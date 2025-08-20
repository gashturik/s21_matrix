#include "../s21_matrix.h"
#include "suites.h"

START_TEST(test_mult_number_matrix) {
  matrix_t A;
  double b = 3.;
  s21_create_matrix(2, 3, &A);
  A.matrix[0][0] = 2, A.matrix[0][1] = 2, A.matrix[0][2] = 2;
  A.matrix[1][0] = 2, A.matrix[1][1] = 2, A.matrix[1][2] = 2;
  matrix_t result;
  int ret_value = s21_mult_number(&A, b, &result);
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 3; ++j) {
      ck_assert_double_eq(result.matrix[i][j], 6.);
    }
  }
  ck_assert_uint_eq(ret_value, OK);
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_mult_number_matrix_null_arg) {
  matrix_t A;
  double b = 3.;
  ck_assert_uint_eq(s21_mult_number(NULL, b, &A), INCORRECT_MATRIX);
}
END_TEST

Suite* mult_number_suite(void) {
  Suite* ps = suite_create("mult_number");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_mult_number_matrix);
  tcase_add_test(tc, test_mult_number_matrix_null_arg);
  suite_add_tcase(ps, tc);
  return ps;
}