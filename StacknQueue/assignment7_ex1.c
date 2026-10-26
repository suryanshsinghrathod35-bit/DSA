#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Page {
    int pageID;
    char url[100];
    struct Page* next;
};

struct Page* top = NULL;
int size = 0;

void push(int id, char* url) {
    struct Page* newPage = (struct Page*)malloc(sizeof(struct Page));
    newPage->pageID = id;
    strcpy(newPage->url, url);
    newPage->next = top;
    top = newPage;
    size++;
    printf("Navigated to: %s\n", url);
}

void pop() {
    if (top == NULL) {
        printf("Browser history is empty.\n");
        return;
    }
    struct Page* temp = top;
    printf("Going back from: %s\n", top->url);
    top = top->next;
    free(temp);
    size--;
}

void peek() {
    if (top == NULL) {
        printf("No active webpage.\n");
        return;
    }
    printf("Current Page: ID: %d, URL: %s\n", top->pageID, top->url);
}

void display() {
    if (top == NULL) {
        printf("Browser history is empty.\n");
        return;
    }
    struct Page* temp = top;
    printf("\nBrowser History:\n");
    while (temp != NULL) {
        printf("[ID: %d, URL: %s] -> ", temp->pageID, temp->url);
        temp = temp->next;
    }
    printf("NULL\n");
}

void isEmpty() {
    if (top == NULL) printf("Stack is empty: Yes\n");
    else printf("Stack is empty: No\n");
}

void getSize() {
    printf("Total webpages in history: %d\n", size);
}

int main() {
    push(1, "google.com");
    push(2, "github.com");
    push(3, "stackoverflow.com");
    display();
    peek();
    getSize();
    pop();
    display();
    isEmpty();
    return 0;
}