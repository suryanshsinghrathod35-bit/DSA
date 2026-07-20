#include<stdio.h>
int main(){
    int n=5;
    int arr[5]={5,3,8,2,1};
    int i,j,temp;
    for(i=1;i<n;i++){
        temp=arr[i];
        for(j=i-1;j>=0;j--){
            if(arr[j]<temp){
                arr[j+1]=arr[j];
                if(j==0){
                    arr[j]=temp;
                }
            }
            else{
                arr[j+1]=temp;
                break;
            }
        }
    }
    for(i=0;i<n;i++){
        printf("%d ",arr[i]);
    }
    return 0;
}