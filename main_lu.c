// Yalda Eftekhari
// Defne Gülmez
#include <stdio.h>
#include <stdlib.h>
#include <time.h> // For time()

#include "matrix_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void lu_decomposition(double **A, double **L, double **U, int size);
void invert_matrix(double **A, double **inverse, int size);
bool verify_lu(double **A, double **L, double **U, int size);
bool varify_mat_inverse(double **A, double **inverse, int size);

int main()
{
    int size; // Matrix size
    printf("Enter the number of rows and columns for Matrix: ");
    scanf("%d", &size);

    // Allocate matrices
    double **A = allocate_matrix(size, size);
    double **L = allocate_matrix(size, size);
    double **U = allocate_matrix(size, size);
    double **inverse = allocate_matrix(size, size);

    // Seed for random number generation
    srand(time(NULL));

    // Initialize random matrix A
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            A[i][j] = random_double();
            L[i][j] = 0.0;
            U[i][j] = 0.0;
        }
    }

    // Test LU decomposition
    printf("Original matrix A:\n");
    print_matrix(A, size, size);

    lu_decomposition(A, L, U, size);
    if (verify_lu(A, L, U, size))
        printf("LU decomposition verification PASSED.\n");
    else
        printf("LU decomposition verification FAILED.\n");

    printf("Lower triangular matrix L:\n");
    print_matrix(L, size, size);

    printf("Upper triangular matrix U:\n");
    print_matrix(U, size, size);

    // Test matrix inversion
    invert_matrix(A, inverse, size);
    if (varify_mat_inverse(A, inverse, size))
        printf("Matrix inversion verification PASSED.\n");
    else
        printf("Matrix inversion verification FAILED.\n");

    printf("Inverse matrix A^-1:\n");
    print_matrix(inverse, size, size);

    // TEST
    /*double **res = allocate_matrix(size, size);
    multiply_matrices(L, U, res, size, size, size);
    print_matrix(res, size, size);
    double **test = allocate_matrix(size, size);

    subtract_matrices(A, res, test, size);
    print_matrix(test, size, size);
    multiply_matrices(A, inverse,res, size, size, size);
    print_matrix(res, size, size);*/

    // Free allocated memory
    free_matrix(A, size);
    free_matrix(L, size);
    free_matrix(U, size);
    free_matrix(inverse, size);

    return 0;
}
