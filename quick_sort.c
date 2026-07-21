#include <stdio.h>

// Function to swap two elements
void swap(int *a, int *b)
{
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

// Partition Function
int partition(int arr[], int low, int high)
{
    // Select the last element as pivot
    int pivot = arr[high];

    // Initialize index i
    int i = low - 1;

    // Compare each element with pivot
    for (int j = low; j <= high - 1; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    // Place pivot at its correct position
    i++;
    swap(&arr[i], &arr[high]);

    return i;
}

// Quick Sort Function
void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        // Find pivot position
        int pivotIndex = partition(arr, low, high);

        // Sort left partition
        quickSort(arr, low, pivotIndex - 1);

        // Sort right partition
        quickSort(arr, pivotIndex + 1, high);
    }
}

// Function to display array
void display(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main()
{
    int n;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("\nOriginal Array:\n");
    display(arr, n);

    quickSort(arr, 0, n - 1);

    printf("\nSorted Array:\n");
    display(arr, n);

    return 0;
}