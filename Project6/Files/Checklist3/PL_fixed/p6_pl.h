// ELEC 522 Project 6 - PS-side control of the three PL IPs (bare-metal)
// File  : src/arm_Vitis/Bare-metal/PL_fixed/p6_pl.h
// Role  : DDR word buffers, cache maintenance, IP init, and the
//         QRD -> mat-vec -> back-sub chain through the Vitis HLS drivers.
//         Shared by the ap_fixed app (item 3, conv_mode 0) and the float app
//         (item 4, conv_mode 1); only the pack/unpack functions differ.
// Origin: NEW. Driver usage follows Reference/Ref_example/2026_t_fixed_PS_conv/
//         arm_Vitis/main.cc (Initialize -> Set -> Start -> poll).  The m_axi
//         buffers and cache handling are new (the reference uses s_axilite only).
//
// Hardware (Vivado design_1, see docs/Evaluation_Checklist_Plan.md appendix B):
//   control : M_AXI_HPM0_LPD -> axi_smc -> s_axi_CTRL
//             p6_backsub_0 0x8000_0000, p6_matvec_0 0x8001_0000, p6_qrd_0 0x8002_0000
//   data    : m_axi x5 -> axi_smc_1 -> S_AXI_HP0_FPD -> DDR (HP0 is NOT cache coherent)
//
// Cache rules used here (A53 line = 64 bytes):
//   1. Every buffer is one 64-byte, 64-byte-aligned line, so a flush or an
//      invalidate never touches a neighbouring variable.
//   2. p6_pl_init() flushes all six buffers once.  This writes back the dirty
//      lines left by the C start-up code (.bss zeroing); otherwise a later
//      eviction could overwrite data the PL has written to DDR.
//   3. Inputs (A, b): the PS writes them, then flushes before ap_start.
//   4. Q^T, R, y: written and read only by the PL; the PS never writes them.
//   5. Output x (and Q^T, R, y when printed): invalidate after ap_done, before reading.
#ifndef P6_PL_H
#define P6_PL_H

#include <stdint.h>
#include <string.h>

#include "xparameters.h"
#include "xil_types.h"
#include "xil_cache.h"
#include "xstatus.h"
#include "xiltimer.h"

#include "xp6_qrd.h"
#include "xp6_matvec.h"
#include "xp6_backsub.h"

#include "p6_solver.h"      // fix16_t = ap_fixed<16,4,AP_RND,AP_SAT>

// ---------------------------------------------------------------------------
// Base addresses: xparameters.h names (SDT flow, then classic flow), else the
// values from the Vivado Address Editor.
#if defined(XPAR_P6_QRD_0_BASEADDR)
#define P6_QRD_BASE XPAR_P6_QRD_0_BASEADDR
#elif defined(XPAR_P6_QRD_0_S_AXI_CTRL_BASEADDR)
#define P6_QRD_BASE XPAR_P6_QRD_0_S_AXI_CTRL_BASEADDR
#else
#define P6_QRD_BASE 0x80020000UL
#endif

#if defined(XPAR_P6_MATVEC_0_BASEADDR)
#define P6_MATVEC_BASE XPAR_P6_MATVEC_0_BASEADDR
#elif defined(XPAR_P6_MATVEC_0_S_AXI_CTRL_BASEADDR)
#define P6_MATVEC_BASE XPAR_P6_MATVEC_0_S_AXI_CTRL_BASEADDR
#else
#define P6_MATVEC_BASE 0x80010000UL
#endif

#if defined(XPAR_P6_BACKSUB_0_BASEADDR)
#define P6_BACKSUB_BASE XPAR_P6_BACKSUB_0_BASEADDR
#elif defined(XPAR_P6_BACKSUB_0_S_AXI_CTRL_BASEADDR)
#define P6_BACKSUB_BASE XPAR_P6_BACKSUB_0_S_AXI_CTRL_BASEADDR
#else
#define P6_BACKSUB_BASE 0x80000000UL
#endif

#define P6_CONV_PS 0u        // method 1: words hold ap_fixed<16,4> raw bits
#define P6_CONV_PL 1u        // method 2: words hold IEEE-754 float bits

#define P6_POLL_LIMIT 10000000u   // ~1 s of polling before reporting a timeout

// Return codes of p6_pl_chain() below 0 (>= 0 is the back-sub status word)
#define P6_ERR_QRD_TIMEOUT     (-1)
#define P6_ERR_MATVEC_TIMEOUT  (-2)
#define P6_ERR_BACKSUB_TIMEOUT (-3)

// ---------------------------------------------------------------------------
// DDR buffers: one cache line each (16 x 32-bit words = 64 bytes)
struct alignas(64) P6Buf { u32 w[16]; };

static P6Buf gA, gB, gQT, gR, gY, gX;

static XP6_qrd     gQrd;
static XP6_matvec  gMatvec;
static XP6_backsub gBacksub;

