#include "s21_matrix.h"

#include <stdio.h>
#include <stdlib.h>

#define OK 0
#define INCORRECT_MATRIX 1
#define CALC_ERROR 2
#define SUCCESS 1
#define FAILURE 0

#include <math.h>
#define EPS 1e-6

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (rows <= 0 || columns <= 0 || result == NULL) {
    return INCORRECT_MATRIX;
  }

  result->rows = rows;
  result->columns = columns;

  result->matrix = calloc(rows, sizeof(double *));
  if (!result->matrix) {
    return INCORRECT_MATRIX;
  }

  for (int i = 0; i < rows; i++) {
    result->matrix[i] = calloc(columns, sizeof(double));
    if (!result->matrix[i]) {
      for (int j = 0; j < i; j++) {
        free(result->matrix[j]);
      }
      free(result->matrix);
      return INCORRECT_MATRIX;
    }
  }

  return OK;
}

void s21_remove_matrix(matrix_t *A) {
  if (A && A->matrix) {
    for (int i = 0; i < A->rows; i++) {
      free(A->matrix[i]);
    }
    free(A->matrix);
    A->columns = 0;
    A->rows = 0;
    A->matrix = NULL;
  }
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int result = SUCCESS;
  if (A == NULL || B == NULL || A->matrix == NULL || B->matrix == NULL) {
    result = FAILURE;
  } else if (A->columns == B->columns && A->rows == B->rows &&
             result == SUCCESS) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPS) {
          result = FAILURE;
        }
      }
    }
  } else {
    result = FAILURE;
  }
  return result;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int res = OK;
  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL) {
    res = INCORRECT_MATRIX;
  } else if (A->columns == B->columns && A->rows == B->rows && res == OK) {
    s21_create_matrix(A->rows, A->columns, result);  //
    for (int i = 0; i < result->rows; i++) {
      for (int j = 0; j < result->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
      }
    }
  } else {
    res = CALC_ERROR;
  }
  return res;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int res = OK;
  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL) {
    res = INCORRECT_MATRIX;
  } else if (A->columns == B->columns && A->rows == B->rows && res == OK) {
    s21_create_matrix(A->rows, A->columns, result);  //
    for (int i = 0; i < result->rows; i++) {
      for (int j = 0; j < result->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
      }
    }
  } else {
    res = CALC_ERROR;
  }
  return res;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  int res = OK;
  if (A == NULL || result == NULL || A->matrix == NULL) {
    res = INCORRECT_MATRIX;
  } else {
    s21_create_matrix(A->rows, A->columns, result);  //
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] * number;
      }
    }
  }
  return res;
}

int sum_for_mul(matrix_t *A, matrix_t *B, int i, int j) {
  int sum = 0;
  for (int k = 0; k < B->rows; k++) {
    sum += A->matrix[i][k] * B->matrix[k][j];
  }
  return sum;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int res = OK;
  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL) {
    res = INCORRECT_MATRIX;
  } else if (A->columns == B->rows && res == OK) {
    s21_create_matrix(A->rows, B->columns, result);
    for (int i = 0; i < result->rows; i++) {
      for (int j = 0; j < result->columns; j++) {
        result->matrix[i][j] = sum_for_mul(A, B, i, j);
      }
    }
  } else {
    res = CALC_ERROR;
  }
  return res;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  int res = OK;
  if (A == NULL || result == NULL || A->matrix == NULL) {
    res = INCORRECT_MATRIX;
  } else {
    s21_create_matrix(A->columns, A->rows, result);  //
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[j][i] = A->matrix[i][j];
      }
    }
  }
  return res;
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

int s21_determinant(matrix_t *A, double *result) {
  int ret_res = OK;
  *result = 1;
  if (A == NULL || A->matrix == NULL) {
    ret_res = INCORRECT_MATRIX;
  } else if (ret_res == OK) {
    if (A->rows == 1 && A->columns == 1) {
      *result = A->matrix[0][0];
    } else if (A->rows == A->columns) {
      matrix_t tmp;
      s21_create_matrix(A->rows, A->columns, &tmp);
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          tmp.matrix[i][j] = A->matrix[i][j];
        }
      }
      int isnzero = do_zero_diag_matrix(&tmp, result);
      for (int i = 0; i < tmp.rows && isnzero != 0; i++) {
        *result *= tmp.matrix[i][i];
      }
      s21_remove_matrix(&tmp);
    } else {
      ret_res = CALC_ERROR;
    }
  }
  return ret_res;
}

matrix_t get_new_matrix(int row, int col, matrix_t *A) {
  matrix_t new_matrix;
  s21_create_matrix(A->rows - 1, A->columns - 1, &new_matrix);
  int new_i = 0;
  for (int i = 0; i < A->rows; i++) {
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

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int ret_res = OK;
  double determinant = 0;
  if (A == NULL || result == NULL || A->matrix == NULL) {
    ret_res = INCORRECT_MATRIX;
  } else if (ret_res == OK) {
    s21_create_matrix(A->rows, A->columns, result);  //
    if (A->rows == 1 && A->columns == 1) {
      result->columns = 1;
      result->rows = 1;
      result->matrix[0][0] = 1;
    } else if (A->rows == A->columns) {
      for (int i = 0; i < result->rows; i++) {
        for (int j = 0; j < result->columns; j++) {
          int sign = -1;
          if ((i + j) % 2 == 0) {
            sign = 1;
          }
          matrix_t matrix_tmp = get_new_matrix(i, j, A);
          s21_determinant(&matrix_tmp, &determinant);
          result->matrix[i][j] = sign * determinant;
          s21_remove_matrix(&matrix_tmp);
        }
      }
    } else {
      ret_res = CALC_ERROR;
    }
  }
  return ret_res;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int ret_res = OK;
  double determinant = 0;
  if (A == NULL || result == NULL || A->matrix == NULL) {
    ret_res = INCORRECT_MATRIX;
  }
  if (ret_res == OK) {
    int error = s21_determinant(A, &determinant);
    if (error == 0 && determinant != 0) {
      matrix_t matrix_calc, transpose;
      s21_calc_complements(A, &matrix_calc);
      s21_transpose(&matrix_calc, &transpose);
      s21_mult_number(&transpose, (double)1 / determinant, result);
      s21_remove_matrix(&matrix_calc);
      s21_remove_matrix(&transpose);
    } else {
      ret_res = CALC_ERROR;
    }
  }
  return ret_res;
}

void printf_matrix(matrix_t matrix) {
  for (int i = 0; i < matrix.rows; i++) {
    for (int j = 0; j < matrix.columns; j++) {
      printf("%f ", matrix.matrix[i][j]);
    }
    printf("\n");
  }
}

// int main(){
//     matrix_t matrix2, matrix3;
//     int res = 0;
//     s21_create_matrix(3, 3, &matrix2);
//     s21_create_matrix(3, 3, &matrix3);

//     matrix2.matrix[0][0] = 1;
//     matrix2.matrix[0][1] = 2;
//     matrix2.matrix[0][2] = 3;

//     matrix2.matrix[1][0] = 0;
//     matrix2.matrix[1][1] = 4;
//     matrix2.matrix[1][2] = 2;

//     matrix2.matrix[2][0] = 5;
//     matrix2.matrix[2][1] = 2;
//     matrix2.matrix[2][2] = 1;

//     printf_matrix(matrix2);
//     printf("\n");
//     res = s21_calc_complements(&matrix2, &matrix3);
//     printf_matrix(matrix3);
//     printf("\n");
//     printf("%d", res);
//     return 0;
// }