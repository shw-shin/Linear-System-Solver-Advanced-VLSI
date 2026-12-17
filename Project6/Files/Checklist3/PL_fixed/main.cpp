// ELEC 522 Project 6 - item 3: bare-metal app, ap_fixed on the ARM, PL accelerator (conv_mode 0)
// File  : src/arm_Vitis/Bare-metal/PL_fixed/main.cpp
// Role  : For each of the 3 datasets
//           (a) SW only : ARM ap_fixed<16,4> solver (same code as Arm-only/)
//           (b) PL      : ARM converts nothing (it already holds ap_fixed values),
//                         sends raw Q4.12 words, and runs p6_qrd -> p6_matvec ->
//                         p6_backsub with conv_mode = 0 (method 1, PS conversion)
//         then checks x against MATLAB and the SW result and prints the timings
//         per dataset and the total for all three.
// Origin: NEW. Timing pattern from src/arm_Vitis/Arm-only/main.cpp; driver
//         usage from Reference/Ref_example/2026_t_fixed_PS_conv/arm_Vitis/main.cc.
//
// Vitis (2024.2) setup
//   - Platform from Vivado/project_1/design_1_wrapper.xsa. The three HLS drivers
//     come with the platform BSP; do NOT add src/arm_Vitis/Bare-metal/p6_*_drivers
//     to the application (they are reference copies only).
//   - Application sources: main.cpp, p6_pl.h, p6_solver.h, datasets.h (this folder).
//   - Include path: C:/Xilinx/Vitis/2024.2/include (ap_fixed.h), as for Arm-only.
//   - Build with -O2 (Release) for timing. No console output inside timed regions.
//
// Timing definitions (XTime, COUNTS_PER_SECOND)
//   SW   : sw_solve<fix16_t>(A, b) only.
//   PL   : pack A, b into words + flush, 3 x (register writes + ap_start + poll
//          ap_done), invalidate + unpack x.  This is the full PS-visible cost
//          of one solve, including loading and unloading.
//   Stages of PL: pack | QRD | mat-vec | back-sub | unpack.  Each IP stage
//          includes its register writes and polling, not only the compute.
//   first = cold first call, min = best single call, avg = block of kReps calls.
#include <iostream>
#include <iomanip>
#include <cmath>

#include "datasets.h"
#include "p6_solver.h"
#include "p6_pl.h"

using namespace std;

static const int kReps = 1000;
static const double kLsb = 1.0 / 4096.0;
static const double kXLimit = 4.0e-3;       // same end-to-end limit as the HLS testbench

static volatile float g_sink;
#define P6_BARRIER() __asm__ __volatile__("" ::: "memory")

static double counts_to_us(XTime c) { return 1.0e6 * (double)c / (double)COUNTS_PER_SECOND; }

// ---------------------------------------------------------------------------
// SW only (ap_fixed)
struct SwTiming { double first_us, min_us, avg_us; };

static SwTiming time_sw(const fix16_t A[4][4], const fix16_t b[4], SolverResult<fix16_t>& res) {
    SwTiming t;
    XTime s, e;
    XTime_GetTime(&s);
    sw_solve<fix16_t>(A, b, res);
    XTime_GetTime(&e);
    t.first_us = counts_to_us(e - s);
    g_sink = res.x[0].to_float();

    XTime best = (XTime)-1;
    for (int r = 0; r < kReps; ++r) {
        XTime_GetTime(&s);
        sw_solve<fix16_t>(A, b, res);
        P6_BARRIER();
        XTime_GetTime(&e);
        if (e - s < best) best = e - s;
        g_sink = res.x[0].to_float();
    }
    t.min_us = counts_to_us(best);

    XTime_GetTime(&s);
    for (int r = 0; r < kReps; ++r) {
        sw_solve<fix16_t>(A, b, res);
        P6_BARRIER();
        g_sink = res.x[r & 3].to_float();
    }
    XTime_GetTime(&e);
    t.avg_us = counts_to_us(e - s) / kReps;
    return t;
}

// ---------------------------------------------------------------------------
// PL (conv_mode 0)
enum { ST_PACK, ST_QRD, ST_MV, ST_BS, ST_UNPACK, ST_N };
static const char* const kStageName[ST_N] = { "pack+flush", "QRD", "mat-vec", "back-sub", "inval+unpack" };

// One full PL solve. Returns the p6_pl_chain code (>= 0 back-sub status, < 0 timeout).
static int pl_solve(const fix16_t A[4][4], const fix16_t b[4], fix16_t x[4], XTime st[ST_N]) {
    XTime t0, t1, t5, m[3];
    XTime_GetTime(&t0);
    p6_pack_fixed(A, b);
    XTime_GetTime(&t1);
    const int rc = p6_pl_chain(P6_CONV_PS, m);
    if (rc < 0) return rc;
    p6_unpack_fixed(x);
    XTime_GetTime(&t5);
    st[ST_PACK] = t1 - t0;
    st[ST_QRD] = m[0] - t1;
    st[ST_MV] = m[1] - m[0];
    st[ST_BS] = m[2] - m[1];
    st[ST_UNPACK] = t5 - m[2];
    return rc;
}

