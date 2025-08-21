#ifndef SUITES_H
#define SUITES_H

#include <check.h>

Suite* create_suite(void);
Suite* eq_suite(void);
Suite* sum_suite(void);
Suite* sub_suite(void);
Suite* mult_number_suite(void);
Suite* mult_suite(void);
Suite* transpose_suite(void);
Suite* create_submatrix_suite(void);
Suite* determinant_suite(void);
Suite* calc_complements_suite(void);
Suite* inverse_matrix_suite(void);

#endif