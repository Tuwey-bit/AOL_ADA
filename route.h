
#ifndef ROUTE_H
#define ROUTE_H

#include "graph.h"
#include "../models/vehicle.h"

#define RETURN_TO_WAREHOUSE 1  
#define DEPARTURE_TIME 8.0        
#define UNLOADING_TIME_HOURS 0.0   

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

void printClockTime(double hours);

#endif
