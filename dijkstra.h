#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graph.h"

void dijkstra(
    Graph *graph, 
    int source,
    double distance[],
    int previous[]
);

void displayShortestPath(
    Graph *graph,
    int source,
    int destination,
    double distance[],
    int previous[]
);

#endif