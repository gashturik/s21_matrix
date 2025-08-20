#include "../s21_matrix.h"
#include "suites.h"

START_TEST(test_sum_matrix) {
  matrix_t A;
  matrix_t B;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);
  A.matrix[0][0] = 1, A.matrix[0][1] = 2, A.matrix[0][2] = 3;
  A.matrix[1][0] = 4, A.matrix[1][1] = 5, A.matrix[1][2] = 6;
  B.matrix[0][0] = 6, B.matrix[0][1] = 5, B.matrix[0][2] = 4;
  B.matrix[1][0] = 3, B.matrix[1][1] = 2, B.matrix[1][2] = 1;
  matrix_t result;
  int ret_value = s21_sum_matrix(&A, &B, &result);
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 3; ++j) {
      ck_assert_double_eq(result.matrix[i][j], 7.);
    }
  }
  ck_assert_uint_eq(ret_value, OK);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_sum_matrix_diff_size) {
  matrix_t A;
  matrix_t B;
  matrix_t C;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);
  ck_assert_uint_eq(s21_sum_matrix(&A, &B, &C), ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_null_arg) {
  matrix_t A;
  matrix_t B;
  s21_create_matrix(2, 3, &A);
  ck_assert_uint_eq(s21_sum_matrix(&A, NULL, &B), INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

Suite* sum_suite(void) {
  Suite* ps = suite_create("sum");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_sum_matrix);
  tcase_add_test(tc, test_sum_matrix_diff_size);
  tcase_add_test(tc, test_sum_matrix_null_arg);
  suite_add_tcase(ps, tc);
  return ps;
}