struct PlTiming {
    double first_us, min_us, avg_us;
    double stage_us[ST_N];      // average over kReps
    int rc;                     // code of the first call
    int repeat_mismatch;        // calls whose x differed from the first call
};

static PlTiming time_pl(const fix16_t A[4][4], const fix16_t b[4], fix16_t x[4]) {
    PlTiming t = {};
    XTime st[ST_N], s, e;

    // First (cold) call: also the result that is checked.
    XTime_GetTime(&s);
    t.rc = pl_solve(A, b, x, st);
    XTime_GetTime(&e);
    t.first_us = counts_to_us(e - s);
    if (t.rc < 0) return t;

    // Best single call, average stage split, and repeatability.
    XTime best = (XTime)-1;
    XTime sum[ST_N] = {0, 0, 0, 0, 0};
    fix16_t xr[4];
    for (int r = 0; r < kReps; ++r) {
        XTime_GetTime(&s);
        const int rc = pl_solve(A, b, xr, st);
        XTime_GetTime(&e);
        if (rc < 0) { t.rc = rc; return t; }
        if (e - s < best) best = e - s;
        for (int k = 0; k < ST_N; ++k) sum[k] += st[k];
        for (int i = 0; i < 4; ++i)
            if (xr[i] != x[i]) { ++t.repeat_mismatch; break; }
    }
    t.min_us = counts_to_us(best);
    for (int k = 0; k < ST_N; ++k) t.stage_us[k] = counts_to_us(sum[k]) / kReps;

    // Average over a block of calls.
    XTime_GetTime(&s);
    for (int r = 0; r < kReps; ++r) {
        pl_solve(A, b, xr, st);
        P6_BARRIER();
        g_sink = xr[r & 3].to_float();
    }
    XTime_GetTime(&e);
    t.avg_us = counts_to_us(e - s) / kReps;
    return t;
}

// ---------------------------------------------------------------------------
// Checks and printing
struct XCheck { double max_err, resid; };

static XCheck check_x(int d, const fix16_t x[4]) {
    XCheck c = {0, 0};
    double r2 = 0;
    for (int i = 0; i < 4; ++i) {
        const double e = fabs((double)x[i].to_float() - kXref[d][i]);
        if (e > c.max_err) c.max_err = e;
        double s = -kB[d][i];
        for (int j = 0; j < 4; ++j) s += kA[d][i][j] * (double)x[j].to_float();
        r2 += s * s;
    }
    c.resid = sqrt(r2);
    return c;
}

static void print_vec(const char* label, const fix16_t v[4]) {
    cout << "    " << label << " = [";
    for (int i = 0; i < 4; ++i) cout << setw(10) << v[i].to_float() << (i < 3 ? " " : "]\n");
}

static void print_rc_error(int rc) {
    cout << "    PL ERROR: "
         << (rc == P6_ERR_QRD_TIMEOUT ? "p6_qrd" : rc == P6_ERR_MATVEC_TIMEOUT ? "p6_matvec" : "p6_backsub")
         << " did not assert ap_done\n" << hex
         << "    AP_CTRL qrd=0x" << p6_ctrl_qrd() << " matvec=0x" << p6_ctrl_matvec()
         << " backsub=0x" << p6_ctrl_backsub() << dec
         << "  (bit0 start, bit1 done, bit2 idle, bit3 ready)\n";
}

