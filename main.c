#include <stdio.h>

#include "models/warehouse.h"
#include "models/customer.h"
#include "models/package.h"
#include "models/vehicle.h"

#include "algorithms/graph.h"
#include "algorithms/dijkstra.h"
#include "algorithms/greedy.h"

int main() {

    printf("===============================\n");
    printf("HARDWARE DISTRIBUTION SYSTEM\n");
    printf("===============================\n");

    printf("\nWelcome to Distribution Optimization!\n\n");

    Warehouse warehouse = {
        1,
        "Main Warehouse",
        "Bandung",
        -6.914744,
        107.609810
    };

    Customer customer[] = {   
        {1, "Computer Store A", "Store A", 0.0, 0.0},
        {2, "Computer Store B", "Store B", 0.0, 0.0 },
        {3, "Computer Store C", "Store C", 0.0, 0.0},
        {4, "Computer Store D", "Store D", 0.0, 0.0}
    };
    int customerCount = sizeof(customer) / sizeof(customer[0]);

    Vehicle vehicles[] = {
        {1, "Truck A", 1000.0, 50, 2500, 15000, 1},
        {2, "Truck B", 100.0, 45, 3000, 18000, 1},
        {3, "Truck C", 30.0, 40, 2000, 12000, 1}
    };

    int vehicleCount = sizeof(vehicles) / sizeof(vehicles[0]);

    Package packages[] = {
        {1, "Computer Monitor", 1, 1, 10, 2.5},
        {2, "Keyboard", 1, 2, 3, 2.0},
        {3, "Printer", 1, 3, 4, 10.0},
        {4, "Computer Mouse", 1, 4, 10, 0.5}
    };

    int packageCount = sizeof(packages) / sizeof(packages[0]);

    //dispay warehouse information
     printf("=== WAREHOUSE DATA ===\n");
    printf("ID: %d\n", warehouse.id);
    printf("Name: %s\n", warehouse.name);
    printf("Address: %s\n", warehouse.address);

    // Display customer information
    printf("\n=== CUSTOMER DATA ===\n");
    for ( int i = 0; i < customerCount; i++) {
    printf("ID: %d\n", customer[i].id);
    printf("Name: %s\n", customer[i].name);
    printf("Address: %s\n", customer[i].address);
    printf("----------------------\n");
    }
    

    // Display vehicle information
    printf("\n=== VEHICLE DATA ===\n");
    printf("Vehicle: %s\n", vehicles[0].name);
    printf("Capacity: %.2f kg\n", vehicles[0].capacity);

    // Display package information
    printf("\n=== PACKAGE DATA ===\n");
    printf("Product: %s\n", packages[0].productName);
    printf("Quantity: %d\n", packages[0].quantity);

    double totalWeight = 0;
    for (int i = 0; i < packageCount; i++) {
        totalWeight += packages[i].quantity * packages[i].unitWeight;
    }

    printf("Total Weight: %.2f kg\n", totalWeight);

    Graph graph;

    initGraph(&graph);

    //add location
    int warehouseA = addLocation(&graph, "Warehouse A");
    int warehouseB = addLocation(&graph, "warehouse B");

    int storeA = addLocation(&graph, "Store A");
    int storeB = addLocation(&graph, "Store B");
    int storeC = addLocation(&graph, "Store C");
    int storeD = addLocation(&graph, "Store D");

    //Map customer ID to graph vertex
    int customerVertex[] = {storeA, storeB, storeC, storeD};
    int packageDestinations[packageCount];

    //add connection and distance
    addEdge(&graph, warehouseA, warehouseB, 10);
    addEdge(&graph, warehouseA, storeA, 5);
    addEdge(&graph, warehouseA, storeB, 8);
    addEdge(&graph, warehouseB, storeC, 4);
    addEdge(&graph, storeA, storeC, 6);
    addEdge(&graph, storeB, storeC, 3);
    addEdge(&graph, storeC, storeD, 7);

    displayGraph(&graph);

    //dijkstra algorithm
    double distance[MAX_LOCATIONS];
    int previous[MAX_LOCATIONS];

    //set starting point
    int source = warehouseA;
    int destination = storeC;

    //run dijkstra algorithm
    dijkstra(
        &graph, source, distance, previous
    );

    //display shortest path
    displayShortestPath(
        &graph, source, destination, distance, previous
    );
    

    printf("\n=== VEHICLE SELECTION ===\n");
    printf("Total Weight of Package: %.2f kg\n", totalWeight);
    printf("Truck Capacity: %.2f kg\n", vehicles[0].capacity);

    if (vehicles[0].isAvailable == 1 && totalWeight <= vehicles[0].capacity) {
        printf("Status: Vehicle is available and can carry the package.\n");   
    }
    else {
        printf("Status: Vehicle is not available or cannot carry the package.\n");
    }

    int packageAssignments[packageCount];

    greedy(
        packages, 
        packageCount, 
        vehicles, 
        vehicleCount,
        packageAssignments
    );

    printf("\n========== VEHICLE USAGE SUMMARY ==========\n");
    int vehicleUsed[vehicleCount];

    //initialize all vehicles as unused
    for (int i = 0; i < vehicleCount; i++) {
        vehicleUsed[i] = 0;
    }

    //check package assignments
    for (int i = 0; i < packageCount; i++) {
        if (packageAssignments[i] != -1) {
            vehicleUsed[packageAssignments[i]] = 1;
        }
    }

    //display vehicle usage
    for (int i = 0; i <vehicleCount; i++) {
        printf("%s: %s\n", vehicles[i].name, vehicleUsed[i] ? "Used" : "Not Used");
    }

    printf("===========================================\n");
    
    printf("\n========== DELIVERY COST & TIME ==========\n");
    double totalOperatingCost = 0;
    double totalVehicleHours = 0;
    double maximumDeliveryTime = 0;

    for (int i = 0; i < vehicleCount; i++) {
        if (vehicleUsed[i] == 1) {
            double travelDistance = distance[destination];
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
        printf("Distance: %.2f km\n", travelDistance);
        printf("Travel Time: %.2f hours\n", travelTime);
        printf("Distance Cost: Rp%.2f\n", distanceCost);
        printf("Time Cost: Rp%.2f\n", timeCost);
        printf("Total Cost: Rp%.2f\n", totalCost);
        }
    }

    printf("\n========== TOTAL DELIVERY SUMMARY ==========\n");
    printf("Total Operating Cost: Rp%.2f\n", totalOperatingCost);
    printf("Total Vehicle Hours: %.2f hours\n", totalVehicleHours);
    printf("Estimated Delivery Time: %.2f hours\n", maximumDeliveryTime);
    printf("============================================\n");
     
    printf("\n========== PACKAGE DESTINATION MAPPING ==========\n");
    for (int i = 0; i < packageCount; i++) {
        int customerIndex = -1;

        //fig customer based on customer id
        for (int j = 0; j < customerCount; j++) {
            if (packages[i].customerId == customer[j].id) {
                customerIndex = j;
                break;
            }
        }
        if (customerIndex != -1) {
            packageDestinations[i] = customerVertex[customerIndex];

        printf("\nPackage: %s\n", packages[i].productName);
        printf("Customer: %s\n", customer[customerIndex].name);
        printf("Destination Vertex: %d\n", packageDestinations[i]);
        } else {
            packageDestinations[i] = -1;

        printf("\nPackage: %s\n", packages[i].productName);
        printf("Status: Customer not found!\n");
    }
}

printf("\n=================================================\n");        
        
    
    return 0;
}