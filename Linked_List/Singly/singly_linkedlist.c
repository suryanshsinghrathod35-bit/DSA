#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;

// Insert at beginning
void insertBeginning(int value) {
    struct Node *newNode;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->next = head;
    head = newNode;
}

// Insert at end
void insertEnd(int value) {
    struct Node *newNode;
    struct Node *temp;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        return;
    }

    temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
}

// Insert at any position
// Position starts from 1
void insertPosition(int value, int position) {
    struct Node *newNode;
    struct Node *temp;
    int i;

    newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = value;

    if (position == 1) {
        newNode->next = head;
        head = newNode;
        return;
    }

    temp = head;

    for (i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Invalid position\n");
        free(newNode);
        return;
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

// Delete from beginning
void deleteBeginning() {
    struct Node *temp;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    temp = head;
    head = head->next;

    printf("%d deleted from beginning\n", temp->data);

    free(temp);
}

// Delete from end
void deleteEnd() {
    struct Node *temp;
    struct Node *prev;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    // Only one node
    if (head->next == NULL) {
        printf("%d deleted from end\n", head->data);
        free(head);
        head = NULL;
        return;
    }

    temp = head;

    while (temp->next != NULL) {
        prev = temp;
        temp = temp->next;
    }

    printf("%d deleted from end\n", temp->data);

    prev->next = NULL;
    free(temp);
}

// Delete from any position
// Position starts from 1
void deletePosition(int position) {
    struct Node *temp;
    struct Node *prev;
    int i;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    // Delete first node
    if (position == 1) {
        temp = head;
        head = head->next;

        printf("%d deleted from position %d\n", temp->data, position);

        free(temp);
        return;
    }

    temp = head;

    for (i = 1; i < position && temp != NULL; i++) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Invalid position\n");
        return;
    }

    prev->next = temp->next;

    printf("%d deleted from position %d\n", temp->data, position);

    free(temp);
}

// Traverse the linked list
void traverse() {
    struct Node *temp = head;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    printf("Linked List: ");

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

// Search for an element
void search(int value) {
    struct Node *temp = head;
    int position = 1;

    while (temp != NULL) {
        if (temp->data == value) {
            printf("%d found at position %d\n", value, position);
            return;
        }

        temp = temp->next;
        position++;
    }

    printf("%d not found in the list\n", value);
}

int main() {

    // Insertion
    insertBeginning(20);
    insertBeginning(10);
    insertEnd(30);
    insertEnd(40);
    insertPosition(25, 3);

    traverse();

    // Search
    search(30);
    search(50);

    // Deletion from beginning
    deleteBeginning();
    traverse();

    // Deletion from end
    deleteEnd();
    traverse();

    // Deletion from position
    deletePosition(2);
    traverse();

    return 0;
}