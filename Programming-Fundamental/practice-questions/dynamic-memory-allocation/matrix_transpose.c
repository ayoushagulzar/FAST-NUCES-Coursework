/*
 * Question (Scenario 1):
 * Store an m x n matrix dynamically and compute its transpose.
 *   - Requirement: fixed-size 2D array, use pointer arithmetic.
 *   - Best approach: single pointer or pointer-to-array.
 */

#include <stdio.h>
#include <stdlib.h>

int main()
{
    // APPROACH 1: USING POINTER TO ARRAY
    int m, n;
    printf("Enter no. of rows: ");
    scanf("%d", &m);
    printf("Enter no. of cols: ");
    scanf("%d", &n);

    if (m <= 0 || n <= 0)
    {
        printf("Rows and columns must be positive.\n");
        return 1;
    }

    int (*matrix)[n] = malloc(m * sizeof(*matrix));
    if (matrix == NULL)
    {
        printf("Memory Allocation Failed!\n");
        return 1;
    }

    printf("Enter elements of matrix:\n");
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", *(matrix + i) + j);
        }
    }

    printf("\n============ Matrix ============\n");
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("\t%d ", *(*(matrix + i) + j));
        }
        printf("\n");
    }

    printf("\n=========== Transpose ===========\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            printf("\t%d ", *(*(matrix + j) + i));
        }
        printf("\n");
    }

    free(matrix);
    return 0;
}

/*
 * APPROACH 2: USING A SINGLE POINTER (alternative solution)
 *
 * int main()
 * {
 *     int m, n;
 *     printf("Enter no. of rows: ");
 *     scanf("%d", &m);
 *     printf("Enter no. of cols: ");
 *     scanf("%d", &n);
 *
 *     int *matrix = (int *)malloc(m * n * sizeof(int));
 *     if (matrix == NULL)
 *     {
 *         printf("Memory Allocation Failed!\n");
 *         return 1;
 *     }
 *
 *     printf("Enter elements of matrix:\n");
 *     for (int i = 0; i < m; i++)
 *         for (int j = 0; j < n; j++)
 *             scanf("%d", (matrix + i * n + j));
 *
 *     printf("\n============ Matrix ============\n");
 *     for (int i = 0; i < m; i++)
 *     {
 *         for (int j = 0; j < n; j++)
 *             printf("\t%d ", *(matrix + i * n + j));
 *         printf("\n");
 *     }
 *
 *     printf("\n=========== Transpose ===========\n");
 *     for (int i = 0; i < n; i++)
 *     {
 *         for (int j = 0; j < m; j++)
 *             printf("\t%d ", *(matrix + j * n + i));
 *         printf("\n");
 *     }
 *
 *     free(matrix);
 *     return 0;
 * }
 */
