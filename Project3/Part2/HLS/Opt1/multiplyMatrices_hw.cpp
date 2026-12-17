#include "multiplyMatrices_hw.h"

void multiplyMatrices_hw(
    data_t A[MATRIX_SIZE],
    data_t B[MATRIX_SIZE],
    result_t C[MATRIX_SIZE],
    int mode,
    int *done
) {
#pragma HLS INTERFACE mode=s_axilite port=A
#pragma HLS INTERFACE mode=s_axilite port=B
#pragma HLS INTERFACE mode=s_axilite port=C
#pragma HLS INTERFACE mode=s_axilite port=mode
#pragma HLS INTERFACE mode=s_axilite port=done
#pragma HLS INTERFACE mode=s_axilite port=return

    // Clear all outputs
    Clear:
    for (int index = 0; index < MATRIX_SIZE; index++) {
        #pragma HLS PIPELINE off
        C[index] = 0;
    }

    if (mode == 0) {
        // Matrix-matrix multiplication
        Row:
        for (int i = 0; i < N; i++) {
            #pragma HLS PIPELINE off
            Col:
            for (int j = 0; j < N; j++) {
                #pragma HLS PIPELINE off
                result_t sum = 0;
                Product:
                for (int l = 0; l < N; l++) {
                    #pragma HLS PIPELINE II=1
                    // II stands for Initiation Interval, which means that start new loop iteration every clk, if possible
                    sum += A[i * N + l] * B[l * N + j]; // sum_new = sum_old + product;
                }
                C[i * N + j] = sum;
            }
        }
    } else if (mode == 1) {
        // Matrix-vector multiplication
        // The vector is stored in the first column of B.
        RowVector:
        for (int i = 0; i < N; i++) {
            #pragma HLS PIPELINE off
            result_t sum = 0;
            ProductVector:
            for (int l = 0; l < N; l++) {
                #pragma HLS PIPELINE II=1
                sum += A[i * N + l] * B[l * N];
            }
            // Store the vector result in the first column of C.
            C[i * N] = sum;
        }
    }
    *done = 1;
}