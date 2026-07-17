#include <stdio.h>

int main() {
    int arr[] = {10, 25, 3, 47, 8, 15};
    int n = 6;
    int key = 47;
    int found = -1;

    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            found = i;
            break;
        }
    }

    if (found != -1)
        printf("Element found at index %d\n", found);
    else
        printf("Element not found\n");

    return 0;
}