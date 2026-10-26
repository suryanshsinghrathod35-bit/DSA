#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node
{
    int data;
    struct Node *next;
};

// ================= STACK =================

struct Node *top = NULL;

void push()
{
    int value;

    struct Node *newNode;
    newNode = (struct Node *)malloc(sizeof(struct Node));

    printf("Enter value: ");
    scanf("%d", &value);

    newNode->data = value;
    newNode->next = top;
    top = newNode;

    printf("%d pushed into stack.\n", value);
}

void pop()
{
    struct Node *temp;

    if (top == NULL)
    {
        printf("Stack Underflow!\n");
        return;
    }

    temp = top;
    printf("%d popped from stack.\n", top->data);

    top = top->next;
    free(temp);
}

void stackPeek()
{
    if (top == NULL)
    {
        printf("Stack is empty!\n");
        return;
    }

    printf("Top element = %d\n", top->data);
}

void stackDisplay()
{
    struct Node *temp;

    if (top == NULL)
    {
        printf("Stack is empty!\n");
        return;
    }

    temp = top;

    printf("Stack: ");

    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}


// ================= QUEUE =================

struct Node *front = NULL;
struct Node *rear = NULL;

void enqueue()
{
    int value;

    struct Node *newNode;
    newNode = (struct Node *)malloc(sizeof(struct Node));

    printf("Enter value: ");
    scanf("%d", &value);

    newNode->data = value;
    newNode->next = NULL;

    if (front == NULL)
    {
        front = rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    printf("%d inserted into queue.\n", value);
}

void dequeue()
{
    struct Node *temp;

    if (front == NULL)
    {
        printf("Queue Underflow!\n");
        return;
    }

    temp = front;

    printf("%d removed from queue.\n", front->data);

    front = front->next;

    if (front == NULL)
    {
        rear = NULL;
    }

    free(temp);
}

void queuePeek()
{
    if (front == NULL)
    {
        printf("Queue is empty!\n");
        return;
    }

    printf("Front element = %d\n", front->data);
}

void queueDisplay()
{
    struct Node *temp;

    if (front == NULL)
    {
        printf("Queue is empty!\n");
        return;
    }

    temp = front;

    printf("Queue: ");

    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}


// ================= MAIN =================

int main()
{
    int choice, operation;

    while (1)
    {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Stack\n");
        printf("2. Queue\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        // STACK
        if (choice == 1)
        {
            while (1)
            {
                printf("\n-------- STACK MENU --------\n");
                printf("1. Push\n");
                printf("2. Pop\n");
                printf("3. Peek\n");
                printf("4. Display\n");
                printf("5. Back\n");
                printf("Enter choice: ");
                scanf("%d", &operation);

                switch (operation)
                {
                    case 1:
                        push();
                        break;

                    case 2:
                        pop();
                        break;

                    case 3:
                        stackPeek();
                        break;

                    case 4:
                        stackDisplay();
                        break;

                    case 5:
                        goto mainMenu;

                    default:
                        printf("Invalid choice!\n");
                }
            }
        }

        // QUEUE
        else if (choice == 2)
        {
            while (1)
            {
                printf("\n-------- QUEUE MENU --------\n");
                printf("1. Enqueue\n");
                printf("2. Dequeue\n");
                printf("3. Peek\n");
                printf("4. Display\n");
                printf("5. Back\n");
                printf("Enter choice: ");
                scanf("%d", &operation);

                switch (operation)
                {
                    case 1:
                        enqueue();
                        break;

                    case 2:
                        dequeue();
                        break;

                    case 3:
                        queuePeek();
                        break;

                    case 4:
                        queueDisplay();
                        break;

                    case 5:
                        goto mainMenu;

                    default:
                        printf("Invalid choice!\n");
                }
            }
        }

        else if (choice == 3)
        {
            printf("Program terminated.\n");
            break;
        }

        else
        {
            printf("Invalid choice!\n");
        }

        mainMenu:;
    }

    return 0;
}
