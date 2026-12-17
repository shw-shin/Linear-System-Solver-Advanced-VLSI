// ELEC 522 Project 6 - extra credit (3): C++ control of the PL accelerator under Linux
// File  : src/pynq_cpp/p6_linux.h
// Role  : Shared core of the two Linux C++ versions
//           (3a) pybind/p6_pybind.cpp     : called from Python (PYNQ Overlay + pynq.allocate)
//           (3b) fpgautil/main_linux.cpp  : stand-alone program (bitstream loaded by fpgautil)
//         Same work as item 4/5 (float on the ARM, PL conv_mode 1):
//           SW only  : sw_solve<float> (the same p6_solver.h as the bare-metal app)
//           PL       : pack float bits + flush, QRD -> mat-vec -> back-sub
//                      (registers, ap_start, poll ap_done), invalidate + unpack x
//         Checks and printout match PL_float/main.cpp and the PYNQ notebook.
// Origin: NEW. Converted from src/arm_Vitis/Bare-metal/PL_float/main.cpp and
//         PL_fixed/p6_pl.h (Xilinx drivers and XTime replaced by /dev/mem
//         register access and std::chrono::steady_clock).
//
// Build: needs datasets.h and p6_solver.h (copies of the PL_float files) and the
//        Vitis ap_*.h headers (p6_solver.h includes ap_fixed.h) on the include path.
// Timing: first = first call, min = best of kReps calls (stage times averaged in
//         the same loop), avg = one block of kReps calls.
#ifndef P6_LINUX_H
#define P6_LINUX_H

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <sstream>
#include <string>

#include "datasets.h"
#include "p6_solver.h"

#ifdef P6_PC_FAKE
#include "p6_platform_fake.h"     // PC check only (src/pynq_cpp/pc_check/)
#else
#include "p6_platform_linux.h"
#endif

namespace p6 {

// Vivado Address Editor (control windows, 64 KB each)
const uint64_t kQrdBase = 0x80020000ULL;
const uint64_t kMatvecBase = 0x80010000ULL;
const uint64_t kBacksubBase = 0x80000000ULL;
const size_t kIpSpan = 0x10000;

// Register offsets (xp6_qrd_hw.h, xp6_matvec_hw.h, xp6_backsub_hw.h)
const uint32_t AP_CTRL = 0x00;          // bit0 start, bit1 done (clear on read), bit2 idle, bit3 ready
const uint32_t QRD_A_IN = 0x10, QRD_QT_OUT = 0x1c, QRD_R_OUT = 0x28, QRD_CONV = 0x34;
const uint32_t MV_M_IN = 0x10, MV_V_IN = 0x1c, MV_Y_OUT = 0x28, MV_CONV = 0x34;
const uint32_t BS_RETURN = 0x10, BS_R_IN = 0x18, BS_Y_IN = 0x24, BS_X_OUT = 0x30, BS_CONV = 0x3c;

const uint32_t CONV_PL = 1;             // conv_mode 1: words are IEEE-754 float bits
const uint32_t kPollLimit = 10000000u;
const int kReps = 1000;
const double kLsb = 1.0 / 4096.0;
const double kXLimit = 4.0e-3;
const size_t kBufBytes = 64;            // 16 x 32-bit words = one cache line

// PL x of the item 4 bare-metal board run (Vitis-ARM), in units of 2^-12.
const int kBmPlXQ12[P6_NUM_DATASETS][4] = {
    {3290, -1556, 1216, 535},
    {808, 5460, 3098, -3491},
    {2049, -1024, 3072, -4096},
};

enum BufId { BA, BB, BQT, BR, BY, BX, BN };
static const char* const kBufName[BN] = {"A", "b", "QT", "R", "y", "x"};

struct Buffers {
    uint32_t* va[BN];   // CPU (virtual) address, 64-byte aligned, at least 16 words
    uint64_t pa[BN];    // physical address written to the IP registers
};

typedef std::chrono::steady_clock Clock;
typedef Clock::time_point TP;
inline double to_us(Clock::duration d) { return std::chrono::duration<double, std::micro>(d).count(); }

inline uint32_t f2w(float f) { uint32_t w; std::memcpy(&w, &f, sizeof w); return w; }
inline float w2f(uint32_t w) { float f; std::memcpy(&f, &w, sizeof f); return f; }

#define P6_BARRIER() __asm__ __volatile__("" ::: "memory")

// ---------------------------------------------------------------------------
// PL control (p6_pl.h without the Xilinx drivers)
class Accel {
public:
    Accel(const Buffers& b, uint64_t qrd_pa = kQrdBase, uint64_t mv_pa = kMatvecBase, uint64_t bs_pa = kBacksubBase)
        : buf_(b) {
        qrd_ = p6_map_regs(qrd_pa, kIpSpan);
        mv_ = p6_map_regs(mv_pa, kIpSpan);
        bs_ = p6_map_regs(bs_pa, kIpSpan);
        base_[0] = qrd_pa; base_[1] = mv_pa; base_[2] = bs_pa;
    }
    ~Accel() {
        p6_unmap_regs(qrd_, kIpSpan);
        p6_unmap_regs(mv_, kIpSpan);
        p6_unmap_regs(bs_, kIpSpan);
    }
    bool mapped() const { return qrd_ && mv_ && bs_; }
    uint64_t base(int i) const { return base_[i]; }
    const Buffers& buffers() const { return buf_; }

