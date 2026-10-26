#include <stdio.h>
#include <stdbool.h>

#define N 6   /* Computers A, B, C, D, E, F  ->  indices 0..5 */

/* Recursive DFS; neighbours are scanned in alphabetical (index) order. */
void dfs(int adj[N][N], bool visited[N], int v, int *count) {
    visited[v] = true;                        /* mark on first visit  */
    printf(*count == 0 ? "%c" : " -> %c", 'A' + v);
    (*count)++;

    for (int i = 0; i < N; i++) {
        if (adj[v][i] == 1 && !visited[i]) {
            dfs(adj, visited, i, count);
        }
    }
    /* No unvisited neighbour left: function returns = backtrack */
}

int main(void) {
    int adj[N][N] = {0};
    bool visited[N] = {false};

    /* Network connections: A-B, A-C, B-D, B-E, C-F, E-F */
    char edges[][2] = { {'A','B'}, {'A','C'}, {'B','D'},
                        {'B','E'}, {'C','F'}, {'E','F'} };
    int numEdges = sizeof(edges) / sizeof(edges[0]);

    for (int i = 0; i < numEdges; i++) {
        int u = edges[i][0] - 'A';
        int v = edges[i][1] - 'A';
        adj[u][v] = 1;
        adj[v][u] = 1;                        /* undirected graph */
    }

    printf("Adjacency Matrix:\n   ");
    for (int j = 0; j < N; j++) printf("%3c", 'A' + j);
    printf("\n");
    for (int i = 0; i < N; i++) {
        printf("%3c", 'A' + i);
        for (int j = 0; j < N; j++) printf("%3d", adj[i][j]);
        printf("\n");
    }

    char start = 'A';
    printf("\nDFS traversal starting from Computer %c:\n", start);
    int count = 0;
    dfs(adj, visited, start - 'A', &count);
    printf("\n");

    return 0;
}
