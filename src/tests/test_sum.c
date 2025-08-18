#include <check.h>

#include "../s21_helpers.h"
#include "../s21_matrix.h"

START_TEST(test_s21_sum_matrix_valid) {
  matrix_t mat1, mat2, result;
  s21_create_matrix(2, 2, &mat1);
  s21_create_matrix(2, 2, &mat2);

  mat1.matrix[0][0] = 8.0;
  mat1.matrix[0][1] = 7.0;
  mat1.matrix[1][0] = 6.0;
  mat1.matrix[1][1] = 5.0;

  mat2.matrix[0][0] = 1.0;
  mat2.matrix[0][1] = 2.0;
  mat2.matrix[1][0] = 3.0;
  mat2.matrix[1][1] = 4.0;

  ck_assert_int_eq(s21_sum_matrix(&mat1, &mat2, &result), OK);

  ck_assert_double_eq(result.matrix[0][0], 9.0);
  ck_assert_double_eq(result.matrix[0][1], 9.0);
  ck_assert_double_eq(result.matrix[1][0], 9.0);
  ck_assert_double_eq(result.matrix[1][1], 9.0);

  s21_remove_matrix(&mat1);
  s21_remove_matrix(&mat2);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sum_matrix_diff_sizes) {
  matrix_t mat1, mat2, result;
  s21_create_matrix(2, 2, &mat1);
  s21_create_matrix(3, 2, &mat2);

  ck_assert_int_eq(s21_sum_matrix(&mat1, &mat2, &result), CALC_ERROR);

  s21_remove_matrix(&mat1);
  s21_remove_matrix(&mat2);
}
END_TEST

START_TEST(test_s21_sum_matrix_diff_sizes2) {
  matrix_t mat1, mat2, result;
  s21_create_matrix(2, 3, &mat1);
  s21_create_matrix(2, 2, &mat2);

  ck_assert_int_eq(s21_sum_matrix(&mat1, &mat2, &result), CALC_ERROR);

  s21_remove_matrix(&mat1);
  s21_remove_matrix(&mat2);
}
END_TEST

START_TEST(test_s21_sum_matrix_null_pointers) {
  matrix_t mat1, result;
  s21_create_matrix(2, 2, &mat1);

  ck_assert_int_eq(s21_sum_matrix(NULL, &mat1, &result), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_sum_matrix(&mat1, NULL, &result), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_sum_matrix(&mat1, &mat1, NULL), INCORRECT_MATRIX);

  s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(test_s21_sum_null_matrix) {
  matrix_t mat1, mat2, result;
  mat1.rows = 0;
  mat1.columns = 0;
  mat1.matrix = NULL;

  ck_assert_int_eq(s21_sum_matrix(&mat1, &mat2, &result), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_sum_matrix(&mat2, &mat1, &result), INCORRECT_MATRIX);
}
END_TEST

Suite *s21_sum_matrix_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("s21_sum_matrix");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_s21_sum_matrix_valid);
  tcase_add_test(tc_core, test_s21_sum_matrix_diff_sizes);
  tcase_add_test(tc_core, test_s21_sum_matrix_diff_sizes2);
  tcase_add_test(tc_core, test_s21_sum_matrix_null_pointers);
  tcase_add_test(tc_core, test_s21_sum_null_matrix);

  suite_add_tcase(s, tc_core);

  return s;
}