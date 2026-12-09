/*
 * Question:
 * Read a 3 x 3 matrix from the user and find:
 *   1. its transpose,
 *   2. its determinant,
 *   3. its adjoint (transpose of the cofactor matrix),
 *   4. its inverse = adjoint / determinant (if the determinant is not 0).
 */

#include <stdio.h>

int main()
{
    float matrix[3][3], transpose[3][3], cofactor[3][3], adjoint[3][3], inverse[3][3];
    float determinant = 0;

    printf("Enter elements of 3x3 matrix:\n");
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            scanf("%f", &matrix[i][j]);
        }
    }

    // Display matrix
    printf("\nMatrix:\n");
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
            printf("%6.2f ", matrix[i][j]);
        printf("\n");
    }

    // Transpose
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            transpose[i][j] = matrix[j][i];

    printf("\nTranspose:\n");
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
            printf("%6.2f ", transpose[i][j]);
        printf("\n");
    }

    // Determinant (manual for 3x3)
    determinant = matrix[0][0] * ((matrix[1][1] * matrix[2][2]) - (matrix[1][2] * matrix[2][1])) -
                  matrix[0][1] * ((matrix[1][0] * matrix[2][2]) - (matrix[1][2] * matrix[2][0])) +
                  matrix[0][2] * ((matrix[1][0] * matrix[2][1]) - (matrix[1][1] * matrix[2][0]));

    printf("\nDeterminant: %.2f\n", determinant);

    // Cofactor matrix
    cofactor[0][0] =  (matrix[1][1]*matrix[2][2] - matrix[1][2]*matrix[2][1]);
    cofactor[0][1] = -(matrix[1][0]*matrix[2][2] - matrix[1][2]*matrix[2][0]);
    cofactor[0][2] =  (matrix[1][0]*matrix[2][1] - matrix[1][1]*matrix[2][0]);

    cofactor[1][0] = -(matrix[0][1]*matrix[2][2] - matrix[0][2]*matrix[2][1]);
    cofactor[1][1] =  (matrix[0][0]*matrix[2][2] - matrix[0][2]*matrix[2][0]);
    cofactor[1][2] = -(matrix[0][0]*matrix[2][1] - matrix[0][1]*matrix[2][0]);

    cofactor[2][0] =  (matrix[0][1]*matrix[1][2] - matrix[0][2]*matrix[1][1]);
    cofactor[2][1] = -(matrix[0][0]*matrix[1][2] - matrix[0][2]*matrix[1][0]);
    cofactor[2][2] =  (matrix[0][0]*matrix[1][1] - matrix[0][1]*matrix[1][0]);

    // Adjoint = transpose of cofactor
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            adjoint[i][j] = cofactor[j][i];

    printf("\nAdjoint:\n");
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
            printf("%6.2f ", adjoint[i][j]);
        printf("\n");
    }

    // Inverse = (1/det) * adjoint
    if (determinant == 0)
    {
        printf("\nMatrix is singular - no inverse.\n");
    }
    else
    {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                inverse[i][j] = adjoint[i][j] / determinant;

        printf("\nInverse:\n");
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
                printf("%8.3f ", inverse[i][j]);
            printf("\n");
        }
    }

    return 0;
}
