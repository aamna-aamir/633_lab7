#include <stdio.h>
#include <string.h>
#include "authentication.h"

// coad the keystroke data from a user's text file
int loadUserData(const char *filename, Sample data[TOTAL_SAMPLES]) {

    FILE *file = fopen(filename, "r"); // open file in read mode

    // check whether the file was opened successfully
    if (file == NULL) {
        printf("Error: The file, %s\n, could no be opened", filename);
        return 0;
    }

    char line[512];

    // read the first row (using fgets) = aka header row and do nothing with it (skip it)
    if (fgets(line, sizeof(line), file) == NULL) { // if the first line is null, then file is empty -> quit
        printf("Error: File %s is empty.\n", filename);
        fclose(file);
        return 0;
    }

    int count = 0;
    // read each remaining line
    while (fgets(line, sizeof(line), file) != NULL) {

        // ignore empty lines
        if (strspn(line, " \t\r\n") == strlen(line)) {
            continue;
        }

        // check that there are exactly 3000 data rows
        if (count >= TOTAL_SAMPLES) {
            printf("Error: There are too many samples in %s.\n", filename);
            fclose(file);
            return 0;
        }

        // extract the five measurements from the current row
        int fields = sscanf(line, "%lld %lld %lf %lf %lf",
                            &data[count].firstKey,
                            &data[count].secondKey,
                            &data[count].flyTime,
                            &data[count].firstDwellTime,
                            &data[count].secondDwellTime);

        // check that all five measurements were read
        if (fields != 5) {
            printf("Error: There is invalid data at row %d in %s.\n", count + 1, filename);
            fclose(file);
            return 0;
        }

        count++;
    }

    fclose(file);

    // verify that the file contained exactly 3000 samples
    if (count != TOTAL_SAMPLES) {
        printf("Error: Expected %d samples in %s, but only found %d.\n", TOTAL_SAMPLES, filename, count);
        return 0;
    }

    return 1;
}


