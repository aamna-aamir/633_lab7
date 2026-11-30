#include <stdio.h>
#include "authentication.h"

int main(int argc, char *argv[]) {

    // atleast one dataset file is required but no more than 5 (since 5 users)
    if (argc < 2 || argc > MAX_USERS + 1) {
        printf("Incorect number of files provided");
        return 1;
    }

    Sample data[TOTAL_SAMPLES];

    int numUsers = argc - 1;

    // process each user's dataset
    for (int user = 0; user < numUsers; user++) {

        printf("\nProcessing User %d...\n", user + 1);

        // load the current user's dataset
        if (!loadUserData(argv[user + 1], data)) {
            printf("Failed to load User %d's dataset.\n", user + 1);
            return 1;
        }

        printf("%d samples were successfully loaded.\n", TOTAL_SAMPLES);

        // display the first sample as a verification
        printf("First sample: %lld %lld %.2f %.2f %.2f\n",
               data[0].firstKey,
               data[0].secondKey,
               data[0].flyTime,
               data[0].firstDwellTime,
               data[0].secondDwellTime);
    }

    printf("\nAll datasets loaded successfully.\n");
    return 0;
}
