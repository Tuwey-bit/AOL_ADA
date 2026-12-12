
#ifndef ROUTE_H
#define ROUTE_H

#include "graph.h"
#include "../models/vehicle.h"

void optimizeVehicleRoutes(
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

double calculateVehicleCost(Vehicle vehicle, double distance);

#endif
