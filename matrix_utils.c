// Yalda Eftekhari
// Defne Gülmez
#include "matrix_utils.h"
#include <math.h>
double epsilon = 1e-14;

double random_double()
{
    return ((double)rand() / RAND_MAX) * 2.0 - 1.0;
}

double **allocate_matrix(int rows, int cols)
{
    double **matrix = (double **)malloc(rows * sizeof(double *));
    if (matrix == NULL)
    {
        fprintf(stderr, "Memory allocation failed for rows.\n");
        return NULL;
    }

    for (int i = 0; i < rows; i++)
    {
        matrix[i] = (double *)malloc(cols * sizeof(double));
        if (matrix[i] == NULL)
        {
            fprintf(stderr, "Memory allocation failed for row %d.\n", i);
            for (int j = 0; j < i; j++)
                free(matrix[j]);
            free(matrix);
            return NULL;
        }
    }

    return matrix;
}

double **allocate_square_matrix(int size)
{
    double **matrix = (double **)malloc(size * sizeof(double *));
    for (int i = 0; i < size; i++)
    {
        matrix[i] = (double *)malloc(size * sizeof(double));
    }
    return matrix;
}

void free_matrix(double **matrix, int size)
{
    for (int i = 0; i < size; i++)
    {
        free(matrix[i]);
    }
    free(matrix);
}

void fill_matrix_randomly(double **matrix, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            matrix[i][j] = random_double();
        }
    }
}

void add_matrices(double **matrix_a, double **matrix_b, double **result_matrix, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            result_matrix[i][j] = matrix_a[i][j] + matrix_b[i][j];
        }
    }
}

void subtract_matrices(double **matrix_a, double **matrix_b, double **result_matrix, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            result_matrix[i][j] = matrix_a[i][j] - matrix_b[i][j];
        }
    }
}

void generate_random_matrix(double **matrix, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            matrix[i][j] = random_double(); // Random value between -1 and 1
        }
    }
}

void multiply_matrices(double **matrix_a, double **matrix_b, double ***matrix_c, int rows_a, int cols_a, int cols_b)
{
    double **result_matrix = allocate_matrix(rows_a, cols_b);
    for (int i = 0; i < rows_a; i++)
    {
        for (int j = 0; j < cols_b; j++)
        {
            result_matrix[i][j] = 0.0;
            for (int k = 0; k < cols_a; k++)
            {
                result_matrix[i][j] += matrix_a[i][k] * matrix_b[k][j];
            }
        }
    }
    *matrix_c = result_matrix;
}

void multiply_square_matrices(double **matrix_a, double **matrix_b, double **matrix_c, int size)
{
    // double** result_matrix = allocate_matrix(size, size);
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            matrix_c[i][j] = 0.0;
            for (int k = 0; k < size; k++)
            {
                matrix_c[i][j] += matrix_a[i][k] * matrix_b[k][j];
            }
        }
    }
}

void print_matrix(double **matrix, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%.14f ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool compare_matrices(double **matrix1, double **matrix2, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (fabsl(matrix1[i][j] - matrix2[i][j]) >= epsilon)
            {
                printf("%d %d \n", i, j);
                return false;
            }
        }
    }
    return true;
}

int next_power_of_two(int n)
{
    int power = 1;
    while (power < n)
    {
        power *= 2;
    }
    return power;
}

double **pad_matrix(double **matrix, int rows, int cols, int new_size)
{
    double **padded = allocate_matrix(new_size, new_size);
    for (int i = 0; i < new_size; i++)
    {
        for (int j = 0; j < new_size; j++)
        {
            if (i < rows && j < cols)
            {
                padded[i][j] = matrix[i][j];
            }
            else
            {
                padded[i][j] = 0.0; // Fill the padding with zeros
            }
        }
    }
    return padded;
}

double **unpad_matrix(double **padded, int original_rows, int original_cols)
{
    double **unpadded = allocate_matrix(original_rows, original_cols);
    for (int i = 0; i < original_rows; i++)
    {
        for (int j = 0; j < original_cols; j++)
        {
            unpadded[i][j] = padded[i][j];
        }
    }
    return unpadded;
}

// Copy a submatrix from source to destination
void copy_submatrix(double **src, double **dest, int start_row, int start_col, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            dest[i][j] = src[start_row + i][start_col + j];
        }
    }
}
