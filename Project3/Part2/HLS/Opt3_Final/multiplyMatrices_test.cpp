#include <iostream>
#include <vector>
#include <stdio.h>
//#include <unistd.h>
//#include "xil_printf.h"
#include "multiplyMatrices_hw.h"

using namespace std;

// Matrix Multiplication Function for software
std::vector<std::vector<int>> multiplyMatrices_sw(
    const std::vector<std::vector<int>>& A,
    const std::vector<std::vector<int>>& B
) {
    int m = A.size();       // Number of rows of A
    int n = A[0].size();    // Number of columns of A (This must be same with numbers of rows of B)
    int k = B[0].size();    // Number of columns of B

    // Output Matrix C: make it to size of (m x k) and initialize 0
    std::vector<std::vector<int>> C(
        m, std::vector<int>(k, 0)
    );

    // Perform matrix multiplication using a triple loop
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < k; ++j) {
            for (int l = 0; l < n; ++l) {
                C[i][j] += A[i][l] * B[l][j];
            }
        }
    }

    return C;
}

int main(int argc, char **argv) {
    std::vector<std::vector<int>> mat_a = {
        {1,  2,  3,  4},
        {5,  6,  7,  8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };

    std::vector<std::vector<int>> mat_b = {
        {1, 0, 2, 1},
        {0, 1, 3, 2},
        {1, 1, 0, 3},
        {2, 0, 1, 1}
    };

    std::vector<std::vector<int>> vec_b = {
        {1, 0, 0, 0},
        {2, 0, 0, 0},
        {3, 0, 0, 0},
        {4, 0, 0, 0}
    };

    data_t hw_a[MATRIX_SIZE];
    data_t hw_b[MATRIX_SIZE];
    result_t hw_result[MATRIX_SIZE];

    // Flatten 2D matrices into 1D HLS arrays
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            hw_a[i * N + j] = mat_a[i][j];
            hw_b[i * N + j] = mat_b[i][j]; // mode 0
            // hw_b[i * N + j] = vec_b[i][j]; // mode 1
        }
    }

    // Software result
    std::vector<std::vector<int>> sw_result = multiplyMatrices_sw(mat_a, mat_b); // Matrix-matrix mode
    // std::vector<std::vector<int>> sw_result = multiplyMatrices_sw(mat_a, vec_b); // Matrix-vector mode
    
    int out_done = 0;

    // Always call the HLS top function
    multiplyMatrices_hw(
        hw_a,
        hw_b,
        hw_result,
        0,              // Matrix-matrix mode=0, Matrix-vector mode=1
        &out_done
    );

    int err_cnt = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int index = i * N + j;
            //printf("SW[%d][%d] = %d, HW = %d\r\n", i, j, sw_result[i][j], hw_result[index]);
            cout << "SW[" << i << "][" << j << "] = "
                 << sw_result[i][j]
                 << ", HW = " << hw_result[index] << endl;

            if (sw_result[i][j] != hw_result[index]) {
                err_cnt++;
            }
        }
    }

    if (out_done != 1) {
        cout << "ERROR: done was not asserted." << endl;
        err_cnt++;
    }

    if (err_cnt == 0) {
        cout << "Matrix-matrix test passed." << endl;
    } else {
        cout << "ERROR: " << err_cnt
             << " mismatches detected." << endl;
    }

    return err_cnt;
}