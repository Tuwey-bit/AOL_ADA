#include <stdio.h>
#include "dijkstra.h"

void dijkstra(
    Graph *graph,

    int source,
    double distance[],
    int previous[]
) {

    int visited[MAX_LOCATIONS] = {0};
    int n = graph->vertexCount;

    //initialize distance and previous
    for (int i = 0; i < n; i++) {
        distance[i] = INF;
        previous[i] = -1;
    }


    distance[source] = 0;

    //process all vertices
    for (int count = 0; count < n; count++) {

        int minIndex = -1;
        double minDistance = INF;

        //find nearest unvisited vertex
        for (int i = 0; i < n; i++) {
            if (!visited[i] && distance[i] < minDistance) {
            
            minDistance = distance[i];
            minIndex = i;
        }
    }

    //stop if no reachable vertex remains
    if (minIndex == -1) {
        break;
    }

    // mark vertex as visited
    visited[minIndex] = 1;
    for (int i = 0; i < n; i++) {

        double weight = graph->adjacencyMatrix[minIndex][i];
        if (!visited[i] && weight != INF) {

            double newDistance = distance[minIndex] + weight;
            if (newDistance < distance[i]) {
                distance[i] = newDistance;
                previous[i] = minIndex;
            }
        }
    }

}
}

//display shortest path
void displayShortestPath(
    Graph *graph,
    int source,
    int destination,
    double distance[],
    int previous[]
){
    if (source < 0 || source >= graph->vertexCount) {
        printf("Invald location!\n");
        return;
    }

    if (distance[destination] == INF) {
        printf("No route available!\n");
        return;
    }

    int path[MAX_LOCATIONS];
    int pathCount = 0;
    int current = destination;

    //reconstruct path
    while (current != -1) {
        path[pathCount] = current;
        pathCount++;

        if (current == source) {
            break;
        }
        current = previous[current];

    }

    //check whether source was reached
    if (path[pathCount - 1] != source) {
        printf("No route available!\n");
        return;
   }
   //display result
    printf("\n========== SHORTEST ROUTE ==========\n");
   printf("Shortest path from %s to %s:\n", graph->locationNames[source], graph->locationNames[destination]);
   printf("shortest distance to: %s\n", graph->locationNames[source]);
   printf("Route: ");
   for (int i = pathCount - 1; i >= 0; i--) {
        printf("%s", graph->locationNames[path[i]]);
        if (i > 0) {
            printf(" -> ");
        }
    }
    printf("\n");
    printf("\nTotal distance: %.2f\n", distance[destination]);
    printf("====================================\n");
}
