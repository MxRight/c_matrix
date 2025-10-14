#include "s21_helper_funcs.h"
#include "s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (result == NULL) {
    return INCORRECT_MATRIX;
  }

  result->rows = 0;
  result->columns = 0;
  result->matrix = NULL;

  int status = OK;

  if (!s21_is_matrix_correct(A) || !s21_is_matrix_correct(B)) {
    status = INCORRECT_MATRIX;

  } else if (A->columns != B->rows) {
    status = CALCULATION_ERROR;

  } else {
    status = s21_create_matrix(A->rows, B->columns, result);

    if (status == OK) {
      for (int i = 0; i < A->rows; ++i) {
        for (int j = 0; j < B->columns; ++j) {
          double sum = 0.0;
          for (int k = 0; k < A->columns; ++k) {
            sum += A->matrix[i][k] * B->matrix[k][j];
          }
          result->matrix[i][j] = sum;
        }
      }
    }
  }

  return status;
}