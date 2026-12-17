// ELEC 522 Project 2 CUDA Code for Matrix Multiplication
// Adapted from Nvidia learning resources and web site
// Note that there is a lot of error checking on GPU setup

// Include files for Helper functions and utilities to work with CUDA
#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <cstdio>
#include <cstdlib>

// Regular C include file
#include <stdio.h>

// CPU Helper code declaration for CPU function to be detailed later in the file
cudaError_t multiplyWithCuda(float* c, const float* a, const float* b, unsigned int size);

// CUDA definition for code to actually run on GPU
// Inputs are matrices a and b, result is written into matrix c
// The kernel uses two-dimensional "threadIdx.x" and "threadIdx.y" to handle matrix indices
__global__ void matrixMultiplyKernel(float* c, const float* a, const float* b, int N)
{
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;

    if (row < N && col < N) {
        float sum = 0.0f;
        for (int k = 0; k < N; ++k) {
            sum += a[row * N + k] * b[k * N + col];
        }
        c[row * N + col] = sum;
    }
}
// CUDA definition ends

// C Code to run on main CPU and then call GPU kernel
int main()
{
    const int N = 1024;  // Size of the matrix (N x N)
    const int size = N * N;
    printf("Matrix multiplication size. Matrix result c is %d x %d.\n", N, N);
    float* a = new float[size];
    float* b = new float[size];
    float* c = new float[size];
    int i;

    // Initialize matrices A and B with random values
    for (i = 0; i < size; i++) {
        a[i] = static_cast<float>(rand()) / RAND_MAX;
        b[i] = static_cast<float>(rand()) / RAND_MAX;
    }


    // Multiply matrices in parallel. Call CPU helper function
    // This helper then calls GPU
    cudaError_t cudaStatus;
    cudaStatus = multiplyWithCuda(c, a, b, N);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "multiplyWithCuda failed!");
        return 1;
    }
	
    // After results are returned by GPU, the CPU can print or further process the result matrix
    printf("Matrix multiplication completed successfully.\n");

    // Clean up memory
    delete[] a;
    delete[] b;
    delete[] c;

    // cudaDeviceReset must be called before exiting in order for profiling and
    // tracing tools such as Nsight and Visual Profiler to show complete traces.
    cudaStatus = cudaDeviceReset();
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaDeviceReset failed!");
        return 1;
    }

    return 0;
}
// End of main CPU function.


