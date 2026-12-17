#include <stdio.h>
#include <iostream>
#include <vector>
#include <unistd.h>
#include "xil_printf.h"
#include "xil_types.h"
#include "systolic_array.h"
#include "xparameters.h"

/*
int main()
{
    xil_printf("Application test\r\n");
    return 0;
}
*/

// using namespace std;

// Matrix Multiplication Function
std::vector<std::vector<int>> multiplyMatrices(const std::vector<std::vector<int>>& A, const std::vector<std::vector<int>>& B) {
    int m = A.size();       // Number of rows of A
    int n = A[0].size();    // Number of columns of A (This must be same with numbers of rows of B)
    int k = B[0].size();    // Number of columns of B

    // Output Matrix C: make it to size of (m x k) and initialize 0
    std::vector<std::vector<int>> C(m, std::vector<int>(k, 0));

    // Perform matrix multiplication using a triple loop
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < k; ++j) {
            for (int l = 0; l < n; ++l) {
                C[i][j] += A[i][l] * B[l][j];
            }
        }
    }

    return C;
}

const UINTPTR base = XPAR_SYSTOLIC_ARRAY_0_BASEADDR;

void writeInputs(const int a[4], const int b[4])
{
    const unsigned aOffset[4] = {
        SYSTOLIC_ARRAY_GATEWAY_IN_A0,
        SYSTOLIC_ARRAY_GATEWAY_IN_A1,
        SYSTOLIC_ARRAY_GATEWAY_IN_A2,
        SYSTOLIC_ARRAY_GATEWAY_IN_A3
    };
    const unsigned bOffset[4] = {
        SYSTOLIC_ARRAY_GATEWAY_IN_B0,
        SYSTOLIC_ARRAY_GATEWAY_IN_B1,
        SYSTOLIC_ARRAY_GATEWAY_IN_B2,
        SYSTOLIC_ARRAY_GATEWAY_IN_B3
    };

    for (int i = 0; i < 4; ++i) {
        systolic_array_WriteReg(base, aOffset[i], a[i]);
        systolic_array_WriteReg(base, bOffset[i], b[i]);
    }
}

void writeControls(u32 clear, u32 capture, u32 unload, u32 mode)
{
    systolic_array_WriteReg(base, SYSTOLIC_ARRAY_GATEWAY_IN_CLEAR, clear);
    systolic_array_WriteReg(base, SYSTOLIC_ARRAY_GATEWAY_IN_CAPTURE, capture);
    systolic_array_WriteReg(base, SYSTOLIC_ARRAY_GATEWAY_IN_UNLOAD, unload);
    systolic_array_WriteReg(base, SYSTOLIC_ARRAY_GATEWAY_IN_MODE, mode);
}

int32_t readOutput()
{
    return static_cast<int32_t>(
        systolic_array_ReadReg(base, SYSTOLIC_ARRAY_GATEWAY_OUT_SERIAL_C)
    );
}

static u32 stepState = 0U;

void initializeStepState(UINTPTR baseAddress)
{
    stepState =
        systolic_array_ReadReg(
            baseAddress,
            SYSTOLIC_ARRAY_GATEWAY_IN_STEP
        ) & 1U;
}

void stepOnce(UINTPTR baseAddress)
{
    stepState ^= 1U;

    systolic_array_WriteReg(
        baseAddress,
        SYSTOLIC_ARRAY_GATEWAY_IN_STEP,
        stepState
    );

    // AXI write readback
    (void)systolic_array_ReadReg(
        baseAddress,
        SYSTOLIC_ARRAY_GATEWAY_IN_STEP
    );
}

void prepareFpga()
{
    const int zeros[4] = {0, 0, 0, 0};

    initializeStepState(base);

    // Flush any values remaining from a previous execution.
    writeInputs(zeros, zeros);
    writeControls(
        1U,  // clear
        0U,  // capture
        0U,  // unload
        0U   // matrix-matrix mode
    );

    // Keep clear asserted while zeros propagate through the array.
    for (int i = 0; i < 8; ++i) {
        stepOnce(base);
    }

    writeControls(0U, 0U, 0U, 0U);
}

