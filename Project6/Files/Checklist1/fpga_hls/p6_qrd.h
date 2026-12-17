// ELEC 522 Project 6 - QRD IP declaration
// File  : src/fpga_hls/p6_qrd.h
// Role  : p6_qrd() prototype (32-bit word ports + conv_mode).
// Origin: MODIFIED from Reference/Ref_Project5/Part1/fpga_hls/qrd_atsa_pe_top.h
#ifndef P6_QRD_H
#define P6_QRD_H

#include "qrd_cordic_internal.h"
#include "p6_hls_common.h"

static const int QRD_ATSA_PE_N = P6_N;

// A_in, QT_out, R_out: row-major 4x4, one 32-bit word per element.
void p6_qrd(const p6_word_t A_in[P6_N * P6_N],
            p6_word_t QT_out[P6_N * P6_N],
            p6_word_t R_out[P6_N * P6_N],
            int conv_mode);

#endif
