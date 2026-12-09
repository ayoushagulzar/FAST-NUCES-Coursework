/*
 * Question:
 * Read an odd-sized square matrix (n x n, maximum 10 x 10) from the user.
 * Find the sum of its border elements by adding the top row, left column,
 * bottom row and right column (corner elements are counted twice).
 */

#include <stdio.h>

#define MAX 10

int main()
{
    int n;
    int matrix[MAX][MAX];
    int sum = 0;

    // Input size (must be odd and fit in the array)
    do
    {
        printf("Enter odd size of square matrix (1 to %d): ", MAX);
        scanf("%d", &n);
        if (n < 1 || n > MAX || n % 2 == 0)
        {
            printf("Size must be odd and between 1 and %d. Try again.\n", MAX);
        }
    } while (n < 1 || n > MAX || n % 2 == 0);

    // Input matrix elements
    printf("Enter elements of the matrix:\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &matrix[i][j]);
        }
    }

    // Sum top row
    for (int j = 0; j < n; j++)
        sum += matrix[0][j];

    // Sum left column
    for (int i = 0; i < n; i++)
        sum += matrix[i][0];

    // Sum bottom row
    for (int j = 0; j < n; j++)
        sum += matrix[n - 1][j];

    // Sum right column
    for (int i = 0; i < n; i++)
        sum += matrix[i][n - 1];

    printf("Sum of border elements (counting corners twice): %d\n", sum);

    return 0;
}
