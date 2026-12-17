// Bare-metal Vitis application for qrd_atsa_pe_top.
// The generated HLS driver registers hold DDR addresses; Q and R are written
// by the IP into the buffers whose addresses are passed through those regs.

#include "xparameters.h"
#include "xil_cache.h"
#include "xil_printf.h"
#include "xqrd_atsa_pe_top.h"

#include <stdint.h>

#define QRD_N 4
#define QRD_FRAC_BITS 12
#define QRD_SCALE (1 << QRD_FRAC_BITS)

// Vivado/Vitis releases may emit either naming form for an HLS IP base address.
#ifndef QRD_ATSA_BASEADDR
#if defined(XPAR_QRD_ATSA_PE_TOP_0_BASEADDR)
#define QRD_ATSA_BASEADDR XPAR_QRD_ATSA_PE_TOP_0_BASEADDR
#elif defined(XPAR_XQRD_ATSA_PE_TOP_0_BASEADDR)
#define QRD_ATSA_BASEADDR XPAR_XQRD_ATSA_PE_TOP_0_BASEADDR
#else
#error "Set QRD_ATSA_BASEADDR to the qrd_atsa_pe_top AXI-Lite base address from xparameters.h"
#endif
#endif

// data_t is ap_fixed<16,4,AP_RND,AP_SAT>: signed Q4.12 in DDR.
// Keep the buffers cache-line aligned and grouped so cache maintenance covers
// all bytes that the HLS m_axi ports can access.
struct __attribute__((aligned(64))) MatrixBuffers {
    int16_t A[QRD_N][QRD_N];
    int16_t Q[QRD_N][QRD_N];
    int16_t R[QRD_N][QRD_N];
};

static MatrixBuffers buffers;
static XQrd_atsa_pe_top qrd;

static const double kSample[QRD_N][QRD_N] = {
    {0.6900, 0.5054, 0.5914, 0.5547},
    {0.3784, 0.2577, 0.2073, 0.6262},
    {0.3401, 0.8438, 0.0687, 0.4099},
    {0.8799, 0.3194, 0.9805, 0.0850}
};

static const double kMixedSign[QRD_N][QRD_N] = {
    { 2.00,  0.50,  0.25, -0.25},
    { 0.50,  1.75, -0.50,  0.25},
    {-0.25,  0.50,  1.50,  0.50},
    { 0.25, -0.50,  0.75,  1.75}
};

static const double kQrLimit = 5.0e-3;
static const double kOrthLimit = 5.0e-3;
static const double kLowerLimit = 2.0e-3;
static int failures = 0;

static double abs_double(double x) { return (x < 0.0) ? -x : x; }

// Match AP_RND for the supported test values, then saturate to signed Q4.12.
static int16_t to_q4_12(double value) {
    double scaled = value * QRD_SCALE;
    int32_t raw = (int32_t)(scaled >= 0.0 ? scaled + 0.5 : scaled - 0.5);
    if (raw > 32767) raw = 32767;
    if (raw < -32768) raw = -32768;
    return (int16_t)raw;
}

static double from_q4_12(int16_t raw) {
    return (double)raw / QRD_SCALE;
}

// xil_printf has limited floating-point formatting support, so print values
// rounded to six decimal places using integer formatting.
static void print_decimal(const char* label, double value) {
    int32_t scaled = (int32_t)(value * 1000000.0 + (value >= 0.0 ? 0.5 : -0.5));
    int32_t magnitude = scaled < 0 ? -scaled : scaled;
    xil_printf("%s", label);
    if (scaled < 0) xil_printf("-");
    xil_printf("%d.%06d", magnitude / 1000000, magnitude % 1000000);
}

static void print_matrix(const char* label, const int16_t M[QRD_N][QRD_N]) {
    xil_printf("%s\r\n", label);
    for (int row = 0; row < QRD_N; ++row) {
        for (int col = 0; col < QRD_N; ++col) {
            double value = from_q4_12(M[row][col]);
            int32_t scaled = (int32_t)(value * 10000.0 + (value >= 0.0 ? 0.5 : -0.5));
            int32_t magnitude = scaled < 0 ? -scaled : scaled;
            if (scaled < 0) xil_printf("-");
            xil_printf("%d.%04d%s", magnitude / 10000, magnitude % 10000,
                       col == QRD_N - 1 ? "\r\n" : " ");
        }
    }
}

