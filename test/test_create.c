#include "../s21_matrix.h"
#include "./suites.h"

START_TEST(test_create_matrix) {
  matrix_t A;
  int result = s21_create_matrix(2, 3, &A);
  ck_assert_uint_eq(result, OK);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_create_matrix_incorrect) {
  matrix_t A;
  int result = s21_create_matrix(-2, 3, &A);
  ck_assert_uint_eq(result, ERROR);
}
END_TEST

START_TEST(test_create_matrix_zero_col) {
  matrix_t A;
  int result = s21_create_matrix(2, 0, &A);
  ck_assert_uint_eq(result, ERROR);
}
END_TEST

Suite* create_suite(void) {
  Suite* ps = suite_create("create");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_create_matrix);
  tcase_add_test(tc, test_create_matrix_incorrect);
  tcase_add_test(tc, test_create_matrix_zero_col);
  suite_add_tcase(ps, tc);
  return ps;
}