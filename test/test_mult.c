#include "../s21_matrix.h"
#include "suites.h"

START_TEST(test_mult_matrix) {
  matrix_t A;
  matrix_t B;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);
  A.matrix[0][0] = 1, A.matrix[0][1] = -1, A.matrix[0][2] = 1;
  A.matrix[1][0] = 2, A.matrix[1][1] = 3, A.matrix[1][2] = 4;
  B.matrix[0][0] = 1, B.matrix[0][1] = 4;
  B.matrix[1][0] = 2, B.matrix[1][1] = 5;
  B.matrix[2][0] = 3, B.matrix[2][1] = 6;
  matrix_t result;
  int ret_value = s21_mult_matrix(&B, &A, &result);
  ck_assert_double_eq(result.matrix[0][0], 9.);
  ck_assert_double_eq(result.matrix[0][1], 11.);
  ck_assert_double_eq(result.matrix[0][2], 17.);
  ck_assert_double_eq(result.matrix[1][0], 12.);
  ck_assert_double_eq(result.matrix[1][1], 13.);
  ck_assert_double_eq(result.matrix[1][2], 22.);
  ck_assert_double_eq(result.matrix[2][0], 15.);
  ck_assert_double_eq(result.matrix[2][1], 15.);
  ck_assert_double_eq(result.matrix[2][2], 27.);
  ck_assert_uint_eq(ret_value, OK);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_mult_matrix_wrong_size) {
  matrix_t A;
  matrix_t B;
  matrix_t C;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);
  ck_assert_uint_eq(s21_mult_matrix(&A, &B, &C), ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_mult_matrix_null_arg) {
  matrix_t A;
  matrix_t B;
  s21_create_matrix(2, 3, &A);
  ck_assert_uint_eq(s21_mult_matrix(&A, NULL, &B), INCORRECT_MATRIX);
  ck_assert_uint_eq(s21_mult_matrix(NULL, &A, &B), INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

Suite* mult_suite(void) {
  Suite* ps = suite_create("mult");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_mult_matrix);
  tcase_add_test(tc, test_mult_matrix_wrong_size);
  tcase_add_test(tc, test_mult_matrix_null_arg);
  suite_add_tcase(ps, tc);
  return ps;
}