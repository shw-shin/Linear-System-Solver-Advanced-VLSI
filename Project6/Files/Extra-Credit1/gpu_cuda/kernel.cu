// ELEC 522 Project 6 - Extra credit (2): GPU / CUDA version of the ARM solver
// Role  : Solve A x = b with the same 3 stages as the ARM / FPGA design
//           1. Givens QR      (A = Q R, Q^T formed explicitly)
//           2. mat-vec        (y = Q^T b)
//           3. back-substitution (column oriented, R x = y)
//         on the GPU (CUDA, float) and on the CPU (single thread, float), for
//           - 4x4     : the 3 project datasets (datasets.h, MATLAB x reference)
//           - 64x64   : fixed-seed random, diagonally dominant
//           - 128x128 : fixed-seed random, diagonally dominant
//         and report time / speedup / accuracy.
// Origin: NEW. Timing method follows Project 1 (Proj1_kernel.cu: cudaEvent
//         around an nIter loop, "Performance / Time / Size" and
//         "WorkgroupSize" lines); transfer timing follows Project 2
//         (Problem2_CUDA). The CPU solver is the float path of
//         src/arm_Vitis/Arm-only/p6_solver.h generalized to N x N.
// Build : Visual Studio 2026, "CUDA 13.3 Runtime" project, Release | x64.
//         Replace the template kernel.cu with this file and add datasets.h.
//         Code generation is left at the template default (compute_75,sm_75)
//         as in the Project 1 reference project.
//
// Parallel Givens order (Sameh-Kuck):
//   The rotation that zeroes element (i, k) acts on rows (i-1, i) and runs in
//   step t = (N-1-i) + 2k.  There are 2N-3 steps.  In one step the active
//   columns are k = max(0, t-N+2) .. min(t/2, N-2) and their row pairs never
//   overlap, so all rotations of one step run at the same time.
//   For N = 4 the steps are
//     t0: (2,3,c0)  t1: (1,2,c0)  t2: (0,1,c0)+(2,3,c1)  t3: (1,2,c1)  t4: (2,3,c2)
//   which is the ARM / FPGA ATSA order with the two independent rotations
//   (0,1,c0) and (2,3,c1) done together, so the result is the same.

#include "cuda_runtime.h"
#include "device_launch_parameters.h"

#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <cstdint>
#include <chrono>
#include <vector>

#include "datasets.h"

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------
#define MAXN 1024                       // largest N the kernels accept (shared arrays)

static const int kThreadList[]  = { 32, 64, 128, 256, 512, 1024 };
static const int kNumThreadCfg  = sizeof(kThreadList) / sizeof(kThreadList[0]);
static const int kBlocks        = 1;    // design choice: one block, __syncthreads() between steps

static const int kIterSmall     = 10000;  // nIter for 4x4
static const int kIterLarge     = 1000;   // nIter for 64x64 and 128x128

// Pass limits (float solver)
static const double kTolSmall   = 1.0e-4;  // 4x4: max|x - x_MATLAB|
static const double kTolLarge   = 1.0e-3;  // 64/128: max|x - x_true|
static const double kTolGpuCpu  = 1.0e-4;  // max|x_GPU - x_CPU|

#define CUDA_CHECK(call)                                                        \
    do {                                                                        \
        cudaError_t err__ = (call);                                             \
        if (err__ != cudaSuccess) {                                             \
            fprintf(stderr, "CUDA error %s at %s:%d: %s\n", #call, __FILE__,    \
                    __LINE__, cudaGetErrorString(err__));                       \
            exit(EXIT_FAILURE);                                                 \
        }                                                                       \
    } while (0)

// ---------------------------------------------------------------------------
// Sameh-Kuck schedule helpers (shared by CPU and GPU)
// ---------------------------------------------------------------------------
__host__ __device__ inline int sk_num_steps(int n) { return 2 * n - 3; }
__host__ __device__ inline int sk_kmin(int t, int n) { int v = t - n + 2; return v > 0 ? v : 0; }
__host__ __device__ inline int sk_kmax(int t, int n) { int v = t / 2; return v < n - 2 ? v : n - 2; }
// lower row of the rotation for column k in step t (upper row = lower - 1)
__host__ __device__ inline int sk_lower_row(int t, int k, int n) { return n - 1 - (t - 2 * k); }

// ---------------------------------------------------------------------------
// GPU kernels (one block; all loops are strided by blockDim.x so any thread
// count works)
// ---------------------------------------------------------------------------

