/*
 * Question:
 * Multiply a 2 x 4 matrix M1 by a 4 x 3 matrix M2 and print the resulting
 * 2 x 3 matrix.
 *   M1 = | 1 2 3 4 |      M2 = |  1  2  3 |
 *        | 5 6 7 8 |           |  4  5  6 |
 *                              |  7  8  9 |
 *                              | 10 11 12 |
 */

#include <stdio.h>

int main()
{
    int M1[2][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8}};
    int M2[4][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9},
        {10, 11, 12}};
    int product[2][3];

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            product[i][j] = 0;
        }
    }

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            for (int k = 0; k < 4; k++)
            {
                product[i][j] += M1[i][k] * M2[k][j];
            }
        }
    }

    printf("Resultant Matrix:\n");
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 3; j++)
            printf("%d ", product[i][j]);
        printf("\n");
    }

    return 0;
}
