//Yalda Eftekhari
//Defne Gülmez

// matrix_inverse.c
#include "matrix_utils.h"
#include <time.h>
#include <math.h>

void forward_substitution(double **L, double *b, double *y, int size)
{
    for (int i = 0; i < size; i++)
    {
        y[i] = b[i];
        for (int j = 0; j < i; j++)
        {
            y[i] -= L[i][j] * y[j];
        }
    }
}

void backward_substitution(double **U, double *y, double *x, int size)
{
    for (int i = size - 1; i >= 0; i--)
    {
        x[i] = y[i];
        for (int j = i + 1; j < size; j++)
        {
            x[i] -= U[i][j] * x[j];
        }
        x[i] /= U[i][i];
    }
}

void invert_matrix(double **A, double **inverse, int size)
{
    clock_t start = clock();

    double **L = allocate_matrix(size, size);
    double **U = allocate_matrix(size, size);
    extern void lu_decomposition(double **A, double **L, double **U, int size);
    lu_decomposition(A, L, U, size);

    double *b = (double *)malloc(size * sizeof(double));
    double *y = (double *)malloc(size * sizeof(double));
    double *x = (double *)malloc(size * sizeof(double));

    for (int col = 0; col < size; col++)
    {
        for (int i = 0; i < size; i++)
        {
            b[i] = (i == col) ? 1.0 : 0.0;
        }
        forward_substitution(L, b, y, size);
        backward_substitution(U, y, x, size);
        for (int i = 0; i < size; i++)
        {
            inverse[i][col] = x[i];
        }
    }

    free_matrix(L, size);
    free_matrix(U, size);
    free(b);
    free(y);
    free(x);
    clock_t end = clock();

    double time_passed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Matrix inversion took %.6f seconds.\n", time_passed);
}

bool varify_mat_inverse(double **A, double **inverse, int size)
{
    double **id = NULL;
    multiply_matrices(A, inverse, &id, size, size, size);

    double **real_id = allocate_matrix(size, size);
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            real_id[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }

    bool is_correct = compare_matrices(id, real_id, size, size);
    free_matrix(id, size);
    free_matrix(real_id, size);
    return is_correct;
}
