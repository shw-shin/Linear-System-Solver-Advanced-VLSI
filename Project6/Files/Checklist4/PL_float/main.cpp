// ELEC 522 Project 6 - item 4: bare-metal app, float on the ARM, PL accelerator (conv_mode 1)
// File  : src/arm_Vitis/Bare-metal/PL_float/main.cpp
// Role  : For each of the 3 datasets
//           (a) SW only : ARM float solver (sw_solve<float>, same code as Arm-only/)
//           (b) PL      : ARM sends float bits unchanged; each IP converts
//                         float -> ap_fixed<16,4> at its input and back to float
//                         at its output (conv_mode = 1, method 2, PL conversion)
//         then checks x and prints the timings per dataset and the total.
//         Cross-check (not timed): the same inputs through conv_mode 0 must give
//         a bit-identical x (shows both methods share one bitstream and core).
// Origin: NEW. Same structure as src/arm_Vitis/Bare-metal/PL_fixed/main.cpp
//         (item 3); only the data type and conv_mode differ.
//
// Vitis (2024.2) setup: as PL_fixed
//   - Platform from Vivado/project_1/design_1_wrapper.xsa (HLS drivers come with the BSP).
//   - Application sources: main.cpp, p6_pl.h, p6_solver.h, datasets.h (this folder).
//     p6_pl.h, p6_solver.h, datasets.h are identical copies of the PL_fixed files.
//   - Include path: C:/Xilinx/Vitis/2024.2/include (ap_fixed.h, used by p6_pl.h).
//   - UserConfig.cmake optimization -O2 (the Vitis default is -O0).
//
// Timing definitions (same as PL_fixed)
//   SW   : sw_solve<float>(A, b) only.
//   PL   : pack float bits + flush, 3 x (register writes + ap_start + poll
//          ap_done), invalidate + unpack x.
//   Stages: pack+flush | QRD | mat-vec | back-sub | inval+unpack.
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
static const double kXLimit = 4.0e-3;       // same end-to-end limit as item 3 / HLS testbench

static volatile float g_sink;
#define P6_BARRIER() __asm__ __volatile__("" ::: "memory")

static double counts_to_us(XTime c) { return 1.0e6 * (double)c / (double)COUNTS_PER_SECOND; }

// ---------------------------------------------------------------------------
// SW only (float)
struct SwTiming { double first_us, min_us, avg_us; };

static SwTiming time_sw(const float A[4][4], const float b[4], SolverResult<float>& res) {
    SwTiming t;
    XTime s, e;
    XTime_GetTime(&s);
    sw_solve<float>(A, b, res);
    XTime_GetTime(&e);
    t.first_us = counts_to_us(e - s);
    g_sink = res.x[0];

    XTime best = (XTime)-1;
    for (int r = 0; r < kReps; ++r) {
        XTime_GetTime(&s);
        sw_solve<float>(A, b, res);
        P6_BARRIER();
        XTime_GetTime(&e);
        if (e - s < best) best = e - s;
        g_sink = res.x[0];
    }
    t.min_us = counts_to_us(best);

    XTime_GetTime(&s);
    for (int r = 0; r < kReps; ++r) {
        sw_solve<float>(A, b, res);
        P6_BARRIER();
        g_sink = res.x[r & 3];
    }
    XTime_GetTime(&e);
    t.avg_us = counts_to_us(e - s) / kReps;
    return t;
}

// ---------------------------------------------------------------------------
// PL (conv_mode 1)
enum { ST_PACK, ST_QRD, ST_MV, ST_BS, ST_UNPACK, ST_N };
static const char* const kStageName[ST_N] = { "pack+flush", "QRD", "mat-vec", "back-sub", "inval+unpack" };

