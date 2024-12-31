// Yalda Eftekhari
// Defne Gülmez
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#include "matrix_utils.h"

void multiply_matrices(double **A, double **B, double ***C, int rows_A, int cols_A, int cols_B);
void strassen_multiply(double **A, double **B, double ***C, int rows_A, int cols_A, int cols_B);
void (*multiply_function)(double **, double **, double ***, int, int, int);

// Choose the multiplication function based on the macro
#ifdef USE_STRASSEN
#define multiply_function strassen_multiply
#elif defined(USE_NAIVE)
#define multiply_function multiply_matrices
#endif

// Improved version of Strassen's matrix inversion/*
void strassen_invert(double **A, double **A_inv, int n)
{
    if (n == 1)
    {
        if (A[0][0] == 0)
        {
            A_inv[0][0] = 0;
            return;
        }
        A_inv[0][0] = 1 / A[0][0];
        return;
    }

    int new_size = n / 2;

    // Allocate submatrices
    double **A11 = allocate_matrix(new_size, new_size);
    double **A12 = allocate_matrix(new_size, new_size);
    double **A21 = allocate_matrix(new_size, new_size);
    double **A22 = allocate_matrix(new_size, new_size);

    double **E = allocate_matrix(new_size, new_size);
    double **Z = allocate_matrix(new_size, new_size);
    double **T = allocate_matrix(new_size, new_size);
    double **Y = allocate_matrix(new_size, new_size);
    double **X = allocate_matrix(new_size, new_size);
    double **Temp1 = allocate_matrix(new_size, new_size);
    double **Temp2 = allocate_matrix(new_size, new_size);

    // Split A into submatrices
    copy_submatrix(A, A11, 0, 0, new_size);
    copy_submatrix(A, A12, 0, new_size, new_size);
    copy_submatrix(A, A21, new_size, 0, new_size);
    copy_submatrix(A, A22, new_size, new_size, new_size);

    // Step 1: Compute E = A11^-1 recursively
    strassen_invert(A11, E, new_size);

    // Step 2: Compute Z = A22 - A21 * E * A12
    multiply_function(A21, E, &Temp1, new_size, new_size, new_size);     // Temp1 = A21 * E
    multiply_function(Temp1, A12, &Temp2, new_size, new_size, new_size); // Temp2 = (A21 * E) * A12
    subtract_matrices(A22, Temp2, Z, new_size);                          // Z = A22 - (A21 * E * A12)

    // Step 3: Compute T = Z^-1 recursively
    strassen_invert(Z, T, new_size);

    // Step 4: Compute Y = -E * A12 * T
    multiply_function(A12, T, &Temp1, new_size, new_size, new_size); // Temp1 = A12 * T
    multiply_function(E, Temp1, &Y, new_size, new_size, new_size);   // Y = E * (A12 * T)
    for (int i = 0; i < new_size; i++)
    {
        for (int j = 0; j < new_size; j++)
        {
            Y[i][j] = -Y[i][j]; // Y = -Y
        }
    }

    // Step 5: Compute X = E + E * A12 * T * A21 * E
    multiply_function(A12, T, &Temp1, new_size, new_size, new_size);     // Temp1 = A12 * T
    multiply_function(Temp1, A21, &Temp2, new_size, new_size, new_size); // Temp2 = (A12 * T) * A21
    multiply_function(E, Temp2, &Temp1, new_size, new_size, new_size);   // Temp1 = E * ((A12 * T) * A21)
    multiply_function(Temp1, E, &Temp2, new_size, new_size, new_size);   // Temp2 = Temp1 * E

    add_matrices(E, Temp2, X, new_size); // X = E + Temp2

    // Step 6: Compute Z = -T * A21 * E
    multiply_function(T, A21, &Temp1, new_size, new_size, new_size); // Temp1 = T * A21
    multiply_function(Temp1, E, &Z, new_size, new_size, new_size);   // Z = (T * A21) * E
    for (int i = 0; i < new_size; i++)
    {
        for (int j = 0; j < new_size; j++)
        {
            Z[i][j] = -Z[i][j]; // Z = -Z
        }
    }
    // Combine the results into A_inv
    for (int i = 0; i < new_size; i++)
    {
        for (int j = 0; j < new_size; j++)
        {
            A_inv[i][j] = X[i][j];
            A_inv[i][j + new_size] = Y[i][j];
            A_inv[i + new_size][j] = Z[i][j];
            A_inv[i + new_size][j + new_size] = T[i][j];
        }
    }

    // Free allocated memory
    free_matrix(A11, new_size);
    free_matrix(A12, new_size);
    free_matrix(A21, new_size);
    free_matrix(A22, new_size);
    free_matrix(E, new_size);
    free_matrix(Z, new_size);
    free_matrix(T, new_size);
    free_matrix(Y, new_size);
    free_matrix(X, new_size);
    free_matrix(Temp1, new_size);
    free_matrix(Temp2, new_size);
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <choice>\n", argv[0]);
        fprintf(stderr, "Choice: 1 for Naive Multiplication, 2 for Strassen Multiplication\n");
        return 1;
    }

    int choice = atoi(argv[1]); // Convert the argument to an integer
    if (choice == 1)
    {
        multiply_function = multiply_matrices;
        printf("Using Naive Multiplication\n");
    }
    else if (choice == 2)
    {
        multiply_function = strassen_multiply;
        printf("Using Strassen Multiplication\n");
    }
    else
    {
        fprintf(stderr, "Invalid choice: %s\n", argv[1]);
        fprintf(stderr, "Please use 1 for Naive Multiplication or 2 for Strassen Multiplication.\n");
        return 1;
    }
    int size;
    printf("Enter the size of the n*n matrix:");
    scanf("%d", &size);
    int new_size = next_power_of_two(fmax(size, fmax(size, size)));

    // Step 1: Allocate matrices
    double **A = allocate_matrix(size, size);
    fill_matrix_randomly(A, size);

    double **A_inv = allocate_matrix(new_size, new_size);
    double **Identity = allocate_matrix(size, size); // Result for A * A_inv
    // Step 2: Fill matrix A randomly
    // Padding the matrix to the next power of two
    double **padded_A = pad_matrix(A, size, size, new_size);
    clock_t start = clock();
    strassen_invert(padded_A, A_inv, new_size);
    clock_t end = clock();
    // Unpadding the resulting matrix A_inv
    double **unpadded_A_inv = unpad_matrix(A_inv, size, size);

    // Step 5: Print the inverse matrix A_inv
    printf("\nInverse matrix A^-1:\n");
    print_matrix(unpadded_A_inv, size, size);

    // Step 6: Multiply A and A_inv to verify the result
    multiply_function(A, unpadded_A_inv, &Identity, size, size, size);
    // Step 7: Print the resulting matrix (should be close to the identity matrix)
    printf("\n A * A^-1 (should be close to Identity matrix):\n");
    print_matrix(Identity, size, size);
    multiply_function(A, unpadded_A_inv, &Identity, size, size, size);
    double time_passed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Inversion took %.6f seconds.\n ", time_passed);

    // Step 8: Free memory
    free_matrix(A, size);
    free_matrix(A_inv, new_size);
    free_matrix(unpadded_A_inv, size);
    free_matrix(Identity, size);

    return 0;
}