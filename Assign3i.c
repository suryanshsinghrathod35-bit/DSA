#include <stdio.h>
#include <string.h>
struct Student
{
    int rollNo;
    char name[50];
    int cgpa;
};
void swap(struct Student *a, struct Student *b)
{
    struct Student temp = *a;
    *a = *b;
    *b = temp;
}
int partition(struct Student s[], int low, int high, int choice, int *comp)
{
    int i = low - 1;
    if(choice==1){
        int pivot = s[high].rollNo;
        for (int j = low; j < high; j++)
    {
        (*comp)++;
        if (s[j].rollNo < pivot)
        {
            i++;
            swap(&s[i], &s[j]);
        }
    }
    }
    if(choice==2){

        int pivot = s[high].cgpa;
        for (int j = low; j < high; j++)
    {
        (*comp)++;
        if (s[j].cgpa < pivot)
        {
            i++;
            swap(&s[i], &s[j]);
        }
    }
    }
    i++;
    swap(&s[i], &s[high]);
    return i;
}
void quicksort(struct Student s[], int low, int high, int choice, int *comp)
{
    if (low < high)
    {
        int pivotIndex = partition(s, low, high, choice, comp);
        quicksort(s, low, pivotIndex - 1,choice, comp);
        quicksort(s, pivotIndex + 1, high, choice, comp);
    }
}
int main()
{
    int n;
    int comparisons=0;
    printf("Enter number of Students: ");
    scanf("%d", &n);
    struct Student s[n];
    for (int i = 0; i < n; i++)
    {
        printf("Enter Roll number of student %d: ", i+1);
        scanf("%d", &s[i].rollNo);
        printf("Enter Student's name: ");
        scanf("%s", s[i].name);
        printf("Enter Student's CGPA: ");
        scanf("%d", &s[i].cgpa);
    }
    int choice;
    printf("Choose Sorting Option:\n");
    printf("1.By Roll Number\n");
    printf("2.By CGPA\n");
    printf("Your choice: ");
    scanf("%d", &choice);
    quicksort(s, 0, n - 1, choice, &comparisons);
    printf("\n%-15s %-20s %-10s\n", "Roll Number", "Name of Student", "CGPA");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-15d %-20s %-10d\n", s[i].rollNo, s[i].name, s[i].cgpa);
    }
    if(choice==2){
        printf("Student with highest cgpa is: %s\n", s[n-1].name);
    }
    printf("Number of comparsions: %d", comparisons);
    return 0;
}