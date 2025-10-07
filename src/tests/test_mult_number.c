#include <check.h>

#include "../s21_matrix.h"

START_TEST(mult_number_identity) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 0;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 1;

  int status = s21_mult_number(&A, 5.0, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq(C.matrix[0][0], 5.0);
  ck_assert_double_eq(C.matrix[0][1], 0.0);
  ck_assert_double_eq(C.matrix[1][0], 0.0);
  ck_assert_double_eq(C.matrix[1][1], 5.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(mult_number_zero) {
  matrix_t A, C;
  s21_create_matrix(2, 3, &A);

  A.matrix[0][0] = -4.2;
  A.matrix[0][1] = 2.1;
  A.matrix[0][2] = 3.3;
  A.matrix[1][0] = 7.0;
  A.matrix[1][1] = 0.0;
  A.matrix[1][2] = -8.1;

  int status = s21_mult_number(&A, 0.0, &C);
  ck_assert_int_eq(status, OK);

  for (int i = 0; i < C.rows; i++)
    for (int j = 0; j < C.columns; j++)
      ck_assert_double_eq(C.matrix[i][j], 0.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(mult_number_negative) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.5;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = 0.5;
  A.matrix[1][1] = -1.0;

  int status = s21_mult_number(&A, -2.0, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq(C.matrix[0][0], -3.0);
  ck_assert_double_eq(C.matrix[0][1], 4.0);
  ck_assert_double_eq(C.matrix[1][0], -1.0);
  ck_assert_double_eq(C.matrix[1][1], 2.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(mult_number_null_A) {
  matrix_t C;
  int status = s21_mult_number(NULL, 2.0, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_number_null_result) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  int status = s21_mult_number(&A, 2.0, NULL);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(mult_number_incorrect_matrix) {
  matrix_t A = {0}, C;
  A.rows = 0;
  A.columns = 0;
  A.matrix = NULL;
  int status = s21_mult_number(&A, 3.0, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_number_big_matrix) {
  matrix_t A, C;
  s21_create_matrix(3, 3, &A);

  double counter = 1.0;
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) A.matrix[i][j] = counter++;

  int status = s21_mult_number(&A, 10.0, &C);
  ck_assert_int_eq(status, OK);

  counter = 1.0;
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j)
      ck_assert_double_eq(C.matrix[i][j], counter++ * 10.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(mult_number_fraction) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 0.5;
  A.matrix[0][1] = -0.25;
  A.matrix[1][0] = 1.0;
  A.matrix[1][1] = -1.0;

  int status = s21_mult_number(&A, 2.0, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq(C.matrix[0][0], 1.0);
  ck_assert_double_eq(C.matrix[0][1], -0.5);
  ck_assert_double_eq(C.matrix[1][0], 2.0);
  ck_assert_double_eq(C.matrix[1][1], -2.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(mult_number_result_size) {
  matrix_t A, C;
  s21_create_matrix(4, 5, &A);

  int status = s21_mult_number(&A, 1.0, &C);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(C.rows, 4);
  ck_assert_int_eq(C.columns, 5);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(mult_number_large_coef) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  int status = s21_mult_number(&A, 1e6, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq(C.matrix[0][0], 1.0e6);
  ck_assert_double_eq(C.matrix[0][1], 2.0e6);
  ck_assert_double_eq(C.matrix[1][0], 3.0e6);
  ck_assert_double_eq(C.matrix[1][1], 4.0e6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

Suite *test_mult_number(void) {
  Suite *s = suite_create("s21_mult_number");
  TCase *tc = tcase_create("base");

  tcase_add_test(tc, mult_number_identity);
  tcase_add_test(tc, mult_number_zero);
  tcase_add_test(tc, mult_number_negative);
  tcase_add_test(tc, mult_number_null_A);
  tcase_add_test(tc, mult_number_null_result);
  tcase_add_test(tc, mult_number_incorrect_matrix);
  tcase_add_test(tc, mult_number_big_matrix);
  tcase_add_test(tc, mult_number_fraction);
  tcase_add_test(tc, mult_number_result_size);
  tcase_add_test(tc, mult_number_large_coef);

  suite_add_tcase(s, tc);
  return s;
}