#include "s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (A == NULL || result == NULL) {
    return INCORRECT;
  }

  if (A->rows <= 0 || A->columns <= 0) {
    return INCORRECT;
  }

  if (A->rows != A->columns) {
    return CALC_ERROR;
  }

  double det = 0.0;
  int exit_status = s21_determinant(A, &det);

  if (exit_status == OK && fabs(det) < 1e-7) {
    exit_status = CALC_ERROR;
  }

  if (exit_status == OK) {
    matrix_t complements;
    exit_status = s21_calc_complements(A, &complements);

    if (exit_status == OK) {
      matrix_t transposed;
      exit_status = s21_transpose(&complements, &transposed);

      if (exit_status == OK) {
        exit_status = s21_mult_number(&transposed, 1.0 / det, result);

        s21_remove_matrix(&transposed);
      }
      s21_remove_matrix(&complements);
    }
  }

  return exit_status;
}