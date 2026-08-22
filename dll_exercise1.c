#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Page {
    int page_id;
    char website_name[50];
    char url[100];
    char timestamp[30];
    struct Page* prev;
    struct Page* next;
};

struct Page* head = NULL;
struct Page* current = NULL;

void visitPage(int id, const char* name, const char* url, const char* time) {
    struct Page* newPage = (struct Page*)malloc(sizeof(struct Page));
    newPage->page_id = id;
    strcpy(newPage->website_name, name);
    strcpy(newPage->url, url);
    strcpy(newPage->timestamp, time);
    newPage->next = NULL;

    if (head == NULL) {
        newPage->prev = NULL;
        head = newPage;
    } else {
        struct Page* temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newPage;
        newPage->prev = temp;
    }
    current = newPage;
}

void movePrevious() {
    if (current != NULL && current->prev != NULL) {
        current = current->prev;
        printf("Moved back to: %s\n", current->website_name);
    } else {
        printf("No previous page.\n");
    }
}

void moveNext() {
    if (current != NULL && current->next != NULL) {
        current = current->next;
        printf("Moved forward to: %s\n", current->website_name);
    } else {
        printf("No next page.\n");
    }
}

void deletePage(int id) {
    struct Page* temp = head;
    while (temp != NULL && temp->page_id != id) {
        temp = temp->next;
    }
    if (temp == NULL) return;
    if (temp->prev != NULL) temp->prev->next = temp->next;
    else head = temp->next;
    if (temp->next != NULL) temp->next->prev = temp->prev;
    if (current == temp) current = temp->prev ? temp->prev : temp->next;
    free(temp);
    printf("Page %d deleted.\n", id);
}

void displayOldestToNewest() {
    struct Page* temp = head;
    printf("\nHistory (Oldest -> Newest):\n");
    while (temp != NULL) {
        printf("[%s] %s (%s)\n", temp->timestamp, temp->website_name, temp->url);
        temp = temp->next;
    }
}

void displayNewestToOldest() {
    if (head == NULL) return;
    struct Page* temp = head;
    while (temp->next != NULL) temp = temp->next;
    printf("\nHistory (Newest -> Oldest):\n");
    while (temp != NULL) {
        printf("[%s] %s (%s)\n", temp->timestamp, temp->website_name, temp->url);
        temp = temp->prev;
    }
}

void searchPage(const char* url) {
    struct Page* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->url, url) == 0) {
            printf("\nFound: %s at %s\n", temp->website_name, temp->timestamp);
            return;
        }
        temp = temp->next;
    }
    printf("\nURL not found in history.\n");
}

int main() {
    visitPage(1, "Google", "www.google.com", "10:00 AM");
    visitPage(2, "StackOverflow", "www.stackoverflow.com", "10:05 AM");
    visitPage(3, "GitHub", "www.github.com", "10:15 AM");
    
    displayOldestToNewest();
    movePrevious();
    moveNext();
    searchPage("www.github.com");
    deletePage(2);
    displayNewestToOldest();
    
    return 0;
}