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
    struct Node *thirdNode;

    // Head pointer stores address of first node
    struct Node *head;

    // Temp pointer is used for traversal
    struct Node *temp;

    // Create memory for first node
    firstNode = (struct Node*)malloc(sizeof(struct Node));

    // Create memory for second node
    secondNode = (struct Node*)malloc(sizeof(struct Node));
    
    // Create memory for third node
    thirdNode = (struct Node*)malloc(sizeof(struct Node));


    // Store data in first node
    firstNode->data = 10;

    // First node has previous thirdnode
    firstNode->prev = thirdNode;

    // Connect first node to second node
    firstNode->next = secondNode;

    // Store data in second node
    secondNode->data = 20;

    // Connect second node back to first node
    secondNode->prev = firstNode;

    // Second node, so next is third node
    secondNode->next = thirdNode;
    
    // Store data in third node
    thirdNode->data = 30;

    // Connect second node back to second node
    thirdNode->prev = secondNode;

    // third node is last node, so next is first
    thirdNode->next = firstNode;

    // Forward traversal starts from firstnode
    temp = firstNode;

    printf("Circular Linked List Forward: ");

    // Traverse until temp reaches final node
    do{
        printf("%d <-> ", temp->data);

        // Move temp to next node
        temp = temp->next;
    }
    while(temp != thirdNode);
    printf("%d ", temp->data);
    printf("<-> start");
    // Free memory
    free(thirdNode);
    free(secondNode);
    free(firstNode);

    return 0;
}
