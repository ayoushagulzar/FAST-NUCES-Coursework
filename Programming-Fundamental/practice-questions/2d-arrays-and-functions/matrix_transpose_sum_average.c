/*
 * Question:
 * Take the number of rows and columns from the user and read a 2D array.
 * Print the original array, find and print its transpose, and then print the
 * sum and average of the elements of the transposed array.
 */

#include <stdio.h>

int main()
{
    int rows, columns;
    int sum = 0;
    float average;

    printf("Enter number of rows: ");
    scanf("%d", &rows);
    printf("Enter number of columns: ");
    scanf("%d", &columns);

    if (rows <= 0 || columns <= 0)
    {
        printf("Rows and columns must be positive.\n");
        return 1;
    }

    int twoDimensionalArray[rows][columns];
    int transposedArray[columns][rows];

    // Input 2D array
    printf("Enter elements of 2D Array:\n");
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            scanf("%d", &twoDimensionalArray[i][j]);
        }
    }

    // Print original array
    printf("\nOriginal 2D Array:\n");
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            printf("%d ", twoDimensionalArray[i][j]);
        }
        printf("\n");
    }

    // Transpose
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            transposedArray[j][i] = twoDimensionalArray[i][j];
        }
    }

    // Print transposed array and calculate sum
    printf("\nTransposed Array:\n");
    for (int i = 0; i < columns; i++)
    {
        for (int j = 0; j < rows; j++)
        {
            printf("%d ", transposedArray[i][j]);
            sum += transposedArray[i][j];
        }
        printf("\n");
    }

    average = sum / (float)(rows * columns);

    printf("\nSum of elements of Transposed Array: %d\n", sum);
    printf("Average of elements of Transposed Array: %.2f\n", average);

    return 0;
}
