#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct Service{
    int ticketID;
    char name[50];
    char category[30];
    struct Service *next;
};
struct Service *head=NULL;
void insertBeginning(int id, char name[], char category[]) {
    struct Service *newNode = (struct Service *)malloc(sizeof(struct Service));
    newNode->ticketID = id;
    strcpy(newNode->name, name);
    strcpy(newNode->category, category);
    newNode->next = head;
    head = newNode;
}
void insertEnd(int id, char name[], char category[]) {
    struct Service *newNode = (struct Service *)malloc(sizeof(struct Service));
    newNode->ticketID = id;
    strcpy(newNode->name, name);
    strcpy(newNode->category, category);
    newNode->next = NULL;
    if (head == NULL) {
        head = newNode;
        return;
    }
    struct Service *temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
}
void insertAtPosition(int id, char name[], char category[], int pos) {
    if (pos == 1) {
        insertBeginning(id, name, category);
        return;
    }
    struct Service *newNode = (struct Service *)malloc(sizeof(struct Service));
    newNode->ticketID = id;
    strcpy(newNode->name, name);
    strcpy(newNode->category, category);
    struct Service *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;
 
    if (temp == NULL) {
        printf("Invalid position\n");
        free(newNode);
        return;
    }
    newNode->next = temp->next;
    temp->next = newNode;
}
void deleteTicket(int id) {
    if (head == NULL) { printf("No tickets found\n"); return; }
    if (head->ticketID == id) {
        struct Service *temp = head;
        head = head->next;
        free(temp);
        printf("Ticket %d deleted\n", id);
        return;
    }
    struct Service *temp = head;
    while (temp->next != NULL && temp->next->ticketID != id)
        temp = temp->next;
 
    if (temp->next == NULL) { printf("Ticket %d not found\n", id); return; }
 
    struct Service *toDelete = temp->next;
    temp->next = toDelete->next;
    free(toDelete);
    printf("Ticket %d deleted\n", id);
}
struct Service *searchTicket(int id) {
    struct Service *temp = head;
    while (temp != NULL) {
        if (temp->ticketID == id) return temp;
        temp = temp->next;
    }
    return NULL;
}
void display() {
    struct Service *temp = head;
    if (temp == NULL) { printf("No pending tickets\n"); return; }
 
    printf("\n%-10s %-20s %-15s\n", "TicketID", "Customer", "Category");
    while (temp != NULL) {
        printf("%-10d %-20s %-15s\n", temp->ticketID, temp->name, temp->category);
        temp = temp->next;
    }
}
int main(){
    insertEnd(101, "Rahul Sharma", "Network");
    insertEnd(102, "Priya Singh", "Billing");
    insertBeginning(100, "Aman Verma", "Hardware");
    insertAtPosition(103, "Neha Gupta", "Software", 3);
 
    printf("All pending tickets:\n");
    display();
 
    struct Service *found = searchTicket(102);
    if (found != NULL)
        printf("\nFound Ticket %d - %s (%s)\n", found->ticketID, found->name, found->category);
    else
        printf("\nTicket not found\n");
 
    deleteTicket(101);
    printf("\nAfter deletion:\n");
    display();
    return 0;
}