    // Clean every buffer line once (bare-metal rule 2).
    void init_flush() {
        for (int k = 0; k < BN; ++k) p6_cache_flush(buf_.va[k], kBufBytes);
    }

    // Register readback / idle self-test (p6_pl_selftest).
    int selftest(uint32_t conv) {
        int err = 0;
        w64(qrd_, QRD_A_IN, buf_.pa[BA]); w64(qrd_, QRD_QT_OUT, buf_.pa[BQT]); w64(qrd_, QRD_R_OUT, buf_.pa[BR]);
        p6_wr32(qrd_, QRD_CONV, conv);
        if (r64(qrd_, QRD_A_IN) != buf_.pa[BA] || r64(qrd_, QRD_QT_OUT) != buf_.pa[BQT] ||
            r64(qrd_, QRD_R_OUT) != buf_.pa[BR] || p6_rd32(qrd_, QRD_CONV) != conv) err |= 1;
        w64(mv_, MV_M_IN, buf_.pa[BQT]); w64(mv_, MV_V_IN, buf_.pa[BB]); w64(mv_, MV_Y_OUT, buf_.pa[BY]);
        p6_wr32(mv_, MV_CONV, conv);
        if (r64(mv_, MV_M_IN) != buf_.pa[BQT] || r64(mv_, MV_V_IN) != buf_.pa[BB] ||
            r64(mv_, MV_Y_OUT) != buf_.pa[BY] || p6_rd32(mv_, MV_CONV) != conv) err |= 2;
        w64(bs_, BS_R_IN, buf_.pa[BR]); w64(bs_, BS_Y_IN, buf_.pa[BY]); w64(bs_, BS_X_OUT, buf_.pa[BX]);
        p6_wr32(bs_, BS_CONV, conv);
        if (r64(bs_, BS_R_IN) != buf_.pa[BR] || r64(bs_, BS_Y_IN) != buf_.pa[BY] ||
            r64(bs_, BS_X_OUT) != buf_.pa[BX] || p6_rd32(bs_, BS_CONV) != conv) err |= 4;
        if (!(p6_rd32(qrd_, AP_CTRL) & 0x4)) err |= 8;
        if (!(p6_rd32(mv_, AP_CTRL) & 0x4)) err |= 16;
        if (!(p6_rd32(bs_, AP_CTRL) & 0x4)) err |= 32;
        return err;
    }

