#include "s21_matrix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_corect_matrix(matrix_t *A) {
  if (A && A->columns > 0 && A->rows > 0 && A->matrix) return SUCCESS;
  return FAILURE;
}

int double_cmp(double a, double b) {
  char a_str[24];
  char b_str[24];
  sprintf(a_str, "%.6E", a);
  sprintf(b_str, "%.6E", b);
  return strcmp(a_str, b_str);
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
    for (int row = 0; row < A->rows; ++row) {
      for (int col = 0; col < A->columns; ++col) {
        if (double_cmp(A->matrix[row][col], B->matrix[row][col]))
          return FAILURE;
      }
    }
  } else
    code = FAILURE;
  return code;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!is_corect_matrix(A) || !is_corect_matrix(B)) return INCORRECT_MATRIX;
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
  if (!is_corect_matrix(A) || !is_corect_matrix(B)) return INCORRECT_MATRIX;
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
  if (!is_corect_matrix(A)) return INCORRECT_MATRIX;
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
  if (!is_corect_matrix(A) || !is_corect_matrix(B)) return INCORRECT_MATRIX;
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
  if (!is_corect_matrix(A)) return INCORRECT_MATRIX;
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

int create_submatrix(matrix_t *A, int rowToSkip, int colToSkip,
                     matrix_t *result) {
  if (!is_corect_matrix(A)) return INCORRECT_MATRIX;
  if (A->columns != A->rows || rowToSkip >= A->rows || colToSkip >= A->rows ||
      A->rows < 2)
    return ERROR;
  if (s21_create_matrix(A->rows - 1, A->rows - 1, result) == OK) {
    for (int i = 0, destRow = 0; i < A->rows; ++i) {
      if (i != rowToSkip) {  // skip row
        for (int j = 0, destCol = 0; j < A->rows; ++j) {
          if (j != colToSkip) {  // skip col
            result->matrix[destRow][destCol++] = A->matrix[i][j];
          }
        }
        destRow++;
      }
    }
    return OK;
  } else {
    return ERROR;
  }
}

int s21_determinant(matrix_t *A, double *result) {
  if (!is_corect_matrix(A)) return INCORRECT_MATRIX;
  if (A->columns != A->rows) return ERROR;
  if (A->rows == 1) {
    *result = A->matrix[0][0];
  } else {
    int sign = 1;
    *result = 0;
    for (int i = 0; i < A->columns; ++i) {
      matrix_t sub_A;
      if (create_submatrix(A, 0, i, &sub_A) == OK) {
        double det_sub_A;
        if (s21_determinant(&sub_A, &det_sub_A) == OK) {
          *result += sign * A->matrix[0][i] * det_sub_A;
        } else {
          s21_remove_matrix(&sub_A);
          return ERROR;
        }
        s21_remove_matrix(&sub_A);
      } else
        return ERROR;
      sign *= -1;
    }
  }
  return OK;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (!is_corect_matrix(A)) return INCORRECT_MATRIX;
  if (A->columns != A->rows) return ERROR;
  if (A->rows == 1) {
    s21_create_matrix(1, 1, result);
    result->matrix[0][0] = 1.;
  } else {
    s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; i < A->columns; ++i) {
      for (int j = 0; j < A->rows; ++j) {
        int sign = (i + j) % 2 == 0 ? 1 : -1;
        matrix_t sub_A;
        if (create_submatrix(A, j, i, &sub_A) == OK) {
          double det_sub_A;
          if (s21_determinant(&sub_A, &det_sub_A) == OK) {
            result->matrix[j][i] = sign * det_sub_A;
          } else {
            s21_remove_matrix(&sub_A);
            return ERROR;
          }
          s21_remove_matrix(&sub_A);
        } else
          return ERROR;
      }
    }
  }
  return OK;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (!is_corect_matrix(A)) return INCORRECT_MATRIX;
  if (A->columns != A->rows) return ERROR;
  matrix_t compl_A;
  double det_A;
  int code = ERROR;
  if (s21_determinant(A, &det_A) == OK && double_cmp(det_A, 0.)) {
    if (s21_calc_complements(A, &compl_A) == OK) {
      matrix_t trans_compl_A;
      if (s21_transpose(&compl_A, &trans_compl_A) == OK) {
        if (s21_mult_number(&trans_compl_A, 1. / det_A, result) == OK)
          code = OK;
        s21_remove_matrix(&trans_compl_A);
      }
      s21_remove_matrix(&compl_A);
    }
  }
  return code;
}