#include<stdio.h>
#include<stdlib.h>
struct Node{
    int plate_number;
    struct Node *nextplate;
};
int main(){
    struct Node *top = NULL;
    struct Node *newplate;
    struct Node *temp;
    int choice, num;
    do{
        printf("What do you want do ?\n");
        printf("1. Add plate to stack\n");
        printf("2. Remove plate from stack\n");
        printf("3. See all plates stacked\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);
        switch(choice){
            case 1:
            newplate=(struct Node*)malloc(sizeof(struct Node));
            printf("Enter plate number: ");
            scanf("%d",&num);
            newplate->plate_number = num;
            newplate->nextplate = top;
            top = newplate;
            printf("Plate pushed in successfully\n");
            break;

            case 2:
            if(top == NULL){
                printf("Plate Stack is Empty.\n");
            }
            else{
                temp = top;
                printf("Plate number removed: %d\n", temp->plate_number);
                top = top->nextplate;
                free(temp);
            }
            break;

            case 3:
            if(top == NULL){
                printf("Stack is Empty.\n");
            }
            else{
                temp = top;
                printf("Plates stacked: ");
                while(temp != NULL){
                    printf("%d -> ",temp->plate_number);
                    temp = temp->nextplate;
                }
                printf("NULL\n");
            }
            break;

            case 4:
            printf("Program ended\n");
            break;

            default:
            printf("Invalid choice");
        }
    }while(choice!=4);
    return 0;
}