    // The PL chain (p6_pl_chain).  Registers written again for every solve.
    // Returns the back-sub status (>= 0) or -1/-2/-3 when an IP times out.
    int chain(uint32_t conv, TP m[3]) {
        w64(qrd_, QRD_A_IN, buf_.pa[BA]);
        w64(qrd_, QRD_QT_OUT, buf_.pa[BQT]);
        w64(qrd_, QRD_R_OUT, buf_.pa[BR]);
        p6_wr32(qrd_, QRD_CONV, conv);
        p6_wr32(qrd_, AP_CTRL, 0x1);
        if (!wait_done(qrd_)) return -1;
        m[0] = Clock::now();

        w64(mv_, MV_M_IN, buf_.pa[BQT]);
        w64(mv_, MV_V_IN, buf_.pa[BB]);
        w64(mv_, MV_Y_OUT, buf_.pa[BY]);
        p6_wr32(mv_, MV_CONV, conv);
        p6_wr32(mv_, AP_CTRL, 0x1);
        if (!wait_done(mv_)) return -2;
        m[1] = Clock::now();

        w64(bs_, BS_R_IN, buf_.pa[BR]);
        w64(bs_, BS_Y_IN, buf_.pa[BY]);
        w64(bs_, BS_X_OUT, buf_.pa[BX]);
        p6_wr32(bs_, BS_CONV, conv);
        p6_wr32(bs_, AP_CTRL, 0x1);
        if (!wait_done(bs_)) return -3;
        const int status = (int)p6_rd32(bs_, BS_RETURN);
        m[2] = Clock::now();
        return status;
    }

    // conv_mode 1 pack (A row-major, b) + flush, and invalidate + unpack x.
    void pack_float(const float A[4][4], const float b[4]) {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) buf_.va[BA][i * 4 + j] = f2w(A[i][j]);
            buf_.va[BB][i] = f2w(b[i]);
        }
        p6_cache_flush(buf_.va[BA], kBufBytes);
        p6_cache_flush(buf_.va[BB], kBufBytes);
    }
    void unpack_float(float x[4]) {
        p6_cache_invalidate(buf_.va[BX], kBufBytes);
        for (int i = 0; i < 4; ++i) x[i] = w2f(buf_.va[BX][i]);
    }
    void invalidate_intermediates() {
        p6_cache_invalidate(buf_.va[BQT], kBufBytes);
        p6_cache_invalidate(buf_.va[BR], kBufBytes);
        p6_cache_invalidate(buf_.va[BY], kBufBytes);
    }
    float word_f(BufId id, int i) const { return w2f(buf_.va[id][i]); }
    uint32_t ctrl(int ip) { return p6_rd32(ip == 0 ? qrd_ : ip == 1 ? mv_ : bs_, AP_CTRL); }

private:
    static void w64(volatile uint32_t* b, uint32_t off, uint64_t a) {
        p6_wr32(b, off, (uint32_t)(a & 0xFFFFFFFFu));
        p6_wr32(b, off + 4, (uint32_t)(a >> 32));
    }
    static uint64_t r64(volatile uint32_t* b, uint32_t off) {
        return (uint64_t)p6_rd32(b, off) | ((uint64_t)p6_rd32(b, off + 4) << 32);
    }
    static bool wait_done(volatile uint32_t* b) {
        uint32_t n = 0;
        while (!(p6_rd32(b, AP_CTRL) & 0x2))
            if (++n > kPollLimit) return false;
        return true;
    }

    Buffers buf_;
    volatile uint32_t* qrd_ = nullptr;
    volatile uint32_t* mv_ = nullptr;
    volatile uint32_t* bs_ = nullptr;
    uint64_t base_[3];
};

// ---------------------------------------------------------------------------
// Timing (main.cpp time_sw / pl_solve / time_pl)
static volatile float g_sink;

struct SwTiming { double first_us, min_us, avg_us; };

