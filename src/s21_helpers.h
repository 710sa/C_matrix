#ifndef S21_HELPERS_H
#define S21_HELPERS_H

#include <math.h>
#include <stdlib.h>

#include "s21_matrix.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALC_ERROR 2
#define SUCCESS 1
#define FAILURE 0
#define EPS 1e-6

int is_valid_matrix(const matrix_t *A);
double sum_for_mul(matrix_t *A, matrix_t *B, int i, int j);
int do_zero_diag_matrix(matrix_t *A, double *result);
matrix_t get_new_matrix(int row, int col, matrix_t *A);

#endif