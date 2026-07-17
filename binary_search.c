#include<stdio.h>
int main(){
    int n,num,target,mid;
    int flag=0;
    printf("Enter number of elements in array: ");
    scanf("%d",&n);
    int arrr[n];
    for(int i=0;i<n;i++){
        printf("Enter number to be filled: ");
        scanf("%d",&arrr[i]);
    }
    for(int i=0;i<n;i++){
        printf("%d ",arrr[i]);
    }
    printf("Enter number to be find: ");
    scanf("%d",&target);
    int low=0;
    int high=n-1;
    while(low<=high){
        mid=low+((high-low)/2);
        if(arrr[mid]==target){
            flag=1;
            break;
        }
        else if(arrr[mid]<target){
            low=mid+1;
            continue;
        }
        else{
            high=mid-1;
            continue;
        }
    }
    if(flag==1){
        printf("Target found at %d index", mid);
    }
    else{
        printf("Target not found");
    }
    return 0;
}