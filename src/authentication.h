// the header file
// purpose: defines structure used to store the keystroke measurements + declares functions used to load data

#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H


#define TOTAL_SAMPLES 3000 // each of the 5 users have 3k samples
#define MAX_USERS 5

// struct containing the five measurements from each row of the keystroke sample data
typedef struct {
    long long firstKey;
    long long secondKey;
    double flyTime;
    double firstDwellTime;
    double secondDwellTime;
} Sample;

// Reads and stores the samples from a user's file
// delcaring here so other c files can use it
int loadUserData(const char *filename, Sample data[TOTAL_SAMPLES]);

#endif
