#include <stdio.h>

#define MAX_VERTICES 20
#define INF 999999

void floydWarshall(int V, int graph[MAX_VERTICES][MAX_VERTICES]) {
    long long dist[MAX_VERTICES][MAX_VERTICES];

    // Initialize distance matrix with the given graph weights
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            dist[i][j] = graph[i][j];
        }
    }

    // Main Floyd-Warshall triple nested loop (k must be outermost)
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                // Never do arithmetic with INF
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    // Negative-weight cycle check: a negative diagonal entry means a cycle
    for (int i = 0; i < V; i++) {
        if (dist[i][i] < 0) {
            printf("\nWarning: Negative weight cycle detected in the graph!\n");
            printf("Shortest paths are not well defined.\n");
            return;
        }
    }

    // Display the final shortest distance matrix
    printf("\n--- All-Pairs Shortest Distance Matrix ---\n\t");
    for (int i = 0; i < V; i++) {
        printf("V%d\t", i);
    }
    printf("\n");

    for (int i = 0; i < V; i++) {
        printf("V%d\t", i);
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF) {
                printf("INF\t");
            } else {
                printf("%lld\t", dist[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    int V, E, directed;
    int graph[MAX_VERTICES][MAX_VERTICES];

    printf("Enter number of vertices (1-%d): ", MAX_VERTICES);
    if (scanf("%d", &V) != 1 || V <= 0 || V > MAX_VERTICES) {
        printf("Invalid vertex count.\n");
        return 1;
    }

    printf("Is the graph directed? (1 = Yes, 0 = No): ");
    if (scanf("%d", &directed) != 1 || (directed != 0 && directed != 1)) {
        printf("Invalid choice.\n");
        return 1;
    }

    // Initialize matrix: 0 on the diagonal, INF elsewhere
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            graph[i][j] = (i == j) ? 0 : INF;
        }
    }

    printf("Enter number of edges: ");
    if (scanf("%d", &E) != 1 || E < 0) {
        printf("Invalid edge count.\n");
        return 1;
    }

    printf("Enter edges (source destination weight), 0-based indexing:\n");
    for (int i = 0; i < E; i++) {
        int u, v, w;
        if (scanf("%d %d %d", &u, &v, &w) != 3) {
            printf("Invalid edge input.\n");
            return 1;
        }
        if (u < 0 || u >= V || v < 0 || v >= V) {
            printf("Warning: edge (%d, %d) ignored - vertex out of range.\n", u, v);
            continue;
        }
        // Keep the smaller weight if the same edge is entered twice
        if (w < graph[u][v]) {
            graph[u][v] = w;
        }
        if (!directed && w < graph[v][u]) {
            graph[v][u] = w;
        }
    }

    floydWarshall(V, graph);

    return 0;
}