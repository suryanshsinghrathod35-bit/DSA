#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Process {
    int id;
    char name[20];
    int burst_time;
    int rem_time;
    struct Process* next;
};

struct Process* head = NULL;

void insertBegin(int id, char* name, int burst_time) {
    struct Process* newP = (struct Process*)malloc(sizeof(struct Process));
    newP->id = id;
    strcpy(newP->name, name);
    newP->burst_time = burst_time;
    newP->rem_time = burst_time;

    if (head == NULL) {
        head = newP;
        newP->next = head;
    } else {
        struct Process* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        newP->next = head;
        temp->next = newP;
        head = newP;
    }
}

void insertEnd(int id, char* name, int burst_time) {
    struct Process* newP = (struct Process*)malloc(sizeof(struct Process));
    newP->id = id;
    strcpy(newP->name, name);
    newP->burst_time = burst_time;
    newP->rem_time = burst_time;

    if (head == NULL) {
        head = newP;
        newP->next = head;
    } else {
        struct Process* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        temp->next = newP;
        newP->next = head;
    }
}

void insertPosition(int id, char* name, int burst_time, int pos) {
    if (pos == 1) {
        insertBegin(id, name, burst_time);
        return;
    }

    struct Process* newP = (struct Process*)malloc(sizeof(struct Process));
    newP->id = id;
    strcpy(newP->name, name);
    newP->burst_time = burst_time;
    newP->rem_time = burst_time;

    if (head == NULL) {
        head = newP;
        newP->next = head;
        return;
    }

    struct Process* temp = head;
    for (int i = 1; i < pos - 1; i++) {
        temp = temp->next;
        if (temp == head) {
            printf("Position out of bounds.\n");
            free(newP);
            return;
        }
    }

    newP->next = temp->next;
    temp->next = newP;
}

void deleteProcess(int id) {
    if (head == NULL) {
        printf("No processes to delete.\n");
        return;
    }

    struct Process *temp = head, *prev = NULL;

    if (head->id == id) {
        if (head->next == head) {
            free(head);
            head = NULL;
            return;
        }
        struct Process* last = head;
        while (last->next != head) {
            last = last->next;
        }
        head = head->next;
        last->next = head;
        free(temp);
        return;
    }

    prev = head;
    temp = head->next;
    while (temp != head) {
        if (temp->id == id) {
            prev->next = temp->next;
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Process ID %d not found for deletion.\n", id);
}

void searchProcess(int id) {
    if (head == NULL) {
        printf("Process list is empty.\n");
        return;
    }
    struct Process* temp = head;
    do {
        if (temp->id == id) {
            printf("Found - ID: %d | Name: %s | Burst Time: %d\n", temp->id, temp->name, temp->burst_time);
            return;
        }
        temp = temp->next;
    } while (temp != head);
    printf("Process ID %d not found.\n", id);
}

void displayProcesses() {
    if (head == NULL) {
        printf("Process list is empty.\n");
        return;
    }
    struct Process* temp = head;
    printf("Circular Process Queue: \n");
    do {
        printf("[ID: %d | %s | BT: %d | RT: %d] -> ", temp->id, temp->name, temp->burst_time, temp->rem_time);
        temp = temp->next;
    } while (temp != head);
    printf("(HEAD)\n");
}

void simulateRR(int time_quantum, int cycles) {
    if (head == NULL) {
        printf("No processes to schedule.\n");
        return;
    }
    struct Process* temp = head;
    printf("\n--- Simulating Round Robin (Time Quantum: %d, Cycles: %d) ---\n", time_quantum, cycles);
    
    for (int i = 1; i <= cycles; i++) {
        int start_id = temp->id;
        while (temp->rem_time <= 0) {
            temp = temp->next;
            if (temp->id == start_id) {
                printf("Cycle %d: All processes have finished execution.\n", i);
                return;
            }
        }

        printf("Cycle %d: Executing %s (ID: %d) | Remaining time before cycle: %d\n", i, temp->name, temp->id, temp->rem_time);
        temp->rem_time -= time_quantum;
        if (temp->rem_time < 0) {
            temp->rem_time = 0;
        }
        temp = temp->next;
    }
}

int main() {
    insertBegin(101, "P1", 10);
    insertEnd(102, "P2", 8);
    insertEnd(104, "P4", 5);
    insertPosition(103, "P3", 12, 3); 
    
    printf("Initial List of Processes:\n");
    displayProcesses();
    
    printf("\nSearching for Process 102:\n");
    searchProcess(102);
    
    printf("\nDeleting Process 104...\n");
    deleteProcess(104);
    displayProcesses();
    
    simulateRR(4, 7);

    return 0;
}