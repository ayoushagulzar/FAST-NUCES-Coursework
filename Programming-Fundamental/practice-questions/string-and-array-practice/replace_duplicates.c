/*
 * Question:
 * Read 10 integers into an array. Keep the first occurrence of every value and
 * replace each later duplicate with -1. Print the updated array.
 *   Example: 1 2 3 2 4 1 5 3 6 7  ->  1 2 3 -1 4 -1 5 -1 6 7
 */

#include <stdio.h>

int main() {
    int arr[10];
    int i, j;

    // Step 1: Read 10 integers from the user
    printf("Enter 10 integers: ");
    for(i = 0; i < 10; i++) {
        scanf("%d", &arr[i]);
    }

    // Step 2: Replace duplicates with -1
    for(i = 0; i < 10; i++) {
        // Skip if already marked as -1
        if(arr[i] == -1)
            continue;

        for(j = i + 1; j < 10; j++) {
            if(arr[j] == arr[i]) {
                arr[j] = -1; // Mark duplicate
            }
        }
    }

    // Step 3: Display the updated array
    printf("Updated array: ");
    for(i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