inline SwTiming time_sw(const float A[4][4], const float b[4], SolverResult<float>& res) {
    SwTiming t;
    TP s = Clock::now();
    sw_solve<float>(A, b, res);
    TP e = Clock::now();
    t.first_us = to_us(e - s);
    g_sink = res.x[0];

    Clock::duration best = Clock::duration::max();
    for (int r = 0; r < kReps; ++r) {
        s = Clock::now();
        sw_solve<float>(A, b, res);
        P6_BARRIER();
        e = Clock::now();
        if (e - s < best) best = e - s;
        g_sink = res.x[0];
    }
    t.min_us = to_us(best);

    s = Clock::now();
    for (int r = 0; r < kReps; ++r) {
        sw_solve<float>(A, b, res);
        P6_BARRIER();
        g_sink = res.x[r & 3];
    }
    e = Clock::now();
    t.avg_us = to_us(e - s) / kReps;
    return t;
}

enum { ST_PACK, ST_QRD, ST_MV, ST_BS, ST_UNPACK, ST_N };
static const char* const kStageName[ST_N] = {"pack+flush", "QRD", "mat-vec", "back-sub", "inval+unpack"};

inline int pl_solve(Accel& acc, const float A[4][4], const float b[4], float x[4], Clock::duration st[ST_N]) {
    TP m[3];
    const TP t0 = Clock::now();
    acc.pack_float(A, b);
    const TP t1 = Clock::now();
    const int rc = acc.chain(CONV_PL, m);
    if (rc < 0) return rc;
    acc.unpack_float(x);
    const TP t5 = Clock::now();
    st[ST_PACK] = t1 - t0;
    st[ST_QRD] = m[0] - t1;
    st[ST_MV] = m[1] - m[0];
    st[ST_BS] = m[2] - m[1];
    st[ST_UNPACK] = t5 - m[2];
    return rc;
}

struct PlTiming {
    double first_us, min_us, avg_us;
    double stage_us[ST_N];
    int rc;
    int repeat_mismatch;
};

inline PlTiming time_pl(Accel& acc, const float A[4][4], const float b[4], float x[4]) {
    PlTiming t;
    std::memset(&t, 0, sizeof t);
    Clock::duration st[ST_N];
    TP s = Clock::now();
    t.rc = pl_solve(acc, A, b, x, st);
    TP e = Clock::now();
    t.first_us = to_us(e - s);
    if (t.rc < 0) return t;

    Clock::duration best = Clock::duration::max();
    Clock::duration sum[ST_N] = {};
    float xr[4];
    for (int r = 0; r < kReps; ++r) {
        s = Clock::now();
        const int rc = pl_solve(acc, A, b, xr, st);
        e = Clock::now();
        if (rc < 0) { t.rc = rc; return t; }
        if (e - s < best) best = e - s;
        for (int k = 0; k < ST_N; ++k) sum[k] += st[k];
        for (int i = 0; i < 4; ++i)
            if (f2w(xr[i]) != f2w(x[i])) { ++t.repeat_mismatch; break; }
    }
    t.min_us = to_us(best);
    for (int k = 0; k < ST_N; ++k) t.stage_us[k] = to_us(sum[k]) / kReps;

    s = Clock::now();
    for (int r = 0; r < kReps; ++r) {
        pl_solve(acc, A, b, xr, st);
        P6_BARRIER();
        g_sink = xr[r & 3];
    }
    e = Clock::now();
    t.avg_us = to_us(e - s) / kReps;
    return t;
}

// ---------------------------------------------------------------------------
// Checks (main.cpp check_x, on_q412_grid)
struct XCheck { double max_err, resid; };

inline XCheck check_x(int d, const float x[4]) {
    XCheck c = {0, 0};
    double r2 = 0;
    for (int i = 0; i < 4; ++i) {
        const double e = std::fabs((double)x[i] - kXref[d][i]);
        if (e > c.max_err) c.max_err = e;
        double s = -kB[d][i];
        for (int j = 0; j < 4; ++j) s += kA[d][i][j] * (double)x[j];
        r2 += s * s;
    }
    c.resid = std::sqrt(r2);
    return c;
}

inline bool on_q412_grid(const float v[4]) {
    for (int i = 0; i < 4; ++i) {
        const double s = (double)v[i] * 4096.0;
        if (s != std::floor(s)) return false;
    }
    return true;
}

