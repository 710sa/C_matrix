#include <check.h>

#include "../s21_helpers.h"
#include "../s21_matrix.h"

START_TEST(test_s21_eq_matrix_valid) {
  matrix_t mat1, mat2;
  s21_create_matrix(2, 2, &mat1);
  s21_create_matrix(2, 2, &mat2);

  mat1.matrix[0][0] = 8.0;
  mat1.matrix[0][1] = 7.0;
  mat1.matrix[1][0] = 6.0;
  mat1.matrix[1][1] = 5.0;

  mat2.matrix[0][0] = 8.0;
  mat2.matrix[0][1] = 7.0;
  mat2.matrix[1][0] = 6.0;
  mat2.matrix[1][1] = 5.0;

  ck_assert_int_eq(s21_eq_matrix(&mat1, &mat2), SUCCESS);

  s21_remove_matrix(&mat1);
  s21_remove_matrix(&mat2);
}
END_TEST

START_TEST(test_s21_eq_matrix_valid2) {
  matrix_t mat1, mat2;
  s21_create_matrix(2, 2, &mat1);
  s21_create_matrix(2, 2, &mat2);

  mat1.matrix[0][0] = 8.0;
  mat1.matrix[0][1] = 7.0;
  mat1.matrix[1][0] = 6.0;
  mat1.matrix[1][1] = 5.0;

  mat2.matrix[0][0] = 8.0;
  mat2.matrix[0][1] = 10.0;
  mat2.matrix[1][0] = 6.0;
  mat2.matrix[1][1] = 5.0;

  ck_assert_int_eq(s21_eq_matrix(&mat1, &mat2), FAILURE);

  s21_remove_matrix(&mat1);
  s21_remove_matrix(&mat2);
}
END_TEST

START_TEST(test_s21_eq_matrix_diff_sizes) {
  matrix_t mat1, mat2;
  s21_create_matrix(2, 2, &mat1);
  s21_create_matrix(3, 2, &mat2);

  ck_assert_int_eq(s21_eq_matrix(&mat1, &mat2), FAILURE);

  s21_remove_matrix(&mat1);
  s21_remove_matrix(&mat2);
}
END_TEST

START_TEST(test_s21_eq_matrix_diff_sizes2) {
  matrix_t mat1, mat2;
  s21_create_matrix(2, 3, &mat1);
  s21_create_matrix(2, 2, &mat2);

  ck_assert_int_eq(s21_eq_matrix(&mat1, &mat2), FAILURE);

  s21_remove_matrix(&mat1);
  s21_remove_matrix(&mat2);
}
END_TEST

START_TEST(test_s21_eq_matrix_null_pointers) {
  matrix_t mat1;
  s21_create_matrix(2, 2, &mat1);

  ck_assert_int_eq(s21_eq_matrix(NULL, &mat1), FAILURE);
  ck_assert_int_eq(s21_eq_matrix(&mat1, NULL), FAILURE);

  s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(test_s21_eq_null_matrix) {
  matrix_t mat1, mat2;
  mat1.rows = 0;
  mat1.columns = 0;
  mat1.matrix = NULL;

  ck_assert_int_eq(s21_eq_matrix(&mat1, &mat2), FAILURE);
  ck_assert_int_eq(s21_eq_matrix(&mat2, &mat1), FAILURE);
}
END_TEST

Suite *s21_eq_matrix_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("s21_eq_matrix");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_s21_eq_matrix_valid);
  tcase_add_test(tc_core, test_s21_eq_matrix_valid2);
  tcase_add_test(tc_core, test_s21_eq_matrix_diff_sizes);
  tcase_add_test(tc_core, test_s21_eq_matrix_diff_sizes2);
  tcase_add_test(tc_core, test_s21_eq_matrix_null_pointers);
  tcase_add_test(tc_core, test_s21_eq_null_matrix);

  suite_add_tcase(s, tc_core);

  return s;
}
