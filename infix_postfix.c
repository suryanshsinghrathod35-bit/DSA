#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 100

// Global Stack and Top indicator
char stack[MAX];
int top = -1;

// Stack Operations
void push(char item) {
    if (top >= MAX - 1) {
        printf("Stack Overflow\n");
    } else {
        stack[++top] = item;
    }
}

char pop() {
    if (top < 0) {
        return '\0';
    } else {
        return stack[top--];
    }
}

// Function to check operator precedence
int precedence(char symbol) {
    if (symbol == '^') return 3;
    if (symbol == '*' || symbol == '/') return 2;
    if (symbol == '+' || symbol == '-') return 1;
    return 0; // For '('
}

// Function to convert Infix to Postfix
void infixToPostfix(char* infix, char* postfix) {
    int i = 0, j = 0;
    
    while (infix[i] != '\0') {
        // 1. If the character is an operand (letter or number), add it to the output.
        if (isalnum(infix[i])) {
            postfix[j++] = infix[i];
        }
        // 2. If the character is a '(', push it to the stack.
        else if (infix[i] == '(') {
            push(infix[i]);
        }
        // 3. If the character is a ')', pop from stack to output until '(' is found.
        else if (infix[i] == ')') {
            while (top != -1 && stack[top] != '(') {
                postfix[j++] = pop();
            }
            pop(); // Remove the '(' from the stack
        }
        // 4. If an operator is encountered
        else {
            while (top != -1 && precedence(stack[top]) >= precedence(infix[i])) {
                // To handle right-associativity of '^', you can modify the condition to:
                // precedence(stack[top]) > precedence(infix[i]) if infix[i] == '^'
                postfix[j++] = pop();
            }
            push(infix[i]);
        }
        i++;
    }
    
    // 5. Pop all remaining operators in the stack
    while (top != -1) {
        postfix[j++] = pop();
    }
    
    postfix[j] = '\0'; // Null-terminate the postfix string
}

int main() {
    char infix[MAX], postfix[MAX];

    printf("Enter an infix expression (e.g., A+B*C or (A+B)*C): ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);

    printf("Postfix Expression: %s\n", postfix);

    return 0;
}