inline bool same_as_baremetal(int d, const float x[4]) {
    for (int i = 0; i < 4; ++i)
        if ((double)x[i] * 4096.0 != (double)kBmPlXQ12[d][i]) return false;
    return true;
}

// ---------------------------------------------------------------------------
// Full run: self-test, 3 datasets x (SW float, PL conv_mode 1), summary.
struct Summary {
    int selftest;
    int fails;
    double sw_avg[P6_NUM_DATASETS], pl_avg[P6_NUM_DATASETS], pl_min[P6_NUM_DATASETS];
    double sum_sw, sum_pl, sum_pl_min, sum_stage[ST_N];
};

inline void put_vec(std::ostringstream& o, const char* label, const float v[4]) {
    o << "    " << label << " = [";
    for (int i = 0; i < 4; ++i) o << std::setw(10) << v[i] << (i < 3 ? " " : "]\n");
}

inline std::string run_report(Accel& acc, const char* env, Summary& sm) {
    using namespace std;
    ostringstream o;
    memset(&sm, 0, sizeof sm);
    o << "=== ELEC 522 Project 6, extra (3): " << env << ", float on ARM, PL accelerator conv_mode 1 ===\n";
    o << "timer = std::chrono::steady_clock, reps = " << kReps << "\n";
    o << hex << "Base: qrd 0x" << acc.base(0) << "  matvec 0x" << acc.base(1) << "  backsub 0x" << acc.base(2) << "\n";
    const Buffers& b = acc.buffers();
    o << "Buffers (phys):";
    for (int k = 0; k < BN; ++k) o << " " << kBufName[k] << " 0x" << b.pa[k];
    o << "\nBuffers (virt):";
    for (int k = 0; k < BN; ++k) o << " " << kBufName[k] << " 0x" << reinterpret_cast<uintptr_t>(b.va[k]);
    o << dec << "\n";
    if (!acc.mapped()) {
        o << "ERROR: /dev/mem mmap of the IP registers failed (run as root)\n";
        sm.fails = 1;
        return o.str();
    }

    acc.init_flush();
    sm.selftest = acc.selftest(CONV_PL);
    o << "Register readback / idle self-test: " << (sm.selftest ? "FAIL" : "PASS");
    if (sm.selftest) o << " (mask " << sm.selftest << ": 1/2/4 = qrd/matvec/backsub regs, 8/16/32 = not idle)";
    o << "\n" << fixed << setprecision(6);
    sm.fails = sm.selftest ? 1 : 0;

    for (int d = 0; d < P6_NUM_DATASETS; ++d) {
        o << "\n" << kDatasetName[d] << "\n";
        o << "    MATLAB x  = [";
        for (int i = 0; i < 4; ++i) o << setw(10) << kXref[d][i] << (i < 3 ? " " : "]\n");

        float A[4][4], bb[4];
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) A[i][j] = (float)kA[d][i][j];
            bb[i] = (float)kB[d][i];
        }

        // (a) SW only (float, same sw_solve<float> as the bare-metal app)
        SolverResult<float> sw;
        const SwTiming ts = time_sw(A, bb, sw);
        const XCheck cs = check_x(d, sw.x);
        put_vec(o, "SW x      ", sw.x);
        o << "      max|x - x_matlab| = " << scientific << setprecision(3) << cs.max_err << " (" << fixed
          << setprecision(4) << cs.max_err / kLsb << " LSB)  ||Ax-b|| = " << scientific << setprecision(3)
          << cs.resid << fixed << "\n";
        o << setprecision(3) << "      SW time us: first " << ts.first_us << "  min " << ts.min_us << "  avg "
          << ts.avg_us << "\n" << setprecision(6);

        // (b) PL, conv_mode 1
        float x[4];
        const PlTiming tp = time_pl(acc, A, bb, x);
        if (tp.rc < 0) {
            o << "    PL ERROR: " << (tp.rc == -1 ? "p6_qrd" : tp.rc == -2 ? "p6_matvec" : "p6_backsub")
              << " did not assert ap_done\n" << hex << "    AP_CTRL qrd=0x" << acc.ctrl(0) << " matvec=0x"
              << acc.ctrl(1) << " backsub=0x" << acc.ctrl(2) << dec
              << "  (bit0 start, bit1 done, bit2 idle, bit3 ready)\n";
            ++sm.fails;
            continue;
        }
        acc.invalidate_intermediates();
        o << "    PL R diag = [";
        for (int i = 0; i < 4; ++i) o << setw(10) << acc.word_f(BR, i * 5) << (i < 3 ? " " : "]\n");
        o << "    PL y      = [";
        for (int i = 0; i < 4; ++i) o << setw(10) << acc.word_f(BY, i) << (i < 3 ? " " : "]\n");
        put_vec(o, "PL x      ", x);

        const XCheck cp = check_x(d, x);
        double d_sw = 0;
        for (int i = 0; i < 4; ++i) d_sw = fmax(d_sw, fabs((double)x[i] - (double)sw.x[i]));
        const bool grid = on_q412_grid(x);
        const bool bm = same_as_baremetal(d, x);
        const bool ok = (tp.rc == 0) && (cp.max_err <= kXLimit) && (tp.repeat_mismatch == 0) && grid && bm;
        if (!ok) ++sm.fails;
        o << "      max|x - x_matlab| = " << scientific << setprecision(3) << cp.max_err << " (" << fixed
          << setprecision(2) << cp.max_err / kLsb << " LSB)  ||Ax-b|| = " << scientific << setprecision(3)
          << cp.resid << fixed << "  max|x_PL - x_SW| = " << setprecision(2) << d_sw / kLsb << " LSB\n";
        o << "      back-sub status " << tp.rc << ", repeat mismatches " << tp.repeat_mismatch << "/" << kReps
          << ", x on Q4.12 grid " << (grid ? "yes" : "NO") << ", same bits as bare-metal PL x "
          << (bm ? "yes" : "NO") << "  -> " << (ok ? "PASS" : "FAIL") << "\n";
        o << setprecision(3) << "      PL time us: first " << tp.first_us << "  min " << tp.min_us << "  avg "
          << tp.avg_us << "\n      PL stages avg us:";
        for (int k = 0; k < ST_N; ++k) o << " " << kStageName[k] << " " << tp.stage_us[k];
        o << "\n      speedup SW/PL (avg) = " << setprecision(2) << ts.avg_us / tp.avg_us << "\n" << setprecision(6);

        sm.sw_avg[d] = ts.avg_us;
        sm.pl_avg[d] = tp.avg_us;
        sm.pl_min[d] = tp.min_us;
        sm.sum_sw += ts.avg_us;
        sm.sum_pl += tp.avg_us;
        sm.sum_pl_min += tp.min_us;
        for (int k = 0; k < ST_N; ++k) sm.sum_stage[k] += tp.stage_us[k];
    }

    o << "\n=== Summary: avg us per solve (" << env << ", float on ARM, conv_mode 1) ===\n" << setprecision(3);
    o << "  SW only float (C++)  total (3 datasets) " << sm.sum_sw << "\n";
    o << "  PL accelerated       total (3 datasets) " << sm.sum_pl << "  (min-based " << sm.sum_pl_min << ")\n";
    o << "  PL stage totals:";
    for (int k = 0; k < ST_N; ++k) o << " " << kStageName[k] << " " << sm.sum_stage[k];
    o << "\n  speedup SW/PL (total) = " << setprecision(2) << (sm.sum_pl > 0 ? sm.sum_sw / sm.sum_pl : 0.0) << "\n";
    o << "  RESULT: " << (sm.fails ? "FAILED" : "ALL PASS") << " (failures " << sm.fails << ")\n";
    o << "=== done ===\n";
    return o.str();
}

}  // namespace p6

#endif  // P6_LINUX_H
