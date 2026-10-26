#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Job {
    int jobID;
    char docName[100];
    int pages;
    struct Job* next;
};

struct Job *front = NULL, *rear = NULL;
int size = 0;

void enqueue(int id, char* name, int p) {
    struct Job* newJob = (struct Job*)malloc(sizeof(struct Job));
    newJob->jobID = id;
    strcpy(newJob->docName, name);
    newJob->pages = p;
    newJob->next = NULL;
    if (rear == NULL) {
        front = rear = newJob;
    } else {
        rear->next = newJob;
        rear = newJob;
    }
    size++;
    printf("Job Enqueued: %s (%d pages)\n", name, p);
}

void dequeue() {
    if (front == NULL) {
        printf("No pending jobs.\n");
        return;
    }
    struct Job* temp = front;
    printf("Processing Job: %s\n", front->docName);
    front = front->next;
    if (front == NULL) rear = NULL;
    free(temp);
    size--;
}

void peek() {
    if (front == NULL) {
        printf("No pending jobs.\n");
        return;
    }
    printf("Next Job: ID: %d, Doc: %s, Pages: %d\n", front->jobID, front->docName, front->pages);
}

void display() {
    if (front == NULL) {
        printf("No pending jobs.\n");
        return;
    }
    struct Job* temp = front;
    printf("\nPending Print Jobs:\n");
    while (temp != NULL) {
        printf("[ID: %d, %s, %d pages] -> ", temp->jobID, temp->docName, temp->pages);
        temp = temp->next;
    }
    printf("NULL\n");
}

void isEmpty() {
    if (front == NULL) printf("Queue is empty: Yes\n");
    else printf("Queue is empty: No\n");
}

void getSize() {
    printf("Total pending jobs: %d\n", size);
}

int main() {
    enqueue(101, "Assignment.pdf", 5);
    enqueue(102, "Resume.docx", 1);
    enqueue(103, "Notes.txt", 12);
    display();
    peek();
    getSize();
    dequeue();
    display();
    isEmpty();
    return 0;
}