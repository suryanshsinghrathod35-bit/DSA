#include <stdio.h>
#include <stdlib.h>

// Define the structure for a linked list node
struct Node {
    int data;
    struct Node* next;
};

// Function to print the linked list
void printList(struct Node* node) {
    while (node != NULL) {
        printf("%d -> ", node->data);
        node = node->next; // Move to the next node
    }
    printf("NULL\n");
}

int main() {
    // Initialize pointers
    struct Node* head = NULL;
    struct Node* second = NULL;
    struct Node* third = NULL;

    // Allocate memory for 3 nodes in the heap
    head = (struct Node*)malloc(sizeof(struct Node));
    second = (struct Node*)malloc(sizeof(struct Node));
    third = (struct Node*)malloc(sizeof(struct Node));

    // Assign data and link the nodes together
    head->data = 10;      // Assign data to first node
    head->next = second;  // Link first node to second

    second->data = 20;    // Assign data to second node
    second->next = third; // Link second node to third

    third->data = 30;     // Assign data to third node
    third->next = NULL;   // End of the list

    // Print the list
    printf("Hardcoded Linked List: ");
    printList(head);

    return 0;
}