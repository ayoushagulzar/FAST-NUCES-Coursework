/*
 * Question:
 * Read a matrix (maximum 5 x 5) from the user and print every type it belongs
 * to: Square / Rectangular, Zero, Identity, Diagonal, Scalar, Upper
 * Triangular, Lower Triangular, Symmetric, Skew-Symmetric, Row and Column
 * matrix. Optionally read a second matrix of the same size and check whether
 * the two matrices are equal.
 */

#include <stdio.h>

int main() {
    int matrix[5][5], matrix2[5][5];
    int rows, cols;
    int i, j;
    int isZero = 1, isIdentity = 1, isDiagonal = 1, isScalar = 1;
    int isUpper = 1, isLower = 1, isSymmetric = 1, isSkewSymmetric = 1;
    int isRow = 1, isColumn = 1, isEqual = 1;

    printf("Enter number of rows (max 5): ");
    scanf("%d", &rows);
    printf("Enter number of columns (max 5): ");
    scanf("%d", &cols);

    if(rows < 1 || rows > 5 || cols < 1 || cols > 5) {
        printf("Rows and columns must be between 1 and 5.\n");
        return 1;
    }

    printf("Enter elements of the matrix:\n");
    for(i = 0; i < rows; i++)
        for(j = 0; j < cols; j++)
            scanf("%d", &matrix[i][j]);

    char checkEqual;
    printf("Do you want to check equality with another matrix? (y/n): ");
    scanf(" %c", &checkEqual);
    if(checkEqual == 'y' || checkEqual == 'Y') {
        printf("Enter elements of second matrix:\n");
        for(i = 0; i < rows; i++)
            for(j = 0; j < cols; j++)
                scanf("%d", &matrix2[i][j]);
    }

    // Loop through matrix to check properties
    for(i = 0; i < rows; i++) {
        for(j = 0; j < cols; j++) {
            int val = matrix[i][j];

            // Zero matrix
            if(val != 0) isZero = 0;

            // Identity matrix (only square)
            if(rows == cols) {
                if(i == j && val != 1) isIdentity = 0;
                if(i != j && val != 0) isIdentity = 0;
            } else {
                isIdentity = 0;
            }

            // Diagonal matrix
            if(i != j && val != 0) isDiagonal = 0;

            // Scalar matrix (all diagonal values equal to the first one)
            if(i == j && val != matrix[0][0]) isScalar = 0;
            if(i != j && val != 0) isScalar = 0;

            // Upper and Lower Triangular
            if(i > j && val != 0) isUpper = 0;
            if(i < j && val != 0) isLower = 0;

            // Symmetric / Skew-symmetric (only square)
            if(rows == cols) {
                if(matrix[i][j] != matrix[j][i]) isSymmetric = 0;
                if(matrix[i][j] != -matrix[j][i]) isSkewSymmetric = 0;
            } else {
                isSymmetric = 0;
                isSkewSymmetric = 0;
            }

            // Row / Column matrix
            if(rows != 1) isRow = 0;
            if(cols != 1) isColumn = 0;
        }
    }

    // Print results
    if(rows == cols) printf("Square Matrix\n");
    else printf("Rectangular Matrix\n");

    if(isZero) printf("Zero Matrix\n");
    if(isIdentity) printf("Identity Matrix\n");
    if(isDiagonal) printf("Diagonal Matrix\n");
    if(isScalar) printf("Scalar Matrix\n");
    if(isUpper) printf("Upper Triangular Matrix\n");
    if(isLower) printf("Lower Triangular Matrix\n");
    if(isSymmetric) printf("Symmetric Matrix\n");
    if(isSkewSymmetric) printf("Skew-Symmetric Matrix\n");
    if(isRow) printf("Row Matrix\n");
    if(isColumn) printf("Column Matrix\n");

    if(checkEqual == 'y' || checkEqual == 'Y') {
        for(i = 0; i < rows; i++)
            for(j = 0; j < cols; j++)
                if(matrix[i][j] != matrix2[i][j])
                    isEqual = 0;
        if(isEqual) printf("Equal Matrix\n");
        else printf("Not Equal Matrix\n");
    }

    return 0;
}
