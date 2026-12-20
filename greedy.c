
#include <stdio.h>
#include "greedy.h"
#include "sort.h"
#include "analysis.h"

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

    printf("\n========== MERGE SORT RESULT ==========\n");

    for (int i = 0; i < packageCount; i++) {

        int packageIndex = packageOrder[i];

        printf("%s - %.2f kg\n", packages[packageIndex].productName, getPackageWeight(packages[packageIndex]));
    }

    printf("=======================================\n");


    printf("\n===== GREEDY COST-BASED BEST FIT ASSIGNMENT =====\n");

    for (int i = 0; i < packageCount; i++) {

        int packageIndex = packageOrder[i];

        double packageWeight = getPackageWeight(packages[packageIndex]);

        int bestVehicle = -1;
        double minimumCost = 1e100;
        double minimumRemaining = 1e100;

        for (int j = 0; j < vehicleCount; j++) {

            greedyOperations++;

            if (vehicles[j].isAvailable == 1 && packageWeight <= remainingCapacity[j]) {

                double effectiveCost =
                    vehicles[j].costPerKm +
                    vehicles[j].costPerHour / vehicles[j].AvrgSpeed;
                double remaining =
                    remainingCapacity[j] - packageWeight;

                if (effectiveCost < minimumCost || (effectiveCost == minimumCost && remaining < minimumRemaining)) 
                {
                    minimumCost = effectiveCost;
                    minimumRemaining = remaining;
                    bestVehicle = j;
                }
            }
        }

        if (bestVehicle != -1) {

            packageAssignments[packageIndex] = bestVehicle;
            remainingCapacity[bestVehicle] -= packageWeight;

            printf("\nPackage: %s\n", packages[packageIndex].productName);
            printf("Weight: %.2f kg\n", packageWeight);
            printf("Assigned to: %s\n", vehicles[bestVehicle].name);
            printf("Effective Cost: Rp%.2f/km\n", minimumCost);
            printf("Remaining Capacity: %.2f kg\n", remainingCapacity[bestVehicle]);
        } else {

            printf("\nPackage: %s\n", packages[packageIndex].productName);

            printf("Status: No available vehicle!\n");
        }
    }

    printf("\n===== END OF GREEDY ASSIGNMENT =====\n");
}
