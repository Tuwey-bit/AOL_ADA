#include <stdio.h>
#include <string.h>

#include "graph.h"

void initGraph(Graph *graph) {
    graph->vertexCount = 0;
    for (int i = 0; i <MAX_LOCATIONS; i++) {
        for (int j = 0; j < MAX_LOCATIONS; j++) {
            if (i ==j) {
                graph ->adjacencyMatrix[i][j] = 0;
            } else {
                graph->adjacencyMatrix[i][j] = INF;
            }
        }
    }
}

//add location to graph
int addLocation(Graph *graph, const char *name) {
    if (graph->vertexCount >= MAX_LOCATIONS) {
        printf("Error: Maximum location reached!\n");
        return -1;
    }

    int index = graph->vertexCount;
    strcpy(graph->locationNames[index], name);
    graph->vertexCount++;

    return index;
}

//connect two locations
void addEdge(Graph *graph, int source, int destination, double distance) {

    if (source < 0 || source >= graph->vertexCount || destination < 0 || destination >= graph->vertexCount || distance <= 0) {
        printf("Error: Invalid edge data!\n");
        return;
    }


    graph->adjacencyMatrix[source][destination] = distance;
    graph->adjacencyMatrix[destination][source] = distance; // Assuming undirected graph
}

//display graph
void displayGraph(Graph *graph) {
    printf("\n========== GRAPH DISTANCE MATRIX ==========\n\n");
    printf("%-18s", "");
    for (int i = 0; i <graph->vertexCount; i++) {
        printf("%-18s", graph->locationNames[i]);
    }
    printf("\n");
    for (int i = 0; i <graph->vertexCount; i++) {
        printf("%-18s", graph->locationNames[i]);
        for (int j = 0; j <graph->vertexCount; j++) {
            if (graph->adjacencyMatrix[i][j] == INF) {
                printf("%-18s", "INF");
            } else {
                printf("%-18.1f", graph->adjacencyMatrix[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n===========================================\n");
}