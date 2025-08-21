#include "../s21_matrix.h"
#include "suites.h"

START_TEST(test_determinant) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1, A.matrix[0][1] = 2, A.matrix[0][2] = 3;
  A.matrix[1][0] = 4, A.matrix[1][1] = 5, A.matrix[1][2] = 6;
  A.matrix[2][0] = 7, A.matrix[2][1] = 8, A.matrix[2][2] = 9;
  double result;
  ck_assert_uint_eq(s21_determinant(&A, &result), OK);
  ck_assert_double_eq(result, 0.);
  A.matrix[0][0] = 2, A.matrix[0][1] = 5, A.matrix[0][2] = 7;
  A.matrix[1][0] = 6, A.matrix[1][1] = 3, A.matrix[1][2] = 4;
  A.matrix[2][0] = 5, A.matrix[2][1] = -2, A.matrix[2][2] = -3;
  ck_assert_uint_eq(s21_determinant(&A, &result), OK);
  ck_assert_double_eq(result, -1.);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_wrong_size) {
  matrix_t A;
  double result;
  s21_create_matrix(2, 3, &A);
  ck_assert_uint_eq(s21_determinant(&A, &result), ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_size_1) {
  matrix_t A;
  double result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.;
  ck_assert_uint_eq(s21_determinant(&A, &result), OK);
  ck_assert_double_eq(result, 5.);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_size_2) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1, A.matrix[0][1] = 2;
  A.matrix[1][0] = 4, A.matrix[1][1] = 5;
  double result;
  ck_assert_uint_eq(s21_determinant(&A, &result), OK);
  ck_assert_double_eq(result, -3.);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_null_arg) {
  double result;
  ck_assert_uint_eq(s21_determinant(NULL, &result), INCORRECT_MATRIX);
}
END_TEST

Suite* determinant_suite(void) {
  Suite* ps = suite_create("determinant");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_determinant);
  tcase_add_test(tc, test_determinant_wrong_size);
  tcase_add_test(tc, test_determinant_size_1);
  tcase_add_test(tc, test_determinant_size_2);
  tcase_add_test(tc, test_determinant_null_arg);
  suite_add_tcase(ps, tc);
  return ps;
}