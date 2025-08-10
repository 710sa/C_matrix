#include "s21_matrix.h"
#include <stdlib.h>
#include <stdio.h>

#define OK 0
#define INCORRECT_MATRIX 1
#define CALC_ERROR 2
#define SUCCESS 1
#define FAILURE 0

int s21_create_matrix(int rows, int columns, matrix_t *result){
    if (rows <= 0 || columns <= 0 || result == NULL){
        return INCORRECT_MATRIX;
    }

    result->rows = rows;
    result->columns = columns;
    
    result->matrix = calloc(rows, sizeof(double*));
    if (!result->matrix){
        return INCORRECT_MATRIX;
    }

    for(int i = 0; i < rows; i++){
        result->matrix[i] = calloc(columns, sizeof(double));
        if(!result->matrix[i]){
            for(int j = 0; j < i; j++){
                free(result->matrix[j]);
            }
            free(result->matrix);
            return INCORRECT_MATRIX;
        }
    }

    return OK;
}

void s21_remove_matrix(matrix_t *A){
    if(A){
        for(int i = 0; i < A->rows; i++){
            free(A->matrix[i]);
        }
        free(A->matrix);
        A->columns = 0;
        A->rows = 0;
        A->matrix = NULL;
    }
}

int s21_eq_matrix(matrix_t *A, matrix_t *B){
    int result = SUCCESS;
    if(A->columns == B->columns && A->rows == B->rows){
        for(int i = 0; i < A->rows; i++){
            for(int j = 0; j < A->columns; j++){
                if(A->matrix[i][j] != B->matrix[i][j]){
                    result = FAILURE;
                }
            }
        }
    }
    else{
        result = FAILURE;
    }
    return result;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result){
    int res = OK;
    if(A->columns == B->columns && A->rows == B->rows){
        s21_create_matrix(A->rows, A->columns, result);
        for(int i = 0; i < result->rows; i++){
            for(int j = 0; j < result->columns; j++){
                result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
            }
        }
    }
    else{
        res = CALC_ERROR;
    }
    return res;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result){
    int res = OK;
    if(A->columns == B->columns && A->rows == B->rows){
        s21_create_matrix(A->rows, A->columns, result);
        for(int i = 0; i < result->rows; i++){
            for(int j = 0; j < result->columns; j++){
                result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
            }
        }
    }
    else{
        res = CALC_ERROR;
    }
    return res;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result){
    int res = OK;
    s21_create_matrix(A->rows, A->columns, result);
    for(int i = 0; i < A->rows; i++){
        for(int j = 0; j < A->columns; j++){
            result->matrix[i][j] = A->matrix[i][j] * number;
        }
    }
    return res;
}

int sum_for_mul(matrix_t *A, matrix_t *B, int i, int j){
    int sum = 0;
    for(int k = 0; k < B->rows; k++){//подумать
        sum += A->matrix[i][k] * B->matrix[k][j];
    }
    return sum;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result){
    int res = OK;
    if(A->columns == B->rows && A->rows == B->columns){
        s21_create_matrix(B->columns, A->rows, result);//подумать
        for(int i = 0; i < result->rows; i++){
            for(int j = 0; j < result->columns; j++){
                result->matrix[i][j] = sum_for_mul(A, B, i, j);
            }
        }
    }
    else{
        res = CALC_ERROR;
    }
    return res;
}

int s21_transpose(matrix_t *A, matrix_t *result){
    int res = OK;
    s21_create_matrix(A->columns, A->rows, result);
    for(int i = 0; i < A->rows; i++){
        for(int j = 0; j < A->columns; j++){
            result->matrix[j][i] = A->matrix[i][j];
        }
    }
    return res;
}



void printf_matrix(matrix_t matrix){
    for(int i = 0; i < matrix.rows; i++){
        for(int j = 0; j < matrix.columns; j++){
            printf("%f ", matrix.matrix[i][j]);
        }
        printf("\n");
    }
}

int main(){
    matrix_t matrix1, matrix2, res;
    s21_create_matrix(3, 2, &matrix1);
    s21_create_matrix(2, 3, &matrix2);
    matrix1.matrix[0][0] = 1;
    matrix1.matrix[0][1] = 4;

    matrix1.matrix[1][0] = 2;
    matrix1.matrix[1][1] = 5;

    matrix1.matrix[2][0] = 3;
    matrix1.matrix[2][1] = 6;


    matrix2.matrix[0][0] = 1;
    matrix2.matrix[0][1] = -1;
    matrix2.matrix[0][2] = 1;

    matrix2.matrix[1][0] = 2;
    matrix2.matrix[1][1] = 3;
    matrix2.matrix[1][2] = 4;

    printf_matrix(matrix1);
    printf("\n");
    printf_matrix(matrix2);
    printf("\n");
    s21_transpose(&matrix1, &res);
    printf_matrix(res);
    return 0;
}