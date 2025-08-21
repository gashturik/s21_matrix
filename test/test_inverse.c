#include "../s21_matrix.h"
#include "suites.h"

START_TEST(test_inverse_matrix) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 2, A.matrix[0][1] = 5, A.matrix[0][2] = 7;
  A.matrix[1][0] = 6, A.matrix[1][1] = 3, A.matrix[1][2] = 4;
  A.matrix[2][0] = 5, A.matrix[2][1] = -2, A.matrix[2][2] = -3;
  matrix_t result;
  ck_assert_uint_eq(s21_inverse_matrix(&A, &result), OK);
  ck_assert_double_eq(result.matrix[0][0], 1.);
  ck_assert_double_eq(result.matrix[0][1], -1.);
  ck_assert_double_eq(result.matrix[0][2], 1.);
  ck_assert_double_eq(result.matrix[1][0], -38.);
  ck_assert_double_eq(result.matrix[1][1], 41.);
  ck_assert_double_eq(result.matrix[1][2], -34.);
  ck_assert_double_eq(result.matrix[2][0], 27.);
  ck_assert_double_eq(result.matrix[2][1], -29.);
  ck_assert_double_eq(result.matrix[2][2], 24.);
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_matrix_wrong_size) {
  matrix_t A;
  matrix_t result;
  s21_create_matrix(2, 3, &A);
  ck_assert_uint_eq(s21_inverse_matrix(&A, &result), ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_size_1) {
  matrix_t A;
  matrix_t result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.;
  ck_assert_uint_eq(s21_inverse_matrix(&A, &result), OK);
  ck_assert_double_eq(result.matrix[0][0], 0.2);
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}

END_TEST

START_TEST(test_inverse_matrix_null_arg) {
  matrix_t result;
  ck_assert_uint_eq(s21_calc_complements(NULL, &result), INCORRECT_MATRIX);
}
END_TEST

Suite* inverse_matrix_suite(void) {
  Suite* ps = suite_create("inverse_matrix");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_inverse_matrix);
  tcase_add_test(tc, test_inverse_matrix_wrong_size);
  tcase_add_test(tc, test_inverse_matrix_size_1);
  tcase_add_test(tc, test_inverse_matrix_null_arg);
  suite_add_tcase(ps, tc);
  return ps;
}