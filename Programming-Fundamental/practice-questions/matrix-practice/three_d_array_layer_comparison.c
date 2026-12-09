/*
 * Question:
 * Read the elements of a 3 x 3 x 3 array (a set of three 3 x 3 layers).
 * Compare every pair of layers and print whether they are IDENTICAL or
 * DIFFERENT.
 */

#include <stdio.h>

int main()
{
    int arr[3][3][3];
    int same;

    printf("Enter 27 elements for the 3x3x3 matrix set:\n");
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            for (int k = 0; k < 3; k++)
                scanf("%d", &arr[i][j][k]);

    // Compare layers
    for (int a = 0; a < 3; a++)
    {
        for (int b = a + 1; b < 3; b++)
        {
            same = 1;
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    if (arr[a][i][j] != arr[b][i][j])
                        same = 0;

            if (same)
                printf("Layer %d and Layer %d are IDENTICAL.\n", a + 1, b + 1);
            else
                printf("Layer %d and Layer %d are DIFFERENT.\n", a + 1, b + 1);
        }
    }

    return 0;
}
