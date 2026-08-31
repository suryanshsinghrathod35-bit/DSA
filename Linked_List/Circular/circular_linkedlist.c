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
    struct Node *temp;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    newNode->data = value;

    // If list is empty
    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    temp = head;

    // Go to last node
    while (temp->next != head) {
        temp = temp->next;
    }

    newNode->next = head;
    temp->next = newNode;
    head = newNode;
}

// Insert at end
void insertEnd(int value) {
    struct Node *newNode;
    struct Node *temp;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    newNode->data = value;

    // If list is empty
    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    temp = head;

    // Go to last node
    while (temp->next != head) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->next = head;
}

// Insert at any position
// Position starts from 1
void insertPosition(int value, int position) {
    struct Node *newNode;
    struct Node *temp;
    int i;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    newNode->data = value;

    // Insert at beginning
    if (position == 1) {
        insertBeginning(value);
        free(newNode);
        return;
    }

    if (head == NULL) {
        printf("Invalid position\n");
        free(newNode);
        return;
    }

    temp = head;

    for (i = 1; i < position - 1; i++) {
        temp = temp->next;

        if (temp == head) {
            printf("Invalid position\n");
            free(newNode);
            return;
        }
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

// Delete from beginning
void deleteBeginning() {
    struct Node *temp;
    struct Node *last;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    // Only one node
    if (head->next == head) {
        printf("%d deleted from beginning\n", head->data);
        free(head);
        head = NULL;
        return;
    }

    last = head;

    // Find last node
    while (last->next != head) {
        last = last->next;
    }

    temp = head;
    head = head->next;
    last->next = head;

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
    if (head->next == head) {
        printf("%d deleted from end\n", head->data);
        free(head);
        head = NULL;
        return;
    }

    temp = head;

    while (temp->next != head) {
        prev = temp;
        temp = temp->next;
    }

    prev->next = head;

    printf("%d deleted from end\n", temp->data);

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
        deleteBeginning();
        return;
    }

    temp = head;

    for (i = 1; i < position; i++) {
        prev = temp;
        temp = temp->next;

        if (temp == head) {
            printf("Invalid position\n");
            return;
        }
    }

    prev->next = temp->next;

    printf("%d deleted from position %d\n", temp->data, position);

    free(temp);
}

// Forward traversal
void traverse() {
    struct Node *temp;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    temp = head;

    printf("Circular List: ");

    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);

    printf("(head)\n");
}

// Search for an element
void search(int value) {
    struct Node *temp;
    int position = 1;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    temp = head;

    do {
        if (temp->data == value) {
            printf("%d found at position %d\n", value, position);
            return;
        }

        temp = temp->next;
        position++;

    } while (temp != head);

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