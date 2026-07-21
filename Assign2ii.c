#include<stdio.h>
#include<string.h>
struct Employee{
    int empID;
    char name[50];
    int salary;
};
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
    int comparisons=0;
    int shifts=0;
    printf("Choose sort by: \n");
    printf("1. By Employee ID\n");
    printf("2. By salary\n");
    printf("Choose one: ");
    scanf("%d", &choice);
    if(choice==1){
        int i,j;
        struct Employee temp;
        for(i=1;i<num;i++){
            temp=emp[i];
            for(j=i-1;j>=0;j--){
                if(emp[j].empID>temp.empID){
                    emp[j+1]=emp[j];
                if(j==0){
                    emp[j]=temp;
                }
                comparisons++;
            }
                else{
                    emp[j+1]=temp;
                    break;
                }
        }shifts++;
    }
    }
    if(choice==2){
        int i,j;
        struct Employee temp;
        for(i=1;i<num;i++){
            temp=emp[i];
            for(j=i-1;j>=0;j--){
                if(emp[j].salary>temp.salary){
                    emp[j+1]=emp[j];    
                if(j==0){
                    emp[j]=temp;
                }
                comparisons++;
            }
                else{
                    emp[j+1]=temp;
                    break;
                }
        }shifts++;
    }
    printf("Employee with lowest salary: Name: %s  EmployeeID: %d\n",emp[0].name,emp[0].empID);
    printf("Employee with highest salary: Name: %s  EmployeeID: %d\n",emp[num-1].name,emp[num-1].empID);
    }
    printf("--------------------\n");
    printf("Emp ID          Name          Salary\n");
    for(int i=0;i<num;i++){
        printf("%d          %s          %d\n",emp[i].empID,emp[i].name,emp[i].salary);
    }
    printf("Number of comparisons: %d\n",comparisons);
    printf("Number of shifts: %d",shifts);
    return 0;


}