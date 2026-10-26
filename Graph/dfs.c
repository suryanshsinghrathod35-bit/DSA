#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 50

/* Reads one integer; returns true on success.
   On bad input the rest of the line is discarded and false is returned. */
bool readInt(int *value) {
    int r = scanf("%d", value);
    if (r == EOF) {
        printf("\nInput ended unexpectedly.\n");
        exit(1);
    }
    if (r == 1) return true;
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
    return false;
}

/* Recursive DFS on an adjacency matrix.
   'count' tells how many vertices have been printed so far (used for spacing). */
void dfs(int adj[MAX_VERTICES][MAX_VERTICES], bool visited[], int n,
         int v, int *count) {
    visited[v] = true;                    /* mark when first explored      */
    printf(*count == 0 ? "%d" : " -> %d", v);
    (*count)++;

    for (int i = 0; i < n; i++) {         /* ascending order of neighbours */
        if (adj[v][i] == 1 && !visited[i]) {
            dfs(adj, visited, n, i, count);
        }
    }
    /* returning from this call = backtracking to the caller vertex */
}

int main(void) {
    int adj[MAX_VERTICES][MAX_VERTICES] = {0};
    bool visited[MAX_VERTICES] = {false};
    int n, e, start;

    printf("Enter the number of vertices (1-%d): ", MAX_VERTICES);
    while (!readInt(&n) || n < 1 || n > MAX_VERTICES)
        printf("Invalid input. Enter a number between 1 and %d: ", MAX_VERTICES);

    int maxEdges = n * (n - 1) / 2;
    printf("Enter the number of edges (0-%d): ", maxEdges);
    while (!readInt(&e) || e < 0 || e > maxEdges)
        printf("Invalid input. Enter a number between 0 and %d: ", maxEdges);

    if (e > 0)
        printf("Enter the edges (u v), vertices are 0 to %d:\n", n - 1);
    for (int i = 0; i < e; ) {
        int u, v;
        printf("Edge %d: ", i + 1);
        if (!readInt(&u) || !readInt(&v)) {
            printf("  Invalid input. Please enter two integers.\n");
            continue;
        }
        if (u < 0 || u >= n || v < 0 || v >= n) {
            printf("  Vertex out of range. Try again.\n");
            continue;
        }
        if (u == v) {
            printf("  Self-loops are not allowed. Try again.\n");
            continue;
        }
        if (adj[u][v] == 1) {
            printf("  This edge already exists. Try again.\n");
            continue;
        }
        adj[u][v] = 1;
        adj[v][u] = 1;                    /* undirected graph */
        i++;
    }

    printf("Enter the starting vertex (0-%d): ", n - 1);
    while (!readInt(&start) || start < 0 || start >= n)
        printf("Invalid input. Enter a vertex between 0 and %d: ", n - 1);

    printf("\nAdjacency Matrix:\n   ");
    for (int j = 0; j < n; j++) printf("%3d", j);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%3d", i);
        for (int j = 0; j < n; j++) printf("%3d", adj[i][j]);
        printf("\n");
    }

    printf("\nDFS traversal starting from vertex %d:\n", start);
    int count = 0;
    dfs(adj, visited, n, start, &count);
    printf("\n");

    return 0;
}
