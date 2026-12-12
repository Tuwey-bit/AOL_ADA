#include <stdio.h>
#include "floyd_warshall.h"

void floydWarshall(
    Graph *graph,
    double dist[MAX_LOCATIONS][MAX_LOCATIONS]
) {
    int n = graph->vertexCount;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dist[i][j] = graph->adjacencyMatrix[i][j];
        }
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                if (dist[i][k] < INF && dist[k][j] < INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }
}

void displayAllPairsShortestPaths(
    Graph *graph,
    double dist[MAX_LOCATIONS][MAX_LOCATIONS]
) {
    int n = graph->vertexCount;

    printf("\n========================================\n");
    printf("     ALL-PAIRS SHORTEST PATH (FLOYD)\n");
    printf("========================================\n\n");
    printf("%-12s", "Location");

    for (int j = 0; j < n; j++) {
        printf("%-12.12s", graph->locationNames[j]);
}

printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%-12.12s", graph->locationNames[i]);

        for (int j = 0; j < n; j++) {
            if (dist[i][j] >= INF) {
                printf("%-12s", "INF");
            } else {
                printf("%-12.2f", dist[i][j]);
            }
        }

        printf("\n");
    }

    printf("\n========================================\n");
}
