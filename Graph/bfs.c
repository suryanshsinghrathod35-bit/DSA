#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 50

// Queue Structure
typedef struct {
    int items[MAX_VERTICES];
    int front;
    int rear;
} Queue;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

bool isEmpty(Queue *q) {
    return q->front > q->rear;
}

void enqueue(Queue *q, int value) {
    if (q->rear == MAX_VERTICES - 1) {
        printf("Queue Overflow\n");
        return;
    }
    q->rear++;
    q->items[q->rear] = value;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return -1;
    }
    int item = q->items[q->front];
    q->front++;
    return item;
}

void bfs(int adj[MAX_VERTICES][MAX_VERTICES], int numVertices, int startVertex) {
    bool visited[MAX_VERTICES] = {false};
    Queue q;
    initQueue(&q);

    // Start with the initial vertex
    visited[startVertex] = true;
    enqueue(&q, startVertex);

    printf("\nBFS Traversal Order starting from vertex %d: ", startVertex);

    while (!isEmpty(&q)) {
        int currentVertex = dequeue(&q);
        printf("%d ", currentVertex);

        // Check all adjacent vertices
        for (int i = 0; i < numVertices; i++) {
            if (adj[currentVertex][i] == 1 && !visited[i]) {
                visited[i] = true;
                enqueue(&q, i);
            }
        }
    }
    printf("\n");
}

int main() {
    int numVertices, numEdges;
    int adj[MAX_VERTICES][MAX_VERTICES] = {0};

    printf("Enter the number of vertices: ");
    if (scanf("%d", &numVertices) != 1 || numVertices <= 0) return 0;

    printf("Enter the number of edges: ");
    if (scanf("%d", &numEdges) != 1) return 0;

    printf("Enter the edges (source destination):\n");
    for (int i = 0; i < numEdges; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
            adj[u][v] = 1;
            adj[v][u] = 1; // Undirected Graph
        }
    }

    int startVertex;
    printf("Enter the starting vertex: ");
    scanf("%d", &startVertex);

    if (startVertex >= 0 && startVertex < numVertices) {
        bfs(adj, numVertices, startVertex);
    } else {
        printf("Invalid starting vertex!\n");
    }

    return 0;
}