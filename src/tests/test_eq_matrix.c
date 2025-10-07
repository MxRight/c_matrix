#include <check.h>

#include "../s21_matrix.h"

START_TEST(eq_matrix_equal) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.1234567;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 1.1234567;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 4.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_matrix_almost_equal) {
  matrix_t A, B;
  s21_create_matrix(1, 2, &A);
  s21_create_matrix(1, 2, &B);

  A.matrix[0][0] = 1.00000001;
  A.matrix[0][1] = 2.0;

  B.matrix[0][0] = 1.00000002;
  B.matrix[0][1] = 2.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_matrix_not_equal) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 5.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_matrix_diff_size) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 3, &B);

  ck_assert_int_eq(s21_eq_matrix(&A, &B), 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_matrix_incorrect) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  ck_assert_int_eq(s21_eq_matrix(&A, NULL), 0);
  ck_assert_int_eq(s21_eq_matrix(NULL, &A), 0);
  ck_assert_int_eq(s21_eq_matrix(NULL, NULL), 0);

  s21_remove_matrix(&A);
}
END_TEST

Suite *test_eq_matrix(void) {
  Suite *s = suite_create("s21_eq_matrix");
  TCase *tc = tcase_create("base");

  tcase_add_test(tc, eq_matrix_equal);
  tcase_add_test(tc, eq_matrix_almost_equal);
  tcase_add_test(tc, eq_matrix_not_equal);
  tcase_add_test(tc, eq_matrix_diff_size);
  tcase_add_test(tc, eq_matrix_incorrect);

  suite_add_tcase(s, tc);
  return s;
}