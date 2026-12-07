// formula given in the lab, then FAR/FRR/EER over all 5 users

#include <stdio.h>
#include <stdlib.h>
#include "authentication.h"

#define SET_SIZE 500      // 3000 samples / 6 sets = 500 per set
#define NUM_SETS 6        // set 0 = enrollment, sets 1-5 = verification sessions
#define NUM_USERS 5

// avoid dividing by 0 when a monitored time happens to be 0 in the data
double safeDenom(double v) {
    if (v == 0)
        return 1.0;
    return v;
}

// calculates the deviation D between a reference (enrollment) set and a
// monitored (verification) set, using the formula from the lab
// digraphs = fly times (n-1 = 499 terms), monographs = avg of the two dwell
// times per row (n = 500 terms)
double computeD(Sample *ref, Sample *mon) {

    double digraphSum = 0;
    for (int i = 0; i < SET_SIZE - 1; i++) {
        double diff = ref[i].flyTime - mon[i].flyTime;
        if (diff < 0) diff = -diff;
        digraphSum += diff / safeDenom(mon[i].flyTime);
    }

    double monographSum = 0;
    for (int i = 0; i < SET_SIZE; i++) {
        double refDwell = (ref[i].firstDwellTime + ref[i].secondDwellTime) / 2.0;
        double monDwell = (mon[i].firstDwellTime + mon[i].secondDwellTime) / 2.0;

        double diff = refDwell - monDwell;
        if (diff < 0) diff = -diff;
        monographSum += diff / safeDenom(monDwell);
    }

    double D = ((1.0 / (SET_SIZE - 1)) * digraphSum + (1.0 / SET_SIZE) * monographSum) * 50;
    return D;
}

// splits a user's 3000 loaded samples into 6 sets of 500
// sets[0] is the enrollment set, sets[1..5] are the 5 verification sessions
void splitIntoSets(Sample full[TOTAL_SAMPLES], Sample sets[NUM_SETS][SET_SIZE]) {
    for (int s = 0; s < NUM_SETS; s++) {
        for (int i = 0; i < SET_SIZE; i++) {
            sets[s][i] = full[s * SET_SIZE + i];
        }
    }
}

// runs the full enrollment/verification test for all 5 users at a given
// threshold and fills in the overall FAR and FRR
void runTest(Sample allSets[NUM_USERS][NUM_SETS][SET_SIZE], double thr, double *outFAR, double *outFRR) {

    int totalFR = 0;      // false rejects, out of 5 trials per user (own sessions)
    int totalFRtrials = 0;
    int totalFA = 0;      // false accepts, out of 4*5 trials per user (other users' sessions)
    int totalFAtrials = 0;

    for (int u = 0; u < NUM_USERS; u++) {

        // false reject: user's own 5 verification sessions vs their own enrollment set
        for (int s = 1; s < NUM_SETS; s++) {
            double D = computeD(allSets[u][0], allSets[u][s]);
            if (D >= thr) totalFR++;
            totalFRtrials++;
        }

        // false accept: the other 4 users' verification sessions vs this user's enrollment set
        for (int other = 0; other < NUM_USERS; other++) {
            if (other == u) continue;
            for (int s = 1; s < NUM_SETS; s++) {
                double D = computeD(allSets[u][0], allSets[other][s]);
                if (D <= thr) totalFA++;
                totalFAtrials++;
            }
        }
    }

    *outFRR = (double)totalFR / totalFRtrials;
    *outFAR = (double)totalFA / totalFAtrials;
}

int main(int argc, char *argv[]) {

    if (argc != NUM_USERS + 1) {
        printf("usage: %s user1.txt user2.txt user3.txt user4.txt user5.txt\n", argv[0]);
        return 1;
    }

    Sample full[TOTAL_SAMPLES];
    Sample allSets[NUM_USERS][NUM_SETS][SET_SIZE];

    // load and split each user's data into the 6 sets
    for (int u = 0; u < NUM_USERS; u++) {
        if (!loadUserData(argv[u + 1], full)) {
            printf("failed to load user %d's data\n", u + 1);
            return 1;
        }
        splitIntoSets(full, allSets[u]);
    }
    printf("all 5 users loaded and split into 6 sets of %d samples each.\n\n", SET_SIZE);

    // sweep a range of thresholds to find roughly where FAR = FRR (the EER)
    printf("thr%%\tFAR\tFRR\n");
    double bestThr = -1, bestGap = 1e9;
    for (double thr = 0; thr <= 100; thr += 2) {
        double far, frr;
        runTest(allSets, thr, &far, &frr);
        printf("%.0f\t%.3f\t%.3f\n", thr, far, frr);

        double gap = far - frr;
        if (gap < 0) gap = -gap;
        if (gap < bestGap) {
            bestGap = gap;
            bestThr = thr;
        }
    }

    double far, frr;
    runTest(allSets, bestThr, &far, &frr);
    printf("\nclosest to EER at threshold = %.0f%% -> FAR = %.3f, FRR = %.3f\n", bestThr, far, frr);

    // let the user try their own threshold too, like the lab asks for
    double thr;
    printf("\nenter a threshold to test (%%): ");
    scanf("%lf", &thr);
    runTest(allSets, thr, &far, &frr);
    printf("at threshold %.1f%% -> FAR = %.3f, FRR = %.3f\n", thr, far, frr);

    return 0;
}
