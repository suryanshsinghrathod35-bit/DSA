#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node* next;
};

struct Graph {
    int numVertices;
    int** adjMatrix;
    struct Node** adjLists;
};

struct Node* createNode(int v) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

struct Graph* createGraph(int vertices) {
    int i, j;
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->numVertices = vertices;

    // Allocate Adjacency Matrix
    graph->adjMatrix = (int**)malloc(vertices * sizeof(int*));
    for (i = 0; i < vertices; i++) {
        graph->adjMatrix[i] = (int*)malloc(vertices * sizeof(int));
        for (j = 0; j < vertices; j++) {
            graph->adjMatrix[i][j] = 0;
        }
    }

    // Allocate Adjacency List heads
    graph->adjLists = (struct Node**)malloc(vertices * sizeof(struct Node*));
    for (i = 0; i < vertices; i++) {
        graph->adjLists[i] = NULL;
    }

    return graph;
}

void addEdge(struct Graph* graph, int src, int dest) {
    // Add edge to Adjacency Matrix
    graph->adjMatrix[src][dest] = 1;
    graph->adjMatrix[dest][src] = 1;

    // Add edge to Adjacency List (src to dest)
    struct Node* newNode = createNode(dest);
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;

    // Add edge to Adjacency List (dest to src)
    newNode = createNode(src);
    newNode->next = graph->adjLists[dest];
    graph->adjLists[dest] = newNode;
}

void displayAdjacencyMatrix(struct Graph* graph) {
    int i, j;
    printf("\n--- Adjacency Matrix ---\n  ");
    for (i = 0; i < graph->numVertices; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (i = 0; i < graph->numVertices; i++) {
        printf("%d ", i);
        for (j = 0; j < graph->numVertices; j++) {
            printf("%d ", graph->adjMatrix[i][j]);
        }
        printf("\n");
    }
}

void displayAdjacencyList(struct Graph* graph) {
    int v;
    printf("\n--- Adjacency List ---\n");
    for (v = 0; v < graph->numVertices; v++) {
        struct Node* temp = graph->adjLists[v];
        printf("Vertex %d: ", v);
        while (temp) {
            printf("%d -> ", temp->vertex);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

int main() {
    int vertices, edges, i, u, v;

    printf("Enter total number of vertices: ");
    scanf("%d", &vertices);

    struct Graph* graph = createGraph(vertices);

    printf("Enter total number of edges: ");
    scanf("%d", &edges);

    for (i = 0; i < edges; i++) {
        printf("Enter edge %d (src dest): ", i + 1);
        scanf("%d %d", &u, &v);
        if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
            addEdge(graph, u, v);
        } else {
            printf("Invalid vertices! Re-enter edge %d.\n", i + 1);
            i--;
        }
    }

    displayAdjacencyMatrix(graph);
    displayAdjacencyList(graph);

    return 0;
}