// Stage 1: R = A, QT = I, then 2N-3 parallel Givens steps.
__global__ void qrGivensKernel(const float* A, float* QT, float* R, int n)
{
    __shared__ float sc[MAXN / 2];
    __shared__ float ss[MAXN / 2];
    const int tid = threadIdx.x;
    const int nt  = blockDim.x;

    for (int idx = tid; idx < n * n; idx += nt) {
        R[idx]  = A[idx];
        QT[idx] = (idx / n == idx % n) ? 1.0f : 0.0f;
    }
    __syncthreads();

    const int steps = sk_num_steps(n);
    for (int t = 0; t < steps; ++t) {
        const int kmin = sk_kmin(t, n);
        const int nrot = sk_kmax(t, n) - kmin + 1;

        // (a) one thread per rotation: c, s, r (same formula as the ARM float path)
        for (int q = tid; q < nrot; q += nt) {
            const int k = kmin + q;
            const int l = sk_lower_row(t, k, n);
            const int u = l - 1;
            const float a = R[u * n + k];
            const float b = R[l * n + k];
            const float r = sqrtf(a * a + b * b);
            float c, s;
            if (r == 0.0f) { c = 1.0f; s = 0.0f; }
            else           { c = a / r; s = b / r; }
            sc[q] = c; ss[q] = s;
            R[u * n + k] = r;
            R[l * n + k] = 0.0f;
        }
        __syncthreads();

        // (b) (rotation, column) work items: columns 0..n-1 of R (only j > k
        //     are used) and columns 0..n-1 of QT
        const int width = 2 * n;
        for (int w = tid; w < nrot * width; w += nt) {
            const int q  = w / width;
            const int jj = w - q * width;
            const int k  = kmin + q;
            const int l  = sk_lower_row(t, k, n);
            const int u  = l - 1;
            const float c = sc[q], s = ss[q];
            float* M;
            int j;
            if (jj < n) { if (jj <= k) continue; M = R;  j = jj; }
            else        {                        M = QT; j = jj - n; }
            const float mu = M[u * n + j];
            const float ml = M[l * n + j];
            M[u * n + j] = c * mu + s * ml;
            M[l * n + j] = c * ml - s * mu;
        }
        __syncthreads();
    }
}

// Stage 2: y = QT b, one thread per row.
__global__ void matVecKernel(const float* QT, const float* b, float* y, int n)
{
    for (int i = threadIdx.x; i < n; i += blockDim.x) {
        float sum = 0.0f;
        for (int k = 0; k < n; ++k) sum += QT[i * n + k] * b[k];
        y[i] = sum;
    }
}

// Stage 3: column-oriented back-substitution (same as ARM sw_back_sub).
// flag[0] = 1 if a zero pivot was found.
__global__ void backSubKernel(const float* R, const float* y, float* x, int* flag, int n)
{
    __shared__ float yw[MAXN];
    __shared__ float xj;
    const int tid = threadIdx.x;
    const int nt  = blockDim.x;

    for (int i = tid; i < n; i += nt) yw[i] = y[i];
    if (tid == 0) flag[0] = 0;
    __syncthreads();

    for (int j = n - 1; j >= 0; --j) {
        if (tid == 0) {
            const float d = R[j * n + j];
            if (d == 0.0f) { flag[0] = 1; xj = 0.0f; }
            else           { xj = yw[j] / d; }
            x[j] = xj;
        }
        __syncthreads();
        for (int i = tid; i < j; i += nt) yw[i] = yw[i] - R[i * n + j] * xj;
        __syncthreads();
    }
}

