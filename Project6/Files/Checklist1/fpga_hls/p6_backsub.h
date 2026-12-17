// ELEC 522 Project 6 - back-substitution IP declaration
// File  : src/fpga_hls/p6_backsub.h
// Role  : p6_backsub() prototype, internal types, divide/reciprocal option.
// Origin: NEW.
#ifndef P6_BACKSUB_H
#define P6_BACKSUB_H

#include "p6_hls_common.h"

// Division strategy (synthesize both and compare area/latency):
//   P6_BS_USE_RECIP = 0 : x(j) = y(j) / R(j,j)          (4 dividers or 1 shared)
//   P6_BS_USE_RECIP = 1 : x(j) = y(j) * (1 / R(j,j))    (reciprocal + multiply)
#ifndef P6_BS_USE_RECIP
#define P6_BS_USE_RECIP 0
#endif

// Running y updates stay wide (dataset 2 reaches 5.82, only 1.38x below the
// <16,4> limit), so only x is rounded to the 16-bit format.
typedef ap_fixed<32, 8, AP_RND, AP_SAT>  p6_bs_acc_t;
typedef ap_fixed<28, 8>                  p6_bs_num_t;   // 20 fraction bits for the quotient
typedef ap_fixed<24, 8, AP_RND, AP_SAT>  p6_bs_recip_t; // 1/R(j,j), 16 fraction bits

#define P6_BS_STATUS_SINGULAR 0x1

// R_in: row-major upper-triangular 4x4, y_in: Q^T b, x_out: solution.
// Returns a status word (bit 0 = some |R(j,j)| == 0, that x(j) is forced to 0).
int p6_backsub(const p6_word_t R_in[P6_N * P6_N],
               const p6_word_t y_in[P6_N],
               p6_word_t x_out[P6_N],
               int conv_mode);

#endif
