#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* head = NULL;

void insertEnd(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    if (head == NULL) {
        head = newNode;
        newNode->next = head;
    } else {
        struct Node* temp = head;
        while (temp->next != head) temp = temp->next;
        temp->next = newNode;
        newNode->next = head;
    }
}

void display() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node* temp = head;
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(HEAD)\n");
}

void deleteBegin() {
    if (head == NULL) {
        printf("List is empty, nothing to delete.\n");
        return;
    }
    
    if (head->next == head) {
        free(head); 
        head = NULL; 
        return;
    }
    struct Node* temp = head;
    struct Node* last = head;
    
    while (last->next != head) {
        last = last->next;
    }
    
    head = head->next;
    last->next = head;
    free(temp);
}

void deleteEnd() {
    if (head == NULL) {
        printf("List is empty, nothing to delete.\n");
        return;
    }

    if (head->next == head) {
        free(head); 
        head = NULL; 
        return;
    }
    struct Node* temp = head;
    struct Node* prev = NULL;
    
    while (temp->next != head) {
        prev = temp;
        temp = temp->next;
    }
    
    prev->next = head;
    free(temp);
}

void deletePosition(int pos) {
    if (head == NULL) {
        printf("List is empty, nothing to delete.\n");
        return;
    }
    if (pos == 1) {
        deleteBegin();
        return;
    }
    
    struct Node* temp = head;
    struct Node* prev = NULL;
    
    for (int i = 1; i < pos; i++) {
        prev = temp;
        temp = temp->next;
        if (temp == head) {
            printf("Position out of bounds.\n");
            return;
        }
    }
    
    prev->next = temp->next;
    free(temp);
}

int main() {
    insertEnd(10);
    insertEnd(20);
    insertEnd(30);
    insertEnd(40);
    insertEnd(50);
    
    printf("Initial List:\n");
    display();
    
    printf("\nAfter Deleting from Beginning:\n");
    deleteBegin(); 
    display();
    
    printf("\nAfter Deleting from End:\n");
    deleteEnd();   
    display();
    
    printf("\nAfter Deleting from Position 2:\n");
    deletePosition(2); 
    display();

    return 0;
}