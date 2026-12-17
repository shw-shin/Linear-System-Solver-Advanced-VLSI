#include <iostream>
#include "xparameters.h"
#include "xiltimer.h"
#include "xstatus.h"
#include "xmultiplymatrices_hw.h"

using namespace std;

static const int N = 4;
static const int MATRIX_SIZE = N * N;

XMultiplymatrices_hw MatrixMultiplier;

static void multiplyMatrixSW(
    const word_type A[MATRIX_SIZE],
    const word_type B[MATRIX_SIZE],
    int C[MATRIX_SIZE]
) {
    for (int i = 0; i < MATRIX_SIZE; ++i) {
        C[i] = 0;
    }

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            int sum = 0;
            for (int k = 0; k < N; ++k) {
                sum += static_cast<int>(A[i * N + k]) * static_cast<int>(B[k * N + j]);
            }
            C[i * N + j] = sum;
        }
    }
}

static void multiplyVectorSW(
    const word_type A[MATRIX_SIZE],
    const word_type B[MATRIX_SIZE],
    int C[MATRIX_SIZE]
) {
    for (int i = 0; i < MATRIX_SIZE; ++i) {
        C[i] = 0;
    }

    // The input vector is stored in the first column of B.
    for (int i = 0; i < N; ++i) {
        int sum = 0;
        for (int k = 0; k < N; ++k) {
            sum += static_cast<int>(A[i * N + k]) * static_cast<int>(B[k * N]);
        }
        C[i * N] = sum;
    }
}

static bool runHardware(
    word_type A[MATRIX_SIZE],
    word_type B[MATRIX_SIZE],
    int mode,
    word_type C[MATRIX_SIZE],
    XTime &elapsedCounts,
    unsigned int &doneOutput
) {
    XTime startTime;
    XTime stopTime;

    XTime_GetTime(&startTime);

    if (XMultiplymatrices_hw_Write_A_Words(
            &MatrixMultiplier, 0, A, MATRIX_SIZE) != MATRIX_SIZE) {
        cout << "ERROR: Failed to write matrix A." << endl;
        return false;
    }

    if (XMultiplymatrices_hw_Write_B_Words(
            &MatrixMultiplier, 0, B, MATRIX_SIZE) != MATRIX_SIZE) {
        cout << "ERROR: Failed to write matrix B." << endl;
        return false;
    }

    XMultiplymatrices_hw_Set_mode(&MatrixMultiplier, mode);
    XMultiplymatrices_hw_Start(&MatrixMultiplier);

    while (!XMultiplymatrices_hw_IsDone(&MatrixMultiplier)) {
        // Poll until the current operation is complete.
    }

    doneOutput = XMultiplymatrices_hw_Get_done(&MatrixMultiplier);

    if (XMultiplymatrices_hw_Read_C_Words(
            &MatrixMultiplier, 0, C, MATRIX_SIZE) != MATRIX_SIZE) {
        cout << "ERROR: Failed to read matrix C." << endl;
        return false;
    }

    XTime_GetTime(&stopTime);
    elapsedCounts = stopTime - startTime;
    return true;
}

static void printMatrix(const char *name, const word_type C[MATRIX_SIZE]) {
    cout << name << endl;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cout << static_cast<int>(C[i * N + j]) << " ";
        }
        cout << endl;
    }
}

static void printMatrix(const char *name, const int C[MATRIX_SIZE]) {
    cout << name << endl;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cout << C[i * N + j] << " ";
        }
        cout << endl;
    }
}

static bool compareResults(
    const word_type hardware[MATRIX_SIZE],
    const int software[MATRIX_SIZE]
) {
    bool passed = true;

    for (int i = 0; i < MATRIX_SIZE; ++i) {
        if (static_cast<int>(hardware[i]) != software[i]) {
            cout << "Mismatch at C[" << i / N << "][" << i % N << "]"
                 << ": HW = " << static_cast<int>(hardware[i])
                 << ", SW = " << software[i] << endl;
            passed = false;
        }
    }

    return passed;
}

static void printTiming(
    const char *testName,
    XTime plCounts,
    XTime psCounts
) {
    const double countsPerSecond = static_cast<double>(COUNTS_PER_SECOND);
    const double plSeconds = static_cast<double>(plCounts) / countsPerSecond;
    const double psSeconds = static_cast<double>(psCounts) / countsPerSecond;

    cout << testName << " PL counts (AXI write + compute + AXI read) = "
         << static_cast<unsigned long long>(plCounts) << endl;
    cout << testName << " PL time (s) = " << plSeconds << endl;
    cout << testName << " PS counts (software computation only) = "
         << static_cast<unsigned long long>(psCounts) << endl;
    cout << testName << " PS time (s) = " << psSeconds << endl;

    if (plCounts != 0) {
        cout << testName << " speedup (PS / PL) = "
             << static_cast<double>(psCounts) /
                    static_cast<double>(plCounts)
             << endl;
    }
}

