#include<stdio.h>
int main(){
    int n=6;
    int arr[6]={1,2,3,2,5,6};
    int i,temp;
    for(int j=0;j<n-1;j++){
        for(i=0;i<n-j-1;i++){
            if(arr[i]<arr[i+1]){
                temp = arr[i];
                arr[i]=arr[i+1];
                arr[i+1]=temp;
        }
    }
    }
    for(i=0;i<n;i++){
        printf("%d ",arr[i]);
    }
    return 0;
    }