static inline u64 p6_addr(const P6Buf& b) { return (u64)(UINTPTR)b.w; }
static inline void p6_flush(const P6Buf& b)      { Xil_DCacheFlushRange((INTPTR)b.w, sizeof(P6Buf)); }
static inline void p6_invalidate(const P6Buf& b) { Xil_DCacheInvalidateRange((INTPTR)b.w, sizeof(P6Buf)); }

// ---------------------------------------------------------------------------
// Initialization.  Uses the driver lookup; if the config table does not hold
// the IP (wrong platform), falls back to the fixed base address so that the
// readback test below still tells what is wrong.
template <typename Inst>
static void p6_force_base(Inst& inst, UINTPTR base) {
    inst.Ctrl_BaseAddress = base;
    inst.IsReady = XIL_COMPONENT_IS_READY;
}

static int p6_pl_init() {
    int bad = 0;
#ifdef SDT
    if (XP6_qrd_Initialize(&gQrd, P6_QRD_BASE) != XST_SUCCESS)             { p6_force_base(gQrd, P6_QRD_BASE); bad |= 1; }
    if (XP6_matvec_Initialize(&gMatvec, P6_MATVEC_BASE) != XST_SUCCESS)    { p6_force_base(gMatvec, P6_MATVEC_BASE); bad |= 2; }
    if (XP6_backsub_Initialize(&gBacksub, P6_BACKSUB_BASE) != XST_SUCCESS) { p6_force_base(gBacksub, P6_BACKSUB_BASE); bad |= 4; }
#else
    if (XP6_qrd_Initialize(&gQrd, 0) != XST_SUCCESS)         { p6_force_base(gQrd, P6_QRD_BASE); bad |= 1; }
    if (XP6_matvec_Initialize(&gMatvec, 0) != XST_SUCCESS)   { p6_force_base(gMatvec, P6_MATVEC_BASE); bad |= 2; }
    if (XP6_backsub_Initialize(&gBacksub, 0) != XST_SUCCESS) { p6_force_base(gBacksub, P6_BACKSUB_BASE); bad |= 4; }
#endif
    // Rule 2: clean every buffer line once.
    p6_flush(gA); p6_flush(gB); p6_flush(gQT); p6_flush(gR); p6_flush(gY); p6_flush(gX);
    return bad;   // bit i set = driver lookup failed for IP i (qrd, matvec, backsub)
}

// Register readback test: writes the buffer addresses and conv_mode, reads
// them back.  A mismatch means the control path (base address, AXI-Lite) is wrong.
static int p6_pl_selftest(u32 conv) {
    int err = 0;
    XP6_qrd_Set_A_in(&gQrd, p6_addr(gA));
    XP6_qrd_Set_QT_out(&gQrd, p6_addr(gQT));
    XP6_qrd_Set_R_out(&gQrd, p6_addr(gR));
    XP6_qrd_Set_conv_mode(&gQrd, conv);
    if (XP6_qrd_Get_A_in(&gQrd) != p6_addr(gA) || XP6_qrd_Get_QT_out(&gQrd) != p6_addr(gQT) ||
        XP6_qrd_Get_R_out(&gQrd) != p6_addr(gR) || XP6_qrd_Get_conv_mode(&gQrd) != conv) err |= 1;

    XP6_matvec_Set_M_in(&gMatvec, p6_addr(gQT));
    XP6_matvec_Set_v_in(&gMatvec, p6_addr(gB));
    XP6_matvec_Set_y_out(&gMatvec, p6_addr(gY));
    XP6_matvec_Set_conv_mode(&gMatvec, conv);
    if (XP6_matvec_Get_M_in(&gMatvec) != p6_addr(gQT) || XP6_matvec_Get_v_in(&gMatvec) != p6_addr(gB) ||
        XP6_matvec_Get_y_out(&gMatvec) != p6_addr(gY) || XP6_matvec_Get_conv_mode(&gMatvec) != conv) err |= 2;

    XP6_backsub_Set_R_in(&gBacksub, p6_addr(gR));
    XP6_backsub_Set_y_in(&gBacksub, p6_addr(gY));
    XP6_backsub_Set_x_out(&gBacksub, p6_addr(gX));
    XP6_backsub_Set_conv_mode(&gBacksub, conv);
    if (XP6_backsub_Get_R_in(&gBacksub) != p6_addr(gR) || XP6_backsub_Get_y_in(&gBacksub) != p6_addr(gY) ||
        XP6_backsub_Get_x_out(&gBacksub) != p6_addr(gX) || XP6_backsub_Get_conv_mode(&gBacksub) != conv) err |= 4;

    if (!XP6_qrd_IsIdle(&gQrd))         err |= 8;
    if (!XP6_matvec_IsIdle(&gMatvec))   err |= 16;
    if (!XP6_backsub_IsIdle(&gBacksub)) err |= 32;
    return err;
}

