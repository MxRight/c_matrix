#include <check.h>

#include "../s21_matrix.h"

START_TEST(calc_complements_null_A) {
  matrix_t C;
  int status = s21_calc_complements(NULL, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(calc_complements_null_result) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  int status = s21_calc_complements(&A, NULL);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(calc_complements_incorrect_A) {
  matrix_t A = {0}, C;
  int status = s21_calc_complements(&A, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(calc_complements_rectangular) {
  matrix_t A, C;
  s21_create_matrix(2, 3, &A);
  int status = s21_calc_complements(&A, &C);
  ck_assert_int_eq(status, CALCULATION_ERROR);
  ck_assert_ptr_null(C.matrix);
  ck_assert_int_eq(C.rows, 0);
  ck_assert_int_eq(C.columns, 0);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(calc_complements_1x1) {
  matrix_t A, C;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.5;

  int status = s21_calc_complements(&A, &C);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(C.rows, 1);
  ck_assert_int_eq(C.columns, 1);
  ck_assert_double_eq(C.matrix[0][0], 1.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(calc_complements_2x2) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  int status = s21_calc_complements(&A, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq(C.matrix[0][0], 4);
  ck_assert_double_eq(C.matrix[0][1], -3);
  ck_assert_double_eq(C.matrix[1][0], -2);
  ck_assert_double_eq(C.matrix[1][1], 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(calc_complements_signs) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 0;
  A.matrix[0][1] = 1;
  A.matrix[1][0] = -1;
  A.matrix[1][1] = 2;

  int status = s21_calc_complements(&A, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq(C.matrix[0][0], 2);
  ck_assert_double_eq(C.matrix[0][1], 1);
  ck_assert_double_eq(C.matrix[1][0], -1);
  ck_assert_double_eq(C.matrix[1][1], 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(calc_complements_3x3) {
  matrix_t A, C;
  s21_create_matrix(3, 3, &A);

  double values[3][3] = {{1, 2, 3}, {0, 4, 2}, {5, 2, 1}};
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = values[i][j];
    }
  }

  int status = s21_calc_complements(&A, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq(C.matrix[0][0], 0);
  ck_assert_double_eq(C.matrix[0][1], 10);
  ck_assert_double_eq(C.matrix[0][2], -20);
  ck_assert_double_eq(C.matrix[1][0], 4);
  ck_assert_double_eq(C.matrix[1][1], -14);
  ck_assert_double_eq(C.matrix[1][2], 8);
  ck_assert_double_eq(C.matrix[2][0], -8);
  ck_assert_double_eq(C.matrix[2][1], -2);
  ck_assert_double_eq(C.matrix[2][2], 4);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(calc_complements_size) {
  matrix_t A, C;
  s21_create_matrix(4, 4, &A);

  int status = s21_calc_complements(&A, &C);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(C.rows, 4);
  ck_assert_int_eq(C.columns, 4);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(calc_complements_big) {
  matrix_t A, C;
  s21_create_matrix(5, 5, &A);

  double val = 1.0;
  for (int i = 0; i < A.rows; ++i)
    for (int j = 0; j < A.columns; ++j) A.matrix[i][j] = val++;

  int status = s21_calc_complements(&A, &C);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(C.rows, 5);
  ck_assert_int_eq(C.columns, 5);

  ck_assert_ptr_nonnull(C.matrix);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

Suite *test_calc_complements(void) {
  Suite *s = suite_create("s21_calc_complements");
  TCase *tc = tcase_create("base");

  tcase_add_test(tc, calc_complements_null_A);
  tcase_add_test(tc, calc_complements_null_result);
  tcase_add_test(tc, calc_complements_incorrect_A);
  tcase_add_test(tc, calc_complements_rectangular);
  tcase_add_test(tc, calc_complements_1x1);
  tcase_add_test(tc, calc_complements_2x2);
  tcase_add_test(tc, calc_complements_signs);
  tcase_add_test(tc, calc_complements_3x3);
  tcase_add_test(tc, calc_complements_size);
  tcase_add_test(tc, calc_complements_big);

  suite_add_tcase(s, tc);
  return s;
}