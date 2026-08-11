#include<stdio.h>
int main(){
    int n=6;
    int arr[6]={1,2,3,2,5,6};
    int i,j,temp;
    for(int i=0;i<n-1;i++){
        for(j=0;i<n-i-1;j++){
            if(arr[j]>arr[j+1]){
                temp = arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
        }
    }
    }
    for(i=0;i<n;i++){
        printf("%d ",arr[i]);
    }
    return 0;
    }
