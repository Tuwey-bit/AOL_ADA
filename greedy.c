#include <stdio.h>
#include "greedy.h"
#include "sort.h"

#include "../models/package.h"
#include "../models/vehicle.h"


void greedy(
    Package packages[],
    int packageCount,
    Vehicle vehicles[],
    int vehicleCount,
    int packageAssignments[]
) {
    if (packageCount <= 0 || vehicleCount <= 0) {
        return;
    }

    int packageOrder[packageCount];
    int temp[packageCount];
    double remainingCapacity[vehicleCount];

    for (int i = 0; i < packageCount; i++) {
        packageOrder[i] = i;
        packageAssignments[i] = -1;
    }
    for (int i = 0; i < vehicleCount; i++) {
        remainingCapacity[i] = vehicles[i].capacity;
    }

    mergeSort(packageOrder, temp, 0, packageCount - 1, packages);

    for (int i = 0; i < packageCount; i++) {

        int packageIndex = packageOrder[i];
        double packageWeight = getPackageWeight(packages[packageIndex]);
        int bestVehicle = -1;
        double minimumCost = 1e100;
        double minimumRemaining = 1e100;

        for (int j = 0; j < vehicleCount; j++) {
            if (vehicles[j].isAvailable == 1 && packageWeight <= remainingCapacity[j]) {

                double effectiveCost =
                    vehicles[j].costPerKm +
                    vehicles[j].costPerHour / vehicles[j].AvrgSpeed;

                double remaining =
                    remainingCapacity[j] - packageWeight;

                if (effectiveCost < minimumCost ||
                    (effectiveCost == minimumCost &&
                     remaining < minimumRemaining)) {
                    minimumCost = effectiveCost;
                    minimumRemaining = remaining;
                    bestVehicle = j;
                }
            }
        }

        if (bestVehicle != -1) {

            packageAssignments[packageIndex] = bestVehicle;
            remainingCapacity[bestVehicle] -= packageWeight;
        } else {

            printf("\nPackage: %s\n", packages[packageIndex].productName);

            printf("Status: No available vehicle!\n");
        }
    }
}
