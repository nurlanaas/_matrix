#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int error = 0;
  if (result == NULL || rows <= 0 || columns <= 0) {
    return 1;
  }
  result->matrix = malloc(rows * sizeof(double *));
  for (int i = 0; i < rows; i++) {
    result->matrix[i] = calloc(columns, sizeof(double));
  }
  result->rows = rows;
  result->columns = columns;
  return error;
}

void s21_remove_matrix(matrix_t *A) {
  if (A == NULL) {
    return;
  }
  for (int i = 0; i < A->rows && A->matrix != NULL; i++) {
    free(A->matrix[i]);
  }
  if (A->matrix != NULL) free(A->matrix);
  A->matrix = NULL;
  A->rows = 0;
  A->columns = 0;
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int ans = SUCCESS;
  if ((A->rows == B->rows && A->columns == B->columns) != 1) {
    ans = FAILURE;
  }
  for (int i = 0; i < A->rows && ans == SUCCESS; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (compare(A->matrix[i][j], B->matrix[i][j]) == 0) {
        ans = FAILURE;
      }
    }
  }
  return ans;
}

int compare(double a, double b) {
  int ans = 1;
  if (a < 0 && b < 0) {
    a = -a;
    b = -b;
  } else if (a < 0) {
    ans = 0;
  } else if (b < 0) {
    ans = 0;
  }
  if (ans == 1 &&
      (long long int)a * pow(10, 7) != (long long int)b * pow(10, 7)) {
    ans = 0;
  }
  return ans;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int error = 0;
  if (result == NULL || A == NULL || B == NULL || A->matrix == NULL ||
      B->matrix == NULL || A->rows <= 0 || B->rows <= 0 || A->columns <= 0 ||
      B->columns <= 0) {
    error = INCORRECT_MATRIX;
    return error;
  }
  if ((A->rows != B->rows) || (A->columns != B->columns)) {
    error = CALCULATION_ERROR;
    return error;
  }
  s21_create_matrix(A->rows, B->columns, result);
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
    }
  }
  return error;
}
int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int error = 0;
  if (result == NULL || A == NULL || B == NULL || A->matrix == NULL ||
      B->matrix == NULL || A->rows <= 0 || B->rows <= 0 || A->columns <= 0 ||
      B->columns <= 0) {
    error = INCORRECT_MATRIX;
    return error;
  }
  if ((A->rows != B->rows) || (A->columns != B->columns)) {
    error = CALCULATION_ERROR;
    return error;
  }
  s21_create_matrix(A->rows, B->columns, result);
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
    }
  }
  return error;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  int error = 0;
  if (A == NULL || result == NULL || A->matrix == NULL || A->rows <= 0 ||
      A->columns <= 0) {
    error = INCORRECT_MATRIX;
    return error;
  }
  s21_create_matrix(A->rows, A->columns, result);
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] * number;
    }
  }
  return error;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int error = 0;
  if (result == NULL || A == NULL || B == NULL || A->matrix == NULL ||
      B->matrix == NULL || A->rows <= 0 || B->rows <= 0 || A->columns <= 0 ||
      B->columns <= 0) {
    error = INCORRECT_MATRIX;
    return error;
  }
  if (A->columns != B->rows) {
    error = CALCULATION_ERROR;
    return error;
  }
  s21_create_matrix(A->rows, B->columns, result);
  for (int i = 0; i < A->rows && i < result->rows; i++) {
    for (int j = 0; j < B->columns && j < result->columns; j++) {
      result->matrix[i][j] = answer(*A, *B, i, j);
    }
  }
  return error;
}

