#include "s21_matrix.h"
#define row 1
#define col 2
void copy(matrix_t *a, double b[row][col]) {
  for (int i = 0; i < a->rows; i++) {
    for (int j = 0; j < a->columns; j++) {
      a->matrix[i][j] = b[i][j];
    }
  }
}

void print_matrix(matrix_t *a) {
  for (int i = 0; i < a->rows; i++) {
    for (int j = 0; j < a->columns; j++) {
      printf("%f ", a->matrix[i][j]);
    }
    printf("\n");
  }
}

int main() {
  matrix_t a = {0};
  matrix_t d = {0};
  matrix_t res = {0};
  int error = s21_create_matrix(row, col, &a);
  s21_create_matrix(row, col, &d);
  // s21_create_matrix(row, col, &result);
  printf("%d\n", error);
  // double b[row][col] = {
  //     {1,0, 2,-1},
  //     {2,0,-2, 1},
  //     {3,1,3,1},
  //     {4, -1, 1, 2},
  // };
  //     double b[row][col] = {
  //     {-1, 2,5},
  //     {7,-4,3},
  //     {-5, 0, 10},
  // };
  double b[row][col] = {
      {1, 2},
  };
  copy(&a, b);

  double c[row][col] = {
      {2.8, 5.6},
  };
  copy(&d, c);

  // Test values (1 from 11):
  // A (1 x 2):
  //    1.00    2.00

  // B (2 x 3):
  //    3.00    6.00    9.00
  //   15.00   18.00   21.00

  // result_act (0 x 0):

  // result_exp (1 x 3):
  //   33.00   42.00   51.00

  // return_act = 2
  // return_exp = 0

  int result = s21_sum_matrix(&a, &d, &res);
  print_matrix(&res);

  printf("result %d\n", result);
}