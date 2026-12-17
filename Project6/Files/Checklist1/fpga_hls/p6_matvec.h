// ELEC 522 Project 6 - matrix-vector IP declaration
// File  : src/fpga_hls/p6_matvec.h
// Role  : p6_matvec() prototype and accumulator type.
// Origin: NEW (P3 multiplyMatrices_hw.h interface was replaced).
#ifndef P6_MATVEC_H
#define P6_MATVEC_H

#include "p6_hls_common.h"

// Products are exact (32 bits, 24 fraction bits); 4-term sum needs 2 more bits.
typedef ap_fixed<34, 10> p6_mv_acc_t;

// M_in: row-major 4x4 (Q^T from the QRD IP), v_in: b, y_out: Q^T b.
void p6_matvec(const p6_word_t M_in[P6_N * P6_N],
               const p6_word_t v_in[P6_N],
               p6_word_t y_out[P6_N],
               int conv_mode);

#endif
