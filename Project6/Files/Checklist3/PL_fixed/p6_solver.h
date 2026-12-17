// ELEC 522 Project 6 - ARM-only 4x4 linear solver (Ax = b)
// File  : src/arm_Vitis/p6_solver.h  (identical copy in src/fpga_hls/)
// Role  : PS software solver (Givens QR -> Q^T b -> back-substitution).
//         arm_Vitis: the ARM-only baseline. fpga_hls: reference values for
//         tb_p6_chain.cpp.
// Origin: NEW. Givens order follows
//         Reference/Ref_Project5/Part1/fpga_hls/qrd_atsa_pe_top.cpp (ATSA order);
//         back-substitution follows
//         Reference/Ref_example/Project6_Linear_Solver_Notes/Iterative_Back_substitution_function.txt
//
//
// Same algorithm and step order as the FPGA path so intermediate values can be
// compared one to one:
//   1. Givens QR in the Project 5 ATSA elimination order
//      (row pairs (2,3)->(1,2)->(0,1) for column 0, (2,3)->(1,2) for column 1,
//       (2,3) for column 2).  T accumulates Q^T (P5 internal T matrix).
//   2. y = Q^T b
//   3. Column-oriented back-substitution
//      (see Origin above).
//
// Two builds of the same template:
//   - float                           : conversion method 2 ARM reference
//   - ap_fixed<16,4,AP_RND,AP_SAT>    : conversion method 1 ARM reference
//     (every stored value is rounded/saturated to 16 bits; products and sums
//      are evaluated exactly by ap_fixed and rounded once on assignment)
#ifndef P6_SOLVER_H
#define P6_SOLVER_H

#include <cmath>
#include "ap_fixed.h"

#define P6_SOLVER_N 4

typedef ap_fixed<16, 4, AP_RND, AP_SAT> fix16_t;   // interface / storage format
typedef ap_fixed<18, 2, AP_RND, AP_SAT> fixcs_t;   // Givens c, s (|c|,|s| <= 1)

// Per-type helpers ----------------------------------------------------------
template <typename T> struct SolverTraits;

template <> struct SolverTraits<float> {
    typedef float cs_t;
    static float  to_float(float v) { return v; }
    static void   rotation(float a, float b, float& r, cs_t& c, cs_t& s) {
        r = std::sqrt(a * a + b * b);
        if (r == 0.0f) { c = 1.0f; s = 0.0f; }
        else           { c = a / r; s = b / r; }
    }
    static float  divide(float num, float den) { return num / den; }
};

template <int W, int I> struct SolverTraits<ap_fixed<W, I, AP_RND, AP_SAT> > {
    typedef ap_fixed<W, I, AP_RND, AP_SAT> fix_t;
    typedef fixcs_t cs_t;
    static float  to_float(fix_t v) { return v.to_float(); }
    // sqrt is not native to ap_fixed on the ARM; evaluate the radius in float
    // and round it (and c, s) back to fixed point, which mirrors the MATLAB
    // emulation "exact rotation, quantize every stored value".
    static void   rotation(fix_t a, fix_t b, fix_t& r, cs_t& c, cs_t& s) {
        const float af = a.to_float(), bf = b.to_float();
        const float rf = std::sqrt(af * af + bf * bf);
        r = rf;
        if (rf == 0.0f) { c = 1; s = 0; }
        else            { c = af / rf; s = bf / rf; }
    }
    // Exact ap_fixed quotient with 12 extra fraction bits, rounded once.
    static fix_t divide(fix_t num, fix_t den) {
        typedef ap_fixed<40, 16> wide_t;
        const wide_t q = wide_t(num) / wide_t(den);
        return fix_t(q);
    }
};

// Accumulator for y = Q^T b (wide, rounded once at the output, like the IP).
template <typename T> struct AccType          { typedef T type; };
template <int W, int I> struct AccType<ap_fixed<W, I, AP_RND, AP_SAT> > { typedef ap_fixed<40, 10> type; };

template <typename T>
struct SolverResult {
    T QT[P6_SOLVER_N][P6_SOLVER_N];
    T R[P6_SOLVER_N][P6_SOLVER_N];
    T y[P6_SOLVER_N];
    T x[P6_SOLVER_N];
    bool singular;
};

// ATSA order: {upper row, lower row, pivot column}
static const int kGivensOrder[6][3] = {
    {2, 3, 0}, {1, 2, 0}, {0, 1, 0},
    {2, 3, 1}, {1, 2, 1},
    {2, 3, 2},
};

template <typename T>
void sw_qr_givens(const T A[P6_SOLVER_N][P6_SOLVER_N],
                  T QT[P6_SOLVER_N][P6_SOLVER_N], T R[P6_SOLVER_N][P6_SOLVER_N]) {
    typedef typename SolverTraits<T>::cs_t cs_t;
    const int n = P6_SOLVER_N;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            R[i][j]  = A[i][j];
            QT[i][j] = (i == j) ? T(1) : T(0);
        }
    for (int e = 0; e < 6; ++e) {
        const int u = kGivensOrder[e][0], l = kGivensOrder[e][1], p = kGivensOrder[e][2];
        T r; cs_t c, s;
        SolverTraits<T>::rotation(R[u][p], R[l][p], r, c, s);
        for (int j = p + 1; j < n; ++j) {
            const T ru = c * R[u][j] + s * R[l][j];
            const T rl = c * R[l][j] - s * R[u][j];
            R[u][j] = ru; R[l][j] = rl;
        }
        R[u][p] = r; R[l][p] = 0;
        for (int j = 0; j < n; ++j) {
            const T tu = c * QT[u][j] + s * QT[l][j];
            const T tl = c * QT[l][j] - s * QT[u][j];
            QT[u][j] = tu; QT[l][j] = tl;
        }
    }
}

template <typename T>
void sw_matvec(const T M[P6_SOLVER_N][P6_SOLVER_N], const T v[P6_SOLVER_N], T out[P6_SOLVER_N]) {
    typedef typename AccType<T>::type acc_t;
    for (int i = 0; i < P6_SOLVER_N; ++i) {
        acc_t sum = 0;
        for (int k = 0; k < P6_SOLVER_N; ++k) sum += M[i][k] * v[k];
        out[i] = T(sum);
    }
}

// Column-oriented back-substitution: solve x(j), then update y(0..j-1).
template <typename T>
bool sw_back_sub(const T R[P6_SOLVER_N][P6_SOLVER_N], const T y_in[P6_SOLVER_N], T x[P6_SOLVER_N]) {
    T yw[P6_SOLVER_N];
    for (int i = 0; i < P6_SOLVER_N; ++i) yw[i] = y_in[i];
    bool singular = false;
    for (int j = P6_SOLVER_N - 1; j >= 0; --j) {
        if (R[j][j] == T(0)) { singular = true; x[j] = 0; continue; }
        x[j] = SolverTraits<T>::divide(yw[j], R[j][j]);
        for (int i = 0; i < j; ++i) yw[i] = yw[i] - R[i][j] * x[j];
    }
    return !singular;
}

template <typename T>
void sw_solve(const T A[P6_SOLVER_N][P6_SOLVER_N], const T b[P6_SOLVER_N], SolverResult<T>& res) {
    sw_qr_givens<T>(A, res.QT, res.R);
    sw_matvec<T>(res.QT, b, res.y);
    res.singular = !sw_back_sub<T>(res.R, res.y, res.x);
}

#endif // P6_SOLVER_H