// ---------------------------------------------------------------------------
// CPU reference (single thread, float, same algorithm and same order)
// ---------------------------------------------------------------------------
static void cpu_qr_givens(const float* A, float* QT, float* R, int n)
{
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            R[i * n + j]  = A[i * n + j];
            QT[i * n + j] = (i == j) ? 1.0f : 0.0f;
        }
    const int steps = sk_num_steps(n);
    for (int t = 0; t < steps; ++t) {
        const int kmin = sk_kmin(t, n), kmax = sk_kmax(t, n);
        for (int k = kmin; k <= kmax; ++k) {
            const int l = sk_lower_row(t, k, n);
            const int u = l - 1;
            const float a = R[u * n + k];
            const float b = R[l * n + k];
            const float r = std::sqrt(a * a + b * b);
            float c, s;
            if (r == 0.0f) { c = 1.0f; s = 0.0f; }
            else           { c = a / r; s = b / r; }
            for (int j = k + 1; j < n; ++j) {
                const float ru = c * R[u * n + j] + s * R[l * n + j];
                const float rl = c * R[l * n + j] - s * R[u * n + j];
                R[u * n + j] = ru; R[l * n + j] = rl;
            }
            R[u * n + k] = r; R[l * n + k] = 0.0f;
            for (int j = 0; j < n; ++j) {
                const float tu = c * QT[u * n + j] + s * QT[l * n + j];
                const float tl = c * QT[l * n + j] - s * QT[u * n + j];
                QT[u * n + j] = tu; QT[l * n + j] = tl;
            }
        }
    }
}

static void cpu_matvec(const float* QT, const float* b, float* y, int n)
{
    for (int i = 0; i < n; ++i) {
        float sum = 0.0f;
        for (int k = 0; k < n; ++k) sum += QT[i * n + k] * b[k];
        y[i] = sum;
    }
}

static bool cpu_back_sub(const float* R, const float* y, float* x, float* yw, int n)
{
    for (int i = 0; i < n; ++i) yw[i] = y[i];
    bool singular = false;
    for (int j = n - 1; j >= 0; --j) {
        const float d = R[j * n + j];
        if (d == 0.0f) { singular = true; x[j] = 0.0f; continue; }
        x[j] = yw[j] / d;
        for (int i = 0; i < j; ++i) yw[i] = yw[i] - R[i * n + j] * x[j];
    }
    return !singular;
}

// ---------------------------------------------------------------------------
// Operation counts (for the Project 1 "Performance= ... MFlop/s" line)
//   rotation: 2 mul + 1 add + 1 sqrt + 2 div = 6 flops
//   one column update of a row pair: 4 mul + 2 add = 6 flops
// ---------------------------------------------------------------------------
static double flops_qr(int n)
{
    double f = 0.0;
    for (int k = 0; k <= n - 2; ++k) {
        const double rot = (double)(n - 1 - k);                 // rotations in column k
        f += rot * (6.0 + 6.0 * (n - 1 - k) + 6.0 * n);         // c/s + R cols + QT cols
    }
    return f;
}
static double flops_matvec(int n)  { return 2.0 * n * n; }
static double flops_backsub(int n) { return (double)n + (double)n * (n - 1); }  // n div + (mul+sub) per update

// ---------------------------------------------------------------------------
// Test cases
// ---------------------------------------------------------------------------
struct TestCase {
    char name[96];
    int n;
    int nIter;
    std::vector<float>  A, b;    // row-major float input
    std::vector<double> Ad, bd;  // double copy for the residual
    std::vector<double> xref;    // MATLAB x (4x4) or x_true (random)
    double tol;
};

static uint32_t g_lcg = 1;
static double lcg_uniform_pm1()   // uniform in [-1, 1)
{
    g_lcg = 1664525u * g_lcg + 1013904223u;
    return 2.0 * ((double)g_lcg / 4294967296.0) - 1.0;
}

static TestCase make_dataset_case(int d)
{
    TestCase tc;
    snprintf(tc.name, sizeof(tc.name), "4x4 %s", kDatasetName[d]);
    tc.n = P6_N; tc.nIter = kIterSmall; tc.tol = kTolSmall;
    tc.A.resize(16); tc.Ad.resize(16); tc.b.resize(4); tc.bd.resize(4); tc.xref.resize(4);
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) { tc.Ad[i * 4 + j] = kA[d][i][j]; tc.A[i * 4 + j] = (float)kA[d][i][j]; }
        tc.bd[i] = kB[d][i]; tc.b[i] = (float)kB[d][i]; tc.xref[i] = kXref[d][i];
    }
    return tc;
}

