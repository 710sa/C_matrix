#include <check.h>

#include "../s21_helpers.h"
#include "../s21_matrix.h"

START_TEST(test_s21_mul_number_valid) {
  matrix_t mat1, result;
  s21_create_matrix(2, 2, &mat1);

  mat1.matrix[0][0] = 8.0;
  mat1.matrix[0][1] = 7.0;
  mat1.matrix[1][0] = 6.0;
  mat1.matrix[1][1] = 5.0;

  double number = 2;

  ck_assert_int_eq(s21_mult_number(&mat1, number, &result), OK);

  ck_assert_double_eq(result.matrix[0][0], 16.0);
  ck_assert_double_eq(result.matrix[0][1], 14.0);
  ck_assert_double_eq(result.matrix[1][0], 12.0);
  ck_assert_double_eq(result.matrix[1][1], 10.0);

  s21_remove_matrix(&mat1);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mul_number_null_pointers) {
  matrix_t mat1, result;
  s21_create_matrix(2, 2, &mat1);
  double number = 2;

  ck_assert_int_eq(s21_mult_number(NULL, number, &result), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_mult_number(&mat1, number, NULL), INCORRECT_MATRIX);

  s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(test_s21_mul_n_null_matrix) {
  matrix_t mat1, result;
  mat1.rows = 0;
  mat1.columns = 0;
  mat1.matrix = NULL;
  double number = 2;

  ck_assert_int_eq(s21_mult_number(&mat1, number, &result), INCORRECT_MATRIX);
}
END_TEST

Suite *s21_mult_number_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("s21_mult_number");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_s21_mul_number_valid);
  tcase_add_test(tc_core, test_s21_mul_number_null_pointers);
  tcase_add_test(tc_core, test_s21_mul_n_null_matrix);
  suite_add_tcase(s, tc_core);

  return s;
}