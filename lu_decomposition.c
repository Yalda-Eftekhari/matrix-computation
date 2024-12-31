//Yalda Eftekhari
//Defne Gülmez
// lu_decomposition.c
#include "matrix_utils.h"
#include <time.h>
#include <math.h>

void lu_decomposition(double **A, double **L, double **U, int size)
{
    clock_t start = clock();
    for (int i = 0; i < size; i++)
    {
        for (int k = i; k < size; k++)
        {
            U[i][k] = A[i][k];
            for (int j = 0; j < i; j++)
            {
                U[i][k] -= L[i][j] * U[j][k];
            }
        }
        for (int k = i; k < size; k++)
        {
            if (i == k)
            {
                L[i][i] = 1.0;
            }
            else
            {
                L[k][i] = A[k][i];
                for (int j = 0; j < i; j++)
                {
                    L[k][i] -= L[k][j] * U[j][i];
                }
                L[k][i] /= U[i][i];
            }
        }
    }
    clock_t end = clock();
    double time_passed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("LU decomposition took %.6f seconds.\n ", time_passed);
}

bool verify_lu(double **A, double **L, double **U, int size)
{
    double **LU = NULL;
    multiply_matrices(L, U, &LU, size, size, size);
    bool is_correct = compare_matrices(A, LU, size, size);
    free_matrix(LU, size);

    return is_correct;
}
