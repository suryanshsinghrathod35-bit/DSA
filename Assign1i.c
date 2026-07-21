#include<stdio.h>
int main(){
    int roll[10]={198,210,235,202, 204, 216, 247, 299, 300, 173};
    int key, i;
    int flag = -1;
    int comparisons = 0;
    printf("Enter roll number to find: ");
    scanf("%d",&key);
    for (int i = 0; i < 10; i++) {
        if (roll[i] == key) {
            flag = i;
            break;
        }
        else{
            comparisons++;
        }
    }
    if (flag != -1){
        printf("Element found at index %d\n", flag);
    }   
    else{
        printf("Element not found\n");
    }
    printf("Comparisons took place: %d\n",comparisons);
    return 0;
}