#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define NUM_USERS 6

const char* names[NUM_USERS] = {
    "Aarav",  // Index 0
    "Diya",   // Index 1
    "Rohan",  // Index 2
    "Anaya",  // Index 3
    "Vivaan", // Index 4
    "Isha"    // Index 5
};

typedef struct {
    int items[NUM_USERS];
    int front;
    int rear;
} Queue;

void initQueue(Queue* q) {
    q->front = 0;
    q->rear = -1;
}

bool isEmpty(Queue* q) {
    return q->front > q->rear;
}

void enqueue(Queue* q, int val) {
    q->items[++(q->rear)] = val;
}

int dequeue(Queue* q) {
    return q->items[(q->front)++];
}

int main() {
    // Adjacency Matrix for Friendship Graph
    int adj[NUM_USERS][NUM_USERS] = {0};

    // Connections setup
    // Aarav (0) - Diya (1), Rohan (2)
    adj[0][1] = adj[1][0] = 1;
    adj[0][2] = adj[2][0] = 1;
    // Diya (1) - Anaya (3)
    adj[1][3] = adj[3][1] = 1;
    // Rohan (2) - Vivaan (4)
    adj[2][4] = adj[4][2] = 1;
    // Anaya (3) - Isha (5)
    adj[3][5] = adj[5][3] = 1;
    // Vivaan (4) - Isha (5)
    adj[4][5] = adj[5][4] = 1;

    bool visited[NUM_USERS] = {false};
    int level[NUM_USERS] = {0};

    Queue q;
    initQueue(&q);

    int startUser = 0; // Aarav
    visited[startUser] = true;
    level[startUser] = 0;
    enqueue(&q, startUser);

    printf("===========================================\n");
    printf("   SOCIAL NETWORK BFS DISCOVERY ORDER     \n");
    printf("===========================================\n\n");
    printf("Traversal Order of Discovery:\n");

    while (!isEmpty(&q)) {
        int u = dequeue(&q);
        printf("-> %s (Level %d)\n", names[u], level[u]);

        for (int v = 0; v < NUM_USERS; v++) {
            if (adj[u][v] == 1 && !visited[v]) {
                visited[v] = true;
                level[v] = level[u] + 1;
                enqueue(&q, v);
            }
        }
    }

    printf("\n===========================================\n");
    printf("         USERS BY CONNECTION LEVEL         \n");
    printf("===========================================\n");
    for (int l = 0; l <= 3; l++) {
        printf("Level %d: ", l);
        bool first = true;
        for (int i = 0; i < NUM_USERS; i++) {
            if (level[i] == l) {
                if (!first) printf(", ");
                printf("%s", names[i]);
                first = false;
            }
        }
        printf("\n");
    }

    return 0;
}