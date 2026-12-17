// ELEC 522 Project 6 - QRD IP (Project 5 CORDIC ATSA QRD, reused)
// File  : src/fpga_hls/p6_qrd.cpp   (HLS top: p6_qrd)
// Role  : A -> Q^T, R  (first IP of the solver chain)
// Origin: MODIFIED from Reference/Ref_Project5/Part1/fpga_hls/qrd_atsa_pe_top.cpp
//
// The ATSA PE structure below (vectoring PEs, triangular R mesh, 3x4 Q mesh,
// skewed input load) is copied unchanged from Project 5 qrd_atsa_pe_top.cpp.
// Project 6 changes are limited to the top-level boundary:
//   1. DDR buffers are 32-bit words with a conv_mode register (method 1 / 2).
//   2. Q^T (the internal T matrix) is written directly, without the P5
//      transpose, so the matrix-vector IP can read it from DDR as-is.
#include "p6_qrd.h"

namespace {

const int N = QRD_ATSA_PE_N;
const int NUM_GIVENS = 6;

// A template specialization is one statically placed PE. The three vectoring
// cells sit on the diagonal of the 3+2+1 R-generation mesh.
template <int PE_ID>
void atsa_vectoring_pe(data_t x, data_t y, data_t& radius,
                       data_t& residual, data_t& theta) {
#pragma HLS inline off
    cordic_vectoring(x, y, radius, residual, theta);
}

// Six distinct scalar rotation PEs occupy the strict upper triangle:
// (pivot column, data column) = (0,1..3), (1,2..3), (2,3).
template <int PE_ID>
void atsa_r_rotation_pe(data_t x, data_t y, data_t theta,
                        data_t& x_out, data_t& y_out) {
#pragma HLS inline off
    data_t residual = 0;
    cordic_rotation(x, y, theta, x_out, y_out, residual);
}

// Separate Q-generation array from lecture slides 55–56: three rows by four
// columns of rotation cells. The last Q row is carried through the lower
// boundary of the array; all 12 cells are explicit specializations.
template <int PE_ID>
void atsa_q_rotation_pe(data_t x, data_t y, data_t theta,
                        data_t& x_out, data_t& y_out) {
#pragma HLS inline off
    data_t residual = 0;
    cordic_rotation(x, y, theta, x_out, y_out, residual);
}

// Input tokens are read in the anti-diagonal order drawn on lecture slide 48.
// The matrix registers are the PE boundary storage; individual cells below
// receive only their scalar operand pair and angle.
void load_input_skewed(const data_t A_in[N][N], data_t A[N][N]) {
    for (int diagonal = 0; diagonal <= 2 * (N - 1); ++diagonal) {
        for (int row = 0; row < N; ++row) {
#pragma HLS PIPELINE II=1
            const int col = diagonal - row;
            if (col >= 0 && col < N) {
                A[row][col] = A_in[row][col];
            }
        }
    }
}

// One vectoring token enters the diagonal PE for this pivot column. Its angle
// is broadcast horizontally to the statically connected rotation cells.
// Route one row-pair token through the row of the triangular R mesh. These
// fixed call sites describe the actual 3, 2, and 1 rotation-cell rows.
void r_mesh_row_0(data_t A[N][N], int upper, int lower, data_t theta) {
    data_t x1, y1, x2, y2, x3, y3;
    atsa_r_rotation_pe<0>(A[upper][1], A[lower][1], theta, x1, y1);
    atsa_r_rotation_pe<1>(A[upper][2], A[lower][2], theta, x2, y2);
    atsa_r_rotation_pe<2>(A[upper][3], A[lower][3], theta, x3, y3);
    A[upper][1] = x1; A[lower][1] = y1;
    A[upper][2] = x2; A[lower][2] = y2;
    A[upper][3] = x3; A[lower][3] = y3;
}

void r_mesh_row_1(data_t A[N][N], int upper, int lower, data_t theta) {
    data_t x2, y2, x3, y3;
    atsa_r_rotation_pe<3>(A[upper][2], A[lower][2], theta, x2, y2);
    atsa_r_rotation_pe<4>(A[upper][3], A[lower][3], theta, x3, y3);
    A[upper][2] = x2; A[lower][2] = y2;
    A[upper][3] = x3; A[lower][3] = y3;
}

void r_mesh_row_2(data_t A[N][N], int upper, int lower, data_t theta) {
    data_t x3, y3;
    atsa_r_rotation_pe<5>(A[upper][3], A[lower][3], theta, x3, y3);
    A[upper][3] = x3; A[lower][3] = y3;
}

// Apply one saved Givens angle to the identity-side operands. Physical Q PE
// row is selected by the upper row of the Givens pair; columns run across the
// full four-element row, matching the extra rectangular Q array in slide 56.
template <int UPPER>
void q_mesh_row(data_t T[N][N], data_t theta) {
    const int upper = UPPER;
    const int lower = UPPER + 1;
    data_t x0, y0, x1, y1, x2, y2, x3, y3;
    if (UPPER == 0) {
        atsa_q_rotation_pe<0>(T[upper][0], T[lower][0], theta, x0, y0);
        atsa_q_rotation_pe<1>(T[upper][1], T[lower][1], theta, x1, y1);
        atsa_q_rotation_pe<2>(T[upper][2], T[lower][2], theta, x2, y2);
        atsa_q_rotation_pe<3>(T[upper][3], T[lower][3], theta, x3, y3);
    } else if (UPPER == 1) {
        atsa_q_rotation_pe<4>(T[upper][0], T[lower][0], theta, x0, y0);
        atsa_q_rotation_pe<5>(T[upper][1], T[lower][1], theta, x1, y1);
        atsa_q_rotation_pe<6>(T[upper][2], T[lower][2], theta, x2, y2);
        atsa_q_rotation_pe<7>(T[upper][3], T[lower][3], theta, x3, y3);
    } else {
        atsa_q_rotation_pe<8>(T[upper][0], T[lower][0], theta, x0, y0);
        atsa_q_rotation_pe<9>(T[upper][1], T[lower][1], theta, x1, y1);
        atsa_q_rotation_pe<10>(T[upper][2], T[lower][2], theta, x2, y2);
        atsa_q_rotation_pe<11>(T[upper][3], T[lower][3], theta, x3, y3);
    }
    T[upper][0] = x0; T[lower][0] = y0;
    T[upper][1] = x1; T[lower][1] = y1;
    T[upper][2] = x2; T[lower][2] = y2;
    T[upper][3] = x3; T[lower][3] = y3;
}

template <int PIVOT_COL>
void atsa_pivot_token(data_t A[N][N], data_t& theta_out, int upper, int lower) {
    data_t radius = 0;
    data_t residual = 0;
    data_t theta = 0;
    atsa_vectoring_pe<PIVOT_COL>(A[upper][PIVOT_COL], A[lower][PIVOT_COL],
                                 radius, residual, theta);
    A[upper][PIVOT_COL] = radius;
    A[lower][PIVOT_COL] = residual;

    if (PIVOT_COL == 0)
        r_mesh_row_0(A, upper, lower, -theta);
    else if (PIVOT_COL == 1)
        r_mesh_row_1(A, upper, lower, -theta);
    else
        r_mesh_row_2(A, upper, lower, -theta);
    theta_out = -theta;
}

} // namespace

