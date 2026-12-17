// ELEC 522 Project 6 - shared HLS definitions for the three IPs
// (QRD, matrix-vector, back-substitution).
// File  : src/fpga_hls/p6_hls_common.h
// Role  : data type ap_fixed<16,4> (= P5 data_t), 32-bit DDR word, and the
//         conv_mode word<->fixed conversion functions used by all three IPs.
// Origin: NEW. Conversion methods follow
//         Reference/Ref_example/2026_t_fixed_PS_conv (method 1) and
//         Reference/Ref_example/2026_t_fixed_PL_conv (method 2).
//
// Every DDR buffer is an array of 32-bit words.  The conv_mode register selects
// how a word is interpreted at the IP boundary; the compute core is identical:
//   conv_mode = 0 (method 1, PS conversion): low 16 bits = ap_fixed<16,4> raw bits
//   conv_mode = 1 (method 2, PL conversion): word = IEEE-754 float bits,
//                 converted to/from ap_fixed<16,4> inside the PL
#ifndef P6_HLS_COMMON_H
#define P6_HLS_COMMON_H

#include <ap_fixed.h>
#include <ap_int.h>
#include <stdint.h>

#define P6_N 4

typedef ap_fixed<16, 4, AP_RND, AP_SAT> p6_data_t;   // = P5 data_t
typedef uint32_t p6_word_t;                           // DDR word

static inline float p6_bits_to_float(uint32_t w) {
    union { uint32_t u; float f; } c;
    c.u = w;
    return c.f;
}

static inline uint32_t p6_float_to_bits(float f) {
    union { uint32_t u; float f; } c;
    c.f = f;
    return c.u;
}

// IP input boundary: 32-bit word -> ap_fixed<16,4>
static inline p6_data_t p6_word_to_fixed(p6_word_t w, bool pl_conv) {
#pragma HLS INLINE
    p6_data_t v;
    if (pl_conv) {
        v = p6_bits_to_float(w);                     // float -> fixed (AP_RND, AP_SAT)
    } else {
        v.range(15, 0) = ap_uint<16>(w & 0xFFFFu);   // raw Q4.12 bits
    }
    return v;
}

// IP output boundary: ap_fixed<16,4> -> 32-bit word
static inline p6_word_t p6_fixed_to_word(p6_data_t v, bool pl_conv) {
#pragma HLS INLINE
    if (pl_conv) {
        return p6_float_to_bits(v.to_float());
    }
    // Sign-extend the raw bits so the PS can read the low 16 bits or the whole word.
    const ap_int<16> raw = v.range(15, 0);
    return (p6_word_t)(int32_t)raw;
}

#endif // P6_HLS_COMMON_H
