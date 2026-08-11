#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
struct Product {
    int productID;
    char productName[50];
    int quantity;
    struct Product *next;
};
 
struct Product *head = NULL;
 
/* Insert a new product into the inventory (at the end) */
void insertProduct(int id, char name[], int qty) {
    struct Product *newNode = (struct Product *)malloc(sizeof(struct Product));
    newNode->productID = id;
    strcpy(newNode->productName, name);
    newNode->quantity = qty;
    newNode->next = NULL;
 
    if (head == NULL) { head = newNode; return; }
    struct Product *temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
}
 
/* Delete a product using its Product ID */
void deleteProduct(int id) {
    if (head == NULL) { printf("Inventory is empty\n"); return; }
 
    if (head->productID == id) {
        struct Product *temp = head;
        head = head->next;
        free(temp);
        printf("Product %d deleted\n", id);
        return;
    }
 
    struct Product *temp = head;
    while (temp->next != NULL && temp->next->productID != id)
        temp = temp->next;
 
    if (temp->next == NULL) { printf("Product %d not found\n", id); return; }
 
    struct Product *toDelete = temp->next;
    temp->next = toDelete->next;
    free(toDelete);
    printf("Product %d deleted\n", id);
}
 
/* Search for a product using its Product ID */
struct Product *searchProduct(int id) {
    struct Product *temp = head;
    while (temp != NULL) {
        if (temp->productID == id) return temp;
        temp = temp->next;
    }
    return NULL;
}
 
/* Display all available products */
void display() {
    struct Product *temp = head;
    if (temp == NULL) { printf("No products in inventory\n"); return; }
 
    printf("\n%-10s %-20s %-10s\n", "ProductID", "Name", "Quantity");
    while (temp != NULL) {
        printf("%-10d %-20s %-10d\n", temp->productID, temp->productName, temp->quantity);
        temp = temp->next;
    }
}
 
int main() {
    insertProduct(201, "Wireless Mouse", 50);
    insertProduct(202, "Keyboard", 30);
    insertProduct(203, "USB Cable", 100);
 
    printf("Available products:\n");
    display();
 
    struct Product *found = searchProduct(202);
    if (found != NULL)
        printf("\nFound Product %d - %s (Qty: %d)\n", found->productID, found->productName, found->quantity);
    else
        printf("\nProduct not found\n");
 
    deleteProduct(201);
    printf("\nAfter deletion:\n");
    display();
 
    return 0;
}
