#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(int arr[], int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] < arr[smallest])
        smallest = left;

    if (right < n && arr[right] < arr[smallest])
        smallest = right;

    if (smallest != i) {
        swap(&arr[i], &arr[smallest]);
        minHeapify(arr, n, smallest);
    }
}

void heapSortDescending(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        minHeapify(arr, n, i);
    }

    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        minHeapify(arr, i, 0);
    }
}

int main() {
    int n;

    printf("Enter the number of network devices: ");
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    int bandwidth[n];
    printf("Enter bandwidth usage value for each device:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &bandwidth[i]);
    }

    printf("\nOriginal Bandwidth Usage Values: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", bandwidth[i]);
    }
    printf("\n");

    heapSortDescending(bandwidth, n);

    printf("Sorted Bandwidth Usage Values (Descending Order): ");
    for (int i = 0; i < n; i++) {
        printf("%d ", bandwidth[i]);
    }
    printf("\n");

    return 0;
}