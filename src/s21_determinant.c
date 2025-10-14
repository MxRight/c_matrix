#include "s21_helper_funcs.h"
#include "s21_matrix.h"

int s21_determinant(matrix_t *A, double *result) {
  if (result == NULL) {
    return INCORRECT_MATRIX;
  }

  *result = 0.0;
  int status = OK;

  if (!s21_is_matrix_correct(A)) {
    status = INCORRECT_MATRIX;

  } else if (A->rows != A->columns) {
    status = CALCULATION_ERROR;

  } else if (A->rows == 1) {
    *result = A->matrix[0][0];

  } else if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];

  } else {
    for (int j = 0; j < A->columns; ++j) {
      matrix_t minor;
      int create_status =
          s21_create_matrix(A->rows - 1, A->columns - 1, &minor);

      if (create_status != OK) {
        status = CALCULATION_ERROR;
        break;
      }

      for (int mi = 1, mrow = 0; mi < A->rows; ++mi, ++mrow) {
        for (int mj = 0, mcol = 0; mj < A->columns; ++mj) {
          if (mj == j) continue;
          minor.matrix[mrow][mcol++] = A->matrix[mi][mj];
        }
      }

      double minor_det = 0.0;
      int det_status = s21_determinant(&minor, &minor_det);
      if (det_status != OK) {
        status = det_status;
        s21_remove_matrix(&minor);
        break;
      }

      double sign = (j % 2 == 0) ? 1.0 : -1.0;
      *result += sign * A->matrix[0][j] * minor_det;

      s21_remove_matrix(&minor);
    }
  }

  return status;
}