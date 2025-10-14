#include <check.h>

#include "../s21_matrix.h"

START_TEST(remove_matrix_null_ptr) { s21_remove_matrix(NULL); }
END_TEST

START_TEST(remove_matrix_null_matrix) {
  matrix_t A = {0};
  s21_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

START_TEST(remove_matrix_ok) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1.0;
  A.matrix[1][1] = 2.0;
  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

START_TEST(remove_matrix_partial_null_row) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  free(A.matrix[1]);
  A.matrix[1] = NULL;
  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

START_TEST(remove_matrix_double_free) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  s21_remove_matrix(&A);

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

Suite *test_remove_matrix(void) {
  Suite *s = suite_create("s21_remove_matrix");
  TCase *tc = tcase_create("base");

  tcase_add_test(tc, remove_matrix_null_ptr);
  tcase_add_test(tc, remove_matrix_null_matrix);
  tcase_add_test(tc, remove_matrix_ok);
  tcase_add_test(tc, remove_matrix_partial_null_row);
  tcase_add_test(tc, remove_matrix_double_free);

  suite_add_tcase(s, tc);
  return s;
}