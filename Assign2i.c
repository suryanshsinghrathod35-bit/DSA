#include<stdio.h>
struct Book{
    int BookID;
    int copies;
};
int main(){
    int entries;
    printf("Enter number of entries to be made: ");
    scanf("%d",&entries);
    struct Book b[entries];
    for(int i=0;i<entries;i++){
        printf("Enter Book ID of Book %d: ",i+1);
        scanf("%d", &b[i].BookID);
        printf("Enter number of copies: ");
        scanf("%d", &b[i].copies);
    }
    int choice;
    int comparisons=0;
    int swaps=0;
    printf("Choose sort by: \n");
    printf("1. By BookID\n");
    printf("2. By number of copies\n");
    printf("Choose one: ");
    scanf("%d", &choice);
    if(choice==1){
        int i,temp;
        for(int j=0;j<entries-1;j++){
            for(i=0;i<entries-j-1;i++){
                if(b[i].BookID>b[i+1].BookID){
                temp = b[i].BookID;
                b[i].BookID=b[i+1].BookID;
                b[i+1].BookID=temp;
                comparisons++;
                }   
            }swaps++;
        }
    }
    if(choice==2){
        int i,temp;
        for(int j=0;j<entries-1;j++){
            for(i=0;i<entries-j-1;i++){
                if(b[i].copies>b[i+1].copies){
                temp = b[i].copies;
                b[i].copies=b[i+1].copies;
                b[i+1].copies=temp;
                comparisons++;
                }   
            }swaps++;
        }
        printf("BookId of book with most copies: %d\n",b[entries-1]);
    }
    printf("--------------------\n");
    printf("Book ID          Copies\n");
    for(int i=0;i<entries;i++){
        printf("%d          %d\n",b[i].BookID,b[i].copies);
    }
    printf("Number of comparisons: %d\n",comparisons);
    printf("Number of swaps: %d",swaps);
    return 0;
}