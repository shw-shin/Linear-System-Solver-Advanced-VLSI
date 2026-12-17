// ELEC 522 Project 6 - back-substitution IP: solve R x = y (R upper triangular)
// File  : src/fpga_hls/p6_backsub.cpp   (HLS top: p6_backsub)
// Role  : R, y -> x  (third IP of the solver chain)
// Origin: NEW. Algorithm from
//         Reference/Ref_example/Project6_Linear_Solver_Notes/Iterative_Back_substitution_function.txt
//
// Column-oriented algorithm:
//     for j = n:-1:1
//         x(j) = y(j) / R(j,j)
//         y(1:j-1) = y(1:j-1) - R(1:j-1, j) * x(j)
// For the fixed 4x4 size the loops are fully unrolled: each step is one
// divide (or reciprocal-multiply) followed by up to 3 parallel MAC updates.
#include "p6_backsub.h"

int p6_backsub(const p6_word_t R_in[P6_N * P6_N],
               const p6_word_t y_in[P6_N],
               p6_word_t x_out[P6_N],
               int conv_mode) {
#pragma HLS INTERFACE m_axi port=R_in  offset=slave bundle=gmem depth=16
#pragma HLS INTERFACE m_axi port=y_in  offset=slave bundle=gmem depth=4
#pragma HLS INTERFACE m_axi port=x_out offset=slave bundle=gmem depth=4
#pragma HLS INTERFACE s_axilite port=R_in      bundle=CTRL
#pragma HLS INTERFACE s_axilite port=y_in      bundle=CTRL
#pragma HLS INTERFACE s_axilite port=x_out     bundle=CTRL
#pragma HLS INTERFACE s_axilite port=conv_mode bundle=CTRL
#pragma HLS INTERFACE s_axilite port=return    bundle=CTRL

    const bool pl_conv = (conv_mode != 0);

    p6_data_t R[P6_N][P6_N];
    p6_bs_acc_t yw[P6_N];
    p6_data_t x[P6_N];
#pragma HLS ARRAY_PARTITION variable=R complete dim=0
#pragma HLS ARRAY_PARTITION variable=yw complete dim=1
#pragma HLS ARRAY_PARTITION variable=x complete dim=1

    LoadR:
    for (int idx = 0; idx < P6_N * P6_N; ++idx) {
#pragma HLS PIPELINE II=1
        R[idx / P6_N][idx % P6_N] = p6_word_to_fixed(R_in[idx], pl_conv);
    }
    LoadY:
    for (int idx = 0; idx < P6_N; ++idx) {
#pragma HLS PIPELINE II=1
        yw[idx] = p6_word_to_fixed(y_in[idx], pl_conv);
    }

    int status = 0;
    Column:
    for (int j = P6_N - 1; j >= 0; --j) {
#pragma HLS UNROLL
        const p6_data_t diag = R[j][j];
        if (diag == 0) {
            status |= P6_BS_STATUS_SINGULAR;
            x[j] = 0;
        } else {
#if P6_BS_USE_RECIP
            const p6_bs_recip_t recip = p6_bs_num_t(1) / diag;
            x[j] = p6_data_t(yw[j] * recip);
#else
            x[j] = p6_data_t(p6_bs_num_t(yw[j]) / diag);
#endif
        }
        Update:
        for (int i = 0; i < P6_N; ++i) {
#pragma HLS UNROLL
            if (i < j) yw[i] = yw[i] - R[i][j] * x[j];
        }
    }

    StoreX:
    for (int idx = 0; idx < P6_N; ++idx) {
#pragma HLS PIPELINE II=1
        x_out[idx] = p6_fixed_to_word(x[idx], pl_conv);
    }
    return status;
}