// CPU Helper function for using CUDA to multiply matrices in parallel.
// The call to the GPU will happen in this helper.
cudaError_t multiplyWithCuda(float* c, const float* a, const float* b, unsigned int N)
{
    float* dev_a = 0;
    float* dev_b = 0;
    float* dev_c = 0;
    cudaError_t cudaStatus;

    // Number of threads per block and number of blocks per grid
    dim3 threadsPerBlock(32, 32);
    dim3 blocksPerGrid((N + threadsPerBlock.x - 1) / threadsPerBlock.x,
        (N + threadsPerBlock.y - 1) / threadsPerBlock.y);

    // Allocate CUDA a, b to GPU transport start and stop events for timing analysis
    cudaEvent_t to_start;
    cudaStatus = cudaEventCreate(&to_start);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to create to GPU transport start event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    cudaEvent_t to_stop;
    cudaStatus = cudaEventCreate(&to_stop);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to create to GPU transport stop event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Allocate CUDA c from GPU transport start and stop events for timing analysis
    cudaEvent_t from_start;
    cudaStatus = cudaEventCreate(&from_start);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to create from GPU transport start event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    cudaEvent_t from_stop;
    cudaStatus = cudaEventCreate(&from_stop);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to create from GPU transport stop event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Record the to transport start event timestamp on the GPU clock
    cudaStatus = cudaEventRecord(to_start, NULL);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to record to GPU transport start event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Choose which GPU to run on, change this on a multi-GPU system.
    cudaStatus = cudaSetDevice(0);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaSetDevice failed!  Do you have a CUDA-capable GPU installed?");
        exit(EXIT_FAILURE);
    }

    // Allocate GPU buffers for three matrices (two input, one output)
    cudaStatus = cudaMalloc((void**)&dev_c, N * N * sizeof(float));
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMalloc failed!");
        exit(EXIT_FAILURE);
    }

    cudaStatus = cudaMalloc((void**)&dev_a, N * N * sizeof(float));
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMalloc failed!");
        exit(EXIT_FAILURE);
    }

    cudaStatus = cudaMalloc((void**)&dev_b, N * N * sizeof(float));
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMalloc failed!");
        exit(EXIT_FAILURE);
    }

    // Copy input matrices from host memory to GPU buffers.
    cudaStatus = cudaMemcpy(dev_a, a, N * N * sizeof(float), cudaMemcpyHostToDevice);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMemcpy failed!");
        exit(EXIT_FAILURE);
    }

    cudaStatus = cudaMemcpy(dev_b, b, N * N * sizeof(float), cudaMemcpyHostToDevice);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMemcpy failed!");
        exit(EXIT_FAILURE);
    }

    // Record the to transport stop event
    cudaStatus = cudaEventRecord(to_stop, NULL);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to record to GPU transport stop event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Wait for the to transport stop event to complete
    cudaStatus = cudaEventSynchronize(to_stop);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to synchronize on the to GPU transport stop event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Allocate CUDA kernel start and stop events for timing analysis
    cudaEvent_t start;
    cudaStatus = cudaEventCreate(&start);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to create kernel start event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    cudaEvent_t stop;
    cudaStatus = cudaEventCreate(&stop);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to create kernel stop event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Record the kernel start event timestamp on the GPU clock
    cudaStatus = cudaEventRecord(start, NULL);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to record start event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Launch the kernel on the GPU with appropriate grid and block dimensions
    matrixMultiplyKernel << <blocksPerGrid, threadsPerBlock >> > (dev_c, dev_a, dev_b, N);

    // Record the kernel stop event on GPU after "matrixMultiplyKernel" finishes
    cudaStatus = cudaEventRecord(stop, NULL);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to record stop event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Wait for the stop event to complete
    cudaStatus = cudaEventSynchronize(stop);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to synchronize on the stop event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Record the c from GPU transport start event timestamp on the GPU clock
    cudaStatus = cudaEventRecord(from_start, NULL);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to record c from GPU transport start event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Copy output matrix from GPU buffer to host memory
    cudaStatus = cudaMemcpy(c, dev_c, N * N * sizeof(float), cudaMemcpyDeviceToHost);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMemcpy failed!");
        exit(EXIT_FAILURE);
    }

    // Record the c from GPU transport stop event
    cudaStatus = cudaEventRecord(from_stop, NULL);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to record c from GPU transport stop event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Wait for the c from GPU transport stop event to complete
    cudaStatus = cudaEventSynchronize(from_stop);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to synchronize on the c from GPU stop event (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Compute GPU kernel elapsed time as difference of stop and start timestamps
    float msecTotal = 0.0f;
    cudaStatus = cudaEventElapsedTime(&msecTotal, start, stop);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to get time elapsed between events (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Compute a, b to GPU transport elapsed time as difference of to_stop and to_start timestamps
    float to_msecTotal = 0.0f;
    cudaStatus = cudaEventElapsedTime(&to_msecTotal, to_start, to_stop);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to get time elapsed between to transport events (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Compute c from GPU transport elapsed time as difference of from_stop and from_start timestamps
    float from_msecTotal = 0.0f;
    cudaStatus = cudaEventElapsedTime(&from_msecTotal, from_start, from_stop);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "Failed to get time elapsed between c from GPU transport events (error code %s)!\n", cudaGetErrorString(cudaStatus));
        exit(EXIT_FAILURE);
    }

    // Compute and print the performance
    double flopsPerMatrixMul = 2.0 * static_cast<double>(N) * static_cast<double>(N) * static_cast<double>(N);
    double gigaFlops = (flopsPerMatrixMul * 1.0e-9f) / (msecTotal / 1000.0f);
    printf("Transport time a, b data to GPU Time= %.4f msec\n", to_msecTotal);
    printf("Kernel Performance= %.4f GFlop/s, Time= %.4f msec, Size= %.0f Ops\n",
        gigaFlops, msecTotal, flopsPerMatrixMul);
    printf("Transport time c result from GPU Time= %.4f msec\n", from_msecTotal);
    printf("Total transport and kernel GPU Time sum= %.4f msec\n", to_msecTotal + msecTotal + from_msecTotal);
    printf("WorkgroupSize: Threads= (%u,%u), Blocks= (%u,%u)\n\n",
        threadsPerBlock.x, threadsPerBlock.y, blocksPerGrid.x, blocksPerGrid.y);

    // Free allocated GPU memory
    cudaFree(dev_c);
    cudaFree(dev_a);
    cudaFree(dev_b);

    return cudaStatus;
}
