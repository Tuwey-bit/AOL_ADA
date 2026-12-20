#ifndef ANALYSIS_H
#define ANALYSIS_H

extern long long floydOperations;
extern long long dijkstraOperations;
extern long long mergeSortOperations;
extern long long greedyOperations;
extern long long nearestNeighborOperations;
extern long long bruteForceAssignments;
extern long long bruteForceOperations;

double getCurrentTimeMs(void);

void displayAlgorithmAnalysis(
    double floydTime,
    double dijkstraTime,
    double greedyTime,
    double routeTime,
    double bruteForceTime
);

void displayNPNotes(void);

#endif
