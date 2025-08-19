#include "s21_helpers.h"

int is_valid_matrix(const matrix_t *A) {
  return (A != NULL && A->matrix != NULL && A->columns > 0 && A->rows > 0);
}

double sum_for_mul(matrix_t *A, matrix_t *B, int i, int j) {
  double sum = 0;
  for (int k = 0; k < B->rows; k++) {
    sum += A->matrix[i][k] * B->matrix[k][j];
  }
  return sum;
}

int do_zero_diag_matrix(matrix_t *A, double *result) {
  int isnzero = 1;
  for (int i = 0; i < A->rows - 1 && isnzero != 0; i++) {
    if (A->matrix[i][i] == 0) {
      int index = 0;
      isnzero = 0;
      for (int j = i; j < A->rows; j++) {
        if (A->matrix[j][i] != 0) {
          index = j;
          isnzero = 1;
          break;
        }
      }
      if (isnzero == 0) {
        *result = 0;
        continue;
      } else {
        *result *= -1;
        double *tmp = A->matrix[i];
        A->matrix[i] = A->matrix[index];
        A->matrix[index] = tmp;
      }
    }
    for (int j = i + 1; j < A->rows; j++) {
      double number = A->matrix[j][i] / A->matrix[i][i];
      for (int k = i; k < A->rows; k++) {
        A->matrix[j][k] = A->matrix[j][k] - A->matrix[i][k] * number;
      }
    }
  }
  return isnzero;
}

matrix_t get_new_matrix(int row, int col, matrix_t *A) {
  matrix_t new_matrix;
  int res = s21_create_matrix(A->rows - 1, A->columns - 1, &new_matrix);
  int new_i = 0;
  for (int i = 0; i < A->rows && res == OK; i++) {
    if (i == row) {
      continue;
    }
    int new_j = 0;
    for (int j = 0; j < A->columns; j++) {
      if (j == col) {
        continue;
      }
      new_matrix.matrix[new_i][new_j] = A->matrix[i][j];
      new_j++;
    }
    new_i++;
  }
  return new_matrix;
}