int main() {
    cout << "--- Start of the Program ---" << endl;

    word_type A[MATRIX_SIZE] = {
        1, 2, 3, 4,
        5, 6, 7, 8,
        9, 10, 11, 12,
        13, 14, 15, 16
    };

    word_type BMatrix[MATRIX_SIZE] = {
        1, 0, 2, 1,
        0, 1, 3, 2,
        1, 1, 0, 3,
        2, 0, 1, 1
    };

    // In mode 1, only BVector[0], [4], [8], and [12] are used.
    word_type BVector[MATRIX_SIZE] = {
        1, 11, 21, 31,
        2, 12, 22, 32,
        3, 13, 23, 33,
        4, 14, 24, 34
    };

    word_type hardwareResult[MATRIX_SIZE] = {0};
    int softwareResult[MATRIX_SIZE] = {0};

    // This follows the initialization form used by the course demo.
    // For the generated 2024.2 SDT driver, zero selects the first instance.
    int status = XMultiplymatrices_hw_Initialize(&MatrixMultiplier, 0);
    if (status != XST_SUCCESS) {
        cout << "ERROR: Failed to initialize the matrix multiplier." << endl;
        return 1;
    }

    bool allPassed = true;

    // Test 1: matrix-matrix multiplication (mode = 0)
    cout << endl << "========================================" << endl;
    cout << "TEST 1: MATRIX-MATRIX MODE" << endl;
    cout << "========================================" << endl;

    XTime plMatrixCounts = 0;
    XTime psMatrixCounts = 0;
    XTime startTime;
    XTime stopTime;
    unsigned int matrixDone = 0;

    bool matrixHardwareRan = runHardware(
        A, BMatrix, 0, hardwareResult, plMatrixCounts, matrixDone);

    XTime_GetTime(&startTime);
    multiplyMatrixSW(A, BMatrix, softwareResult);
    XTime_GetTime(&stopTime);
    psMatrixCounts = stopTime - startTime;

    if (!matrixHardwareRan) {
        return 1;
    }

    printMatrix("Hardware result:", hardwareResult);
    printMatrix("Software result:", softwareResult);

    bool matrixPassed = compareResults(hardwareResult, softwareResult);
    cout << "Done output = " << matrixDone << endl;
    cout << "Matrix-matrix test: "
         << (matrixPassed ? "PASSED" : "FAILED") << endl;
    printTiming("Matrix-matrix", plMatrixCounts, psMatrixCounts);
    allPassed = allPassed && matrixPassed && (matrixDone == 1);

    // Test 2: matrix-vector multiplication (mode = 1)
    cout << endl << "========================================" << endl;
    cout << "TEST 2: MATRIX-VECTOR MODE" << endl;
    cout << "========================================" << endl;

    for (int i = 0; i < MATRIX_SIZE; ++i) {
        hardwareResult[i] = 0;
        softwareResult[i] = 0;
    }

    XTime plVectorCounts = 0;
    XTime psVectorCounts = 0;
    unsigned int vectorDone = 0;

    bool vectorHardwareRan = runHardware(
        A, BVector, 1, hardwareResult, plVectorCounts, vectorDone);

    XTime_GetTime(&startTime);
    multiplyVectorSW(A, BVector, softwareResult);
    XTime_GetTime(&stopTime);
    psVectorCounts = stopTime - startTime;

    if (!vectorHardwareRan) {
        return 1;
    }

    printMatrix("Hardware result:", hardwareResult);
    printMatrix("Software result:", softwareResult);

    bool vectorPassed = compareResults(hardwareResult, softwareResult);
    cout << "Done output = " << vectorDone << endl;
    cout << "Matrix-vector test: "
         << (vectorPassed ? "PASSED" : "FAILED") << endl;
    printTiming("Matrix-vector", plVectorCounts, psVectorCounts);
    allPassed = allPassed && vectorPassed && (vectorDone == 1);

    cout << endl << "Overall result: "
         << (allPassed ? "ALL TESTS PASSED" : "TEST FAILED") << endl;
    cout << "--- End of the Program ---" << endl;

    return allPassed ? 0 : 1;
}