static void check_metric(const char* name, double value, double limit) {
    const int pass = value <= limit;
    xil_printf("%s %s: ", pass ? "PASS" : "FAIL", name);
    print_decimal("", value);
    xil_printf(" (limit ");
    print_decimal("", limit);
    xil_printf(")\r\n");
    if (!pass) ++failures;
}

static int run_matrix(const char* name, const double source[QRD_N][QRD_N]) {
    for (int row = 0; row < QRD_N; ++row) {
        for (int col = 0; col < QRD_N; ++col) {
            buffers.A[row][col] = to_q4_12(source[row][col]);
            buffers.Q[row][col] = 0;
            buffers.R[row][col] = 0;
        }
    }

    // Flush input and output cache lines before the PL master accesses DDR.
    Xil_DCacheFlushRange((INTPTR)&buffers, sizeof(buffers));

    XQrd_atsa_pe_top_Set_A_in(&qrd, (u64)(UINTPTR)buffers.A);
    XQrd_atsa_pe_top_Set_Q_out(&qrd, (u64)(UINTPTR)buffers.Q);
    XQrd_atsa_pe_top_Set_R_out(&qrd, (u64)(UINTPTR)buffers.R);
    XQrd_atsa_pe_top_Start(&qrd);

    // A finite wait prevents a failed AXI connection from hanging the app.
    uint32_t timeout = 100000000U;
    while (!XQrd_atsa_pe_top_IsDone(&qrd) && timeout != 0U) --timeout;
    if (timeout == 0U) {
        xil_printf("FAIL %s: accelerator timeout\r\n", name);
        ++failures;
        return 0;
    }

    // Discard stale PS cache lines before reading PL-written output buffers.
    Xil_DCacheInvalidateRange((INTPTR)&buffers, sizeof(buffers));

    xil_printf("\r\n===== %s =====\r\n", name);
    print_matrix("A (Q4.12):", buffers.A);
    print_matrix("Q:", buffers.Q);
    print_matrix("R:", buffers.R);

    double max_qr_error = 0.0;
    double max_orth_error = 0.0;
    double max_lower_error = 0.0;
    for (int row = 0; row < QRD_N; ++row) {
        for (int col = 0; col < QRD_N; ++col) {
            double qr = 0.0;
            double orth = 0.0;
            for (int k = 0; k < QRD_N; ++k) {
                qr += from_q4_12(buffers.Q[row][k]) * from_q4_12(buffers.R[k][col]);
                orth += from_q4_12(buffers.Q[k][row]) * from_q4_12(buffers.Q[k][col]);
            }
            const double qr_error = abs_double(qr - from_q4_12(buffers.A[row][col]));
            const double identity = row == col ? 1.0 : 0.0;
            const double orth_error = abs_double(orth - identity);
            if (qr_error > max_qr_error) max_qr_error = qr_error;
            if (orth_error > max_orth_error) max_orth_error = orth_error;
            if (row > col) {
                const double lower_error = abs_double(from_q4_12(buffers.R[row][col]));
                if (lower_error > max_lower_error) max_lower_error = lower_error;
            }
        }
    }

    check_metric("QR ~= A max_abs_error", max_qr_error, kQrLimit);
    check_metric("Q^TQ ~= I max_abs_error", max_orth_error, kOrthLimit);
    check_metric("lower-triangle R max_abs_error", max_lower_error, kLowerLimit);
    return 1;
}

int main() {
    xil_printf("4x4 CORDIC ATSA QRD hardware test\r\n");
    xil_printf("AXI-Lite base address: 0x%08x\r\n", (uint32_t)QRD_ATSA_BASEADDR);

    // Initialize the generated driver's public instance fields directly from
    // the Vivado address map, avoiding assumptions about generated DeviceId names.
    qrd.Ctrl_BaseAddress = (u64)QRD_ATSA_BASEADDR;
    qrd.IsReady = XIL_COMPONENT_IS_READY;

    run_matrix("Project 5 sample matrix", kSample);
    run_matrix("additional mixed-sign matrix", kMixedSign);

    xil_printf("\r\nSUMMARY failures=%d\r\n", failures);
    return failures == 0 ? 0 : 1;
}
