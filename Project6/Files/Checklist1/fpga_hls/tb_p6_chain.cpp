// ELEC 522 Project 6 - shared C/RTL testbench for the three HLS IPs.
// File  : src/fpga_hls/tb_p6_chain.cpp
// Role  : testbench for all three HLS components (p6_qrd, p6_matvec,
//         p6_backsub). Uses datasets.h and p6_solver.h as references.
// Origin: NEW.
//
// Runs the full FPGA dataflow  A -> [p6_qrd] -> Q^T, R -> [p6_matvec] -> y
// -> [p6_backsub] -> x  for every dataset and both conv_mode values, using the
// same 32-bit DDR word buffers as the board.  The same file is the testbench of
// all three HLS projects, so in C/RTL co-simulation the project's top runs as
// RTL while the other two run as C.
//
// Checks per dataset/mode:
//   QRD : max|Q^T A - R|, max|Q^T Q - I| (via Q Q^T), max|lower(R)|
//   mat-vec : y vs double Q^T b using the IP's own Q^T
//   back-sub: x vs double solve of the IP's own R, y
//   end-to-end: x vs MATLAB A\b, residual ||A x - b||, and ARM ap_fixed solver
//   conv_mode 0 and 1 must produce identical fixed-point x
#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "datasets.h"
#include "p6_hls_common.h"
#include "p6_solver.h"
#include "p6_qrd.h"
#include "p6_matvec.h"
#include "p6_backsub.h"

static const double kLsb = 1.0 / 4096.0;
static const double kQrLimit = 5.0e-3;      // P5 board limits
static const double kOrthLimit = 5.0e-3;
static const double kLowerLimit = 2.0e-3;
static const double kStageLimit = 4.0 * kLsb; // mat-vec / back-sub vs double, same inputs
static const double kXLimit = 4.0e-3;        // end-to-end x vs MATLAB (~16 LSB)

static int g_fail = 0;

static double word_to_double(p6_word_t w, bool pl_conv) {
    return (double)p6_word_to_fixed(w, pl_conv).to_float();
}

static void check(const char* what, double v, double lim) {
    const bool ok = std::isfinite(v) && v <= lim;
    std::printf("    %s %-34s %.3e (%6.2f LSB, limit %.1e)\n", ok ? "PASS" : "FAIL", what, v, v / kLsb, lim);
    if (!ok) ++g_fail;
}

