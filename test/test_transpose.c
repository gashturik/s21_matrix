#include "../s21_matrix.h"
#include "suites.h"

START_TEST(test_transpose) {
  matrix_t A;
  s21_create_matrix(2, 3, &A);
  A.matrix[0][0] = 1, A.matrix[0][1] = 2, A.matrix[0][2] = 3;
  A.matrix[1][0] = 4, A.matrix[1][1] = 5, A.matrix[1][2] = 6;
  matrix_t result;
  int ret_value = s21_transpose(&A, &result);
  ck_assert_double_eq(result.matrix[0][0], 1.);
  ck_assert_double_eq(result.matrix[0][1], 4.);
  ck_assert_double_eq(result.matrix[1][0], 2.);
  ck_assert_double_eq(result.matrix[1][1], 5.);
  ck_assert_double_eq(result.matrix[2][0], 3.);
  ck_assert_double_eq(result.matrix[2][1], 6.);
  ck_assert_uint_eq(ret_value, OK);
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_transpose_null_arg) {
  matrix_t B;
  ck_assert_uint_eq(s21_transpose(NULL, &B), INCORRECT_MATRIX);
}
END_TEST

Suite* transpose_suite(void) {
  Suite* ps = suite_create("transpose");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_transpose);
  tcase_add_test(tc, test_transpose_null_arg);
  suite_add_tcase(ps, tc);
  return ps;
}