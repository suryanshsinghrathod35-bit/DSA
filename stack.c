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
    // top stores the address of the top node of the stack
    // Initially, stack is empty, so top is NULL
    struct Node *top = NULL;

    // newNode is used to create a new node
    struct Node *newNode;

    // temp is a temporary pointer used for pop and display operations
    struct Node *temp;

    int choice, value;

    do
    {
        printf("\n--- Stack Using Linked List ---\n");
        printf("1. Push\n");
        printf("2. Pop\n");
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

                // New node points to the old top node
                newNode->next = top;

                // New node becomes the new top of the stack
                top = newNode;

                printf("Value pushed successfully.\n");
                break;

            case 2:
                // Check whether stack is empty
                if(top == NULL)
                {
                    printf("Stack is Empty.\n");
                }
                else
                {
                    // Store current top node in temp
                    temp = top;

                    // Print the value which is going to be removed
                    printf("Popped value: %d\n", temp->data);

                    // Move top to the next node
                    top = top->next;

                    // Free memory of the old top node
                    free(temp);
                }
                break;

            case 3:
                // Check whether stack is empty
                if(top == NULL)
                {
                    printf("Stack is Empty.\n");
                }
                else
                {
                    // Start display from top node
                    temp = top;

                    printf("Stack: ");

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