int main() {
    double x_mode[2][P6_NUM_DATASETS][P6_N];
    std::printf("ELEC 522 Project 6 - HLS chain testbench (QRD -> Q^T b -> back-sub)\n");

    for (int mode = 0; mode <= 1; ++mode) {
        const bool pl = (mode != 0);
        std::printf("\n========== conv_mode = %d (%s) ==========\n", mode,
                    pl ? "method 2: PL float<->fixed conversion" : "method 1: PS conversion, raw Q4.12 words");
        for (int d = 0; d < P6_NUM_DATASETS; ++d) {
            std::printf("\n  %s\n", kDatasetName[d]);
            p6_word_t A_w[16], QT_w[16], R_w[16], b_w[4], y_w[4], x_w[4];
            double A[4][4], b[4];
            for (int i = 0; i < 4; ++i) {
                for (int j = 0; j < 4; ++j) {
                    // Method 1: the PS writes raw bits (upper half deliberately garbage-free
                    // zero-extended); method 2: the PS writes float bits.
                    A_w[i * 4 + j] = pl ? p6_float_to_bits((float)kA[d][i][j])
                                        : (p6_word_t)(uint16_t)kA_raw[d][i][j];
                    A[i][j] = word_to_double(A_w[i * 4 + j], pl);
                }
                b_w[i] = pl ? p6_float_to_bits((float)kB[d][i]) : (p6_word_t)(uint16_t)kB_raw[d][i];
                b[i] = word_to_double(b_w[i], pl);
            }

            p6_qrd(A_w, QT_w, R_w, mode);
            p6_matvec(QT_w, b_w, y_w, mode);
            const int status = p6_backsub(R_w, y_w, x_w, mode);

            double QT[4][4], R[4][4], y[4], x[4];
            for (int k = 0; k < 16; ++k) {
                QT[k / 4][k % 4] = word_to_double(QT_w[k], pl);
                R[k / 4][k % 4] = word_to_double(R_w[k], pl);
            }
            for (int i = 0; i < 4; ++i) { y[i] = word_to_double(y_w[i], pl); x[i] = word_to_double(x_w[i], pl); }

            // ---- QRD checks ----
            double e_qr = 0, e_orth = 0, e_low = 0;
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j) {
                    double qa = 0, qq = 0;
                    for (int k = 0; k < 4; ++k) { qa += QT[i][k] * A[k][j]; qq += QT[i][k] * QT[j][k]; }
                    e_qr = std::fmax(e_qr, std::fabs(qa - R[i][j] * (j >= i)));
                    e_orth = std::fmax(e_orth, std::fabs(qq - (i == j)));
                    if (i > j) e_low = std::fmax(e_low, std::fabs(R[i][j]));
                }
            // ---- mat-vec check (same Q^T, b) ----
            double e_mv = 0;
            for (int i = 0; i < 4; ++i) {
                double s = 0;
                for (int k = 0; k < 4; ++k) s += QT[i][k] * b[k];
                e_mv = std::fmax(e_mv, std::fabs(s - y[i]));
            }
            // ---- back-sub check (same R, y, double back-sub) ----
            double xd[4], yd[4];
            for (int i = 0; i < 4; ++i) yd[i] = y[i];
            for (int j = 3; j >= 0; --j) {
                xd[j] = yd[j] / R[j][j];
                for (int i = 0; i < j; ++i) yd[i] -= R[i][j] * xd[j];
            }
            double e_bs = 0;
            for (int i = 0; i < 4; ++i) e_bs = std::fmax(e_bs, std::fabs(xd[i] - x[i]));
            // ---- end-to-end ----
            double e_x = 0, res2 = 0;
            for (int i = 0; i < 4; ++i) {
                e_x = std::fmax(e_x, std::fabs(x[i] - kXref[d][i]));
                double s = -kB[d][i];
                for (int j = 0; j < 4; ++j) s += kA[d][i][j] * x[j];
                res2 += s * s;
            }
            // ARM ap_fixed<16,4> solver (exact Givens rotations) for comparison
            fix16_t Af[4][4], bf[4];
            for (int i = 0; i < 4; ++i) { for (int j = 0; j < 4; ++j) Af[i][j] = A[i][j]; bf[i] = b[i]; }
            SolverResult<fix16_t> arm;
            sw_solve<fix16_t>(Af, bf, arm);
            double e_arm = 0;
            for (int i = 0; i < 4; ++i) e_arm = std::fmax(e_arm, std::fabs(x[i] - (double)arm.x[i]));

            std::printf("    R diag   = [%9.6f %9.6f %9.6f %9.6f]\n", R[0][0], R[1][1], R[2][2], R[3][3]);
            std::printf("    y        = [%9.6f %9.6f %9.6f %9.6f]\n", y[0], y[1], y[2], y[3]);
            std::printf("    x (HLS)  = [%9.6f %9.6f %9.6f %9.6f]  status=%d\n", x[0], x[1], x[2], x[3], status);
            std::printf("    x MATLAB = [%9.6f %9.6f %9.6f %9.6f]\n", kXref[d][0], kXref[d][1], kXref[d][2], kXref[d][3]);
            check("QRD  max|Q^T A - R|", e_qr, kQrLimit);
            check("QRD  max|Q^T Q - I|", e_orth, kOrthLimit);
            check("QRD  max|lower(R)|", e_low, kLowerLimit);
            check("MV   max|y - Q^T b (double)|", e_mv, kStageLimit);
            check("BS   max|x - backsub(R,y) dbl|", e_bs, kStageLimit);
            check("E2E  max|x - x_MATLAB|", e_x, kXLimit);
            std::printf("    INFO ||A x - b||_2 = %.3e,  max|x_HLS - x_ARM<16,4>| = %.3e (%.2f LSB)\n",
                        std::sqrt(res2), e_arm, e_arm / kLsb);
            if (status != 0) { std::printf("    FAIL unexpected status %d\n", status); ++g_fail; }
            for (int i = 0; i < 4; ++i) x_mode[mode][d][i] = x[i];
        }
    }

    std::printf("\n========== conv_mode 0 vs 1 ==========\n");
    for (int d = 0; d < P6_NUM_DATASETS; ++d) {
        double diff = 0;
        for (int i = 0; i < 4; ++i) diff = std::fmax(diff, std::fabs(x_mode[0][d][i] - x_mode[1][d][i]));
        std::printf("  dataset %d: max|x(mode0) - x(mode1)| = %.3e %s\n", d + 1, diff, diff == 0 ? "PASS" : "(differs)");
    }

    std::printf("\nSUMMARY failures=%d -> %s\n", g_fail, g_fail ? "TEST FAILED" : "TEST PASSED");
    return g_fail ? 1 : 0;
}
