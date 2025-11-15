#ifndef MATRIX
#define MATRIX
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct matrix_struct {
  double **matrix;
  int rows;     // строчки
  int columns;  // столбцы
} matrix_t;

int s21_create_matrix(int rows, int columns, matrix_t *result);
void s21_remove_matrix(matrix_t *A);

#define SUCCESS 1
#define FAILURE 0

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2
int s21_eq_matrix(matrix_t *A, matrix_t *B);
int compare(double a, double b);

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int s21_mult_number(matrix_t *A, double number, matrix_t *result);
int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
double answer(matrix_t A, matrix_t B, int i, int j);
int s21_transpose(matrix_t *A, matrix_t *result);
int s21_calc_complements(matrix_t *A, matrix_t *result);
int s21_determinant(matrix_t *A, double *result);
double s21_temp_determinant(matrix_t A);
void cross_out_matrix(int i, int j, matrix_t A, matrix_t *temp);
int s21_inverse_matrix(matrix_t *A, matrix_t *result);
#endif