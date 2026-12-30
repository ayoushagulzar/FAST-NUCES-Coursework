/*
 * Question (X Pattern):
 * Take the size n from the user and print an X shape of '*' using nested loops.
 * A '*' is printed on both diagonals of an n x n grid and a space elsewhere.
 *   Example (n = 5):
 *   *   *
 *    * *
 *     *
 *    * *
 *   *   *
 */

#include <stdio.h>

int main()
{
    int n; // Size of the pattern

    printf("Enter the size of X pattern (odd number recommended): ");
    scanf("%d", &n);

    for (int i = 1; i <= n; i++) // rows
    {
        for (int j = 1; j <= n; j++) // columns
        {
            if (i == j || j == (n - i + 1)) // on a diagonal
                printf("*");
            else
                printf(" ");
        }
        printf("\n");
    }

    return 0;
}
