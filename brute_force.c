#include <stdio.h>

#include "brute_force.h"
#include "route.h"
#include "sort.h"
#include "analysis.h"

#define BRUTE_FORCE_MAX_PACKAGES 10

int collectVehicleDestinations(
    int vehicleIndex,
    int packageDestinations[],
    int packageAssignments[],
    int packageCount,
    int vertexCount,
    int source,
    int destinations[]
) {
    int destinationCount = 0;
    for (int i = 0; i < packageCount; i++) {
        if (packageAssignments[i] == vehicleIndex) {
            int destination = packageDestinations[i];
            if (destination < 0 || destination >= vertexCount) {
                continue;
            }

            int alreadyAdded = 0;
            for (int j = 0; j < destinationCount; j++) {
                if (destinations[j] == destination) {
                    alreadyAdded = 1;
                    break;
                }
            }

            if (!alreadyAdded && destination != source) {

                if (destinationCount < MAX_LOCATIONS) {
                    destinations[destinationCount] = destination;
                    destinationCount++;
                }
            }
        }
    }

    return destinationCount;
}

void permuteRoute(
    double allPairsDistance[MAX_LOCATIONS][MAX_LOCATIONS],
    int source,
    int destinations[],
    int destinationCount,
    int index,
    double *bestDistance
) {
    if (index == destinationCount) {

        double totalDistance = 0;
        int currentLocation = source;

        for (int i = 0; i < destinationCount; i++) {
            totalDistance += allPairsDistance[currentLocation][destinations[i]];
            currentLocation = destinations[i];
            bruteForceOperations++;
        }
        if (RETURN_TO_WAREHOUSE) {
            totalDistance += allPairsDistance[currentLocation][source];
            bruteForceOperations++;
        }
        if (totalDistance < *bestDistance) {
            *bestDistance = totalDistance;
        }

        return;
    }

    for (int i = index; i < destinationCount; i++) {
        int temporary = destinations[index];
        destinations[index] = destinations[i];
        destinations[i] = temporary;

        permuteRoute(allPairsDistance, source, destinations, destinationCount, index + 1, bestDistance);

        temporary = destinations[index];
        destinations[index] = destinations[i];
        destinations[i] = temporary;
    }
}

double calculateExactRoute(
    double allPairsDistance[MAX_LOCATIONS][MAX_LOCATIONS],
    int source,
    int destinations[],
    int destinationCount
) {
    if (destinationCount == 0) {
        return 0;
    }

    int temporaryDestinations[MAX_LOCATIONS];
    for (int i = 0; i < destinationCount; i++) {
        temporaryDestinations[i] = destinations[i];
    }

    double bestDistance = INF;
    permuteRoute(allPairsDistance, source, temporaryDestinations, destinationCount, 0, &bestDistance);
    return bestDistance;
}

