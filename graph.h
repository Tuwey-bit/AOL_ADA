#ifndef GRAPH_H
#define GRAPH_H

#define MAX_LOCATIONS 20
#define INF 999999

typedef struct {
    int vertexCount;

    char locationNames[MAX_LOCATIONS][50];
    double adjacencyMatrix[MAX_LOCATIONS][MAX_LOCATIONS];

}Graph;

void initGraph(Graph *graph);
int addLocation(Graph *graph, const char *name);
void addEdge(Graph *graph, int source, int destination, double distance);
void displayGraph(Graph *graph);
#endif