double answer(matrix_t A, matrix_t B, int i, int j) {
  double res = 0;
  for (int k = 0; k < A.columns && k < B.rows; k++) {
    res += A.matrix[i][k] * B.matrix[k][j];
  }
  return res;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  int error = 0;
  if (A == NULL || result == NULL || A->matrix == NULL || A->rows <= 0 ||
      A->columns <= 0) {
    error = INCORRECT_MATRIX;
    return error;
  }
  s21_create_matrix(A->columns, A->rows, result);
  for (int i = 0; i < A->columns && i < result->rows; i++) {
    for (int j = 0; j < A->rows && j < result->columns; j++) {
      result->matrix[i][j] = A->matrix[j][i];
    }
  }
  return error;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int error = 0;
  if (A == NULL || A->matrix == NULL || A->rows <= 0 || A->columns <= 0) {
    error = INCORRECT_MATRIX;
    return error;
  }
  if (A->rows != A->columns) {
    error = CALCULATION_ERROR;
    return error;
  }
  matrix_t temp = {0};
  s21_create_matrix(A->rows, A->columns, result);
  if (A->rows == 1) {
    result->matrix[0][0] = 1;
  }
  for (int i = 0; i < A->rows && A->rows > 1; i++) {
    for (int j = 0; j < A->columns; j++) {
      s21_create_matrix(A->rows - 1, A->columns - 1, &temp);
      cross_out_matrix(i, j, *A, &temp);
      result->matrix[i][j] =
          pow(-1, i + 1 + j + 1) * s21_temp_determinant(temp);
      s21_remove_matrix(&temp);
    }
  }
  return error;
}

int s21_determinant(matrix_t *A, double *result) {
  int error = 0;
  if (A == NULL || A->matrix == NULL || A->rows <= 0 || A->columns <= 0) {
    error = INCORRECT_MATRIX;
    return error;
  }
  if (A->rows != A->columns) {
    error = CALCULATION_ERROR;
    return error;
  } else {
    *result = s21_temp_determinant(*A);
  }
  return error;
}

double s21_temp_determinant(matrix_t A) {
  double ans = 0;
  if (A.rows == 1) {
    ans = A.matrix[0][0];
  }
  if (A.rows == 2) {
    ans = A.matrix[0][0] * A.matrix[1][1] - A.matrix[0][1] * A.matrix[1][0];
  } else if (A.rows > 2) {
    int flag = 0;
    matrix_t temp = {0};
    for (int i = 0; i < A.rows; i++) {
      flag = 1;
      if (i % 2 == 1) flag = -1;
      s21_create_matrix(A.rows - 1, A.columns - 1, &temp);
      cross_out_matrix(i, 0, A, &temp);
      ans += flag * A.matrix[i][0] * s21_temp_determinant(temp);
      s21_remove_matrix(&temp);
    }
  }
  return ans;
}

void cross_out_matrix(int i, int j, matrix_t A, matrix_t *temp) {
  for (int m = 0; m < A.columns; m++) {
    for (int k = 0; k < A.rows; k++) {
      if (k > i && m > j) {
        temp->matrix[k - 1][m - 1] = A.matrix[k][m];
      } else if (k < i && m > j) {
        temp->matrix[k][m - 1] = A.matrix[k][m];
      } else if (k > i && m < j) {
        temp->matrix[k - 1][m] = A.matrix[k][m];
      } else if (k < i && m < j) {
        temp->matrix[k][m] = A.matrix[k][m];
      }
    }
  }
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int error = 0;
  if (A == NULL || A->matrix == NULL || A->rows <= 0 || A->columns <= 0) {
    error = INCORRECT_MATRIX;
    return error;
  }
  if ((A->rows != A->columns)) {
    error = CALCULATION_ERROR;
    return error;
  }
  double determinant = s21_temp_determinant(*A);
  if (determinant == 0.0) {
    error = CALCULATION_ERROR;
  } else {
    matrix_t calc = {0};
    s21_calc_complements(A, &calc);  // calc = M.
    matrix_t calc_trans = {0};
    s21_transpose(&calc, &calc_trans);  // calc_tranc = M^T.
    s21_mult_number(&calc_trans, 1 / determinant, result);
    s21_remove_matrix(&calc);
    s21_remove_matrix(&calc_trans);
  }
  return error;
}