void runFpga(
    const std::vector<std::vector<int>>& A,
    const std::vector<std::vector<int>>& B,
    u32 operationMode,
    int32_t fpgaResult[4][4])
{
    int32_t serialOutput[16] = {0};
    int serialIndex = 0;

    prepareFpga();

    // Reproduce logical time t = 0 through t = 28
    // from PE_matrix_matrix_clk.m.
    for (int t = 0; t <= 28; ++t) {

        /*
         * The MATLAB testbench samples serial output at the
         * beginning of logical times 13 through 28.
         * This is after the preceding FPGA step.
         */
        if (t >= 13 && t <= 28) {
            serialOutput[serialIndex] = readOutput();

            xil_printf(
                "Serial[%d] = %d\r\n",
                serialIndex,
                static_cast<int>(serialOutput[serialIndex])
            );

            ++serialIndex;
        }

        int aInput[4] = {0, 0, 0, 0};
        int bInput[4] = {0, 0, 0, 0};

        /*
         * Row/column i begins at logical time i + 1.
         *
         * aInput[i] receives row i of A.
         * bInput[i] receives column i of B.
         */
        for (int i = 0; i < 4; ++i) {
            int matrixIndex = t - (i + 1);

            if (matrixIndex >= 0 && matrixIndex < 4) {
                aInput[i] = A[i][matrixIndex];
                bInput[i] = B[matrixIndex][i];
            }
        }

        u32 clear   = (t == 0) ? 1U : 0U;
        u32 capture = (t == 12) ? 1U : 0U;
        u32 unload  = (t >= 13 && t <= 27) ? 1U : 0U;
        // u32 mode    = 0U;  // matrix-matrix mode
        u32 mode = operationMode;

        // Inputs and controls must be stable before advancing FPGA state.
        writeInputs(aInput, bInput);
        writeControls(clear, capture, unload, mode);
        stepOnce(base);
    }

    /*
     * Convert the snake-chain output order back into
     * conventional row-major matrix coordinates.
     */
    const int snakeRow[16] = {
        0, 0, 0, 0,
        1, 1, 1, 1,
        2, 2, 2, 2,
        3, 3, 3, 3
    };

    const int snakeCol[16] = {
        0, 1, 2, 3,
        3, 2, 1, 0,
        0, 1, 2, 3,
        3, 2, 1, 0
    };

    for (int i = 0; i < 16; ++i) {
        fpgaResult[snakeRow[i]][snakeCol[i]] = serialOutput[i];
    }
}

void runTwoMatrixPipeline(
    const std::vector<std::vector<int>>& A1,
    const std::vector<std::vector<int>>& B1,
    const std::vector<std::vector<int>>& A2,
    const std::vector<std::vector<int>>& B2,
    int32_t fpgaResult1[4][4],
    int32_t fpgaResult2[4][4])
{
    int32_t serialOutput1[16] = {0};
    int32_t serialOutput2[16] = {0};

    int serialIndex1 = 0;
    int serialIndex2 = 0;

    // Only once: do not reset between the two operations.
    prepareFpga();

    // Continuous pipeline schedule, logical time t = 0 through 44.
    for (int t = 0; t <= 44; ++t) {

        /*
         * Read output before executing the current logical step.
         *
         * First result:  t = 13 through 28
         * Second result: t = 29 through 44
         */
        if (t >= 13 && t <= 28) {
            serialOutput1[serialIndex1] = readOutput();

            xil_printf(
                "Pipeline 1 Serial[%d] = %d\r\n",
                serialIndex1,
                static_cast<int>(serialOutput1[serialIndex1])
            );

            ++serialIndex1;
        }

        if (t >= 29 && t <= 44) {
            serialOutput2[serialIndex2] = readOutput();

            xil_printf(
                "Pipeline 2 Serial[%d] = %d\r\n",
                serialIndex2,
                static_cast<int>(serialOutput2[serialIndex2])
            );

            ++serialIndex2;
        }

        int aInput[4] = {0, 0, 0, 0};
        int bInput[4] = {0, 0, 0, 0};

        for (int i = 0; i < 4; ++i) {

            /*
             * First operation starts at t = 1.
             * Row/column i starts at t = 1 + i.
             */
            int firstMatrixIndex = t - (1 + i);

            if (firstMatrixIndex >= 0 &&
                firstMatrixIndex < 4) {

                aInput[i] = A1[i][firstMatrixIndex];
                bInput[i] = B1[firstMatrixIndex][i];
            }

            /*
             * Second operation starts at t = 14.
             * Row/column i starts at t = 14 + i.
             */
            int secondMatrixIndex = t - (14 + i);

            if (secondMatrixIndex >= 0 &&
                secondMatrixIndex < 4) {

                aInput[i] = A2[i][secondMatrixIndex];
                bInput[i] = B2[secondMatrixIndex][i];
            }
        }

        /*
         * Clear the first calculation at t=0.
         * Clear the PE accumulators for the second calculation at t=13,
         * while the first captured result continues unloading.
         */
        u32 clear =
            (t == 0 || t == 13) ? 1U : 0U;

        u32 capture =
            (t == 12 || t == 28) ? 1U : 0U;

        u32 unload =
            ((t >= 13 && t <= 27) ||
             (t >= 29 && t <= 43)) ? 1U : 0U;

        u32 mode = 0U;

        writeInputs(aInput, bInput);
        writeControls(clear, capture, unload, mode);
        stepOnce(base);
    }

    const int snakeRow[16] = {
        0, 0, 0, 0,
        1, 1, 1, 1,
        2, 2, 2, 2,
        3, 3, 3, 3
    };

    const int snakeCol[16] = {
        0, 1, 2, 3,
        3, 2, 1, 0,
        0, 1, 2, 3,
        3, 2, 1, 0
    };

    for (int i = 0; i < 16; ++i) {
        fpgaResult1[snakeRow[i]][snakeCol[i]] =
            serialOutput1[i];

        fpgaResult2[snakeRow[i]][snakeCol[i]] =
            serialOutput2[i];
    }
}

