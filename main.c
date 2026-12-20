#include <stdio.h>

#include "models/warehouse.h"
#include "models/customer.h"
#include "models/vehicle.h"
#include "models/package.h"

#include "algorithms/graph.h"
#include "algorithms/dijkstra.h"
#include "algorithms/greedy.h"
#include "algorithms/route.h"
#include "algorithms/floyd_warshall.h"
#include "algorithms/brute_force.h"
#include "algorithms/analysis.h"

int main() {

    printf("===============================\n");
    printf("HARDWARE DISTRIBUTION SYSTEM\n");
    printf("===============================\n");
    printf("\nWelcome to Distribution Optimization!\n");

    Warehouse warehouse = {1, "Warehouse A", "Not specified in case data"};

    printf("\n=== WAREHOUSE DATA ===\n");
    printf("ID: %d\n", warehouse.id);
    printf("Name: %s\n", warehouse.name);
    printf("Address: %s\n", warehouse.address);

    Customer customers[] = {
        {1, "P1"},
        {2, "P2"},
        {3, "P3"},
        {4, "P4"},
        {5, "P5"}
    };

    int customerCount = sizeof(customers) / sizeof(customers[0]);

    printf("\n=== CUSTOMER DATA ===\n");

    for (int i = 0; i < customerCount; i++) {
        printf("ID: %d\n", customers[i].id);
        printf("Name: %s\n", customers[i].name);
        printf("----------------------\n");
    }

    Vehicle vehicles[] = {
        {1, "Truck 1", 200, 40.0, 2500.0, 15000.0, 1},
        {2, "Truck 2", 150.0, 40.0, 3000.0, 18000.0, 1}
    };

    int vehicleCount = sizeof(vehicles) / sizeof(vehicles[0]);

    printf("\n=== VEHICLE DATA ===\n");

    for (int i = 0; i < vehicleCount; i++) {
        printf("Vehicle: %s\n", vehicles[i].name);
        printf("Capacity: %.2f kg\n", vehicles[i].capacity);
        printf("Average Speed: %.2f km/h\n", vehicles[i].AvrgSpeed);
        printf("----------------------\n");
    }

    Package packages[] = {
        {1, "Package P1", 1, 1, 1, 20.0},
        {2, "Package P2", 1, 2, 1, 50.0},
        {3, "Package P3", 1, 3, 1, 40.0},
        {4, "Package P4", 1, 4, 1, 70.0},
        {5, "Package P5", 1, 5, 1, 30.0}
    };

    int packageCount = sizeof(packages) / sizeof(packages[0]);

    double totalPackageWeight = 0;

    printf("\n=== PACKAGE DATA ===\n");

    for (int i = 0; i < packageCount; i++) {

        double packageWeight =
            packages[i].quantity * packages[i].unitWeight;

        totalPackageWeight += packageWeight;

        printf("Product: %s\n", packages[i].productName);
        printf("Quantity: %d\n", packages[i].quantity);
        printf("Total Weight: %.2f kg\n", packageWeight);
        printf("----------------------\n");
    }

    printf("Total All Packages: %.2f kg\n", totalPackageWeight);

    // assumptions and limitations

    printf("\n=== ASSUMPTIONS & LIMITATIONS ===\n");
    printf("1. Average speed is %.0f km/h, cost per km and cost per hour follow vehicle data.\n", vehicles[0].AvrgSpeed);
    printf("2. Distance between customers is not given, so vehicle passes the warehouse.\n");
    printf("3. Vehicle departs from warehouse at ");
    printClockTime(DEPARTURE_TIME);
    printf(".\n");
    printf("4. Unloading time is %.2f hours per customer (not given in the case).\n", UNLOADING_TIME_HOURS);
    if (RETURN_TO_WAREHOUSE) {
        printf("5. Every vehicle returns to the warehouse after the last delivery.\n");
    } else {
        printf("5. Vehicle does not return to the warehouse (open route).\n");
    }
    printf("6. Only one warehouse is available, so there is no warehouse selection logic.\n");
    printf("=================================\n");

    // graph creation

    Graph graph;
    initGraph(&graph);

    // add location

    int warehouseA = addLocation(&graph, "Warehouse A");

    // add customer
    int customerVertex[customerCount];

    for (int i = 0; i < customerCount; i++) {
        customerVertex[i] = addLocation(&graph, customers[i].name);
    }

    // distance from warehouse to customers
    double customerDistances[] = {5.0, 10.0, 12.0, 8.0, 15.0};

    // connect warehouse with customers
    for (int i = 0; i <customerCount; i++) {
        addEdge(&graph, warehouseA, customerVertex[i], customerDistances[i]);
    }

    printf("\n=== GRAPH INFORMATION ===\n");
    displayGraph(&graph);

    //floyd warshall
    double allPairsDistance[MAX_LOCATIONS][MAX_LOCATIONS];

    double startTime = getCurrentTimeMs();
    floydWarshall(&graph, allPairsDistance);
    double floydTime = getCurrentTimeMs() - startTime;

    displayAllPairsShortestPaths(&graph, allPairsDistance);


    // package destination

    int packageDestinations[packageCount];

    printf("\n========== PACKAGE DESTINATION MAPPING ==========\n");

    for (int i = 0; i < packageCount; i++) {
        int customerIndex = -1;
        
        for (int j = 0; j < customerCount; j++) {

            if (packages[i].customerId == customers[j].id) {
                customerIndex = j;
                break;
            }
        }

        printf("\nPackage: %s\n", packages[i].productName);

        if (customerIndex != -1) {

            packageDestinations[i] = customerVertex[customerIndex];

            printf("Customer: %s\n", customers[customerIndex].name);
            printf("Destination Vertex: %d\n", packageDestinations[i]);

        } else {

            packageDestinations[i] = -1;
            printf("Status: Customer not found!\n");
        }
    }

    printf("\n=================================================\n");

    // dijkstra algorithm

    double distance[MAX_LOCATIONS];
    int previous[MAX_LOCATIONS];

    int source = warehouseA;

    startTime = getCurrentTimeMs();
    dijkstra(&graph, source, distance, previous);
    double dijkstraTime = getCurrentTimeMs() - startTime;

    printf("\n========== PACKAGE ROUTE CALCULATION ==========\n");

    for (int i = 0; i < packageCount; i++) {

        int destination = packageDestinations[i];

        if (destination == -1) {
            continue;
        }

        printf("\nPackage: %s\n", packages[i].productName);

        if (distance[destination] >= INF) {
            printf("Destination is unreachable!\n");
        } else {
            displayShortestPath(
                &graph,
                source,
                destination,
                distance,
                previous
            );
        }
    }

    printf("\n================================================\n");

    // greedy

    int packageAssignments[packageCount];

    startTime = getCurrentTimeMs();
    greedy(packages, packageCount, vehicles, vehicleCount, packageAssignments);
    double greedyTime = getCurrentTimeMs() - startTime;

    // delivery route 

    double vehicleRouteDistance[vehicleCount];

    startTime = getCurrentTimeMs();
    optimizeVehicleRoutes(&graph, allPairsDistance, source, packageDestinations, packageAssignments, packageCount, vehicleCount, vehicles, vehicleRouteDistance);
    double routeTime = getCurrentTimeMs() - startTime;

    // vehicle usage

    int vehicleUsed[vehicleCount];
    double vehicleLoad[vehicleCount];

    for (int i = 0; i < vehicleCount; i++) {
        vehicleUsed[i] = 0;
        vehicleLoad[i] = 0;
    }

    for (int i = 0; i < packageCount; i++) {

        int vehicleIndex = packageAssignments[i];

        if (vehicleIndex >= 0 && vehicleIndex < vehicleCount) {
            vehicleUsed[vehicleIndex] = 1;
            vehicleLoad[vehicleIndex] += packages[i].quantity * packages[i].unitWeight;
        }
    }

    printf("\n========== VEHICLE USAGE SUMMARY ==========\n");

    int usedVehicleCount = 0;
    double utilizationSum = 0;
    double totalLoad = 0;
    double totalUsedCapacity = 0;

    for (int i = 0; i < vehicleCount; i++) {

        if (vehicleUsed[i]) {

            double utilization = vehicleLoad[i] / vehicles[i].capacity * 100.0;

            usedVehicleCount++;
            utilizationSum += utilization;
            totalLoad += vehicleLoad[i];
            totalUsedCapacity += vehicles[i].capacity;

            printf("%s: Used\n", vehicles[i].name);
            printf("Packages: ");
            int firstPackage = 1;

            for (int j = 0; j < packageCount; j++) {
                if (packageAssignments[j] == i) {
                    if (!firstPackage) {
                        printf(", ");
                    }
                    printf("%s", packages[j].productName);
                    firstPackage = 0;
                }
            }

            printf("\n");
            printf("Total Load: %.2f kg / %.2f kg (%.2f%%)\n", vehicleLoad[i], vehicles[i].capacity, utilization);
        } else {
            printf("%s: Not Used\n", vehicles[i].name);
        }
    }

    if (usedVehicleCount > 0) {
        printf("\nAverage Utilization (Used Vehicles): %.2f%%\n", utilizationSum / usedVehicleCount);
        printf("Total Load / Total Capacity: %.2f kg / %.2f kg (%.2f%%)\n", totalLoad, totalUsedCapacity, totalLoad / totalUsedCapacity * 100.0);
    }
    printf("===========================================\n");


    // delivery cost and time

    double totalOperatingCost = 0;
    double totalVehicleHours = 0;
    double maximumDeliveryTime = 0;

    printf("\n========== DELIVERY COST & TIME ==========\n");

    for (int i = 0; i < vehicleCount; i++) {

        if (!vehicleUsed[i] || vehicleRouteDistance[i] <= 0) {
            continue;
        }
        double travelDistance = vehicleRouteDistance[i];
        double travelTime = travelDistance / vehicles[i].AvrgSpeed;
        double distanceCost = travelDistance * vehicles[i].costPerKm;
        double timeCost = travelTime * vehicles[i].costPerHour;
        double totalCost = distanceCost + timeCost;

        totalOperatingCost += totalCost;
        totalVehicleHours += travelTime;

        if (travelTime > maximumDeliveryTime) {
            maximumDeliveryTime = travelTime;
        }
        printf("\nVehicle: %s\n", vehicles[i].name);
        printf("Total Distance: %.2f km\n", travelDistance);
        printf("Travel Time: %.2f hours\n", travelTime);
        printf("Distance Cost: Rp%.2f\n", distanceCost);
        printf("Time Cost: Rp%.2f\n", timeCost);
        printf("Total Cost: Rp%.2f\n", totalCost);
    }

    // total delivery summary

    printf("\n========== TOTAL DELIVERY SUMMARY ==========\n");
    printf("Total Operating Cost: Rp%.2f\n", totalOperatingCost);
    printf("Total Vehicle Hours: %.2f hours\n", totalVehicleHours);
    printf("Estimated Delivery Time: %.2f hours\n", maximumDeliveryTime);
    printf("============================================\n");

    // brute force (exact solution) as comparison

    int exactAssignments[packageCount];
    double exactCost = 0;

    startTime = getCurrentTimeMs();
    bruteForce(&graph, allPairsDistance, source, packages, packageCount, packageDestinations, vehicles, vehicleCount, exactAssignments, &exactCost);
    double bruteForceTime = getCurrentTimeMs() - startTime;

    printf("\n========== HEURISTIC vs EXACT COMPARISON ==========\n");

    printf("Heuristic (Greedy + Nearest Neighbor): Rp%.2f\n", totalOperatingCost);

    if (exactCost < INF) {

        printf("Exact (Brute Force): Rp%.2f\n", exactCost);
        printf("Cost Difference: Rp%.2f\n", totalOperatingCost - exactCost);

        if (exactCost > 0) {
            printf("Approximation Ratio (Heuristic / Exact): %.4f\n", totalOperatingCost / exactCost);
        }
    } else {
        printf("Exact (Brute Force): not available\n");
    }

    printf("===================================================\n");

    displayNearestNeighborQuality(&graph, allPairsDistance, source, packageDestinations, packageAssignments, packageCount, vehicleCount, vehicles, vehicleRouteDistance);

    // algorithm analysis

    displayAlgorithmAnalysis(floydTime, dijkstraTime, greedyTime, routeTime, bruteForceTime);


    printf("\nDistribution Optimization Completed!\n");


    return 0;
}
