#include <stdlib.h>

#include "suites.h"

int main(void) {
  int number_failed;
  SRunner *sr;

  sr = srunner_create(NULL);
  srunner_add_suite(sr, create_suite());
  srunner_add_suite(sr, eq_suite());
  srunner_add_suite(sr, sum_suite());
  srunner_add_suite(sr, sub_suite());
  srunner_add_suite(sr, mult_number_suite());
  srunner_add_suite(sr, mult_suite());
  srunner_add_suite(sr, transpose_suite());
  srunner_add_suite(sr, create_submatrix_suite());
  srunner_add_suite(sr, determinant_suite());
  srunner_add_suite(sr, calc_complements_suite());
  srunner_add_suite(sr, inverse_matrix_suite());

  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_NORMAL);

  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}