// One full PL solve. Returns the p6_pl_chain code (>= 0 back-sub status, < 0 timeout).
static int pl_solve(const float A[4][4], const float b[4], float x[4], XTime st[ST_N]) {
    XTime t0, t1, t5, m[3];
    XTime_GetTime(&t0);
    p6_pack_float(A, b);
    XTime_GetTime(&t1);
    const int rc = p6_pl_chain(P6_CONV_PL, m);
    if (rc < 0) return rc;
    p6_unpack_float(x);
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

static PlTiming time_pl(const float A[4][4], const float b[4], float x[4]) {
    PlTiming t = {};
    XTime st[ST_N], s, e;

    XTime_GetTime(&s);
    t.rc = pl_solve(A, b, x, st);
    XTime_GetTime(&e);
    t.first_us = counts_to_us(e - s);
    if (t.rc < 0) return t;

    XTime best = (XTime)-1;
    XTime sum[ST_N] = {0, 0, 0, 0, 0};
    float xr[4];
    for (int r = 0; r < kReps; ++r) {
        XTime_GetTime(&s);
        const int rc = pl_solve(A, b, xr, st);
        XTime_GetTime(&e);
        if (rc < 0) { t.rc = rc; return t; }
        if (e - s < best) best = e - s;
        for (int k = 0; k < ST_N; ++k) sum[k] += st[k];
        for (int i = 0; i < 4; ++i)
            if (p6_float_to_word(xr[i]) != p6_float_to_word(x[i])) { ++t.repeat_mismatch; break; }
    }
    t.min_us = counts_to_us(best);
    for (int k = 0; k < ST_N; ++k) t.stage_us[k] = counts_to_us(sum[k]) / kReps;

    XTime_GetTime(&s);
    for (int r = 0; r < kReps; ++r) {
        pl_solve(A, b, xr, st);
        P6_BARRIER();
        g_sink = xr[r & 3];
    }
    XTime_GetTime(&e);
    t.avg_us = counts_to_us(e - s) / kReps;
    return t;
}

// Cross-check (not timed): the same inputs through conv_mode 0.  The PS rounds
// float -> ap_fixed<16,4> (AP_RND, AP_SAT), the same rule the PL uses in
// conv_mode 1, so the two x must be bit-identical.  Returns the max difference
// in LSB, or a negative p6_pl_chain code.
static double cross_check_mode0(const float A[4][4], const float b[4], const float x_mode1[4], int& rc) {
    fix16_t Af[4][4], bf[4], x0[4];
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) Af[i][j] = A[i][j];
        bf[i] = b[i];
    }
    XTime m[3];
    p6_pack_fixed(Af, bf);
    rc = p6_pl_chain(P6_CONV_PS, m);
    if (rc < 0) return -1.0;
    p6_unpack_fixed(x0);
    double d = 0;
    for (int i = 0; i < 4; ++i) d = fmax(d, fabs((double)x0[i].to_float() - (double)x_mode1[i]));
    return d / kLsb;
}

// ---------------------------------------------------------------------------
// Checks and printing
struct XCheck { double max_err, resid; };

static XCheck check_x(int d, const float x[4]) {
    XCheck c = {0, 0};
    double r2 = 0;
    for (int i = 0; i < 4; ++i) {
        const double e = fabs((double)x[i] - kXref[d][i]);
        if (e > c.max_err) c.max_err = e;
        double s = -kB[d][i];
        for (int j = 0; j < 4; ++j) s += kA[d][i][j] * (double)x[j];
        r2 += s * s;
    }
    c.resid = sqrt(r2);
    return c;
}

// True if every value is a multiple of 2^-12 (a Q4.12 value): evidence that the
// PL really computed in ap_fixed<16,4> and returned the result as float.
static bool on_q412_grid(const float v[4]) {
    for (int i = 0; i < 4; ++i) {
        const double s = (double)v[i] * 4096.0;
        if (s != floor(s)) return false;
    }
    return true;
}

