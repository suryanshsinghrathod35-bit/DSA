#include<stdio.h>
int main(){
    int product_id[10]={1004,1015,1021,1032,1033,1041,1045,1050,1055,1060};
    int key;
    int comparisons=0;
    printf("Enter product id to find: ");
    scanf("%d",&key);
    int low=0;
    int high=9;
    int flag=0;
    int mid;
    while(low<=high){
        mid=low+((high-low)/2);
        if(product_id[mid]==key){
            flag=1;
            break;
        }
        else if(product_id[mid]<key){
            low=mid+1;
            comparisons++;
            continue;
        }
        else{
            high=mid-1;
            comparisons++;
            continue;
        }
    }
    if(flag==1){
        printf("Product ID found at %d index\n", mid);
    }
    else{
        printf("Product ID not found\n");
    }
    printf("Comparsions: %d",comparisons);
    return 0;
}