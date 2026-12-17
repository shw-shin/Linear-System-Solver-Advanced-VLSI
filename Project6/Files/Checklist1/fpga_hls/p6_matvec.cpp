// ELEC 522 Project 6 - matrix-vector IP: y = Q^T b
// File  : src/fpga_hls/p6_matvec.cpp   (HLS top: p6_matvec)
// Role  : Q^T, b -> y  (second IP of the solver chain)
// Origin: MODIFIED from Reference/Ref_Project3/Part2/HLS/Opt3_Final/multiplyMatrices_hw.cpp
//
// Changes from the P3 mode == 1 (matrix-vector) path:
//   - arrays moved from s_axilite to m_axi (DDR buffers chained between IPs)
//   - int -> ap_fixed<16,4> operands with a wide accumulator, rounded once
//   - vector port reduced to 4 elements (P3 used column 0 of a 16-word B)
//   - 32-bit word boundary with conv_mode (method 1 / method 2)
// The RowVector / ProductVector loop structure of P3 is kept.
#include "p6_matvec.h"

void p6_matvec(const p6_word_t M_in[P6_N * P6_N],
               const p6_word_t v_in[P6_N],
               p6_word_t y_out[P6_N],
               int conv_mode) {
#pragma HLS INTERFACE m_axi port=M_in  offset=slave bundle=gmem depth=16
#pragma HLS INTERFACE m_axi port=v_in  offset=slave bundle=gmem depth=4
#pragma HLS INTERFACE m_axi port=y_out offset=slave bundle=gmem depth=4
#pragma HLS INTERFACE s_axilite port=M_in      bundle=CTRL
#pragma HLS INTERFACE s_axilite port=v_in      bundle=CTRL
#pragma HLS INTERFACE s_axilite port=y_out     bundle=CTRL
#pragma HLS INTERFACE s_axilite port=conv_mode bundle=CTRL
#pragma HLS INTERFACE s_axilite port=return    bundle=CTRL

    const bool pl_conv = (conv_mode != 0);

    p6_data_t M[P6_N][P6_N];
    p6_data_t v[P6_N];
#pragma HLS ARRAY_PARTITION variable=M complete dim=2
#pragma HLS ARRAY_PARTITION variable=v complete dim=1

    // Input boundary (burst reads from DDR)
    LoadM:
    for (int idx = 0; idx < P6_N * P6_N; ++idx) {
#pragma HLS PIPELINE II=1
        M[idx / P6_N][idx % P6_N] = p6_word_to_fixed(M_in[idx], pl_conv);
    }
    LoadV:
    for (int idx = 0; idx < P6_N; ++idx) {
#pragma HLS PIPELINE II=1
        v[idx] = p6_word_to_fixed(v_in[idx], pl_conv);
    }

    // P3 mat-vec core: one row per iteration, MACs of a row in parallel.
    RowVector:
    for (int i = 0; i < P6_N; i++) {
#pragma HLS PIPELINE II=1
        p6_mv_acc_t sum = 0;
        ProductVector:
        for (int l = 0; l < P6_N; l++) {
            sum += M[i][l] * v[l];
        }
        y_out[i] = p6_fixed_to_word(p6_data_t(sum), pl_conv);   // single rounding
    }
}
