#define _POSIX_C_SOURCE 199309L

#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

#include "analysis.h"

long long floydOperations = 0;
long long dijkstraOperations = 0;
long long mergeSortOperations = 0;
long long greedyOperations = 0;
long long nearestNeighborOperations = 0;
long long bruteForceAssignments = 0;
long long bruteForceOperations = 0;

double getCurrentTimeMs(void) {
#ifdef _WIN32
    LARGE_INTEGER frequency;
    LARGE_INTEGER counter;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart * 1000.0 / (double)frequency.QuadPart;
#else
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return now.tv_sec * 1000.0 + now.tv_nsec / 1000000.0;
#endif
}

void displayAlgorithmAnalysis(
    double floydTime,
    double dijkstraTime,
    double greedyTime,
    double routeTime,
    double bruteForceTime
) {
    printf("\n========== ALGORITHM ANALYSIS ==========\n\n");
    printf("%-28s %-12s %-12s %-16s %-14s\n", "Algorithm", "Operations", "Time (ms)", "Time Complexity", "Space");
    printf("%-28s %-12lld %-12.4f %-16s %-14s\n", "Floyd-Warshall", floydOperations, floydTime, "O(V^3)", "O(V^2)");
    printf("%-28s %-12lld %-12.4f %-16s %-14s\n", "Dijkstra", dijkstraOperations, dijkstraTime, "O(V^2)", "O(V)");
    printf("%-28s %-12lld %-12s %-16s %-14s\n", "Merge Sort", mergeSortOperations, "(in Greedy)", "O(n log n)", "O(n)");
    printf("%-28s %-12lld %-12.4f %-16s %-14s\n", "Greedy Cost-Based Best Fit", greedyOperations, greedyTime, "O(n x m)", "O(n + m)");
    printf("%-28s %-12lld %-12.4f %-16s %-14s\n", "Nearest Neighbor (Approx.)", nearestNeighborOperations, routeTime, "O(k^2)", "O(k)");
    printf("%-28s %-12lld %-12.4f %-16s %-14s\n", "Brute Force (Exact)", bruteForceOperations, bruteForceTime, "O(m^n x k!)", "O(n + k)");

    printf("\nBrute Force Assignments Checked: %lld\n", bruteForceAssignments);
    printf("\nV = locations, n = packages, m = vehicles, k = destinations per vehicle\n");
    printf("Note: Greedy and Nearest Neighbor time includes console output.\n");
    printf("      Operations count is the more reliable basis for comparison.\n");

    printf("========================================\n");
}

