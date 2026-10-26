#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void maxHeapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;

    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        maxHeapify(arr, n, largest);
    }
}

void heapSortAscending(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        maxHeapify(arr, n, i);
    }

    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        maxHeapify(arr, i, 0);
    }
}

int main() {
    int n;

    printf("Enter the number of emergency cases: ");
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    int priority[n];
    printf("Enter priority values for each case:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &priority[i]);
    }

    printf("\nOriginal Priority Values: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", priority[i]);
    }
    printf("\n");

    heapSortAscending(priority, n);

    printf("Sorted Priority Values (Ascending Order): ");
    for (int i = 0; i < n; i++) {
        printf("%d ", priority[i]);
    }
    printf("\n");

    return 0;
}