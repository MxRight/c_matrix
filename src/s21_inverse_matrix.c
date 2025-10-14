#include "s21_helper_funcs.h"
#include "s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (result == NULL) {
    return INCORRECT_MATRIX;
  }

  result->rows = 0;
  result->columns = 0;
  result->matrix = NULL;

  int status = OK;
  double det = 0.0;

  if (!s21_is_matrix_correct(A)) {
    status = INCORRECT_MATRIX;

  } else if (A->rows != A->columns) {
    status = CALCULATION_ERROR;

  } else {
    status = s21_determinant(A, &det);

    if (status == OK) {
      if (s21_double_eq(det, 0.0)) {
        status = CALCULATION_ERROR;
      } else {
        matrix_t complements = {0}, transposed = {0};

        status = s21_calc_complements(A, &complements);

        if (status == OK) {
          status = s21_transpose(&complements, &transposed);

          if (status == OK) {
            status = s21_create_matrix(A->rows, A->columns, result);
            if (status == OK) {
              for (int i = 0; i < A->rows; ++i) {
                for (int j = 0; j < A->columns; ++j) {
                  result->matrix[i][j] = transposed.matrix[i][j] / det;
                }
              }
            }
          }
        }

        s21_remove_matrix(&complements);
        s21_remove_matrix(&transposed);
      }
    }
  }

  return status;
}