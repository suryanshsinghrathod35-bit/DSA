#include <stdio.h>
#include <stdlib.h>
 
struct Node {
    int data;
    struct Node *next;
};
 
struct Node *head = NULL;
 
/* ---------- Insertion ---------- */
void insertBeginning(int val) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->next = head;
    head = newNode;
}
 
void insertEnd(int val) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->next = NULL;
 
    if (head == NULL) {
        head = newNode;
        return;
    }
    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
}
 
void insertAtPosition(int val, int pos) {
    if (pos == 1) {
        insertBeginning(val);
        return;
    }
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;
 
    struct Node *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++) {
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
 
/* ---------- Display ---------- */
void display() {
    struct Node *temp = head;
    if (temp == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}
 
int main() {
    insertEnd(10);
    insertEnd(20);
    insertEnd(30);
    display();                 /* 10 -> 20 -> 30 -> NULL */
 
    insertBeginning(5);
    display();                 /* 5 -> 10 -> 20 -> 30 -> NULL */
 
    insertAtPosition(15, 3);
    display();                 /* 5 -> 10 -> 15 -> 20 -> 30 -> NULL */
 
    return 0;
}