// A(i,j) in [-1,1), A(i,i) += n (diagonally dominant), x_true in [-1,1), b = A x_true.
// The generator (LCG, seed 522 + n) is fixed so MATLAB can rebuild the same data.
static TestCase make_random_case(int n)
{
    TestCase tc;
    snprintf(tc.name, sizeof(tc.name), "%dx%d random (LCG seed %d, diag += %d)", n, n, 522 + n, n);
    tc.n = n; tc.nIter = kIterLarge; tc.tol = kTolLarge;
    g_lcg = 522u + (uint32_t)n;
    tc.A.resize(n * n); tc.Ad.resize(n * n); tc.b.resize(n); tc.bd.resize(n); tc.xref.resize(n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            double v = lcg_uniform_pm1();
            if (i == j) v += n;
            tc.A[i * n + j] = (float)v;
            tc.Ad[i * n + j] = (double)tc.A[i * n + j];   // the float matrix is the true system
        }
    for (int i = 0; i < n; ++i) tc.xref[i] = lcg_uniform_pm1();
    for (int i = 0; i < n; ++i) {
        double s = 0.0;
        for (int j = 0; j < n; ++j) s += tc.Ad[i * n + j] * tc.xref[j];
        tc.b[i] = (float)s; tc.bd[i] = (double)tc.b[i];
    }
    return tc;
}

static double max_abs_diff(const float* x, const double* r, int n)
{
    double m = 0.0;
    for (int i = 0; i < n; ++i) { const double d = fabs((double)x[i] - r[i]); if (d > m) m = d; }
    return m;
}
static double max_abs_diff_f(const float* x, const float* y, int n)
{
    double m = 0.0;
    for (int i = 0; i < n; ++i) { const double d = fabs((double)x[i] - (double)y[i]); if (d > m) m = d; }
    return m;
}
static double residual_norm(const TestCase& tc, const float* x)
{
    const int n = tc.n;
    double s2 = 0.0;
    for (int i = 0; i < n; ++i) {
        double r = -tc.bd[i];
        for (int j = 0; j < n; ++j) r += tc.Ad[i * n + j] * (double)x[j];
        s2 += r * r;
    }
    return sqrt(s2);
}

// Project 1 style performance line
static void print_perf(const char* label, double flops, double msec)
{
    const double mflops = (flops * 1.0e-6) / (msec / 1000.0);
    printf("  %-30s Performance= %12.4f MFlop/s, Time= %10.6f msec, Size= %.0f Flops\n",
           label, mflops, msec, flops);
}

// ---------------------------------------------------------------------------
// CPU timing
// ---------------------------------------------------------------------------
struct CpuResult {
    double qr_ms, mv_ms, bs_ms, total_ms;
    std::vector<float> x;
    bool ok;
};

static volatile float g_sink;   // keeps the timed loops from being removed

static CpuResult run_cpu(const TestCase& tc)
{
    typedef std::chrono::steady_clock clk;
    const int n = tc.n, it = tc.nIter;
    std::vector<float> QT(n * n), R(n * n), y(n), x(n), yw(n);
    CpuResult res;

    cpu_qr_givens(tc.A.data(), QT.data(), R.data(), n);          // warm-up
    cpu_matvec(QT.data(), tc.b.data(), y.data(), n);
    cpu_back_sub(R.data(), y.data(), x.data(), yw.data(), n);

    clk::time_point t0 = clk::now();
    for (int k = 0; k < it; ++k) { cpu_qr_givens(tc.A.data(), QT.data(), R.data(), n); g_sink = R[0]; }
    clk::time_point t1 = clk::now();
    for (int k = 0; k < it; ++k) { cpu_matvec(QT.data(), tc.b.data(), y.data(), n); g_sink = y[0]; }
    clk::time_point t2 = clk::now();
    for (int k = 0; k < it; ++k) { cpu_back_sub(R.data(), y.data(), x.data(), yw.data(), n); g_sink = x[0]; }
    clk::time_point t3 = clk::now();
    bool ok = true;
    for (int k = 0; k < it; ++k) {
        cpu_qr_givens(tc.A.data(), QT.data(), R.data(), n);
        cpu_matvec(QT.data(), tc.b.data(), y.data(), n);
        ok = cpu_back_sub(R.data(), y.data(), x.data(), yw.data(), n);
        g_sink = x[0];
    }
    clk::time_point t4 = clk::now();

    const double scale = 1.0 / it;
    res.qr_ms    = std::chrono::duration<double, std::milli>(t1 - t0).count() * scale;
    res.mv_ms    = std::chrono::duration<double, std::milli>(t2 - t1).count() * scale;
    res.bs_ms    = std::chrono::duration<double, std::milli>(t3 - t2).count() * scale;
    res.total_ms = std::chrono::duration<double, std::milli>(t4 - t3).count() * scale;
    res.x = x;
    res.ok = ok;
    return res;
}

