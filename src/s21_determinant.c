#include "s21_matrix.h"

void s21_get_minor_matrix(matrix_t *A, matrix_t *minor, int skip_row,
                          int skip_col) {
  int m_row = 0;
  for (int i = 0; i < A->rows; i++) {
    if (i == skip_row) {
      continue;
    }
    int m_col = 0;
    for (int j = 0; j < A->columns; j++) {
      if (j == skip_col) {
        continue;
      }
      minor->matrix[m_row][m_col] = A->matrix[i][j];
      m_col++;
    }
    m_row++;
  }
}

int s21_determinant(matrix_t *A, double *result) {
  if (A == NULL || A->matrix == NULL || result == NULL) {
    return INCORRECT;
  }
  if (A->rows <= 0 || A->columns <= 0) {
    return INCORRECT;
  }
  if (A->rows != A->columns) {
    return CALC_ERROR;
  }

  int exit_status = OK;
  double det = 0.0;

  if (A->rows == 1) {
    det = A->matrix[0][0];
  } else if (A->rows == 2) {
    det = A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  } else {
    matrix_t minor = {0};
    exit_status = s21_create_matrix(A->rows - 1, A->columns - 1, &minor);

    if (exit_status == OK) {
      for (int j = 0; j < A->columns; j++) {
        s21_get_minor_matrix(A, &minor, 0, j);
        double minor_det = 0.0;
        exit_status = s21_determinant(&minor, &minor_det);

        if (exit_status != OK) {
          break;
        }
        double sign = (j % 2 == 0) ? 1.0 : -1.0;
        det += sign * A->matrix[0][j] * minor_det;
      }
      s21_remove_matrix(&minor);
    }
  }

  if (exit_status == OK) {
    *result = det;
  }

  return exit_status;
}