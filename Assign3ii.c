#include<stdio.h>
#include<string.h>
struct Employee{
    int empID;
    char name[50];
    int salary;
};
void merge(struct Employee emp[], int left, int mid, int right, int choice){
    int i,j,k;
    int n1 = mid - left + 1;
    int n2 = right - mid;
    struct Employee L[n1], R[n2];
    for(i=0;i<n1;i++){
        L[i]=emp[left+i];
    }
    for(j=0;j<n2;j++){
        R[j]=emp[mid+1+j];
    }
    i=0;
    j=0;
    k=left;
    if(choice==1){
        while(i<n1 && j<n2){
        if(L[i].empID<=R[j].empID){
            emp[k]=L[i];
            i++;
        }
        else{
            emp[k]=R[j];
            j++;
        }
        k++;
    }
    }
    if(choice==2){
        while(i<n1 && j<n2){
        if(L[i].salary<=R[j].salary){
            emp[k]=L[i];
            i++;
        }
        else{
            emp[k]=R[j];
            j++;
        }
        k++;
    }
    }
    while(i<n1){
        emp[k]=L[i];
        i++;
        k++;
    }
    while(j<n2){
        emp[k]=R[j];
        j++;
        k++;
    }
}
void mergesort(struct Employee emp[], int left, int right,int choice){
    if(left<right){
        int mid = left + ((right-left)/2);
        mergesort(emp, left, mid, choice);
        mergesort(emp, mid+1, right, choice);
        merge(emp, left, mid, right, choice);
    }
}
void display(struct Employee emp[], int right){
    printf("\n%-15s %-20s %-10s\n", "Employee ID", "Name of Employee", "Salary");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < right; i++) {
        printf("%-15d %-20s %-10d\n", emp[i].empID, emp[i].name, emp[i].salary);
    }
}
int main(){
    int num;
    printf("Enter number of Employees whose data to be uploaded: ");
    scanf("%d",&num);
    struct Employee emp[num];
    for(int i=0;i<num;i++){
        printf("Enter Employee %d ID: ",i+1);
        scanf("%d",&emp[i].empID);
        printf("Enter Employee's name: ");
        scanf("%s", emp[i].name);
        printf("Enter employee's salary: ");
        scanf("%d", &emp[i].salary);
    }
    int choice;
    printf("Choose sort by: \n");
    printf("1. By Employee ID\n");
    printf("2. By salary\n");
    printf("Choose one: ");
    scanf("%d", &choice);
    mergesort(emp, 0, num-1, choice);
    display(emp,num);
    if(choice==2){
        printf("Employee with lowest salary: Name: %s  EmployeeID: %d\n",emp[0].name,emp[0].empID);
        printf("Employee with highest salary: Name: %s  EmployeeID: %d\n",emp[num-1].name,emp[num-1].empID);
    }
    return 0;
}