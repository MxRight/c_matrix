#include <check.h>

#include "../s21_matrix.h"

START_TEST(mult_matrix_example) {
  matrix_t A, B, C;
  s21_create_matrix(3, 2, &A);
  s21_create_matrix(2, 3, &B);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  B.matrix[0][0] = 1;
  B.matrix[0][1] = -1;
  B.matrix[0][2] = 1;
  B.matrix[1][0] = 2;
  B.matrix[1][1] = 3;
  B.matrix[1][2] = 4;

  int status = s21_mult_matrix(&A, &B, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq(C.matrix[0][0], 9);
  ck_assert_double_eq(C.matrix[0][1], 11);
  ck_assert_double_eq(C.matrix[0][2], 17);

  ck_assert_double_eq(C.matrix[1][0], 12);
  ck_assert_double_eq(C.matrix[1][1], 13);
  ck_assert_double_eq(C.matrix[1][2], 22);

  ck_assert_double_eq(C.matrix[2][0], 15);
  ck_assert_double_eq(C.matrix[2][1], 15);
  ck_assert_double_eq(C.matrix[2][2], 27);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(mult_matrix_identity) {
  matrix_t A, I, C;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &I);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  I.matrix[0][0] = 1;
  I.matrix[0][1] = 0;
  I.matrix[1][0] = 0;
  I.matrix[1][1] = 1;

  int status = s21_mult_matrix(&A, &I, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq(C.matrix[0][0], 1);
  ck_assert_double_eq(C.matrix[0][1], 2);
  ck_assert_double_eq(C.matrix[1][0], 3);
  ck_assert_double_eq(C.matrix[1][1], 4);

  s21_remove_matrix(&A);
  s21_remove_matrix(&I);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(mult_matrix_incompatible) {
  matrix_t A, B, C;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);

  int status = s21_mult_matrix(&A, &B, &C);
  ck_assert_int_eq(status, CALCULATION_ERROR);
  ck_assert_ptr_null(C.matrix);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(mult_matrix_null_A) {
  matrix_t B, C;
  s21_create_matrix(2, 2, &B);
  int status = s21_mult_matrix(NULL, &B, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(mult_matrix_null_B) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);
  int status = s21_mult_matrix(&A, NULL, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(mult_matrix_null_res) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  int status = s21_mult_matrix(&A, &B, NULL);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(mult_matrix_invalid_A) {
  matrix_t A = {0}, B, C;
  s21_create_matrix(2, 2, &B);
  int status = s21_mult_matrix(&A, &B, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(mult_matrix_result_size) {
  matrix_t A, B, C;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 4, &B);

  int status = s21_mult_matrix(&A, &B, &C);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(C.rows, 2);
  ck_assert_int_eq(C.columns, 4);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(mult_matrix_zero) {
  matrix_t A, Z, C;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &Z);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  int status = s21_mult_matrix(&A, &Z, &C);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq(C.matrix[0][0], 0);
  ck_assert_double_eq(C.matrix[0][1], 0);
  ck_assert_double_eq(C.matrix[1][0], 0);
  ck_assert_double_eq(C.matrix[1][1], 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&Z);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(mult_matrix_big) {
  matrix_t A, B, C;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  double val = 1;
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) A.matrix[i][j] = val++;

  val = 9;
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) B.matrix[i][j] = val--;

  int status = s21_mult_matrix(&A, &B, &C);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(C.rows, 3);
  ck_assert_int_eq(C.columns, 3);

  int zero_cnt = 0;
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      if (C.matrix[i][j] == 0) zero_cnt++;

  ck_assert_int_lt(zero_cnt, 9);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

Suite *test_mult_matrix(void) {
  Suite *s = suite_create("s21_mult_matrix");
  TCase *tc = tcase_create("base");

  tcase_add_test(tc, mult_matrix_example);
  tcase_add_test(tc, mult_matrix_identity);
  tcase_add_test(tc, mult_matrix_incompatible);
  tcase_add_test(tc, mult_matrix_null_A);
  tcase_add_test(tc, mult_matrix_null_B);
  tcase_add_test(tc, mult_matrix_null_res);
  tcase_add_test(tc, mult_matrix_invalid_A);
  tcase_add_test(tc, mult_matrix_result_size);
  tcase_add_test(tc, mult_matrix_zero);
  tcase_add_test(tc, mult_matrix_big);

  suite_add_tcase(s, tc);
  return s;
}