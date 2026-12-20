#include <stdio.h>
#include "route.h"
#include "floyd_warshall.h"
#include "analysis.h"

double calculateVehicleCost(Vehicle vehicle, double distance) {
double travelTime = distance / vehicle.AvrgSpeed;

return distance * vehicle.costPerKm + travelTime * vehicle.costPerHour;
}


void printClockTime(double hours) {
    int totalMinutes = (int)(hours * 60.0 + 0.5);
    printf("%02d:%02d", (totalMinutes / 60) % 24, totalMinutes % 60);
}

void printFullPath(
    Graph *graph,
    double allPairsDistance[MAX_LOCATIONS][MAX_LOCATIONS],
    int from,
    int to
) {
    int path[MAX_LOCATIONS];
    int pathCount = getFloydPath(graph, allPairsDistance, from, to, path);

    for (int i = 0; i < pathCount; i++) {

        printf("%s", graph->locationNames[path[i]]);

        if (i < pathCount - 1) {
            printf(" -> ");
        }
    }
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
        int fullRoute[MAX_LOCATIONS * (MAX_LOCATIONS + 1)];
        int fullRouteCount = 0;

        fullRoute[fullRouteCount] = source;
        fullRouteCount++;

        printf("Starting Point: %s\n", graph->locationNames[source]);
        printf("Algorithm: Nearest Neighbor (Approximation Heuristic)\n");
        printf("Distance Source: Floyd-Warshall Matrix\n");
        printf("Departure Time: ");
        printClockTime(DEPARTURE_TIME);
        printf("\n");

        while (visitedCount < destinationCount) {
            int nearestDestination = -1;
            double shortestDistance = INF;
            for (int i = 0; i < destinationCount; i++) {
                int candidate = destinations[i];
                nearestNeighborOperations++;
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

            double arrivalTime =
                DEPARTURE_TIME +
                vehicleRouteDistance[v] / vehicles[v].AvrgSpeed +
                UNLOADING_TIME_HOURS * visitedCount;
            double leaveTime = arrivalTime + UNLOADING_TIME_HOURS;

            printf(" -> %s (%.2f km)\n", graph->locationNames[nearestDestination], shortestDistance);
            printf("    Path: ");
            printFullPath(graph, allPairsDistance, currentLocation, nearestDestination);
            printf("\n");
            printf("    Arrival Time: ");
            printClockTime(arrivalTime);
            printf(" | Departure Time: ");
            printClockTime(leaveTime);
            printf("\n");

            int path[MAX_LOCATIONS];
            int pathCount = getFloydPath(graph, allPairsDistance, currentLocation, nearestDestination, path);

            for (int i = 1; i < pathCount; i++) {
                fullRoute[fullRouteCount] = path[i];
                fullRouteCount++;
            }

            visited[nearestDestination] = 1;
            visitedCount++;
            currentLocation = nearestDestination;
        }

        if (RETURN_TO_WAREHOUSE && visitedCount == destinationCount) {
            double returnDistance = allPairsDistance[currentLocation][source];

            vehicleRouteDistance[v] += returnDistance;
            double returnTime =
                DEPARTURE_TIME +
                vehicleRouteDistance[v] / vehicles[v].AvrgSpeed +
                UNLOADING_TIME_HOURS * visitedCount;

            printf(" -> %s (%.2f km) [Return]\n", graph->locationNames[source], returnDistance);
            printf("    Path: ");
            printFullPath(graph, allPairsDistance, currentLocation, source);
            printf("\n");
            printf("    Arrival Time: ");
            printClockTime(returnTime);
            printf("\n");

            int path[MAX_LOCATIONS];
            int pathCount = getFloydPath(graph, allPairsDistance, currentLocation, source, path);

            for (int i = 1; i < pathCount; i++) {
                fullRoute[fullRouteCount] = path[i];
                fullRouteCount++;
            }
        }

        printf("Complete Route: ");

        for (int i = 0; i < fullRouteCount; i++) {
            printf("%s", graph->locationNames[fullRoute[i]]);
            if (i < fullRouteCount - 1) {
                printf(" -> ");
            }
        }

        printf("\n");
        printf("Total Route Distance: %.2f km\n", vehicleRouteDistance[v]);
        if (RETURN_TO_WAREHOUSE) {
            printf("Route Type: Closed Route (Return to Warehouse)\n");
        } else {
            printf("Route Type: Open Route (No Return to Warehouse)\n");
        }
    }
}
