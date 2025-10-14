#include "s21_helper_funcs.h"

int s21_is_matrix_correct(const matrix_t *A) {
  int result = 1;

  if (!A) {
    result = 0;
  } else if (A->rows <= 0 || A->columns <= 0) {
    result = 0;
  } else if (!A->matrix) {
    result = 0;
  } else {
    for (int i = 0; i < A->rows; ++i) {
      if (!A->matrix[i]) {
        result = 0;
        break;
      }
    }
  }

  return result;
}

int s21_double_eq(double a, double b) {
  double epsilon = 1e-7;
  return fabs(a - b) < epsilon;
}