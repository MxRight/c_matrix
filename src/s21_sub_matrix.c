#include "s21_helper_funcs.h"
#include "s21_matrix.h"

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (result == NULL) {
    return INCORRECT_MATRIX;
  }

  result->rows = 0;
  result->columns = 0;
  result->matrix = NULL;

  int status = OK;

  if (!s21_is_matrix_correct(A) || !s21_is_matrix_correct(B)) {
    status = INCORRECT_MATRIX;

  } else if (A->rows != B->rows || A->columns != B->columns) {
    status = CALCULATION_ERROR;

  } else {
    status = s21_create_matrix(A->rows, A->columns, result);

    if (status == OK) {
      for (int i = 0; i < A->rows; ++i) {
        for (int j = 0; j < A->columns; ++j) {
          result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
        }
      }
    }
  }

  return status;
}