void printFpgaResult(const int32_t fpgaResult[4][4])
{
    xil_printf("FPGA Output Matrix:\r\n");

    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            xil_printf(
                "%d ",
                static_cast<int>(fpgaResult[row][col])
            );
        }

        xil_printf("\r\n");
    }
}


bool compareResults(
    const std::vector<std::vector<int>>& armResult,
    const int32_t fpgaResult[4][4])
{
    bool passed = true;

    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (armResult[row][col] != fpgaResult[row][col]) {
                xil_printf(
                    "Mismatch [%d][%d]: ARM=%d, FPGA=%d\r\n",
                    row,
                    col,
                    armResult[row][col],
                    static_cast<int>(fpgaResult[row][col])
                );

                passed = false;
            }
        }
    }

    if (passed) {
        xil_printf("PASS: ARM and FPGA results match.\r\n");
    } else {
        xil_printf("FAIL: ARM and FPGA results do not match.\r\n");
    }

    return passed;
}

int main() {
    // 4x4 A and 4x4 B used in Project2
    std::vector<std::vector<int>> A = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
	    {9, 10, 11, 12},
	    {13, 14, 15, 16}
    };

    std::vector<std::vector<int>> B = {
        {1, 0, 2, 1},
        {0, 1, 3, 2},
	    {1, 1, 0, 3},
	    {2, 0, 1, 1}
    };

    std::vector<std::vector<int>> BVectorMode = {
        {1, 11, 21, 31},
        {2, 12, 22, 32},
        {3, 13, 23, 33},
        {4, 14, 24, 34}
    };

        std::vector<std::vector<int>> BVectorMode2 = {
        {4, 14, 24, 34},
        {3, 13, 23, 33},
        {2, 12, 22, 32},
        {1, 11, 21, 31}
    };

    std::vector<std::vector<int>> A2 = {
        {2, 1, 0, 3},
        {1, 0, 2, 1},
        {3, 2, 1, 0},
        {0, 1, 3, 2}
    };

    std::vector<std::vector<int>> B2 = {
        {1, 2, 0, 1},
        {2, 1, 1, 0},
        {0, 3, 2, 1},
        {1, 0, 1, 2}
    };

    // Check if multiplication is possible (columns of A == rows of B)
    if (A[0].size() != B.size()) {
        xil_printf("Error: Matrix Multiplication impossible due to size.\r\n");
        return 0;
    }

    // std::vector<std::vector<int>> result = multiplyMatrices(A, B);
    // std::vector<std::vector<int>> result = multiplyMatrices(A, BVectorMode);

    //
    // =========================================================
    // Test 1: Matrix-Matrix Mode
    // =========================================================
    //
    xil_printf("\r\n========================================\r\n");
    xil_printf("TEST 1: MATRIX-MATRIX MODE\r\n");
    xil_printf("========================================\r\n");

    std::vector<std::vector<int>> matrixExpected =
        multiplyMatrices(A, B);

    xil_printf("ARM Matrix-Matrix Result1:\r\n");

    for (const auto& row : matrixExpected) {
        for (int value : row) {
            xil_printf("%d ", value);
        }

        xil_printf("\r\n");
    }

    int32_t matrixFpgaResult[4][4] = {};

    xil_printf("\r\nRunning FPGA in matrix-matrix mode...\r\n");

    runFpga(
        A,
        B,
        0U,
        matrixFpgaResult
    );

    xil_printf("\r\nFPGA Matrix-Matrix Result1:\r\n");
    printFpgaResult(matrixFpgaResult);

    bool matrixPassed =
        compareResults(matrixExpected, matrixFpgaResult);

    //
    // =========================================================
    // Test 2: Matrix-Matrix Mode
    // =========================================================
    //
    xil_printf("\r\n========================================\r\n");
    xil_printf("TEST 2: MATRIX-MATRIX MODE\r\n");
    xil_printf("========================================\r\n");

    std::vector<std::vector<int>> matrixExpected2 =
        multiplyMatrices(A2, B2);

    xil_printf("ARM Matrix-Matrix Result2:\r\n");

    for (const auto& row : matrixExpected2) {
        for (int value : row) {
            xil_printf("%d ", value);
        }

        xil_printf("\r\n");
    }

    int32_t matrixFpgaResult2[4][4] = {};

    xil_printf("\r\nRunning FPGA in matrix-matrix mode...\r\n");

    runFpga(
        A2,
        B2,
        0U,
        matrixFpgaResult2
    );

    xil_printf("\r\nFPGA Matrix-Matrix Result2:\r\n");
    printFpgaResult(matrixFpgaResult2);

    bool matrixPassed2 =
        compareResults(matrixExpected2, matrixFpgaResult2);


    //
    // =========================================================
    // Test 3: Matrix-Vector Mode
    // =========================================================
    //
    xil_printf("\r\n========================================\r\n");
    xil_printf("TEST 3: MATRIX-VECTOR MODE\r\n");
    xil_printf("========================================\r\n");

    //
    // In matrix-vector mode, only column 0 is active.
    // Columns 1 through 3 must be blocked by mode=1.
    //
    std::vector<std::vector<int>> vectorExpected(
        4,
        std::vector<int>(4, 0)
    );

    for (int row = 0; row < 4; ++row) {
        for (int k = 0; k < 4; ++k) {
            vectorExpected[row][0] +=
                A[row][k] * BVectorMode[k][0];
        }
    }

    xil_printf("ARM Matrix-Vector Expected Result1:\r\n");

    for (const auto& row : vectorExpected) {
        for (int value : row) {
            xil_printf("%d ", value);
        }

        xil_printf("\r\n");
    }

    int32_t vectorFpgaResult[4][4] = {};

    xil_printf("\r\nRunning FPGA in matrix-vector mode...\r\n");

    runFpga(
        A,
        BVectorMode,
        1U,
        vectorFpgaResult
    );

    xil_printf("\r\nFPGA Matrix-Vector Result1:\r\n");
    printFpgaResult(vectorFpgaResult);

    bool vectorPassed =
        compareResults(vectorExpected, vectorFpgaResult);
    
    //
    // =========================================================
    // Test 4: Matrix-Vector Mode
    // =========================================================
    //
    xil_printf("\r\n========================================\r\n");
    xil_printf("TEST 4: MATRIX-VECTOR MODE\r\n");
    xil_printf("========================================\r\n");

    //
    // In matrix-vector mode, only column 0 is active.
    // Columns 1 through 3 must be blocked by mode=1.
    //
    std::vector<std::vector<int>> vectorExpected2(
        4,
        std::vector<int>(4, 0)
    );

    for (int row = 0; row < 4; ++row) {
        for (int k = 0; k < 4; ++k) {
            vectorExpected2[row][0] +=
                A[row][k] * BVectorMode2[k][0];
        }
    }

    xil_printf("ARM Matrix-Vector Expected Result2:\r\n");

    for (const auto& row : vectorExpected2) {
        for (int value : row) {
            xil_printf("%d ", value);
        }

        xil_printf("\r\n");
    }

    int32_t vectorFpgaResult2[4][4] = {};

    xil_printf("\r\nRunning FPGA in matrix-vector mode...\r\n");

    runFpga(
        A,
        BVectorMode2,
        1U,
        vectorFpgaResult2
    );

    xil_printf("\r\nFPGA Matrix-Vector Result2:\r\n");
    printFpgaResult(vectorFpgaResult2);

    bool vectorPassed2 =
        compareResults(vectorExpected2, vectorFpgaResult2);

    //
    // =========================================================
    // Test 5: Two-Matrix Pipeline
    // =========================================================
    //
    xil_printf("\r\n========================================\r\n");
    xil_printf("TEST 5: TWO-MATRIX PIPELINE\r\n");
    xil_printf("========================================\r\n");

    std::vector<std::vector<int>> pipelineExpected1 =
        multiplyMatrices(A, B);

    std::vector<std::vector<int>> pipelineExpected2 =
        multiplyMatrices(A2, B2);

    xil_printf("ARM Pipeline Result 1:\r\n");

    for (const auto& row : pipelineExpected1) {
        for (int value : row) {
            xil_printf("%d ", value);
        }

        xil_printf("\r\n");
    }

    xil_printf("\r\nARM Pipeline Result 2:\r\n");

    for (const auto& row : pipelineExpected2) {
        for (int value : row) {
            xil_printf("%d ", value);
        }

        xil_printf("\r\n");
    }

    int32_t pipelineFpgaResult1[4][4] = {};
    int32_t pipelineFpgaResult2[4][4] = {};

    xil_printf("\r\nRunning FPGA two-matrix pipeline...\r\n");

    runTwoMatrixPipeline(
        A,
        B,
        A2,
        B2,
        pipelineFpgaResult1,
        pipelineFpgaResult2
    );

    xil_printf("\r\nFPGA Pipeline Result 1:\r\n");
    printFpgaResult(pipelineFpgaResult1);

    xil_printf("\r\nFPGA Pipeline Result 2:\r\n");
    printFpgaResult(pipelineFpgaResult2);

    xil_printf("\r\nComparing Pipeline Result 1...\r\n");

    bool pipeline1Passed =
        compareResults(
            pipelineExpected1,
            pipelineFpgaResult1
        );

    xil_printf("\r\nComparing Pipeline Result 2...\r\n");

    bool pipeline2Passed =
        compareResults(
            pipelineExpected2,
            pipelineFpgaResult2
        );

    //
    // =========================================================
    // Final Summary
    // =========================================================
    //
    xil_printf("\r\n========================================\r\n");
    xil_printf("FINAL TEST SUMMARY\r\n");
    xil_printf("========================================\r\n");

    xil_printf(
        "Matrix-Matrix1: %s\r\n",
        matrixPassed ? "PASS" : "FAIL"
    );

    xil_printf(
        "Matrix-Matrix2: %s\r\n",
        matrixPassed2 ? "PASS" : "FAIL"
    );

    xil_printf(
        "Matrix-Vector1: %s\r\n",
        vectorPassed ? "PASS" : "FAIL"
    );

    xil_printf(
        "Matrix-Vector2: %s\r\n",
        vectorPassed2 ? "PASS" : "FAIL"
    );

    xil_printf(
        "Pipeline Result 1: %s\r\n",
        pipeline1Passed ? "PASS" : "FAIL"
    );

    xil_printf(
        "Pipeline Result 2: %s\r\n",
        pipeline2Passed ? "PASS" : "FAIL"
    );

    bool allPassed =
        matrixPassed &&
        matrixPassed2 &&
        vectorPassed &&
        vectorPassed2 &&
        pipeline1Passed &&
        pipeline2Passed;

    if (allPassed) {
        xil_printf("ALL FPGA TESTS PASSED.\r\n");
        return 0;
    }

    xil_printf("ONE OR MORE FPGA TESTS FAILED.\r\n");
    return 1;

    /*    
    // Output Matrix
    xil_printf("ARM Output Matrix:\r\n");
    for (const auto& row : result) {
        for (int val : row) {
            xil_printf("%d ", val);
        }
        xil_printf("\r\n");
    }
    // Expected Output Matrix
    // 12 5 12 18
    // 28 13 36 46
    // 44 21 60 74
    // 60 29 84 102

    int32_t fpgaResult[4][4] = {};

    xil_printf("\r\nRunning FPGA accelerator...\r\n");

    //runFpga(A, B, fpgaResult);
    // runFpga(A, B, 0U, fpgaResult);
    runFpga(A, BVectorMode, 1U, fpgaResult);

    xil_printf("\r\n");
    printFpgaResult(fpgaResult);

    xil_printf("\r\n");
    bool passed = compareResults(result, fpgaResult);

    return passed ? 0 : 1;
    */

    /*
    const UINTPTR baseAddress =
        XPAR_SYSTOLIC_ARRAY_0_BASEADDR;

    u32 initialValue = systolic_array_ReadReg(
        baseAddress,
        SYSTOLIC_ARRAY_GATEWAY_IN_STEP
    );

        
    xil_printf(
        "Initial step register: %lu\r\n",
        (unsigned long)initialValue
    );

    initializeStepState(baseAddress);
    stepOnce(baseAddress);

    u32 afterStep = systolic_array_ReadReg(
        baseAddress,
        SYSTOLIC_ARRAY_GATEWAY_IN_STEP
    );

    xil_printf(
        "After one step: %lu\r\n",
        (unsigned long)afterStep
    );

    stepOnce(baseAddress);

    u32 afterSecondStep = systolic_array_ReadReg(
        baseAddress,
        SYSTOLIC_ARRAY_GATEWAY_IN_STEP
    );

    xil_printf(
        "After second step: %lu\r\n",
        (unsigned long)afterSecondStep
    );
    */

    // return 0;
}