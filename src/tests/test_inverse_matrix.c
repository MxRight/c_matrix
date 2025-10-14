#include <check.h>

#include "../s21_matrix.h"

START_TEST(inverse_null_A) {
  matrix_t R;
  int status = s21_inverse_matrix(NULL, &R);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(inverse_null_result) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  int status = s21_inverse_matrix(&A, NULL);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(inverse_incorrect_matrix) {
  matrix_t A = {0}, R;
  int status = s21_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(inverse_non_square) {
  matrix_t A, R;
  s21_create_matrix(2, 3, &A);
  int status = s21_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, CALCULATION_ERROR);
  ck_assert_ptr_null(R.matrix);
  ck_assert_int_eq(R.rows, 0);
  ck_assert_int_eq(R.columns, 0);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(inverse_singular_matrix) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 4;

  int status = s21_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, CALCULATION_ERROR);
  ck_assert_ptr_null(R.matrix);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(inverse_1x1) {
  matrix_t A, R;
  s21_create_matrix(1, 1, &A);

  A.matrix[0][0] = 5.0;

  int status = s21_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 0.2, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(inverse_2x2) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 4;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 6;

  int status = s21_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 0.6, 1e-7);
  ck_assert_double_eq_tol(R.matrix[0][1], -0.7, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][0], -0.2, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][1], 0.4, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(inverse_3x3) {
  matrix_t A, R;
  s21_create_matrix(3, 3, &A);

  double vals[3][3] = {{2, 5, 7}, {6, 3, 4}, {5, -2, -3}};
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) A.matrix[i][j] = vals[i][j];

  int status = s21_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, OK);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      double expected[3][3] = {{1, -1, 1}, {-38, 41, -34}, {27, -29, 24}};
      ck_assert_double_eq_tol(R.matrix[i][j], expected[i][j], 1e-7);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(inverse_check_size) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 3;
  A.matrix[0][1] = 0;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 2;

  int status = s21_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(R.rows, 2);
  ck_assert_int_eq(R.columns, 2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(inverse_zero_matrix) {
  matrix_t A, R;
  s21_create_matrix(3, 3, &A);

  int status = s21_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, CALCULATION_ERROR);
  ck_assert_ptr_null(R.matrix);

  s21_remove_matrix(&A);
}
END_TEST

Suite *test_inverse_matrix(void) {
  Suite *s = suite_create("s21_inverse_matrix");
  TCase *tc = tcase_create("base");

  tcase_add_test(tc, inverse_null_A);
  tcase_add_test(tc, inverse_null_result);
  tcase_add_test(tc, inverse_incorrect_matrix);
  tcase_add_test(tc, inverse_non_square);
  tcase_add_test(tc, inverse_singular_matrix);
  tcase_add_test(tc, inverse_1x1);
  tcase_add_test(tc, inverse_2x2);
  tcase_add_test(tc, inverse_3x3);
  tcase_add_test(tc, inverse_check_size);
  tcase_add_test(tc, inverse_zero_matrix);

  suite_add_tcase(s, tc);
  return s;
}