// Yalda Eftekhari
// Defne Gülmez
#include "matrix_utils.h"
#include <time.h>

int main()
{
    srand((unsigned int)time(NULL)); // Seed the random number generator

    int rowsA, colsA, rowsB, colsB;

    // Take matrix dimensions as input from the user
    printf("Enter the number of rows for Matrix A: ");
    scanf("%d", &rowsA);
    printf("Enter the number of columns for Matrix A (and rows for Matrix B): ");
    scanf("%d", &colsA);
    rowsB = colsA; // Rows of Matrix B must match the columns of Matrix A
    printf("Enter the number of columns for Matrix B: ");
    scanf("%d", &colsB);

    // Allocate memory for matrices A, B, and C
    double **A = allocate_matrix(rowsA, colsA);
    double **B = allocate_matrix(rowsB, colsB);
    double **C = NULL;
    if (A == NULL || B == NULL)
    {
        return EXIT_FAILURE; // Exit if memory allocation fails
    }

    // Generate random values for matrices A and B
    generate_random_matrix(A, rowsA, colsA);
    generate_random_matrix(B, rowsB, colsB);

    // Print matrices A and B after generation
    printf("Matrix A (%dx%d):\n", rowsA, colsA);
    print_matrix(A, rowsA, colsA);
    printf("\nMatrix B (%dx%d):\n", rowsB, colsB);
    print_matrix(B, rowsB, colsB);

    // Measure time and perform matrix multiplication
    clock_t start = clock();
    multiply_matrices(A, B, &C, rowsA, colsA, colsB);
    clock_t end = clock();

    // Print the resulting matrix C
    printf("\nMatrix C (%dx%d):\n", rowsA, colsB);
    print_matrix(C, rowsA, colsB);

    // Calculate and display the time taken for multiplication
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nTime taken for matrix multiplication: %.6f seconds\n", time_spent);

    // Free allocated memory for matrices A, B, and C
    free_matrix(A, rowsA);
    free_matrix(B, rowsB);
    free_matrix(C, rowsA);

    return 0;
}