void p6_qrd(const p6_word_t A_in[N * N],
            p6_word_t QT_out[N * N],
            p6_word_t R_out[N * N],
            int conv_mode) {
#pragma HLS INTERFACE m_axi port=A_in   offset=slave bundle=data depth=16
#pragma HLS INTERFACE m_axi port=QT_out offset=slave bundle=qmem depth=16
#pragma HLS INTERFACE m_axi port=R_out  offset=slave bundle=rmem depth=16
#pragma HLS INTERFACE s_axilite port=A_in      bundle=CTRL
#pragma HLS INTERFACE s_axilite port=QT_out    bundle=CTRL
#pragma HLS INTERFACE s_axilite port=R_out     bundle=CTRL
#pragma HLS INTERFACE s_axilite port=conv_mode bundle=CTRL
#pragma HLS INTERFACE s_axilite port=return    bundle=CTRL

    const bool pl_conv = (conv_mode != 0);

    data_t A_fix[N][N];
    data_t A[N][N];
    data_t T[N][N];
    data_t angle[NUM_GIVENS];
#pragma HLS ARRAY_PARTITION variable=A_fix complete dim=0
#pragma HLS ARRAY_PARTITION variable=A complete dim=0
#pragma HLS ARRAY_PARTITION variable=T complete dim=0
#pragma HLS ARRAY_PARTITION variable=angle complete dim=1

    // P6 input boundary: 32-bit DDR word -> ap_fixed<16,4> (conv_mode).
    for (int idx = 0; idx < N * N; ++idx) {
#pragma HLS PIPELINE II=1
        A_fix[idx / N][idx % N] = p6_word_to_fixed(A_in[idx], pl_conv);
    }

    // ---- Project 5 ATSA core (unchanged) ----
    load_input_skewed(A_fix, A);
    for (int row = 0; row < N; ++row) {
        for (int col = 0; col < N; ++col) {
#pragma HLS PIPELINE II=1
            T[row][col] = (row == col) ? data_t(1) : data_t(0);
        }
    }

    int event = 0;
    data_t theta = 0;
    atsa_pivot_token<0>(A, theta, 2, 3);
    angle[event++] = theta;
    atsa_pivot_token<0>(A, theta, 1, 2);
    angle[event++] = theta;
    atsa_pivot_token<0>(A, theta, 0, 1);
    angle[event++] = theta;

    atsa_pivot_token<1>(A, theta, 2, 3);
    angle[event++] = theta;
    atsa_pivot_token<1>(A, theta, 1, 2);
    angle[event++] = theta;

    atsa_pivot_token<2>(A, theta, 2, 3);
    angle[event] = theta;

    q_mesh_row<2>(T, angle[0]);
    q_mesh_row<1>(T, angle[1]);
    q_mesh_row<0>(T, angle[2]);
    q_mesh_row<2>(T, angle[3]);
    q_mesh_row<1>(T, angle[4]);
    q_mesh_row<2>(T, angle[5]);
    // ---- end of Project 5 core ----

    // P6 output boundary: R and Q^T (= T, no transpose) -> 32-bit DDR words.
    for (int idx = 0; idx < N * N; ++idx) {
#pragma HLS PIPELINE II=1
        R_out[idx]  = p6_fixed_to_word(A[idx / N][idx % N], pl_conv);
        QT_out[idx] = p6_fixed_to_word(T[idx / N][idx % N], pl_conv);
    }
}
