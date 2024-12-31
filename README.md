This project implements a variety of matrix operations and algorithms, including:

- Naive Matrix Multiplication
- LU Decomposition and inverse
- Strassen Matrix Multiplication
- Matrix Inverses (Naive and Strassen)

## Build & Run Instructions

The provided Makefile automates the build process, allowing you to easily compile and run different targets.

### Available Targets:

- To run the naive matrix multiplication:
  ```bash
  make run_naive
  ```
- To run the LU decomposition and inverse using LU decomposition:
  ```bash
  make run_lu
  ```
- To run the strassen matrix multiplication:
  ```bash
  make run_strassen
  ```
- To run the matrix inversion using naive matrix multiplication:
  ```bash
  make run_inverse_naive
  ```
- To run the matrix inversion using naive matrix multiplication:
  ```bash
  make run_inverse_strassen
  ```
- To remove all compiled files:
  ```bash
  make clean
  ```