// ---------------------------------------------------------------------------
// GPU timing (one thread configuration)
// ---------------------------------------------------------------------------
struct GpuResult {
    int threads;
    double first_ms;                    // first H2D + 3 kernels + D2H of this configuration
    double qr_ms, mv_ms, bs_ms;         // each kernel alone (nIter average)
    double kern_ms;                     // 3 kernels back to back
    double h2d_ms, d2h_ms;              // transfers alone
    double total_ms;                    // H2D + 3 kernels + D2H
    std::vector<float> x;
    int flag;
};

static float event_ms(cudaEvent_t a, cudaEvent_t b)
{
    float ms = 0.0f;
    CUDA_CHECK(cudaEventSynchronize(b));
    CUDA_CHECK(cudaEventElapsedTime(&ms, a, b));
    return ms;
}

static GpuResult run_gpu(const TestCase& tc, int threads)
{
    const int n = tc.n, it = tc.nIter;
    const size_t mbytes = (size_t)n * n * sizeof(float), vbytes = (size_t)n * sizeof(float);
    float *dA = 0, *db = 0, *dQT = 0, *dR = 0, *dy = 0, *dx = 0;
    int* dflag = 0;
    CUDA_CHECK(cudaMalloc((void**)&dA, mbytes));
    CUDA_CHECK(cudaMalloc((void**)&dQT, mbytes));
    CUDA_CHECK(cudaMalloc((void**)&dR, mbytes));
    CUDA_CHECK(cudaMalloc((void**)&db, vbytes));
    CUDA_CHECK(cudaMalloc((void**)&dy, vbytes));
    CUDA_CHECK(cudaMalloc((void**)&dx, vbytes));
    CUDA_CHECK(cudaMalloc((void**)&dflag, sizeof(int)));

    cudaEvent_t start, stop;
    CUDA_CHECK(cudaEventCreate(&start));
    CUDA_CHECK(cudaEventCreate(&stop));

    GpuResult g;
    g.threads = threads;
    g.x.resize(n);

    // first call of this configuration
    CUDA_CHECK(cudaEventRecord(start, NULL));
    CUDA_CHECK(cudaMemcpy(dA, tc.A.data(), mbytes, cudaMemcpyHostToDevice));
    CUDA_CHECK(cudaMemcpy(db, tc.b.data(), vbytes, cudaMemcpyHostToDevice));
    qrGivensKernel<<<kBlocks, threads>>>(dA, dQT, dR, n);
    matVecKernel<<<kBlocks, threads>>>(dQT, db, dy, n);
    backSubKernel<<<kBlocks, threads>>>(dR, dy, dx, dflag, n);
    CUDA_CHECK(cudaMemcpy(g.x.data(), dx, vbytes, cudaMemcpyDeviceToHost));
    CUDA_CHECK(cudaEventRecord(stop, NULL));
    g.first_ms = event_ms(start, stop);
    CUDA_CHECK(cudaGetLastError());

    // each kernel alone
    CUDA_CHECK(cudaEventRecord(start, NULL));
    for (int k = 0; k < it; ++k) qrGivensKernel<<<kBlocks, threads>>>(dA, dQT, dR, n);
    CUDA_CHECK(cudaEventRecord(stop, NULL));
    g.qr_ms = event_ms(start, stop) / it;

    CUDA_CHECK(cudaEventRecord(start, NULL));
    for (int k = 0; k < it; ++k) matVecKernel<<<kBlocks, threads>>>(dQT, db, dy, n);
    CUDA_CHECK(cudaEventRecord(stop, NULL));
    g.mv_ms = event_ms(start, stop) / it;

    CUDA_CHECK(cudaEventRecord(start, NULL));
    for (int k = 0; k < it; ++k) backSubKernel<<<kBlocks, threads>>>(dR, dy, dx, dflag, n);
    CUDA_CHECK(cudaEventRecord(stop, NULL));
    g.bs_ms = event_ms(start, stop) / it;

    // 3 kernels back to back
    CUDA_CHECK(cudaEventRecord(start, NULL));
    for (int k = 0; k < it; ++k) {
        qrGivensKernel<<<kBlocks, threads>>>(dA, dQT, dR, n);
        matVecKernel<<<kBlocks, threads>>>(dQT, db, dy, n);
        backSubKernel<<<kBlocks, threads>>>(dR, dy, dx, dflag, n);
    }
    CUDA_CHECK(cudaEventRecord(stop, NULL));
    g.kern_ms = event_ms(start, stop) / it;
    CUDA_CHECK(cudaGetLastError());

    // transfers alone (pageable host memory, as in Projects 1 and 2)
    CUDA_CHECK(cudaEventRecord(start, NULL));
    for (int k = 0; k < it; ++k) {
        CUDA_CHECK(cudaMemcpy(dA, tc.A.data(), mbytes, cudaMemcpyHostToDevice));
        CUDA_CHECK(cudaMemcpy(db, tc.b.data(), vbytes, cudaMemcpyHostToDevice));
    }
    CUDA_CHECK(cudaEventRecord(stop, NULL));
    g.h2d_ms = event_ms(start, stop) / it;

    CUDA_CHECK(cudaEventRecord(start, NULL));
    for (int k = 0; k < it; ++k)
        CUDA_CHECK(cudaMemcpy(g.x.data(), dx, vbytes, cudaMemcpyDeviceToHost));
    CUDA_CHECK(cudaEventRecord(stop, NULL));
    g.d2h_ms = event_ms(start, stop) / it;

    // full solve: H2D + 3 kernels + D2H
    CUDA_CHECK(cudaEventRecord(start, NULL));
    for (int k = 0; k < it; ++k) {
        CUDA_CHECK(cudaMemcpy(dA, tc.A.data(), mbytes, cudaMemcpyHostToDevice));
        CUDA_CHECK(cudaMemcpy(db, tc.b.data(), vbytes, cudaMemcpyHostToDevice));
        qrGivensKernel<<<kBlocks, threads>>>(dA, dQT, dR, n);
        matVecKernel<<<kBlocks, threads>>>(dQT, db, dy, n);
        backSubKernel<<<kBlocks, threads>>>(dR, dy, dx, dflag, n);
        CUDA_CHECK(cudaMemcpy(g.x.data(), dx, vbytes, cudaMemcpyDeviceToHost));
    }
    CUDA_CHECK(cudaEventRecord(stop, NULL));
    g.total_ms = event_ms(start, stop) / it;
    CUDA_CHECK(cudaGetLastError());

    CUDA_CHECK(cudaMemcpy(&g.flag, dflag, sizeof(int), cudaMemcpyDeviceToHost));

    cudaEventDestroy(start);
    cudaEventDestroy(stop);
    cudaFree(dA); cudaFree(db); cudaFree(dQT); cudaFree(dR); cudaFree(dy); cudaFree(dx); cudaFree(dflag);
    return g;
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------
int main()
{
    CUDA_CHECK(cudaSetDevice(0));
    cudaDeviceProp prop;
    CUDA_CHECK(cudaGetDeviceProperties(&prop, 0));
    printf("ELEC 522 Project 6 - GPU (CUDA) Givens QR solver\n");
    printf("GPU: %s, compute capability %d.%d, %d SMs, max threads/block %d\n",
           prop.name, prop.major, prop.minor, prop.multiProcessorCount, prop.maxThreadsPerBlock);
    printf("Method: 1 block, parallel Givens (Sameh-Kuck, 2N-3 steps), threads swept over");
    for (int i = 0; i < kNumThreadCfg; ++i) printf(" %d", kThreadList[i]);
    printf("\nTiming: cudaEvent around an nIter loop (Project 1); CPU = 1 thread, std::chrono, same nIter\n");
    printf("nIter: 4x4 = %d, 64x64 / 128x128 = %d\n\n", kIterSmall, kIterLarge);

    std::vector<TestCase> cases;
    for (int d = 0; d < P6_NUM_DATASETS; ++d) cases.push_back(make_dataset_case(d));
    cases.push_back(make_random_case(64));
    cases.push_back(make_random_case(128));

    struct Summary {
        const char* name; int n;
        double cpu_ms; int best_t; double gk_ms, gt_ms, gfirst_ms;
    };
    std::vector<Summary> sums;
    bool all_pass = true;

    for (size_t c = 0; c < cases.size(); ++c) {
        const TestCase& tc = cases[c];
        const int n = tc.n;
        if (n > MAXN) { fprintf(stderr, "N=%d exceeds MAXN\n", n); return 1; }
        const double fq = flops_qr(n), fm = flops_matvec(n), fb = flops_backsub(n), ft = fq + fm + fb;

        printf("=====================================================================\n");
        printf("%s  (N = %d, nIter = %d, QR steps = %d)\n", tc.name, n, tc.nIter, sk_num_steps(n));
        printf("=====================================================================\n");

        CpuResult cr = run_cpu(tc);
        const double cpu_err = max_abs_diff(cr.x.data(), tc.xref.data(), n);
        const double cpu_res = residual_norm(tc, cr.x.data());
        const bool cpu_pass = cr.ok && cpu_err <= tc.tol;
        all_pass = all_pass && cpu_pass;
        printf("CPU (1 thread)\n");
        print_perf("QR", fq, cr.qr_ms);
        print_perf("MatVec", fm, cr.mv_ms);
        print_perf("BackSub", fb, cr.bs_ms);
        print_perf("Total solve", ft, cr.total_ms);
        printf("  Check: max|x-%s|= %.3e, ||Ax-b||= %.3e, singular= %d  -> %s\n\n",
               n == 4 ? "x_MATLAB" : "x_true", cpu_err, cpu_res, cr.ok ? 0 : 1, cpu_pass ? "PASS" : "FAIL");

        Summary s;
        s.name = tc.name; s.n = n; s.cpu_ms = cr.total_ms;
        s.best_t = 0; s.gk_ms = 1e30; s.gt_ms = 1e30; s.gfirst_ms = 0.0;

        for (int t = 0; t < kNumThreadCfg; ++t) {
            GpuResult g = run_gpu(tc, kThreadList[t]);
            const double err  = max_abs_diff(g.x.data(), tc.xref.data(), n);
            const double dcpu = max_abs_diff_f(g.x.data(), cr.x.data(), n);
            const double res  = residual_norm(tc, g.x.data());
            const bool pass = (g.flag == 0) && err <= tc.tol && dcpu <= kTolGpuCpu;
            all_pass = all_pass && pass;

            printf("GPU Threads= %d\n", g.threads);
            print_perf("QR kernel", fq, g.qr_ms);
            print_perf("MatVec kernel", fm, g.mv_ms);
            print_perf("BackSub kernel", fb, g.bs_ms);
            print_perf("3 kernels", ft, g.kern_ms);
            print_perf("H2D+3 kernels+D2H", ft, g.total_ms);
            printf("  Transfers: H2D= %.6f msec, D2H= %.6f msec, first call (H2D+kernels+D2H)= %.6f msec\n",
                   g.h2d_ms, g.d2h_ms, g.first_ms);
            printf("  Speedup vs CPU: kernels only= %.3fx, with transfers= %.3fx\n",
                   cr.total_ms / g.kern_ms, cr.total_ms / g.total_ms);
            printf("  WorkgroupSize: Threads= %u, Blocks= %u, Total Threads= %u\n",
                   (unsigned)g.threads, (unsigned)kBlocks, (unsigned)(g.threads * kBlocks));
            printf("  Check: max|x-%s|= %.3e, max|x_GPU-x_CPU|= %.3e, ||Ax-b||= %.3e, singular= %d  -> %s\n\n",
                   n == 4 ? "x_MATLAB" : "x_true", err, dcpu, res, g.flag, pass ? "PASS" : "FAIL");

            if (g.kern_ms < s.gk_ms) { s.gk_ms = g.kern_ms; s.gt_ms = g.total_ms; s.best_t = g.threads; s.gfirst_ms = g.first_ms; }
        }
        sums.push_back(s);
    }

    printf("=====================================================================\n");
    printf("Summary (per solve, microseconds; GPU = fastest thread count by kernel time)\n");
    printf("=====================================================================\n");
    printf("%-58s %5s %12s %8s %12s %12s %10s %10s\n",
           "Case", "N", "CPU", "Threads", "GPU kernels", "GPU +xfer", "Spd kern", "Spd xfer");
    for (size_t i = 0; i < sums.size(); ++i) {
        const Summary& s = sums[i];
        printf("%-58.58s %5d %12.3f %8d %12.3f %12.3f %9.3fx %9.3fx\n",
               s.name, s.n, s.cpu_ms * 1000.0, s.best_t, s.gk_ms * 1000.0, s.gt_ms * 1000.0,
               s.cpu_ms / s.gk_ms, s.cpu_ms / s.gt_ms);
    }
    printf("\n%s\n", all_pass ? "ALL PASS" : "SOME CHECKS FAILED");

    CUDA_CHECK(cudaDeviceReset());
    return all_pass ? 0 : 1;
}
