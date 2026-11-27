// Scenario 1: Store a m x n matrix dynamically and compute the transpose.
// •Requirement: Fixed-size 2D array, use pointer arithmetic
// •Best Approach: Single pointer or pointer-to-array.

#include <stdio.h>
#include <stdlib.h>

int main()
{
    // USING POINTER TO ARRAY
    int m, n;
    printf("Enter no: of rows: ");
    scanf("%d", &m);
    printf("Enter no: of cols: ");
    scanf("%d", &n);

    int (*matrix)[n] = malloc(m * sizeof(*matrix));
    if (matrix == NULL)
    {
        printf("Memory Allocation Failed!\n");
        return -1;
    }

    printf("Enter elements of matrix:\n");
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", *(matrix + i) + j);
        }
    }

    printf("\n============Matrix==========\n");
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("\t%d ", *(*(matrix + i) + j));
        }
        printf("\n");
    }

    printf("\n===========Transpose=========\n");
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

// int main()
// {
//     //USING SINGLE POINTER
//     int m, n;
//     printf("Enter no: of rows: ");
//     scanf("%d", &m);
//     printf("Enter no: of cols: ");
//     scanf("%d", &n);

//     int *matrix = (int *)malloc(m * n * sizeof(int));
//     if (matrix == NULL)
//     {
//         printf("Memory Allocation Failed!\n");
//         return -1;
//     }

//     printf("Enter elements of matrix:\n");
//     for (int i = 0; i < m; i++)
//     {
//         for (int j = 0; j < n; j++)
//         {
//             scanf("%d", (matrix + i * n + j));
//         }
//     }

//     printf("\n============Matrix==========\n");
//     for (int i = 0; i < m; i++)
//     {
//         for (int j = 0; j < n; j++)
//         {
//             printf("\t%d ", *(matrix + i * n + j));
//         }
//         printf("\n");
//     }

//     printf("\n===========Transpose=========\n");
//     for (int i = 0; i < n; i++)
//     {
//         for (int j = 0; j < m; j++)
//         {
//             printf("\t%d ", *(matrix + j * n + i));
//         }
//         printf("\n");
//     }
//     free(matrix);
//     return 0;
// }