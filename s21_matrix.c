#include "s21_matrix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_corect_matrix(matrix_t *A) {
  if (A && A->columns > 0 && A->rows > 0 && A->matrix) return SUCCESS;
  return FAILURE;
}

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int code = OK;
  if (rows > 0 && columns > 0) {
    result->rows = rows;
    result->columns = columns;
    result->matrix = (double **)malloc(rows * sizeof(double *));
    if (result->matrix) {
      for (int i = 0; i < rows; ++i) {
        result->matrix[i] = (double *)calloc(columns, sizeof(double));
        if (!result->matrix[i]) {
          for (int j = 0; j < i; ++j) free(result->matrix[j]);
          free(result->matrix);
          code = ERROR;
          break;
        }
      }
    } else
      code = ERROR;
  } else
    code = ERROR;
  return code;
}

void s21_remove_matrix(matrix_t *A) {
  if (A) {
    for (int i = 0; i < A->rows; ++i) {
      free(A->matrix[i]);
    }
    free(A->matrix);
  }
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int code = SUCCESS;
  if (is_corect_matrix(A) && is_corect_matrix(B) && A->columns == B->columns &&
      A->rows == B->rows) {
    char a_str[32];
    char b_str[32];
    for (int row = 0; row < A->rows; ++row) {
      for (int col = 0; col < A->columns; ++col) {
        sprintf(a_str, "%.6E", A->matrix[row][col]);
        sprintf(b_str, "%.6E", B->matrix[row][col]);
        if (strcmp(a_str, b_str)) return FAILURE;
      }
    }
  } else
    code = FAILURE;
  return code;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!is_corect_matrix(A) || !is_corect_matrix(B)) {
    return INCORRECT_MATRIX;
  }
  int code = OK;
  if (A->columns == B->columns && A->rows && B->rows) {
    if (s21_create_matrix(A->rows, A->columns, result) == OK) {
      for (int row = 0; row < A->rows; ++row) {
        for (int col = 0; col < A->columns; ++col) {
          result->matrix[row][col] = A->matrix[row][col] + B->matrix[row][col];
        }
      }
    } else
      code = ERROR;
  } else
    code = ERROR;
  return code;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!is_corect_matrix(A) || !is_corect_matrix(B)) {
    return INCORRECT_MATRIX;
  }
  int code = OK;
  if (A->columns == B->columns && A->rows && B->rows) {
    if (s21_create_matrix(A->rows, A->columns, result) == OK) {
      for (int row = 0; row < A->rows; ++row) {
        for (int col = 0; col < A->columns; ++col) {
          result->matrix[row][col] = A->matrix[row][col] - B->matrix[row][col];
        }
      }
    } else
      code = ERROR;
  } else
    code = ERROR;
  return code;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  if (!is_corect_matrix(A)) {
    return INCORRECT_MATRIX;
  }
  int code = OK;
  if (s21_create_matrix(A->rows, A->columns, result) == OK) {
    for (int row = 0; row < A->rows; ++row) {
      for (int col = 0; col < A->columns; ++col) {
        result->matrix[row][col] = A->matrix[row][col] * number;
      }
    }
  } else
    code = ERROR;
  return code;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!is_corect_matrix(A) || !is_corect_matrix(B)) {
    return INCORRECT_MATRIX;
  }
  int code = OK;
  if (A->columns == B->rows) {
    if (s21_create_matrix(A->rows, B->columns, result) == OK) {
      for (int row = 0; row < A->rows; ++row) {
        for (int col = 0; col < B->columns; ++col) {
          result->matrix[row][col] = 0.;
          for (int i = 0; i < A->columns; ++i)
            result->matrix[row][col] += A->matrix[row][i] * B->matrix[i][col];
        }
      }
    } else
      code = ERROR;
  } else
    code = ERROR;
  return code;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  if (!is_corect_matrix(A)) {
    return INCORRECT_MATRIX;
  }
  int code = OK;
  if (s21_create_matrix(A->columns, A->rows, result) == OK) {
    for (int row = 0; row < result->rows; ++row) {
      for (int col = 0; col < result->columns; ++col) {
        result->matrix[row][col] = A->matrix[col][row];
      }
    }
  } else
    code = ERROR;
  return code;
}