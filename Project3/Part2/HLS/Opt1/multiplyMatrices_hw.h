#ifndef MULTIPLY_MATRICES_HW_H
#define MULTIPLY_MATRICES_HW_H

#include <cmath>
using namespace std;

#define N 4
#define MATRIX_SIZE 16

typedef int data_t;
typedef int result_t;

void multiplyMatrices_hw(
    data_t A[MATRIX_SIZE],
    data_t B[MATRIX_SIZE],
    result_t C[MATRIX_SIZE],
    int mode,
    int *done
);

#endif