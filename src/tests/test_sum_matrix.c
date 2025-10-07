#include <check.h>

#include "../s21_matrix.h"

START_TEST(sum_matrix_equal) {
  matrix_t A, B, C;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;
  B.matrix[0][0] = 5;
  B.matrix[0][1] = 6;
  B.matrix[1][0] = 7;
  B.matrix[1][1] = 8;

  int status = s21_sum_matrix(&A, &B, &C);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq(C.matrix[0][0], 6);
  ck_assert_double_eq(C.matrix[0][1], 8);
  ck_assert_double_eq(C.matrix[1][0], 10);
  ck_assert_double_eq(C.matrix[1][1], 12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(sum_matrix_with_zero) {
  matrix_t A, B, C;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = -1;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = -2;

  int status = s21_sum_matrix(&A, &B, &C);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq_tol(C.matrix[0][0], 1, 1e-7);
  ck_assert_double_eq_tol(C.matrix[0][1], -1, 1e-7);
  ck_assert_double_eq_tol(C.matrix[1][0], 2, 1e-7);
  ck_assert_double_eq_tol(C.matrix[1][1], -2, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(sum_matrix_diff_size) {
  matrix_t A, B, C;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 2, &B);

  int status = s21_sum_matrix(&A, &B, &C);
  ck_assert_int_eq(status, CALCULATION_ERROR);
  ck_assert_ptr_null(C.matrix);
  ck_assert_int_eq(C.rows, 0);
  ck_assert_int_eq(C.columns, 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_matrix_null_A) {
  matrix_t B, C;
  s21_create_matrix(2, 2, &B);
  int status = s21_sum_matrix(NULL, &B, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_matrix_null_B) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);
  int status = s21_sum_matrix(&A, NULL, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(sum_matrix_null_result) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  int status = s21_sum_matrix(&A, &B, NULL);
  ck_assert_int_eq(status, INCORRECT_MATRIX);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_matrix_incorrect_A) {
  matrix_t A = {0}, B, C;
  s21_create_matrix(2, 2, &B);

  int status = s21_sum_matrix(&A, &B, &C);
  ck_assert_int_eq(status, INCORRECT_MATRIX);

  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_matrix_result_size) {
  matrix_t A, B, C;
  s21_create_matrix(3, 4, &A);
  s21_create_matrix(3, 4, &B);

  int status = s21_sum_matrix(&A, &B, &C);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(C.rows, 3);
  ck_assert_int_eq(C.columns, 4);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(sum_matrix_fraction) {
  matrix_t A, B, C;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 0.1;
  A.matrix[0][1] = -0.2;
  A.matrix[1][0] = 1.0;
  A.matrix[1][1] = -1.0;

  B.matrix[0][0] = 0.5;
  B.matrix[0][1] = 0.2;
  B.matrix[1][0] = -1.0;
  B.matrix[1][1] = 1.0;

  int status = s21_sum_matrix(&A, &B, &C);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(C.matrix[0][0], 0.6, 1e-7);
  ck_assert_double_eq_tol(C.matrix[0][1], 0.0, 1e-7);
  ck_assert_double_eq_tol(C.matrix[1][0], 0.0, 1e-7);
  ck_assert_double_eq_tol(C.matrix[1][1], 0.0, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(sum_matrix_big) {
  matrix_t A, B, C;
  s21_create_matrix(5, 5, &A);
  s21_create_matrix(5, 5, &B);

  double val = 1.0;
  for (int i = 0; i < 5; ++i)
    for (int j = 0; j < 5; ++j) {
      A.matrix[i][j] = val;
      B.matrix[i][j] = val;
      val += 1.0;
    }

  int status = s21_sum_matrix(&A, &B, &C);
  ck_assert_int_eq(status, OK);

  val = 1.0;
  for (int i = 0; i < 5; ++i)
    for (int j = 0; j < 5; ++j)
      ck_assert_double_eq_tol(C.matrix[i][j], 2 * val++, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

Suite *test_sum_matrix(void) {
  Suite *s = suite_create("s21_sum_matrix");
  TCase *tc = tcase_create("base");

  tcase_add_test(tc, sum_matrix_equal);
  tcase_add_test(tc, sum_matrix_with_zero);
  tcase_add_test(tc, sum_matrix_diff_size);
  tcase_add_test(tc, sum_matrix_null_A);
  tcase_add_test(tc, sum_matrix_null_B);
  tcase_add_test(tc, sum_matrix_null_result);
  tcase_add_test(tc, sum_matrix_incorrect_A);
  tcase_add_test(tc, sum_matrix_result_size);
  tcase_add_test(tc, sum_matrix_fraction);
  tcase_add_test(tc, sum_matrix_big);

  suite_add_tcase(s, tc);
  return s;
}