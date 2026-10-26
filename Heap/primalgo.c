#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_VERTICES 20
#define INF 999999

int findMinKeyVertex(int key[], bool selected[], int V) {
    int min = INF, min_index = -1;
    for (int v = 0; v < V; v++) {
        if (!selected[v] && key[v] < min) {
            min = key[v];
            min_index = v;
        }
    }
    return min_index;
}

void primMST(int cost[MAX_VERTICES][MAX_VERTICES], int V) {
    int parent[MAX_VERTICES];
    int key[MAX_VERTICES];
    bool selected[MAX_VERTICES];

    for (int i = 0; i < V; i++) {
        key[i] = INF;
        selected[i] = false;
        parent[i] = -1;
    }

    // Start from vertex 0
    key[0] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = findMinKeyVertex(key, selected, V);

        if (u == -1 || key[u] == INF) {
            printf("\nGraph is disconnected! Minimum Spanning Tree cannot be formed.\n");
            return;
        }

        selected[u] = true;

        for (int v = 0; v < V; v++) {
            if (cost[u][v] && !selected[v] && cost[u][v] < key[v]) {
                parent[v] = u;
                key[v] = cost[u][v];
            }
        }
    }

    int totalWeight = 0;
    printf("\n--- Minimum Spanning Tree (MST) Edges ---\n");
    printf("Edge \t\t Weight\n");
    for (int i = 1; i < V; i++) {
        if (parent[i] != -1) {
            printf("%d - %d \t\t %d\n", parent[i], i, cost[i][parent[i]]);
            totalWeight += cost[i][parent[i]];
        }
    }
    printf("-----------------------------------------\n");
    printf("Total Minimum Spanning Tree Weight = %d\n", totalWeight);
}

int main() {
    int V, E;
    int cost[MAX_VERTICES][MAX_VERTICES];

    printf("Enter the number of vertices: ");
    if (scanf("%d", &V) != 1 || V <= 0 || V > MAX_VERTICES) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    // Initialize adjacency matrix
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (i == j) cost[i][j] = 0;
            else cost[i][j] = INF;
        }
    }

    printf("Enter the number of edges: ");
    scanf("%d", &E);

    printf("Enter edges (source destination weight) using 0-based indexing:\n");
    for (int i = 0; i < E; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        if (u >= 0 && u < V && v >= 0 && v < V) {
            cost[u][v] = w;
            cost[v][u] = w;
        }
    }

    primMST(cost, V);

    return 0;
}