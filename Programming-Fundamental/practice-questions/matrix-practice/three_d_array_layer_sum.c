/*
 * Question:
 * Read the elements of a 3 x 3 x 3 array. Treat it as 3 layers of 3 x 3
 * matrices. Print each layer with its total, then print the overall total of
 * all elements and the average per element.
 */

#include <stdio.h>

int main()
{
    int arr[3][3][3];
    int totalSum = 0;

    printf("Enter 27 elements for the 3x3x3 array:\n");
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            for (int k = 0; k < 3; k++)
                scanf("%d", &arr[i][j][k]);

    // Analyze each 2D layer
    for (int i = 0; i < 3; i++)
    {
        int layerSum = 0;
        printf("\nLayer %d:\n", i + 1);
        for (int j = 0; j < 3; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                printf("%3d ", arr[i][j][k]);
                layerSum += arr[i][j][k];
            }
            printf("\n");
        }
        printf("Layer %d total: %d\n", i + 1, layerSum);
        totalSum += layerSum;
    }

    printf("\nOverall Total Sum: %d\n", totalSum);
    printf("Average per element: %.2f\n", totalSum / 27.0);

    return 0;
}
