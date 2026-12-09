/*
 * Question:
 * Read the sizes of two matrices (maximum 10 x 10 each) from the user. If the
 * number of columns of the first matrix equals the number of rows of the
 * second, read both matrices, multiply them and print the resultant matrix.
 * Otherwise print "Matrix multiplication not possible."
 */

#include <stdio.h>

#define MAX 10

int main()
{
    int a[MAX][MAX], b[MAX][MAX], result[MAX][MAX];
    int r1, c1, r2, c2;

    printf("Enter rows and cols of first matrix: ");
    scanf("%d %d", &r1, &c1);
    printf("Enter rows and cols of second matrix: ");
    scanf("%d %d", &r2, &c2);

    if (r1 < 1 || c1 < 1 || r2 < 1 || c2 < 1 ||
        r1 > MAX || c1 > MAX || r2 > MAX || c2 > MAX)
    {
        printf("Sizes must be between 1 and %d.\n", MAX);
        return 1;
    }

    if (c1 != r2)
    {
        printf("Matrix multiplication not possible.\n");
        return 0;
    }

    printf("Enter elements of first matrix:\n");
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c1; j++)
            scanf("%d", &a[i][j]);

    printf("Enter elements of second matrix:\n");
    for (int i = 0; i < r2; i++)
        for (int j = 0; j < c2; j++)
            scanf("%d", &b[i][j]);

    for (int i = 0; i < r1; i++)
    {
        for (int j = 0; j < c2; j++)
        {
            result[i][j] = 0;
            for (int k = 0; k < c1; k++)
                result[i][j] += a[i][k] * b[k][j];
        }
    }

    printf("\nResultant Matrix:\n");
    for (int i = 0; i < r1; i++)
    {
        for (int j = 0; j < c2; j++)
            printf("%4d ", result[i][j]);
        printf("\n");
    }

    return 0;
}
