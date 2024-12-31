#Yalda Eftekhari
#Defne Gülmez
# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -g3

# Directories
SRC_DIR = .
OUT_DIR = output

# Source files and headers for Naive Matrix Multiplication
NAIVE_SRC = $(SRC_DIR)/naive_matrix_multiplication.c $(SRC_DIR)/matrix_utils.c
NAIVE_HEADERS = $(SRC_DIR)/matrix_utils.h
NAIVE_TARGET = $(OUT_DIR)/naive_matrix_multiplication

# Source files and headers for LU Decomposition
LU_SRC = $(SRC_DIR)/main_lu.c $(SRC_DIR)/matrix_utils.c $(SRC_DIR)/lu_decomposition.c $(SRC_DIR)/matrix_lu_inverse.c
LU_HEADERS = $(SRC_DIR)/matrix_utils.h $(SRC_DIR)/lu_decomposition.c $(SRC_DIR)/matrix_lu_inverse.c
LU_TARGET = $(OUT_DIR)/lu_decomposition

# Source files and headers for Strassen Matrix Multiplication
STRASSEN_SRC = $(SRC_DIR)/strassen_main.c $(SRC_DIR)/matrix_utils.c $(SRC_DIR)/strassen_matrix_multiplication.c
STRASSEN_HEADERS = $(SRC_DIR)/matrix_utils.h
STRASSEN_TARGET = $(OUT_DIR)/strassen_matrix_multiplication

INVERSE_STRASSEN_SRC = $(SRC_DIR)/inverse.c $(SRC_DIR)/matrix_utils.c  $(SRC_DIR)/strassen_matrix_multiplication.c
INVERSE_STRASSEN_HEADERS = $(SRC_DIR)/matrix_utils.h
INVERSE_STRASSEN_TARGET = $(OUT_DIR)/inverse_strassen

INVERSE_NAIVE_SRC = $(SRC_DIR)/inverse.c $(SRC_DIR)/matrix_utils.c  $(SRC_DIR)/strassen_matrix_multiplication.c
INVERSE_NAIVE_HEADERS = $(SRC_DIR)/matrix_utils.h
INVERSE_NAIVE_TARGET = $(OUT_DIR)/inverse_naive

# Default target
all: $(NAIVE_TARGET) $(LU_TARGET) $(STRASSEN_TARGET) $(INVERSE_STRASSEN_TARGET) $(INVERSE_NAIVE_TARGET) $(naive_matrix_multiplication)

# Build Naive Matrix Multiplication target
$(NAIVE_TARGET): $(NAIVE_SRC) $(NAIVE_HEADERS)
	mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) $(NAIVE_SRC) -o $(NAIVE_TARGET)

# Build LU Decomposition target
$(LU_TARGET): $(LU_SRC) $(LU_HEADERS)
	mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) $(LU_SRC) -o $(LU_TARGET)

# Build Strassen Matrix Multiplication target
$(STRASSEN_TARGET): $(STRASSEN_SRC) $(STRASSEN_HEADERS)
	mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) $(STRASSEN_SRC) -lm -o $(STRASSEN_TARGET)

$(INVERSE_NAIVE_TARGET): $(INVERSE_NAIVE_SRC) $(INVERSE_NAIVE_HEADERS)
	mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) $(INVERSE_NAIVE_SRC) -lm -o $(INVERSE_NAIVE_TARGET)

$(INVERSE_STRASSEN_TARGET): $(INVERSE_STRASSEN_SRC) $(INVERSE_STRASSEN_HEADERS)
	mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) $(INVERSE_STRASSEN_SRC) -lm -o $(INVERSE_STRASSEN_TARGET)

# Build inverse using Strassen
inverse_strassen: $(INVERSE_STRASSEN_SRC) $(INVERSE_STRASSEN_HEADERS)
	mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) $(INVERSE_STRASSEN_SRC) -DUSE_STRASSEN -lm -o $(INVERSE_STRASSEN_TARGET)

# Build inverse using Naive
inverse_naive: $(INVERSE_NAIVE_SRC) $(INVERSE_NAIVE_HEADERS)
	mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) $(INVERSE_NAIVE_SRC) -DUSE_NAIVE -lm -o $(INVERSE_NAIVE_TARGET)

# Run Naive Matrix Multiplication
run_naive: $(NAIVE_TARGET)
	./$(NAIVE_TARGET)

# Run LU Decomposition
run_lu: $(LU_TARGET)
	./$(LU_TARGET)

# Run Strassen Matrix Multiplication
run_strassen: $(STRASSEN_TARGET)
	./$(STRASSEN_TARGET)


# Run Inverse (Naive) with fixed argument
run_inverse_naive: $(INVERSE_NAIVE_TARGET)
	./$(INVERSE_NAIVE_TARGET) 1


# Run Inverse (Strassen) with fixed argument
run_inverse_strassen: $(INVERSE_STRASSEN_TARGET)
	./$(INVERSE_STRASSEN_TARGET) 2

# Clean up build artifacts
clean:
	rm -rf $(OUT_DIR)

# Rebuild everything from scratch
rebuild: clean all
