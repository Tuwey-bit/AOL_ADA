#include <stdio.h>
#include "floyd_warshall.h"
#include "analysis.h"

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
                floydOperations++;
                if (dist[i][k] < INF && dist[k][j] < INF && dist[i][k] + dist[k][j] < dist[i][j]) 
                {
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

int getFloydPath(
    Graph *graph,
    double dist[MAX_LOCATIONS][MAX_LOCATIONS],
    int source,
    int destination,
    int path[]
) {
    int n = graph->vertexCount;
    int pathCount = 0;
    int current = source;

    path[pathCount] = current;
    pathCount++;

    while (current != destination) {
        int next = -1;
        for (int k = 0; k < n; k++) {
            if (k == current) {
                continue;
            }

            double edge = graph->adjacencyMatrix[current][k];
            double difference = edge + dist[k][destination] - dist[current][destination];

            if (difference < 0) {
                difference = -difference;
            }
            if (edge < INF && dist[k][destination] < INF && difference < 1e-9) {
                next = k;
                break;
            }
        }
        if (next == -1 || pathCount >= MAX_LOCATIONS) {
            return 0;
        }
        path[pathCount] = next;
        pathCount++;
        current = next;
    }

    return pathCount;
}
