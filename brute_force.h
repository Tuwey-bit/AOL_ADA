#ifndef BRUTE_FORCE_H
#define BRUTE_FORCE_H

#include "graph.h"
#include "../models/package.h"
#include "../models/vehicle.h"

void bruteForce(
    Graph *graph,
    double allPairsDistance[MAX_LOCATIONS][MAX_LOCATIONS],
    int source,
    Package packages[],
    int packageCount,
    int packageDestinations[],
    Vehicle vehicles[],
    int vehicleCount,
    int bestAssignments[],
    double *bestCost
);

void displayNearestNeighborQuality(
    Graph *graph,
    double allPairsDistance[MAX_LOCATIONS][MAX_LOCATIONS],
    int source,
    int packageDestinations[],
    int packageAssignments[],
    int packageCount,
    int vehicleCount,
    Vehicle vehicles[],
    double vehicleRouteDistance[]
);

#endif
