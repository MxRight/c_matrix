#include "s21_matrix.h"

int MOCK_TEST = 0;

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (result == NULL) {
    return INCORRECT_MATRIX;
  }

  result->rows = 0;
  result->columns = 0;
  result->matrix = NULL;

  int status = OK;

  if (rows <= 0 || columns <= 0) {
    status = INCORRECT_MATRIX;
  } else {
    result->matrix = calloc(rows, sizeof *result->matrix);
    if (result->matrix == NULL || MOCK_TEST) {
      status = CALCULATION_ERROR;
    } else {
      for (int i = 0; i < rows; ++i) {
        result->matrix[i] = calloc(columns, sizeof *result->matrix[i]);
        if (result->matrix[i] == NULL || MOCK_TEST) {
          status = CALCULATION_ERROR;
          break;
        }
      }
    }
  }

  if (status != OK) {
    s21_remove_matrix(result);
  } else {
    result->rows = rows;
    result->columns = columns;
  }

  return status;
}