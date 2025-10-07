#include <check.h>

#include "../s21_matrix.h"

START_TEST(det_null_A) {
  double res = 0;
  int status = s21_determinant(NULL, &res);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(det_null_result) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  int status = s21_determinant(&A, NULL);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_incorrect_A) {
  matrix_t A = {0};
  double res = 42;
  int status = s21_determinant(&A, &res);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(det_non_square) {
  matrix_t A;
  s21_create_matrix(2, 3, &A);
  double res = 0;
  int status = s21_determinant(&A, &res);
  ck_assert_int_eq(status, CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_1x1) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);

  A.matrix[0][0] = 7.5;
  double res = 0;
  int status = s21_determinant(&A, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_double_eq(res, 7.5);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_2x2) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  double res = 0;
  int status = s21_determinant(&A, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_double_eq(res, -2);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_3x3) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  double vals[3][3] = {{1, 2, 3}, {0, 4, 5}, {1, 0, 6}};
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) A.matrix[i][j] = vals[i][j];

  double res = 0;
  int status = s21_determinant(&A, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_double_eq(res, 22);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_diagonal) {
  matrix_t A;
  s21_create_matrix(4, 4, &A);

  for (int i = 0; i < 4; ++i) A.matrix[i][i] = i + 1;
  double res = 0;
  int status = s21_determinant(&A, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_double_eq(res, 24);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_upper_triangle) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  double vals[3][3] = {{2, 5, 7}, {0, 3, -4}, {0, 0, 1}};
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) A.matrix[i][j] = vals[i][j];

  double res = 0;
  int status = s21_determinant(&A, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_double_eq(res, 6);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_zero) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  double res = -1;
  int status = s21_determinant(&A, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_double_eq(res, 0);

  s21_remove_matrix(&A);
}
END_TEST

Suite *test_determinant(void) {
  Suite *s = suite_create("s21_determinant");
  TCase *tc = tcase_create("base");

  tcase_add_test(tc, det_null_A);
  tcase_add_test(tc, det_null_result);
  tcase_add_test(tc, det_incorrect_A);
  tcase_add_test(tc, det_non_square);
  tcase_add_test(tc, det_1x1);
  tcase_add_test(tc, det_2x2);
  tcase_add_test(tc, det_3x3);
  tcase_add_test(tc, det_diagonal);
  tcase_add_test(tc, det_upper_triangle);
  tcase_add_test(tc, det_zero);

  suite_add_tcase(s, tc);
  return s;
}