#include <math.h>

#include "s21_helper_funcs.h"
#include "s21_matrix.h"

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (result == NULL) {
    return INCORRECT_MATRIX;
  }

  result->rows = 0;
  result->columns = 0;
  result->matrix = NULL;

  int status = OK;

  if (!s21_is_matrix_correct(A)) {
    status = INCORRECT_MATRIX;

  } else if (A->rows != A->columns) {
    status = CALCULATION_ERROR;

  } else if (A->rows == 1) {
    status = s21_create_matrix(1, 1, result);
    if (status == OK) {
      result->matrix[0][0] = 1.0;
    }

  } else {
    status = s21_create_matrix(A->rows, A->columns, result);

    if (status == OK) {
      for (int i = 0; i < A->rows; ++i) {
        for (int j = 0; j < A->columns; ++j) {
          matrix_t minor;
          s21_create_matrix(A->rows - 1, A->columns - 1, &minor);

          int mi = 0;
          for (int ai = 0; ai < A->rows; ++ai) {
            if (ai == i) continue;
            int mj = 0;
            for (int aj = 0; aj < A->columns; ++aj) {
              if (aj == j) continue;
              minor.matrix[mi][mj] = A->matrix[ai][aj];
              mj++;
            }
            mi++;
          }

          double det = 0.0;
          s21_determinant(&minor, &det);
          result->matrix[i][j] = ((i + j) % 2 == 0 ? 1 : -1) * det;

          s21_remove_matrix(&minor);
        }
      }
    }
  }

  return status;
}