#include "s21_helper_funcs.h"
#include "s21_matrix.h"

#define SUCCESS 1
#define FAILURE 0

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  if (!s21_is_matrix_correct(A) || !s21_is_matrix_correct(B)) return FAILURE;
  int status = SUCCESS;

  if (A->columns == B->columns && A->rows == B->rows) {
    int stop_flag = 1;
    for (int i = 0; i < A->rows && stop_flag; ++i)

    {
      for (int j = 0; j < A->columns && stop_flag; ++j) {
        if (!s21_double_eq(A->matrix[i][j], B->matrix[i][j])) {
          stop_flag = 0;
          status = FAILURE;
        }
      }
    }
  }

  else
    status = FAILURE;

  return status;
}