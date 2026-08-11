#include <stdio.h>
#include <stdlib.h>

// 1. Define the structure for a Doubly Linked List node
struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
};

// 2. Function to add a new node at the END of the list
void append(struct Node** head_ref, int new_data) {
    // Allocate memory for the new node
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    
    // We will use this to travel to the end of the list
    struct Node* last = *head_ref; 
    
    // Put data in the new node
    new_node->data = new_data;
    
    // Since this will be the last node, its 'next' must be NULL
    new_node->next = NULL;
    
    // If the list is completely empty, make the new node the head
    if (*head_ref == NULL) {
        new_node->prev = NULL;
        *head_ref = new_node;
        return;
    }
    
    // Otherwise, travel forward until we reach the last node
    while (last->next != NULL) {
        last = last->next;
    }
    
    // Connect the new node to the end of the list
    last->next = new_node;
    
    // Connect the new node back to the old last node
    new_node->prev = last;
}

// 3. Function to print the list
void printList(struct Node* node) {
    printf("Forward Traversal: ");
    while (node != NULL) {
        printf("%d -> ", node->data);
        node = node->next; // Move to the next node
    }
    printf("NULL\n");
}

int main() {
    // Start with an empty list
    struct Node* head = NULL;

    // Add elements using the append function
    // Because it adds to the end, they will appear in this exact order
    append(&head, 10);
    append(&head, 20);
    append(&head, 30);
    append(&head, 40);

    // Print the list
    printList(head);

    return 0;
}