// ---------------------------------------------------------------------------
// The PL chain.  Assumes gA, gB are filled and flushed.  For each IP the
// registers are written again (part of the per-solve control cost), then
// ap_start, then ap_done is polled.  marks[0..2] = time at the end of each IP.
static inline int p6_pl_chain(u32 conv, XTime marks[3]) {
    u32 n;

    XP6_qrd_Set_A_in(&gQrd, p6_addr(gA));
    XP6_qrd_Set_QT_out(&gQrd, p6_addr(gQT));
    XP6_qrd_Set_R_out(&gQrd, p6_addr(gR));
    XP6_qrd_Set_conv_mode(&gQrd, conv);
    XP6_qrd_Start(&gQrd);
    n = 0;
    while (!XP6_qrd_IsDone(&gQrd)) if (++n > P6_POLL_LIMIT) return P6_ERR_QRD_TIMEOUT;
    XTime_GetTime(&marks[0]);

    XP6_matvec_Set_M_in(&gMatvec, p6_addr(gQT));
    XP6_matvec_Set_v_in(&gMatvec, p6_addr(gB));
    XP6_matvec_Set_y_out(&gMatvec, p6_addr(gY));
    XP6_matvec_Set_conv_mode(&gMatvec, conv);
    XP6_matvec_Start(&gMatvec);
    n = 0;
    while (!XP6_matvec_IsDone(&gMatvec)) if (++n > P6_POLL_LIMIT) return P6_ERR_MATVEC_TIMEOUT;
    XTime_GetTime(&marks[1]);

    XP6_backsub_Set_R_in(&gBacksub, p6_addr(gR));
    XP6_backsub_Set_y_in(&gBacksub, p6_addr(gY));
    XP6_backsub_Set_x_out(&gBacksub, p6_addr(gX));
    XP6_backsub_Set_conv_mode(&gBacksub, conv);
    XP6_backsub_Start(&gBacksub);
    n = 0;
    while (!XP6_backsub_IsDone(&gBacksub)) if (++n > P6_POLL_LIMIT) return P6_ERR_BACKSUB_TIMEOUT;
    const int status = (int)XP6_backsub_Get_return(&gBacksub);
    XTime_GetTime(&marks[2]);
    return status;
}

// Raw AP_CTRL words, printed on a timeout (bit0 start, 1 done, 2 idle, 3 ready).
static inline u32 p6_ctrl_qrd()     { return XP6_qrd_ReadReg(gQrd.Ctrl_BaseAddress, XP6_QRD_CTRL_ADDR_AP_CTRL); }
static inline u32 p6_ctrl_matvec()  { return XP6_matvec_ReadReg(gMatvec.Ctrl_BaseAddress, XP6_MATVEC_CTRL_ADDR_AP_CTRL); }
static inline u32 p6_ctrl_backsub() { return XP6_backsub_ReadReg(gBacksub.Ctrl_BaseAddress, XP6_BACKSUB_CTRL_ADDR_AP_CTRL); }

// ---------------------------------------------------------------------------
// Word <-> value conversion at the PS side.
// conv_mode 0: the PS already computes in ap_fixed<16,4>; it only moves the
//              16 raw bits into a 32-bit word (zero-extended; the IP reads the
//              low 16 bits and returns them sign-extended).
static inline u32 p6_fixed_to_word(fix16_t v) {
    return (u32)v.range(15, 0).to_uint();
}
static inline fix16_t p6_word_to_fixed(u32 w) {
    fix16_t v;
    v.range(15, 0) = ap_uint<16>(w & 0xFFFFu);
    return v;
}
// conv_mode 1: IEEE-754 float bits, converted inside the PL.
static inline u32 p6_float_to_word(float f) { u32 w; memcpy(&w, &f, sizeof w); return w; }
static inline float p6_word_to_float(u32 w) { float f; memcpy(&f, &w, sizeof f); return f; }

// Pack inputs (A row-major, b) and flush them (rule 3).
static inline void p6_pack_fixed(const fix16_t A[4][4], const fix16_t b[4]) {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) gA.w[i * 4 + j] = p6_fixed_to_word(A[i][j]);
        gB.w[i] = p6_fixed_to_word(b[i]);
    }
    p6_flush(gA); p6_flush(gB);
}
static inline void p6_pack_float(const float A[4][4], const float b[4]) {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) gA.w[i * 4 + j] = p6_float_to_word(A[i][j]);
        gB.w[i] = p6_float_to_word(b[i]);
    }
    p6_flush(gA); p6_flush(gB);
}

// Invalidate and read x (rule 5).
static inline void p6_unpack_fixed(fix16_t x[4]) {
    p6_invalidate(gX);
    for (int i = 0; i < 4; ++i) x[i] = p6_word_to_fixed(gX.w[i]);
}
static inline void p6_unpack_float(float x[4]) {
    p6_invalidate(gX);
    for (int i = 0; i < 4; ++i) x[i] = p6_word_to_float(gX.w[i]);
}

// Intermediate results for printing/checking (not timed).
static inline void p6_invalidate_intermediates() {
    p6_invalidate(gQT); p6_invalidate(gR); p6_invalidate(gY);
}

#endif // P6_PL_H
