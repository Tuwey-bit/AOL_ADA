#ifndef FLOYD_WARSHALL_H
#define FLOYD_WARSHALL_H

#include "graph.h"

void floydWarshall(
Graph *graph,
double dist[MAX_LOCATIONS][MAX_LOCATIONS]);

void displayAllPairsShortestPaths(
    Graph *graph,
    double dist[MAX_LOCATIONS][MAX_LOCATIONS]
);

#endif