// ---------------------------------------------------------------------------
int main() {
    cout << "\n=== ELEC 522 Project 6, item 3: ap_fixed<16,4> on ARM, PL accelerator conv_mode 0 ===\n";
    cout << "COUNTS_PER_SECOND = " << (unsigned long long)COUNTS_PER_SECOND << ", reps = " << kReps << "\n";

    // ---- PL bring-up ----
    const int init_bad = p6_pl_init();
    cout << hex << "Base: qrd 0x" << (unsigned long long)gQrd.Ctrl_BaseAddress
         << "  matvec 0x" << (unsigned long long)gMatvec.Ctrl_BaseAddress
         << "  backsub 0x" << (unsigned long long)gBacksub.Ctrl_BaseAddress << "\n"
         << "Buffers: A 0x" << p6_addr(gA) << "  b 0x" << p6_addr(gB) << "  QT 0x" << p6_addr(gQT)
         << "  R 0x" << p6_addr(gR) << "  y 0x" << p6_addr(gY) << "  x 0x" << p6_addr(gX) << dec << "\n";
    if (init_bad) cout << "WARNING: driver lookup failed (mask " << init_bad << "), using fixed base addresses\n";
    const int st_err = p6_pl_selftest(P6_CONV_PS);
    cout << "Register readback / idle self-test: " << (st_err ? "FAIL" : "PASS");
    if (st_err) cout << " (mask " << st_err << ": 1/2/4 = qrd/matvec/backsub regs, 8/16/32 = not idle)";
    cout << "\n" << fixed << setprecision(6);

    double sum_sw = 0, sum_pl = 0, sum_pl_min = 0, sum_stage[ST_N] = {0, 0, 0, 0, 0};
    int fails = st_err ? 1 : 0;

    for (int d = 0; d < P6_NUM_DATASETS; ++d) {
        cout << "\n" << kDatasetName[d] << "\n";
        cout << "    MATLAB x  = [";
        for (int i = 0; i < 4; ++i) cout << setw(10) << kXref[d][i] << (i < 3 ? " " : "]\n");

        // Inputs in ap_fixed<16,4> (the ARM works in ap_fixed for method 1).
        fix16_t A[4][4], b[4];
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) A[i][j] = kA[d][i][j];
            b[i] = kB[d][i];
        }

        // ---- (a) SW only ----
        SolverResult<fix16_t> sw;
        const SwTiming ts = time_sw(A, b, sw);
        const XCheck cs = check_x(d, sw.x);
        print_vec("SW x      ", sw.x);
        cout << "      max|x - x_matlab| = " << scientific << setprecision(3) << cs.max_err
             << " (" << fixed << setprecision(2) << cs.max_err / kLsb << " LSB)  ||Ax-b|| = "
             << scientific << setprecision(3) << cs.resid << fixed << "\n";
        cout << setprecision(3) << "      SW time us: first " << ts.first_us << "  min " << ts.min_us
             << "  avg " << ts.avg_us << "\n" << setprecision(6);

        // ---- (b) PL, conv_mode 0 ----
        fix16_t x[4];
        const PlTiming tp = time_pl(A, b, x);
        if (tp.rc < 0) { print_rc_error(tp.rc); ++fails; continue; }

        p6_invalidate_intermediates();
        cout << "    PL R diag = [";
        for (int i = 0; i < 4; ++i) cout << setw(10) << p6_word_to_fixed(gR.w[i * 5]).to_float() << (i < 3 ? " " : "]\n");
        cout << "    PL y      = [";
        for (int i = 0; i < 4; ++i) cout << setw(10) << p6_word_to_fixed(gY.w[i]).to_float() << (i < 3 ? " " : "]\n");
        print_vec("PL x      ", x);

        const XCheck cp = check_x(d, x);
        double d_sw = 0;
        for (int i = 0; i < 4; ++i) d_sw = fmax(d_sw, fabs((double)x[i].to_float() - (double)sw.x[i].to_float()));
        const bool ok = (tp.rc == 0) && (cp.max_err <= kXLimit) && (tp.repeat_mismatch == 0);
        if (!ok) ++fails;
        cout << "      max|x - x_matlab| = " << scientific << setprecision(3) << cp.max_err
             << " (" << fixed << setprecision(2) << cp.max_err / kLsb << " LSB)  ||Ax-b|| = "
             << scientific << setprecision(3) << cp.resid << fixed
             << "  max|x_PL - x_SW| = " << setprecision(2) << d_sw / kLsb << " LSB\n";
        cout << "      back-sub status " << tp.rc << ", repeat mismatches " << tp.repeat_mismatch
             << "/" << kReps << "  -> " << (ok ? "PASS" : "FAIL") << "\n";
        cout << setprecision(3) << "      PL time us: first " << tp.first_us << "  min " << tp.min_us
             << "  avg " << tp.avg_us << "\n      PL stages avg us:";
        for (int k = 0; k < ST_N; ++k) cout << " " << kStageName[k] << " " << tp.stage_us[k];
        cout << "\n      speedup SW/PL (avg) = " << setprecision(2) << ts.avg_us / tp.avg_us << "\n"
             << setprecision(6);

        sum_sw += ts.avg_us;
        sum_pl += tp.avg_us;
        sum_pl_min += tp.min_us;
        for (int k = 0; k < ST_N; ++k) sum_stage[k] += tp.stage_us[k];
    }

    cout << "\n=== Summary: avg us per solve (ap_fixed<16,4>, conv_mode 0) ===\n" << setprecision(3);
    cout << "  SW only ap_fixed  total (3 datasets) " << sum_sw << "\n";
    cout << "  PL accelerated    total (3 datasets) " << sum_pl << "  (min-based " << sum_pl_min << ")\n";
    cout << "  PL stage totals:";
    for (int k = 0; k < ST_N; ++k) cout << " " << kStageName[k] << " " << sum_stage[k];
    cout << "\n  speedup SW/PL (total) = " << setprecision(2) << (sum_pl > 0 ? sum_sw / sum_pl : 0.0) << "\n";
    cout << "  RESULT: " << (fails ? "FAILED" : "ALL PASS") << " (failures " << fails << ")\n";
    cout << "=== done ===\n";
    return 0;
}
