#ifndef GREEDY_H
#define GREEDY_H

#include "../models/package.h"
#include "../models/vehicle.h"

void greedy(
    Package packages[],
    int packageCount,
    Vehicle vehicles[],
    int vehicleCount,
    int packageAssignments[]
);

#endif