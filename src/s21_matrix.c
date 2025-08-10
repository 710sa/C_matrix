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
        for(int i = 0; i < A->rows; i++){
            for(int j = 0; j < A->columns; j++){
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
        for(int i = 0; i < A->rows; i++){
            for(int j = 0; j < A->columns; j++){
                result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
            }
        }
    }
    else{
        res = CALC_ERROR;
    }
    return res;
}









int main(){
    matrix_t matrix;
    s21_create_matrix(2, 2, &matrix);
    matrix.matrix[0][0] = 1;
    for(int i = 0; i < matrix.rows; i++){
        for(int j = 0; j < matrix.columns; j++){
            printf("%f ", matrix.matrix[i][j]);
        }
        printf("\n");
    }
    return 0;
}