static void print_vec(const char* label, const float v[4]) {
    cout << "    " << label << " = [";
    for (int i = 0; i < 4; ++i) cout << setw(10) << v[i] << (i < 3 ? " " : "]\n");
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
    cout << "\n=== ELEC 522 Project 6, item 4: float on ARM, PL accelerator conv_mode 1 (PL conversion) ===\n";
    cout << "COUNTS_PER_SECOND = " << (unsigned long long)COUNTS_PER_SECOND << ", reps = " << kReps << "\n";

    // ---- PL bring-up ----
    const int init_bad = p6_pl_init();
    cout << hex << "Base: qrd 0x" << (unsigned long long)gQrd.Ctrl_BaseAddress
         << "  matvec 0x" << (unsigned long long)gMatvec.Ctrl_BaseAddress
         << "  backsub 0x" << (unsigned long long)gBacksub.Ctrl_BaseAddress << "\n"
         << "Buffers: A 0x" << p6_addr(gA) << "  b 0x" << p6_addr(gB) << "  QT 0x" << p6_addr(gQT)
         << "  R 0x" << p6_addr(gR) << "  y 0x" << p6_addr(gY) << "  x 0x" << p6_addr(gX) << dec << "\n";
    if (init_bad) cout << "WARNING: driver lookup failed (mask " << init_bad << "), using fixed base addresses\n";
    const int st_err = p6_pl_selftest(P6_CONV_PL);
    cout << "Register readback / idle self-test: " << (st_err ? "FAIL" : "PASS");
    if (st_err) cout << " (mask " << st_err << ": 1/2/4 = qrd/matvec/backsub regs, 8/16/32 = not idle)";
    cout << "\n" << fixed << setprecision(6);

    double sum_sw = 0, sum_pl = 0, sum_pl_min = 0, sum_stage[ST_N] = {0, 0, 0, 0, 0};
    int fails = st_err ? 1 : 0;

    for (int d = 0; d < P6_NUM_DATASETS; ++d) {
        cout << "\n" << kDatasetName[d] << "\n";
        cout << "    MATLAB x  = [";
        for (int i = 0; i < 4; ++i) cout << setw(10) << kXref[d][i] << (i < 3 ? " " : "]\n");

        // Inputs in float (the ARM works in native float for method 2).
        float A[4][4], b[4];
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) A[i][j] = (float)kA[d][i][j];
            b[i] = (float)kB[d][i];
        }

        // ---- (a) SW only ----
        SolverResult<float> sw;
        const SwTiming ts = time_sw(A, b, sw);
        const XCheck cs = check_x(d, sw.x);
        print_vec("SW x      ", sw.x);
        cout << "      max|x - x_matlab| = " << scientific << setprecision(3) << cs.max_err
             << " (" << fixed << setprecision(4) << cs.max_err / kLsb << " LSB)  ||Ax-b|| = "
             << scientific << setprecision(3) << cs.resid << fixed << "\n";
        cout << setprecision(3) << "      SW time us: first " << ts.first_us << "  min " << ts.min_us
             << "  avg " << ts.avg_us << "\n" << setprecision(6);

        // ---- (b) PL, conv_mode 1 ----
        float x[4];
        const PlTiming tp = time_pl(A, b, x);
        if (tp.rc < 0) { print_rc_error(tp.rc); ++fails; continue; }

        p6_invalidate_intermediates();
        cout << "    PL R diag = [";
        for (int i = 0; i < 4; ++i) cout << setw(10) << p6_word_to_float(gR.w[i * 5]) << (i < 3 ? " " : "]\n");
        cout << "    PL y      = [";
        for (int i = 0; i < 4; ++i) cout << setw(10) << p6_word_to_float(gY.w[i]) << (i < 3 ? " " : "]\n");
        print_vec("PL x      ", x);

        const XCheck cp = check_x(d, x);
        double d_sw = 0;
        for (int i = 0; i < 4; ++i) d_sw = fmax(d_sw, fabs((double)x[i] - (double)sw.x[i]));
        const bool grid = on_q412_grid(x);
        int rc0 = 0;
        const double d_mode0 = cross_check_mode0(A, b, x, rc0);   // after timing, not timed
        const bool cross_ok = (rc0 >= 0) && (d_mode0 == 0.0);

        const bool ok = (tp.rc == 0) && (cp.max_err <= kXLimit) && (tp.repeat_mismatch == 0) && grid && cross_ok;
        if (!ok) ++fails;
        cout << "      max|x - x_matlab| = " << scientific << setprecision(3) << cp.max_err
             << " (" << fixed << setprecision(2) << cp.max_err / kLsb << " LSB)  ||Ax-b|| = "
             << scientific << setprecision(3) << cp.resid << fixed
             << "  max|x_PL - x_SW| = " << setprecision(2) << d_sw / kLsb << " LSB\n";
        cout << "      back-sub status " << tp.rc << ", repeat mismatches " << tp.repeat_mismatch
             << "/" << kReps << ", x on Q4.12 grid " << (grid ? "yes" : "NO") << ", conv_mode 0 cross-check ";
        if (rc0 < 0) cout << "TIMEOUT";
        else cout << "max|x(mode0) - x(mode1)| = " << setprecision(2) << d_mode0 << " LSB";
        cout << "  -> " << (ok ? "PASS" : "FAIL") << "\n";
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

    cout << "\n=== Summary: avg us per solve (float on ARM, conv_mode 1) ===\n" << setprecision(3);
    cout << "  SW only float     total (3 datasets) " << sum_sw << "\n";
    cout << "  PL accelerated    total (3 datasets) " << sum_pl << "  (min-based " << sum_pl_min << ")\n";
    cout << "  PL stage totals:";
    for (int k = 0; k < ST_N; ++k) cout << " " << kStageName[k] << " " << sum_stage[k];
    cout << "\n  speedup SW/PL (total) = " << setprecision(2) << (sum_pl > 0 ? sum_sw / sum_pl : 0.0) << "\n";
    cout << "  RESULT: " << (fails ? "FAILED" : "ALL PASS") << " (failures " << fails << ")\n";
    cout << "=== done ===\n";
    return 0;
}
