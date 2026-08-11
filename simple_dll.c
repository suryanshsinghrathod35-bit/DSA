#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
};

int main()
{
    // Create first and second node pointers
    struct Node *firstNode;
    struct Node *secondNode;

    // Head pointer stores address of first node
    struct Node *head;

    // Temp pointer is used for traversal
    struct Node *temp;

    // Create memory for first node
    firstNode = (struct Node*)malloc(sizeof(struct Node));

    // Create memory for second node
    secondNode = (struct Node*)malloc(sizeof(struct Node));

    // Store data in first node
    firstNode->data = 10;

    // First node has no previous node
    firstNode->prev = NULL;

    // Connect first node to second node
    firstNode->next = secondNode;

    // Store data in second node
    secondNode->data = 20;

    // Connect second node back to first node
    secondNode->prev = firstNode;

    // Second node is last node, so next is NULL
    secondNode->next = NULL;

    // Head points to first node
    head = firstNode;

    // Forward traversal starts from head
    temp = head;

    printf("Doubly Linked List Forward: ");

    // Traverse until temp becomes NULL
    while(temp != NULL)
    {
        printf("%d <-> ", temp->data);

        // Move temp to next node
        temp = temp->next;
    }

    printf("NULL\n");

    // Free memory
    free(secondNode);
    free(firstNode);

    return 0;
}
