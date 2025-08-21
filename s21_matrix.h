#ifndef S21_MATRIX_H
#define S21_MATRIX_H

#define OK 0
#define INCORRECT_MATRIX 1
#define ERROR 2

/**
 * @brief Matrix structure in C language
 */
typedef struct matrix_struct {
  double **matrix;
  int rows;
  int columns;
} matrix_t;

/**
 * @brief creates matrix
 * @param rows number of rows
 * @param columns number of columns
 * @param result pointer to new matrix
 * @return `OK` code (0) or `ERROR` (2)
 * @date 18 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int s21_create_matrix(int rows, int columns, matrix_t *result);

/**
 * @brief removes matrix
 * @param A pointer to matrix
 * @date 18 aug 2025
 * @author Anton Gashturi (bernieer)
 */
void s21_remove_matrix(matrix_t *A);

#define SUCCESS 1
#define FAILURE 0

/**
 * @brief checks if two matrices are equal
 * @param A pointer to first matrix
 * @param B pointer to second matrix
 * @return `SUCCESS` code (1) or `FAILURE` (0)
 * @date 18 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int s21_eq_matrix(matrix_t *A, matrix_t *B);

/**
 * @brief calculate adding of two matrices
 * @param A pointer to first matrix
 * @param B pointer to second matrix
 * @param result pointer to resulting matrix
 * @return `OK` (0), `INCORRECT_MATRIX` (1) or `ERROR` (2) codes
 * @date 18 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

/**
 * @brief calculate subtracting of two matrices
 * @param A pointer to first matrix
 * @param B pointer to second matrix
 * @param result pointer to resulting matrix
 * @return `OK` (0), `INCORRECT_MATRIX` (1) or `ERROR` (2) codes
 * @date 18 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

/**
 * @brief calculate multiplication of matrices by scalar
 * @param A pointer to matrix
 * @param number pointer scalar
 * @param result pointer to resulting matrix
 * @return `OK` (0), `INCORRECT_MATRIX` (1) or `ERROR` (2) codes
 * @date 18 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int s21_mult_number(matrix_t *A, double number, matrix_t *result);

/**
 * @brief calculate multiplication of two matrices
 * @param A pointer to first matrix
 * @param B pointer to second matrix
 * @param result pointer to resulting matrix
 * @return `OK` (0), `INCORRECT_MATRIX` (1) or `ERROR` (2) codes
 * @date 18 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

/**
 * @brief transposing matrix
 * @param A pointer to matrix
 * @param result pointer to resulting matrix
 * @return `OK` (0), `INCORRECT_MATRIX` (1) or `ERROR` (2) codes
 * @date 18 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int s21_transpose(matrix_t *A, matrix_t *result);

/**
 * @brief calculates complement matrix
 * @param A pointer to matrix
 * @param result pointer to resulting matrix
 * @return `OK` (0), `INCORRECT_MATRIX` (1) or `ERROR` (2) codes
 * @date 21 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int s21_calc_complements(matrix_t *A, matrix_t *result);

/**
 * @brief calculates determinant of the matrix
 * @param A pointer to matrix
 * @param result determinant
 * @return `OK` (0), `INCORRECT_MATRIX` (1) or `ERROR` (2) codes
 * @date 21 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int s21_determinant(matrix_t *A, double *result);

/**
 * @brief calculate inverse matrix
 * @param A pointer to matrix
 * @param result pointer to resulting matrix
 * @return `OK` (0), `INCORRECT_MATRIX` (1) or `ERROR` (2) codes
 * @date 21 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int s21_inverse_matrix(matrix_t *A, matrix_t *result);

//----helpers---------

/**
 * @brief checks if matrix is correct
 * @param A pointer to matrix
 * @return `SUCCESS` code (1) or `FAILURE` (0)
 * @date 18 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int is_corect_matrix(matrix_t *A);

/**
 * @brief create submatrix for compliment calculating
 * @param A pointer to matrix
 * @param rowToSkip index of row to skip
 * @param colToSkip index of column to skip
 * @param result pointer to resulting submatrix
 * @return `SUCCESS` code (1) or `FAILURE` (0)
 * @date 18 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int create_submatrix(matrix_t *A, int rowToSkip, int colToSkip,
                     matrix_t *result);

/**
 * @brief compares two double (up to 6 decimal places)
 * @param a first double
 * @param b second double
 * @return int value of strcmp
 * @date 21 aug 2025
 * @author Anton Gashturi (bernieer)
 */
int double_cmp(double a, double b);
#endif  // S21_MATRIX_H