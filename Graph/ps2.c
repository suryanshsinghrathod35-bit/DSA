#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_USERS 6

const char* userNames[NUM_USERS] = {
    "Aarav", "Diya", "Rohan", "Anaya", "Vivaan", "Isha"
};

struct Node {
    int userIndex;
    struct Node* next;
};

int adjMatrix[NUM_USERS][NUM_USERS];
struct Node* adjList[NUM_USERS];

struct Node* createNode(int index) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->userIndex = index;
    newNode->next = NULL;
    return newNode;
}

void addFriendship(int u, int v) {
    // Matrix
    adjMatrix[u][v] = 1;
    adjMatrix[v][u] = 1;

    // List for u
    struct Node* n1 = createNode(v);
    n1->next = adjList[u];
    adjList[u] = n1;

    // List for v
    struct Node* n2 = createNode(u);
    n2->next = adjList[v];
    adjList[v] = n2;
}

void displaySocialMatrix() {
    printf("\n=== Social Media Network: Adjacency Matrix ===\n\t");
    for (int i = 0; i < NUM_USERS; i++) {
        printf("%s\t", userNames[i]);
    }
    printf("\n");

    for (int i = 0; i < NUM_USERS; i++) {
        printf("%s\t", userNames[i]);
        for (int j = 0; j < NUM_USERS; j++) {
            printf("%d\t", adjMatrix[i][j]);
        }
        printf("\n");
    }
}

void displaySocialList() {
    printf("\n=== Social Media Network: Adjacency List ===\n");
    for (int i = 0; i < NUM_USERS; i++) {
        printf("%s -> ", userNames[i]);
        struct Node* temp = adjList[i];
        while (temp) {
            printf("%s -> ", userNames[temp->userIndex]);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

int main() {
    for (int i = 0; i < NUM_USERS; i++) {
        adjList[i] = NULL;
        for (int j = 0; j < NUM_USERS; j++) {
            adjMatrix[i][j] = 0;
        }
    }

    // Adding defined friendships
    addFriendship(0, 1); // Aarav - Diya
    addFriendship(0, 2); // Aarav - Rohan
    addFriendship(1, 3); // Diya - Anaya
    addFriendship(2, 3); // Rohan - Anaya
    addFriendship(2, 4); // Rohan - Vivaan
    addFriendship(3, 5); // Anaya - Isha
    addFriendship(4, 5); // Vivaan - Isha

    displaySocialMatrix();
    displaySocialList();

    return 0;
}