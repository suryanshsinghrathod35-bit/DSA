#include <stdio.h>
#include <stdlib.h>

// struct Node defines one linked-list node
struct Node
{
    // data stores the value inside the node
    int data;

    // next stores the address of the next node
    struct Node *next;
};

int main()
{
    // front stores the address of the first node of the queue
    // Initially, queue is empty, so front is NULL
    struct Node *front = NULL;

    // rear stores the address of the last node of the queue
    // Initially, queue is empty, so rear is NULL
    struct Node *rear = NULL;

    // newNode is used to create a new node
    struct Node *newNode;

    // temp is a temporary pointer used for dequeue and display operations
    struct Node *temp;

    int choice, value;

    do
    {
        printf("\n--- Queue Using Linked List ---\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                // malloc creates memory for a new node during runtime
                newNode = (struct Node*)malloc(sizeof(struct Node));

                printf("Enter value: ");
                scanf("%d", &value);

                // Store the entered value inside the new node
                newNode->data = value;

                // New node will be the last node, so its next is NULL
                newNode->next = NULL;

                // If front is NULL, queue is empty
                if(front == NULL)
                {
                    // New node becomes the first node
                    front = newNode;

                    // Same new node also becomes the last node
                    rear = newNode;
                }
                else
                {
                    // Old rear node points to the new node
                    rear->next = newNode;

                    // New node becomes the new rear
                    rear = newNode;
                }

                printf("Value inserted successfully.\n");
                break;

            case 2:
                // Check whether queue is empty
                if(front == NULL)
                {
                    printf("Queue is Empty.\n");
                }
                else
                {
                    // Store current front node in temp
                    temp = front;

                    // Print the value which is going to be removed
                    printf("Deleted value: %d\n", temp->data);

                    // Move front to the next node
                    front = front->next;

                    // If front becomes NULL, queue is now empty
                    // So rear should also become NULL
                    if(front == NULL)
                    {
                        rear = NULL;
                    }

                    // Free memory of the old front node
                    free(temp);
                }
                break;

            case 3:
                // Check whether queue is empty
                if(front == NULL)
                {
                    printf("Queue is Empty.\n");
                }
                else
                {
                    // Start display from front node
                    temp = front;

                    printf("Queue: ");

                    // Display all nodes until temp becomes NULL
                    while(temp != NULL)
                    {
                        // Print current node data
                        printf("%d -> ", temp->data);

                        // Move temp to the next node
                        temp = temp->next;
                    }

                    printf("NULL\n");
                }
                break;

            case 4:
                printf("Program Ended.\n");
                break;

            default:
                printf("Invalid Choice.\n");
        }

    } while(choice != 4);

    return 0;
}
