#include "../s21_matrix.h"
#include "suites.h"

START_TEST(test_calc_complements) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1, A.matrix[0][1] = 2, A.matrix[0][2] = 3;
  A.matrix[1][0] = 0, A.matrix[1][1] = 4, A.matrix[1][2] = 2;
  A.matrix[2][0] = 5, A.matrix[2][1] = 2, A.matrix[2][2] = 1;
  matrix_t result;
  ck_assert_uint_eq(s21_calc_complements(&A, &result), OK);
  ck_assert_double_eq(result.matrix[0][0], 0.);
  ck_assert_double_eq(result.matrix[0][1], 10.);
  ck_assert_double_eq(result.matrix[0][2], -20.);
  ck_assert_double_eq(result.matrix[1][0], 4.);
  ck_assert_double_eq(result.matrix[1][1], -14.);
  ck_assert_double_eq(result.matrix[1][2], 8.);
  ck_assert_double_eq(result.matrix[2][0], -8.);
  ck_assert_double_eq(result.matrix[2][1], -2.);
  ck_assert_double_eq(result.matrix[2][2], 4.);
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_calc_complements_wrong_size) {
  matrix_t A;
  matrix_t result;
  s21_create_matrix(2, 3, &A);
  ck_assert_uint_eq(s21_calc_complements(&A, &result), ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_calc_complements_size_1) {
  matrix_t A;
  matrix_t result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.;
  ck_assert_uint_eq(s21_calc_complements(&A, &result), OK);
  ck_assert_double_eq(result.matrix[0][0], 1.);
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}

END_TEST

START_TEST(test_calc_complements_null_arg) {
  matrix_t result;
  ck_assert_uint_eq(s21_calc_complements(NULL, &result), INCORRECT_MATRIX);
}
END_TEST

Suite* calc_complements_suite(void) {
  Suite* ps = suite_create("calc_complements");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_calc_complements);
  tcase_add_test(tc, test_calc_complements_wrong_size);
  tcase_add_test(tc, test_calc_complements_size_1);
  tcase_add_test(tc, test_calc_complements_null_arg);
  suite_add_tcase(ps, tc);
  return ps;
}