#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* head = NULL;

void insertBegin(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    
    if (head == NULL) {
        head = newNode;
        newNode->next = head;
    } else {
        struct Node* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        newNode->next = head;
        temp->next = newNode;
        head = newNode;
    }
}

void insertEnd(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    
    if (head == NULL) {
        head = newNode;
        newNode->next = head;
    } else {
        struct Node* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        temp->next = newNode;
        newNode->next = head;
    }
}

void insertPosition(int value, int pos) {
    if (pos == 1) {
        insertBegin(value);
        return;
    }
    
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    
    if (head == NULL) {
        printf("List is empty. Inserting at the beginning instead.\n");
        head = newNode;
        newNode->next = head;
        return;
    }
    
    struct Node* temp = head;
    for (int i = 1; i < pos - 1; i++) {
        temp = temp->next;
        if (temp == head) {
            printf("Position %d is out of bounds.\n", pos);
            free(newNode);
            return;
        }
    }
    
    newNode->next = temp->next;
    temp->next = newNode;
}

void display() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node* temp = head;
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(HEAD)\n");
}

int main() {
    printf("Inserting 10 at the beginning:\n");
    insertBegin(10);
    display();
    
    printf("\nInserting 30 at the end:\n");
    insertEnd(30);
    display();
    
    printf("\nInserting 40 at the end:\n");
    insertEnd(40);
    display();
    
    printf("\nInserting 20 at position 2:\n");
    insertPosition(20, 2);
    display();

    return 0;
}