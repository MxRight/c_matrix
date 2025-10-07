#include <check.h>

#include "../s21_matrix.h"

START_TEST(create_matrix_ok) {
  matrix_t A;
  int status = s21_create_matrix(2, 3, &A);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(A.rows, 2);
  ck_assert_int_eq(A.columns, 3);
  ck_assert_ptr_nonnull(A.matrix);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(create_matrix_zero_rows) {
  matrix_t A;
  int status = s21_create_matrix(0, 3, &A);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(create_matrix_zero_cols) {
  matrix_t A;
  int status = s21_create_matrix(3, 0, &A);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(create_matrix_negative) {
  matrix_t A;
  int status = s21_create_matrix(-2, -3, &A);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(create_matrix_null_ptr) {
  int status = s21_create_matrix(2, 2, NULL);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(create_matrix_init_on_error) {
  matrix_t A = {.rows = 123, .columns = 456, .matrix = (void *)0x1};
  int status = s21_create_matrix(0, 0, &A);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
  ck_assert_ptr_null(A.matrix);
}
END_TEST

extern int MOCK_TEST;

START_TEST(create_matrix_mock_fail) {
  MOCK_TEST = 1;
  matrix_t A;
  int status = s21_create_matrix(133, 133, &A);
  ck_assert_int_eq(status, CALCULATION_ERROR);
  MOCK_TEST = 0;
}
END_TEST

START_TEST(create_matrix_big) {
  matrix_t A;
  int status = s21_create_matrix(100, 100, &A);
  ck_assert_int_eq(status, OK);
  s21_remove_matrix(&A);
}
END_TEST

Suite *test_create_matrix(void) {
  Suite *s = suite_create("s21_create_matrix");
  TCase *tc = tcase_create("base");

  tcase_add_test(tc, create_matrix_ok);
  tcase_add_test(tc, create_matrix_zero_rows);
  tcase_add_test(tc, create_matrix_zero_cols);
  tcase_add_test(tc, create_matrix_negative);
  tcase_add_test(tc, create_matrix_null_ptr);
  tcase_add_test(tc, create_matrix_init_on_error);
  tcase_add_test(tc, create_matrix_big);
  tcase_add_test(tc, create_matrix_mock_fail);

  suite_add_tcase(s, tc);
  return s;
}