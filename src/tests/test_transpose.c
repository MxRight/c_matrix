#include <check.h>

#include "../s21_matrix.h"

START_TEST(transpose_square) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  int status = s21_transpose(&A, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq(C.matrix[0][0], 1);
  ck_assert_double_eq(C.matrix[0][1], 3);
  ck_assert_double_eq(C.matrix[1][0], 2);
  ck_assert_double_eq(C.matrix[1][1], 4);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(transpose_rectangular) {
  matrix_t A, C;
  s21_create_matrix(2, 3, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;

  int status = s21_transpose(&A, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_int_eq(C.rows, 3);
  ck_assert_int_eq(C.columns, 2);

  ck_assert_double_eq(C.matrix[0][0], 1);
  ck_assert_double_eq(C.matrix[0][1], 4);
  ck_assert_double_eq(C.matrix[1][0], 2);
  ck_assert_double_eq(C.matrix[1][1], 5);
  ck_assert_double_eq(C.matrix[2][0], 3);
  ck_assert_double_eq(C.matrix[2][1], 6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(transpose_identity) {
  matrix_t A, C;
  s21_create_matrix(3, 3, &A);

  for (int i = 0; i < 3; i++) A.matrix[i][i] = 1;

  int status = s21_transpose(&A, &C);
  ck_assert_int_eq(status, OK);

  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      ck_assert_double_eq(C.matrix[i][j], A.matrix[i][j]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(transpose_negative) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = -1;
  A.matrix[0][1] = -2;
  A.matrix[1][0] = -3;
  A.matrix[1][1] = -4;

  int status = s21_transpose(&A, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq(C.matrix[0][0], -1);
  ck_assert_double_eq(C.matrix[0][1], -3);
  ck_assert_double_eq(C.matrix[1][0], -2);
  ck_assert_double_eq(C.matrix[1][1], -4);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(transpose_null_A) {
  matrix_t C;
  int status = s21_transpose(NULL, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(transpose_null_result) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  int status = s21_transpose(&A, NULL);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(transpose_incorrect_A) {
  matrix_t A = {0}, C;
  int status = s21_transpose(&A, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(transpose_vector) {
  matrix_t A, C;
  s21_create_matrix(4, 1, &A);

  for (int i = 0; i < 4; ++i) A.matrix[i][0] = i + 1;

  int status = s21_transpose(&A, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_int_eq(C.rows, 1);
  ck_assert_int_eq(C.columns, 4);

  for (int j = 0; j < 4; ++j) ck_assert_double_eq(C.matrix[0][j], j + 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(transpose_big) {
  matrix_t A, C;
  s21_create_matrix(5, 5, &A);

  double val = 1.0;
  for (int i = 0; i < 5; i++)
    for (int j = 0; j < 5; j++) A.matrix[i][j] = val++;

  int status = s21_transpose(&A, &C);
  ck_assert_int_eq(status, OK);

  for (int i = 0; i < 5; i++)
    for (int j = 0; j < 5; j++)
      ck_assert_double_eq(C.matrix[j][i], A.matrix[i][j]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(transpose_fraction) {
  matrix_t A, C;
  s21_create_matrix(2, 3, &A);

  A.matrix[0][0] = 0.1;
  A.matrix[0][1] = -0.2;
  A.matrix[0][2] = 0.3;
  A.matrix[1][0] = 1.1;
  A.matrix[1][1] = 1.2;
  A.matrix[1][2] = 1.3;

  int status = s21_transpose(&A, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq_tol(C.matrix[0][0], 0.1, 1e-7);
  ck_assert_double_eq_tol(C.matrix[1][0], -0.2, 1e-7);
  ck_assert_double_eq_tol(C.matrix[2][0], 0.3, 1e-7);
  ck_assert_double_eq_tol(C.matrix[0][1], 1.1, 1e-7);
  ck_assert_double_eq_tol(C.matrix[1][1], 1.2, 1e-7);
  ck_assert_double_eq_tol(C.matrix[2][1], 1.3, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

Suite *test_transpose(void) {
  Suite *s = suite_create("s21_transpose");
  TCase *tc = tcase_create("base");

  tcase_add_test(tc, transpose_square);
  tcase_add_test(tc, transpose_rectangular);
  tcase_add_test(tc, transpose_identity);
  tcase_add_test(tc, transpose_negative);
  tcase_add_test(tc, transpose_null_A);
  tcase_add_test(tc, transpose_null_result);
  tcase_add_test(tc, transpose_incorrect_A);
  tcase_add_test(tc, transpose_vector);
  tcase_add_test(tc, transpose_big);
  tcase_add_test(tc, transpose_fraction);

  suite_add_tcase(s, tc);
  return s;
}