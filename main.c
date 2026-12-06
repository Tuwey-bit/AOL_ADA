#include <stdio.h>

#include "models/warehouse.h"
#include "models/customer.h"
#include "models/package.h"
#include "models/vehicle.h"

#include "algorithms/graph.h"
#include "algorithms/dijkstra.h"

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

    Customer customer = {
        1,
        "Computer Store A",
        "Jakarta",
        -6.208763,
        106.845599
    };

    Vehicle vehicle = {
        1,
        "Truck A",
        1000.0,
        50,
        2500,
        15000,
        1
    };

    Package package = {
        1,
        "Computer monitor",
        1,
        1,
        10,
        2.5
    };

    //dispay warehouse information
     printf("=== WAREHOUSE DATA ===\n");
    printf("ID: %d\n", warehouse.id);
    printf("Name: %s\n", warehouse.name);
    printf("Address: %s\n", warehouse.address);

    // Display customer information
    printf("\n=== CUSTOMER DATA ===\n");
    printf("ID: %d\n", customer.id);
    printf("Name: %s\n", customer.name);
    printf("Address: %s\n", customer.address);

    // Display vehicle information
    printf("\n=== VEHICLE DATA ===\n");
    printf("Vehicle: %s\n", vehicle.name);
    printf("Capacity: %.2f kg\n", vehicle.capacity);

    // Display package information
    printf("\n=== PACKAGE DATA ===\n");
    printf("Product: %s\n", package.productName);
    printf("Quantity: %d\n", package.quantity);

    double totalWeight =
        package.quantity * package.unitWeight;

    printf("Total Weight: %.2f kg\n", totalWeight);

    Graph graph;

    initGraph(&graph);

    //add location
    int warehouseA = addLocation(&graph, "Warehouse A");
    int warehouseB = addLocation(&graph, "warehouse B");

    int storeA = addLocation(&graph, "Store A");
    int storeB = addLocation(&graph, "Store B");
    int storeC = addLocation(&graph, "Store C");

    //add connection and distance
    addEdge(&graph, warehouseA, warehouseB, 10);
    addEdge(&graph, warehouseA, storeA, 5);
    addEdge(&graph, warehouseA, storeB, 8);
    addEdge(&graph, warehouseB, storeC, 4);
    addEdge(&graph, storeA, storeC, 6);
    addEdge(&graph, storeB, storeC, 3);

    displayGraph(&graph);

    //dijkstra algorithm
    double distance[MAX_LOCATIONS];
    int previous[MAX_LOCATIONS];

    //set starting point
    int source = warehouseA;
    int destination = storeC;

    //run dijkstra algorithm
    dijkstra(
        &graph,
        source,
        distance,
        previous
    );

    //display shortest path
    displayShortestPath(
        &graph,
        source,
        destination,
        distance,
        previous
    );
    
    //vehicle check
    double totalWeight = package.quantity * package.unitWeight;

    printf("\n=== VEHICLE SELECTION ===\n");
    printf("Total Weight of Package: %.2f kg\n", totalWeight);
    printf("Truck Capacity: %.2f kg\n", vehicle.capacity);

    if (vehicle.isAvailable == 1 && totalWeight <= vehicle.capacity) {
        printf("Status: Vehicle is available and can carry the package.\n");   
    }
    else {
        printf("Status: Vehicle is not available or cannot carry the package.\n");
    }

    //Package assignment
    

    return 0;
}

