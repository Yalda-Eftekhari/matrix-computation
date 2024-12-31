// Yalda Eftekhari
// Defne Gülmez
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "matrix_utils.h"

// Standard matrix multiplication (used for verification)
void standard_multiply(double **A, double **B, double **C, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = 0.0;
            for (int k = 0; k < n; k++)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// Strassen's algorithm for matrix multiplication (recursive)
void strassen_multiply_recursive(double **A, double **B, double **C, int n)
{
    if (n <= 2)
    {
        // Base case: perform standard multiplication
        standard_multiply(A, B, C, n);
        return;
    }

    int half = n / 2;

    // Allocate submatrices for A and B
    double **A11 = allocate_matrix(half, half);
    double **A12 = allocate_matrix(half, half);
    double **A21 = allocate_matrix(half, half);
    double **A22 = allocate_matrix(half, half);
    double **B11 = allocate_matrix(half, half);
    double **B12 = allocate_matrix(half, half);
    double **B21 = allocate_matrix(half, half);
    double **B22 = allocate_matrix(half, half);

    // Allocate matrices M1 to M7 and temporary matrices
    double **M1 = allocate_matrix(half, half);
    double **M2 = allocate_matrix(half, half);
    double **M3 = allocate_matrix(half, half);
    double **M4 = allocate_matrix(half, half);
    double **M5 = allocate_matrix(half, half);
    double **M6 = allocate_matrix(half, half);
    double **M7 = allocate_matrix(half, half);
    double **temp1 = allocate_matrix(half, half);
    double **temp2 = allocate_matrix(half, half);

    // Split matrices A and B into submatrices
    for (int i = 0; i < half; i++)
    {
        for (int j = 0; j < half; j++)
        {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + half];
            A21[i][j] = A[i + half][j];
            A22[i][j] = A[i + half][j + half];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + half];
            B21[i][j] = B[i + half][j];
            B22[i][j] = B[i + half][j + half];
        }
    }

    // Compute M1 to M7 using Strassen's method
    add_matrices(A11, A22, temp1, half);                 // temp1 = A11 + A22
    add_matrices(B11, B22, temp2, half);                 // temp2 = B11 + B22
    strassen_multiply_recursive(temp1, temp2, M1, half); // M1 = (A11 + A22) * (B11 + B22)

    add_matrices(A21, A22, temp1, half);               // temp1 = A21 + A22
    strassen_multiply_recursive(temp1, B11, M2, half); // M2 = (A21 + A22) * B11

    subtract_matrices(B12, B22, temp2, half);          // temp2 = B12 - B22
    strassen_multiply_recursive(A11, temp2, M3, half); // M3 = A11 * (B12 - B22)

    subtract_matrices(B21, B11, temp2, half);          // temp2 = B21 - B11
    strassen_multiply_recursive(A22, temp2, M4, half); // M4 = A22 * (B21 - B11)

    add_matrices(A11, A12, temp1, half);               // temp1 = A11 + A12
    strassen_multiply_recursive(temp1, B22, M5, half); // M5 = (A11 + A12) * B22

    subtract_matrices(A21, A11, temp1, half);            // temp1 = A21 - A11
    add_matrices(B11, B12, temp2, half);                 // temp2 = B11 + B12
    strassen_multiply_recursive(temp1, temp2, M6, half); // M6 = (A21 - A11) * (B11 + B12)

    subtract_matrices(A12, A22, temp1, half);            // temp1 = A12 - A22
    add_matrices(B21, B22, temp2, half);                 // temp2 = B21 + B22
    strassen_multiply_recursive(temp1, temp2, M7, half); // M7 = (A12 - A22) * (B21 + B22)

    // Combine results into matrix C
    for (int i = 0; i < half; i++)
    {
        for (int j = 0; j < half; j++)
        {
            C[i][j] = M1[i][j] + M4[i][j] - M5[i][j] + M7[i][j];               // C11
            C[i][j + half] = M3[i][j] + M5[i][j];                              // C12
            C[i + half][j] = M2[i][j] + M4[i][j];                              // C21
            C[i + half][j + half] = M1[i][j] - M2[i][j] + M3[i][j] + M6[i][j]; // C22
        }
    }

    // Free allocated submatrices
    free_matrix(A11, half);
    free_matrix(A12, half);
    free_matrix(A21, half);
    free_matrix(A22, half);
    free_matrix(B11, half);
    free_matrix(B12, half);
    free_matrix(B21, half);
    free_matrix(B22, half);
    free_matrix(M1, half);
    free_matrix(M2, half);
    free_matrix(M3, half);
    free_matrix(M4, half);
    free_matrix(M5, half);
    free_matrix(M6, half);
    free_matrix(M7, half);
    free_matrix(temp1, half);
    free_matrix(temp2, half);
}

// Wrapper for Strassen's matrix multiplication with padding
void strassen_multiply(double **A, double **B, double ***C, int rows_A, int cols_A, int cols_B)
{
    int new_size = next_power_of_two(fmax(rows_A, fmax(cols_A, cols_B)));
    double **padded_A = pad_matrix(A, rows_A, cols_A, new_size);
    double **padded_B = pad_matrix(B, cols_A, cols_B, new_size);
    double **padded_C = allocate_matrix(new_size, new_size);

    // Perform Strassen's multiplication
    strassen_multiply_recursive(padded_A, padded_B, padded_C, new_size);
    *C = unpad_matrix(padded_C, rows_A, cols_B);

    // Free padded matrices
    free_matrix(padded_A, new_size);
    free_matrix(padded_B, new_size);
    free_matrix(padded_C, new_size);
}
