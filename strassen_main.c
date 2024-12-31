// Yalda Eftekhari
// Defne Gülmez
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "matrix_utils.h"

void standard_multiply(double **A, double **B, double **C, int n);
void strassen_multiply(double **A, double **B, double ***C, int rows_A, int cols_A, int cols_B);

int main()
{
    srand(time(NULL));
    int rows_A, cols_A; // Original matrix dimensions
    printf("Enter the number of rows for Matrix A: ");
    scanf("%d", &rows_A);
    printf("Enter the number of cols for Matrix A(number of rows for Matrix B): ");
    scanf("%d", &cols_A);
    int cols_B; // Matrix B dimensions
    printf("Enter the number of columns for Matrix B: ");
    scanf("%d", &cols_B);

    // Determine the next power of 2 size
    int new_size = next_power_of_two(fmax(rows_A, fmax(cols_A, cols_B)));
    printf("new size: %d\n\n", new_size);
    double **A = allocate_matrix(rows_A, cols_A);
    double **B = allocate_matrix(cols_A, cols_B);
    generate_random_matrix(A, rows_A, cols_A);
    generate_random_matrix(B, cols_A, cols_B);
    printf("Matrix A:\n");
    print_matrix(A, rows_A, cols_A);
    printf("\nMatrix B:\n");
    print_matrix(B, cols_A, cols_B);

    double **C = NULL;
    // Perform Strassen's algorithm
    clock_t start = clock();
    strassen_multiply(A, B, &C, rows_A, cols_A, cols_B);
    clock_t end = clock();
    double time_passed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nResult Matrix C (unpadded):\n");
    print_matrix(C, rows_A, cols_B);

    double **res = allocate_matrix(rows_A, cols_B);
    multiply_matrices(A, B, &res, rows_A, cols_A, cols_B);
    print_matrix(res, rows_A, cols_B);
    printf("Matrix multiplication took %.6f seconds.\n ", time_passed);
    if (compare_matrices(C, res, rows_A, cols_B))
    {
        printf("\nValidation PASSED: Matrices are equal.\n");
    }
    else
    {
        printf("\nValidation FAILED: Matrices are not equal.\n");
    }

    // Free all matrices
    free_matrix(A, rows_A);
    free_matrix(B, cols_A);
    free_matrix(C, rows_A);

    return 0;
}
