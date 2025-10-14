#include <check.h>

#include "../s21_helper_funcs.h"
#include "../s21_matrix.h"

START_TEST(is_matrix_correct_null_ptr) {
  ck_assert_int_eq(s21_is_matrix_correct(NULL), 0);
}
END_TEST

START_TEST(is_matrix_correct_zero_rows) {
  matrix_t A = {NULL, 0, 2};
  ck_assert_int_eq(s21_is_matrix_correct(&A), 0);
}
END_TEST

START_TEST(is_matrix_correct_zero_cols) {
  matrix_t A = {NULL, 2, 0};
  ck_assert_int_eq(s21_is_matrix_correct(&A), 0);
}
END_TEST

START_TEST(is_matrix_correct_null_matrix) {
  matrix_t A = {NULL, 2, 2};
  ck_assert_int_eq(s21_is_matrix_correct(&A), 0);
}
END_TEST

START_TEST(is_matrix_correct_null_row) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  free(A.matrix[1]);
  A.matrix[1] = NULL;
  ck_assert_int_eq(s21_is_matrix_correct(&A), 0);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(is_matrix_correct_ok) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  ck_assert_int_eq(s21_is_matrix_correct(&A), 1);
  s21_remove_matrix(&A);
}
END_TEST

Suite *test_is_matrix_correct(void) {
  Suite *s = suite_create("s21_is_matrix_correct");
  TCase *tc = tcase_create("base");

  tcase_add_test(tc, is_matrix_correct_null_ptr);
  tcase_add_test(tc, is_matrix_correct_zero_rows);
  tcase_add_test(tc, is_matrix_correct_zero_cols);
  tcase_add_test(tc, is_matrix_correct_null_matrix);
  tcase_add_test(tc, is_matrix_correct_null_row);
  tcase_add_test(tc, is_matrix_correct_ok);

  suite_add_tcase(s, tc);
  return s;
}