#include <stdio.h>

#include "route.h"

double calculateVehicleCost(Vehicle vehicle, double distance) {
    double travelTime = distance / vehicle.AvrgSpeed;

    return distance * vehicle.costPerKm + travelTime * vehicle.costPerHour;
}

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
) {

    for (int v = 0; v < vehicleCount; v++) {

        vehicleRouteDistance[v] = 0;

        int destinations[MAX_LOCATIONS];
        int destinationCount = 0;

        int visited[MAX_LOCATIONS] = {0};

        for (int i = 0; i < packageCount; i++) {

            if (packageAssignments[i] == v) {

                int destination = packageDestinations[i];

                if (destination < 0 ||
                    destination >= graph->vertexCount) {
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

        printf("\n========== DELIVERY ROUTE ==========\n");
        printf("Vehicle: %s\n", vehicles[v].name);

        if (destinationCount == 0) {
            printf("No delivery assigned.\n");
            continue;
        }

        int currentLocation = source;
        int visitedCount = 0;

        printf("Starting Point: %s\n", graph->locationNames[source]);
        printf("Algorithm: Nearest Neighbor (Approximation Heuristic)\n");
        printf("Distance Source: Floyd-Warshall Matrix\n");

        while (visitedCount < destinationCount) {
            int nearestDestination = -1;
            double shortestDistance = INF;

            for (int i = 0; i < destinationCount; i++) {
                int candidate = destinations[i];

                if (!visited[candidate] &&
                    allPairsDistance[currentLocation][candidate] < shortestDistance) {

                    shortestDistance = allPairsDistance[currentLocation][candidate];
                    nearestDestination = candidate;
                }
            }

            if (nearestDestination == -1 ||
                shortestDistance >= INF) {

                printf("Warning: Remaining destination unreachable.\n");
                break;
            }

            vehicleRouteDistance[v] += shortestDistance;

            printf(
                " -> %s (%.2f km)\n",
                graph->locationNames[nearestDestination],
                shortestDistance
            );

            visited[nearestDestination] = 1;
            visitedCount++;

            currentLocation = nearestDestination;
        }

        if (visitedCount == destinationCount) {
            double returnDistance = allPairsDistance[currentLocation][source];
            
            vehicleRouteDistance[v] += returnDistance;

            printf(
                " -> %s (%.2f km) [Return]\n",
                graph->locationNames[source],
                returnDistance
            );
        }

        printf(
            "Total Route Distance: %.2f km\n",
            vehicleRouteDistance[v]
        );

        printf("Route Type: Closed Route (Return to Warehouse)\n");
    }
}
