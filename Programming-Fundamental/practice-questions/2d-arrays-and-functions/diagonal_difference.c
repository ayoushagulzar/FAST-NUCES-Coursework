/*
 * Question:
 * Read an n x n square matrix and write a function DiagonalDifference() that
 * returns the absolute difference between the sums of its two diagonals
 * (left-to-right diagonal and right-to-left diagonal).
 */

#include <stdio.h>
#include <stdlib.h> // for abs()

// Function to calculate the absolute diagonal difference
int DiagonalDifference(int n, int arr[n][n])
{
    int leftSum = 0, rightSum = 0;

    for (int i = 0; i < n; i++)
    {
        leftSum += arr[i][i];          // Left-to-right diagonal
        rightSum += arr[i][n - 1 - i]; // Right-to-left diagonal
    }

    return abs(leftSum - rightSum); // Absolute difference
}

int main()
{
    int n;
    printf("Enter the size of the square matrix: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Size must be positive.\n");
        return 1;
    }

    int array[n][n];
    printf("Enter matrix elements:\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &array[i][j]);
        }
    }

    int result = DiagonalDifference(n, array);
    printf("The absolute difference of the diagonals of the square matrix is %d\n", result);

    return 0;
}
