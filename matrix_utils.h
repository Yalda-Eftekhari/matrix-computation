// Yalda Eftekhari
// Defne Gülmez
#ifndef MATRIX_UTILS_H
#define MATRIX_UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Generates a random double value between -1 and 1.
double random_double();

// Allocates memory for a matrix with the specified number of rows and columns.
double **allocate_matrix(int rows, int cols);

// Allocates memory for an n x n square matrix.
double **allocate_square_matrix(int size);

// Frees the memory allocated for a matrix.
void free_matrix(double **matrix, int size);

// Fills a square matrix with random values between -1 and 1.
void fill_matrix_randomly(double **matrix, int size);

// Adds two matrices and stores the result in a third matrix.
void add_matrices(double **matrix_a, double **matrix_b, double **result_matrix, int size);

// Subtracts one matrix from another and stores the result in a third matrix.
void subtract_matrices(double **matrix_a, double **matrix_b, double **result_matrix, int size);

// Fills a matrix with random values between -1 and 1.
void generate_random_matrix(double **matrix, int rows, int cols);

// Multiplies two matrices and stores the result in a third matrix.
void multiply_matrices(double **matrix_a, double **matrix_b, double ***matrix_c, int rows_a, int cols_a, int cols_b);

void multiply_square_matrices(double **matrix_a, double **matrix_b, double **result_matrix, int size);

// Prints the contents of a matrix to the console.
void print_matrix(double **matrix, int rows, int cols);

bool compare_matrices(double **matrix1, double **matrix2, int rows, int cols);

// Function to calculate the next power of 2 greater than or equal to a given number
int next_power_of_two(int n);

// Function to pad a matrix to a new size with zeros
double **pad_matrix(double **matrix, int rows, int cols, int new_size);

// Function to unpad a padded matrix to its original size
double **unpad_matrix(double **padded, int original_rows, int original_cols);

// Function to allocate a matrix of given dimensions (to be defined elsewhere)
void copy_submatrix(double **src, double **dest, int start_row, int start_col, int n);

#endif // MATRIX_UTILS_H
