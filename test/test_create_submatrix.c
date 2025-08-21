#include "../s21_matrix.h"
#include "suites.h"

START_TEST(test_create_submatrix) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1, A.matrix[0][1] = 2, A.matrix[0][2] = 3;
  A.matrix[1][0] = 4, A.matrix[1][1] = 5, A.matrix[1][2] = 6;
  A.matrix[2][0] = 7, A.matrix[2][1] = 8, A.matrix[2][2] = 9;
  matrix_t result;
  int ret_value = create_submatrix(&A, 0, 0, &result);
  ck_assert_double_eq(result.matrix[0][0], 5.);
  ck_assert_double_eq(result.matrix[0][1], 6.);
  ck_assert_double_eq(result.matrix[1][0], 8.);
  ck_assert_double_eq(result.matrix[1][1], 9.);
  ck_assert_uint_eq(ret_value, OK);
  s21_remove_matrix(&result);
  ret_value = create_submatrix(&A, 2, 1, &result);
  ck_assert_double_eq(result.matrix[0][0], 1.);
  ck_assert_double_eq(result.matrix[0][1], 3.);
  ck_assert_double_eq(result.matrix[1][0], 4.);
  ck_assert_double_eq(result.matrix[1][1], 6.);
  ck_assert_uint_eq(ret_value, OK);
  s21_remove_matrix(&result);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_create_submatrix_wrong_size) {
  matrix_t A;
  matrix_t result;
  s21_create_matrix(2, 3, &A);
  ck_assert_uint_eq(create_submatrix(&A, 1, 2, &result), ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_create_submatrix_size_1) {
  matrix_t A;
  matrix_t result;
  s21_create_matrix(1, 1, &A);
  ck_assert_uint_eq(create_submatrix(&A, 0, 0, &result), ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_create_submatrix_wrong_row_to_skip) {
  matrix_t A;
  matrix_t result;
  s21_create_matrix(3, 3, &A);
  ck_assert_uint_eq(create_submatrix(&A, 3, 0, &result), ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_create_submatrix_wrong_column_to_skip) {
  matrix_t A;
  matrix_t result;
  s21_create_matrix(3, 3, &A);
  ck_assert_uint_eq(create_submatrix(&A, 1, 3, &result), ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_create_submatrix_matrix_null_arg) {
  matrix_t result;
  ck_assert_uint_eq(create_submatrix(NULL, 1, 3, &result), INCORRECT_MATRIX);
}
END_TEST

Suite* create_submatrix_suite(void) {
  Suite* ps = suite_create("create_submatrix");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_create_submatrix);
  tcase_add_test(tc, test_create_submatrix_wrong_size);
  tcase_add_test(tc, test_create_submatrix_size_1);
  tcase_add_test(tc, test_create_submatrix_wrong_row_to_skip);
  tcase_add_test(tc, test_create_submatrix_wrong_column_to_skip);
  tcase_add_test(tc, test_create_submatrix_matrix_null_arg);
  suite_add_tcase(ps, tc);
  return ps;
}