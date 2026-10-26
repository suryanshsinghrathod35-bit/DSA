#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function prototypes for Max Heap
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUpMax(int heap[], int index) {
    int parent = (index - 1) / 2;
    while (index > 0 && heap[index] > heap[parent]) {
        swap(&heap[index], &heap[parent]);
        index = parent;
        parent = (index - 1) / 2;
    }
}

void heapifyDownMax(int heap[], int size, int index) {
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < size && heap[left] > heap[largest])
        largest = left;
    if (right < size && heap[right] > heap[largest])
        largest = right;

    if (largest != index) {
        swap(&heap[index], &heap[largest]);
        heapifyDownMax(heap, size, largest);
    }
}

void insertMaxHeap(int heap[], int *size, int value) {
    if (*size >= MAX_SIZE) {
        printf("Heap Overflow!\n");
        return;
    }
    heap[*size] = value;
    *size += 1;
    heapifyUpMax(heap, *size - 1);
}

int deleteMaxHeap(int heap[], int *size) {
    if (*size <= 0) {
        printf("Heap Underflow!\n");
        return -1;
    }
    int root = heap[0];
    heap[0] = heap[*size - 1];
    *size -= 1;
    heapifyDownMax(heap, *size, 0);
    return root;
}

// Function prototypes for Min Heap
void heapifyUpMin(int heap[], int index) {
    int parent = (index - 1) / 2;
    while (index > 0 && heap[index] < heap[parent]) {
        swap(&heap[index], &heap[parent]);
        index = parent;
        parent = (index - 1) / 2;
    }
}

void heapifyDownMin(int heap[], int size, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < size && heap[left] < heap[smallest])
        smallest = left;
    if (right < size && heap[right] < heap[smallest])
        smallest = right;

    if (smallest != index) {
        swap(&heap[index], &heap[smallest]);
        heapifyDownMin(heap, size, smallest);
    }
}

void insertMinHeap(int heap[], int *size, int value) {
    if (*size >= MAX_SIZE) {
        printf("Heap Overflow!\n");
        return;
    }
    heap[*size] = value;
    *size += 1;
    heapifyUpMin(heap, *size - 1);
}

int deleteMinHeap(int heap[], int *size) {
    if (*size <= 0) {
        printf("Heap Underflow!\n");
        return -1;
    }
    int root = heap[0];
    heap[0] = heap[*size - 1];
    *size -= 1;
    heapifyDownMin(heap, *size, 0);
    return root;
}

void displayHeap(int heap[], int size) {
    if (size == 0) {
        printf("Heap is empty.\n");
        return;
    }
    printf("[ ");
    for (int i = 0; i < size; i++) {
        printf("%d ", heap[i]);
    }
    printf("]\n");
}

int main() {
    int maxHeap[MAX_SIZE], minHeap[MAX_SIZE];
    int maxHeapSize = 0, minHeapSize = 0;
    int choice, subChoice, val;

    while (1) {
        printf("\n=== PRIORITY MANAGEMENT SYSTEM (HEAP MENU) ===\n");
        printf("1. Max Heap Operations (Highest Priority First)\n");
        printf("2. Min Heap Operations (Lowest Priority First)\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 3) break;

        switch (choice) {
            case 1:
                printf("\n--- Max Heap Operations ---\n");
                printf("1. Insert Task Priority\n2. Delete Highest Priority Task\n3. Display Max Heap\nEnter option: ");
                scanf("%d", &subChoice);
                if (subChoice == 1) {
                    printf("Enter priority value: ");
                    scanf("%d", &val);
                    insertMaxHeap(maxHeap, &maxHeapSize, val);
                    printf("Inserted %d into Max Heap.\n", val);
                } else if (subChoice == 2) {
                    val = deleteMaxHeap(maxHeap, &maxHeapSize);
                    if (val != -1) printf("Deleted Root (Highest Priority): %d\n", val);
                } else if (subChoice == 3) {
                    printf("Max Heap Array: ");
                    displayHeap(maxHeap, maxHeapSize);
                }
                break;

            case 2:
                printf("\n--- Min Heap Operations ---\n");
                printf("1. Insert Task Priority\n2. Delete Lowest Priority Task\n3. Display Min Heap\nEnter option: ");
                scanf("%d", &subChoice);
                if (subChoice == 1) {
                    printf("Enter priority value: ");
                    scanf("%d", &val);
                    insertMinHeap(minHeap, &minHeapSize, val);
                    printf("Inserted %d into Min Heap.\n", val);
                } else if (subChoice == 2) {
                    val = deleteMinHeap(minHeap, &minHeapSize);
                    if (val != -1) printf("Deleted Root (Lowest Priority): %d\n", val);
                } else if (subChoice == 3) {
                    printf("Min Heap Array: ");
                    displayHeap(minHeap, minHeapSize);
                }
                break;

            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}