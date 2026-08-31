#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *top = NULL;

// Push operation
void push(int value) {
    struct Node *newNode;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->next = top;
    top = newNode;

    printf("%d pushed into stack\n", value);
}

// Pop operation
void pop() {
    struct Node *temp;

    if (top == NULL) {
        printf("Stack Underflow\n");
        return;
    }

    temp = top;

    printf("%d popped from stack\n", temp->data);

    top = top->next;

    free(temp);
}

// Traverse / Display stack
void traverse() {
    struct Node *temp = top;

    if (top == NULL) {
        printf("Stack is empty\n");
        return;
    }

    printf("Stack: ");

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

// Search for an element
void search(int value) {
    struct Node *temp = top;
    int position = 1;

    while (temp != NULL) {
        if (temp->data == value) {
            printf("%d found at position %d from top\n",
                   value, position);
            return;
        }

        temp = temp->next;
        position++;
    }

    printf("%d not found in stack\n", value);
}

int main() {

    // Push elements
    push(10);
    push(20);
    push(30);
    push(40);

    // Traverse
    traverse();

    // Search
    search(30);
    search(50);

    // Pop
    pop();

    // Traverse after pop
    traverse();

    return 0;
}