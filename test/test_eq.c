#include "../s21_matrix.h"
#include "suites.h"

START_TEST(test_eq_matrix) {
  matrix_t A;
  matrix_t B;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);
  A.matrix[0][0] = 1, A.matrix[0][1] = 2, A.matrix[0][2] = 3;
  A.matrix[1][0] = 4, A.matrix[1][1] = 5, A.matrix[1][2] = 6;
  B.matrix[0][0] = 1, B.matrix[0][1] = 2, B.matrix[0][2] = 3;
  B.matrix[1][0] = 4, B.matrix[1][1] = 5, B.matrix[1][2] = 6;
  ck_assert_uint_eq(s21_eq_matrix(&A, &B), SUCCESS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_diff_elem) {
  matrix_t A;
  matrix_t B;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);
  A.matrix[0][0] = 1, A.matrix[0][1] = 2, A.matrix[0][2] = 3;
  A.matrix[1][0] = 4, A.matrix[1][1] = 5, A.matrix[1][2] = 6;
  B.matrix[0][0] = 1, B.matrix[0][1] = 2, B.matrix[0][2] = 3;
  B.matrix[1][0] = 4, B.matrix[1][1] = 0, B.matrix[1][2] = 6;
  ck_assert_uint_eq(s21_eq_matrix(&A, &B), FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_diff_size) {
  matrix_t A;
  matrix_t B;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);
  ck_assert_uint_eq(s21_eq_matrix(&A, &B), FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

Suite* eq_suite(void) {
  Suite* ps = suite_create("eq");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_eq_matrix);
  tcase_add_test(tc, test_eq_matrix_diff_elem);
  tcase_add_test(tc, test_eq_matrix_diff_size);
  suite_add_tcase(ps, tc);
  return ps;
}