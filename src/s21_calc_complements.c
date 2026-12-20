#include "s21_matrix.h"

void s21_get_matrix_algebraic_compl(matrix_t *A, matrix_t *minor,
                                    matrix_t *result, int n, int *exit_status) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      int row = 0;
      for (int k = 0; k < n; k++) {
        if (k == i) {
          continue;
        }
        int col = 0;
        for (int l = 0; l < n; l++) {
          if (l == j) {
            continue;
          }
          minor->matrix[row][col] = A->matrix[k][l];
          col++;
        }
        row++;
      }
      double det = 0.0;
      *exit_status = s21_determinant(minor, &det);
      if (*exit_status == OK) {
        double sign = ((i + j) % 2 == 0) ? 1.0 : -1.0;
        result->matrix[i][j] = sign * det;
      } else {
        break;
      }
    }
    if (*exit_status != OK) {
      break;
    }
  }
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) {
    return INCORRECT;
  }
  if (A->rows <= 0 || A->columns <= 0 || A->rows != A->columns) {
    return CALC_ERROR;
  }

  int n = A->rows;
  int exit_status = s21_create_matrix(n, n, result);

  if (exit_status == OK) {
    if (n == 1) {
      result->matrix[0][0] = 1.0;
    } else {
      matrix_t minor = {0};
      exit_status = s21_create_matrix(n - 1, n - 1, &minor);
      if (exit_status == OK) {
        s21_get_matrix_algebraic_compl(A, &minor, result, n, &exit_status);
        s21_remove_matrix(&minor);
      }
      if (exit_status != OK) {
        s21_remove_matrix(result);
      }
    }
  }
  return exit_status;
}