void searchAssignments(
    Graph *graph,
    double allPairsDistance[MAX_LOCATIONS][MAX_LOCATIONS],
    int source,
    Package packages[],
    int packageCount,
    int packageDestinations[],
    Vehicle vehicles[],
    int vehicleCount,
    int packageIndex,
    int currentAssignments[],
    double remainingCapacity[],
    int bestAssignments[],
    double *bestCost
) {
    if (packageIndex == packageCount) {
        bruteForceAssignments++;
        double totalCost = 0;
        for (int v = 0; v < vehicleCount; v++) {
            int destinations[MAX_LOCATIONS];
            int destinationCount = collectVehicleDestinations(
                v,
                packageDestinations,
                currentAssignments,
                packageCount,
                graph->vertexCount,
                source,
                destinations
            );

            if (destinationCount == 0) {
                continue;
            }

            double routeDistance = calculateExactRoute(allPairsDistance, source, destinations, destinationCount);
            totalCost += calculateVehicleCost(vehicles[v], routeDistance);
        }

        if (totalCost < *bestCost) {
            *bestCost = totalCost;
            for (int i = 0; i < packageCount; i++) {
                bestAssignments[i] = currentAssignments[i];
            }
        }

        return;
    }

    double packageWeight = getPackageWeight(packages[packageIndex]);
    for (int v = 0; v < vehicleCount; v++) {
        bruteForceOperations++;
        if (vehicles[v].isAvailable == 1 && packageWeight <= remainingCapacity[v]) {

            currentAssignments[packageIndex] = v;
            remainingCapacity[v] -= packageWeight;

            searchAssignments(
                graph, allPairsDistance, source,
                packages, packageCount, packageDestinations,
                vehicles, vehicleCount,
                packageIndex + 1,
                currentAssignments, remainingCapacity,
                bestAssignments, bestCost
            );

            remainingCapacity[v] += packageWeight;
            currentAssignments[packageIndex] = -1;
        }
    }
}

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
) {
    *bestCost = INF;
    for (int i = 0; i < packageCount; i++) {
        bestAssignments[i] = -1;
    }

    printf("\n========== BRUTE FORCE (EXACT SOLUTION) ==========\n");
    if (packageCount > BRUTE_FORCE_MAX_PACKAGES || packageCount <= 0 || vehicleCount <= 0) {
        printf("Brute force skipped: too many packages for exact search.\n");
        printf("==================================================\n");
        return;
    }

    int currentAssignments[packageCount];
    double remainingCapacity[vehicleCount];

    for (int i = 0; i < packageCount; i++) {
        currentAssignments[i] = -1;
    }
    for (int i = 0; i < vehicleCount; i++) {
        remainingCapacity[i] = vehicles[i].capacity;
    }

    searchAssignments(
        graph, allPairsDistance, source,
        packages, packageCount, packageDestinations,
        vehicles, vehicleCount,
        0,
        currentAssignments, remainingCapacity,
        bestAssignments, bestCost
    );

    if (*bestCost >= INF) {
        printf("No feasible assignment found!\n");
        printf("==================================================\n");
        return;
    }

    printf("Assignments Checked: %lld\n", bruteForceAssignments);

    for (int v = 0; v < vehicleCount; v++) {
        int destinations[MAX_LOCATIONS];
        int destinationCount = collectVehicleDestinations(
            v,
            packageDestinations,
            bestAssignments,
            packageCount,
            graph->vertexCount,
            source,
            destinations
        );

        printf("\nVehicle: %s\n", vehicles[v].name);
        if (destinationCount == 0) {
            printf("No delivery assigned.\n");
            continue;
        }
        printf("Packages: ");

        int first = 1;
        for (int i = 0; i < packageCount; i++) {
            if (bestAssignments[i] == v) {
                if (!first) {
                    printf(", ");
                }
                printf("%s", packages[i].productName);
                first = 0;
            }
        }

        double routeDistance = calculateExactRoute(allPairsDistance, source, destinations, destinationCount);

        printf("\nRoute Distance: %.2f km\n", routeDistance);
        printf("Cost: Rp%.2f\n", calculateVehicleCost(vehicles[v], routeDistance));
    }

    printf("\nMinimum Total Cost: Rp%.2f\n", *bestCost);
    printf("==================================================\n");
}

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
) {
    printf("\n========== NEAREST NEIGHBOR QUALITY ==========\n");
    for (int v = 0; v < vehicleCount; v++) {
        int destinations[MAX_LOCATIONS];
        int destinationCount = collectVehicleDestinations(
            v,
            packageDestinations,
            packageAssignments,
            packageCount,
            graph->vertexCount,
            source,
            destinations
        );
        if (destinationCount == 0) {
            continue;
        }

        double exactDistance = calculateExactRoute(allPairsDistance, source, destinations, destinationCount);
        printf("\nVehicle: %s\n", vehicles[v].name);
        printf("Nearest Neighbor Route: %.2f km\n", vehicleRouteDistance[v]);
        printf("Exact Route: %.2f km\n", exactDistance);
        if (exactDistance > 0) {
            printf("Route Ratio: %.4f\n", vehicleRouteDistance[v] / exactDistance);
        }
    }

    printf("\n==============================================\n");
}
