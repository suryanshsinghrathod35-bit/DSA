#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *front = NULL;
struct Node *rear = NULL;

// Enqueue operation
void enqueue(int value) {
    struct Node *newNode;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->next = NULL;

    if (rear == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }

    printf("%d inserted into queue\n", value);
}

// Dequeue operation
void dequeue() {
    struct Node *temp;

    if (front == NULL) {
        printf("Queue Underflow\n");
        return;
    }

    temp = front;

    printf("%d deleted from queue\n", temp->data);

    front = front->next;

    // If queue becomes empty
    if (front == NULL) {
        rear = NULL;
    }

    free(temp);
}

// Traverse / Display queue
void traverse() {
    struct Node *temp = front;

    if (front == NULL) {
        printf("Queue is empty\n");
        return;
    }

    printf("Queue: ");

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

// Search for an element
void search(int value) {
    struct Node *temp = front;
    int position = 1;

    while (temp != NULL) {
        if (temp->data == value) {
            printf("%d found at position %d from front\n",
                   value, position);
            return;
        }

        temp = temp->next;
        position++;
    }

    printf("%d not found in queue\n", value);
}

int main() {

    // Enqueue elements
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);

    // Traverse
    traverse();

    // Search
    search(30);
    search(50);

    // Dequeue
    dequeue();

    // Traverse after dequeue
    traverse();

    return 0;
}