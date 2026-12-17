#include "qrd_atsa_pe_top.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

constexpr double kLsb = 1.0 / 4096.0;
constexpr double kQrTolerance = 5.0e-3;
constexpr double kOrthogonalityTolerance = 5.0e-3;
constexpr double kLowerTriangleTolerance = 2.0e-3;

int failures = 0;

void check_metric(const std::string& label, double value, double limit) {
    const bool pass = std::isfinite(value) && value <= limit;
    std::cout << (pass ? "PASS " : "FAIL ") << label
              << " max_abs_error=" << value
              << " limit=" << limit
              << " (" << value / kLsb << " LSB)\n";
    if (!pass) ++failures;
}

void run_matrix(const char* name, const double source[QRD_ATSA_PE_N][QRD_ATSA_PE_N]) {
    data_t A[QRD_ATSA_PE_N][QRD_ATSA_PE_N];
    data_t Q[QRD_ATSA_PE_N][QRD_ATSA_PE_N];
    data_t R[QRD_ATSA_PE_N][QRD_ATSA_PE_N];
    double A_quantized[QRD_ATSA_PE_N][QRD_ATSA_PE_N];
    double Q_double[QRD_ATSA_PE_N][QRD_ATSA_PE_N];
    double R_double[QRD_ATSA_PE_N][QRD_ATSA_PE_N];

    for (int row = 0; row < QRD_ATSA_PE_N; ++row) {
        for (int col = 0; col < QRD_ATSA_PE_N; ++col) {
            A[row][col] = source[row][col];
            A_quantized[row][col] = double(A[row][col]);
        }
    }

    qrd_atsa_pe_top(A, Q, R);

    for (int row = 0; row < QRD_ATSA_PE_N; ++row) {
        for (int col = 0; col < QRD_ATSA_PE_N; ++col) {
            Q_double[row][col] = double(Q[row][col]);
            R_double[row][col] = double(R[row][col]);
        }
    }

    double max_qr_error = 0.0;
    double max_orthogonality_error = 0.0;
    double max_lower_error = 0.0;

    for (int row = 0; row < QRD_ATSA_PE_N; ++row) {
        for (int col = 0; col < QRD_ATSA_PE_N; ++col) {
            double reconstructed = 0.0;
            double q_orthogonality = 0.0;
            for (int k = 0; k < QRD_ATSA_PE_N; ++k) {
                reconstructed += Q_double[row][k] * R_double[k][col];
                q_orthogonality += Q_double[k][row] * Q_double[k][col];
            }
            const double qr_error = std::fabs(reconstructed - A_quantized[row][col]);
            const double expected = row == col ? 1.0 : 0.0;
            const double orth_error = std::fabs(q_orthogonality - expected);
            if (qr_error > max_qr_error) max_qr_error = qr_error;
            if (orth_error > max_orthogonality_error)
                max_orthogonality_error = orth_error;
            if (row > col && std::fabs(R_double[row][col]) > max_lower_error)
                max_lower_error = std::fabs(R_double[row][col]);
        }
    }

    std::cout << "\n===== Matrix: " << name << " =====\n";
    std::cout << "Input A (after data_t quantization):\n";
    for (int row = 0; row < QRD_ATSA_PE_N; ++row) {
        for (int col = 0; col < QRD_ATSA_PE_N; ++col)
            std::cout << A_quantized[row][col] << (col + 1 == QRD_ATSA_PE_N ? '\n' : ' ');
    }
    std::cout << "Q:\n";
    for (int row = 0; row < QRD_ATSA_PE_N; ++row) {
        for (int col = 0; col < QRD_ATSA_PE_N; ++col)
            std::cout << Q_double[row][col] << (col + 1 == QRD_ATSA_PE_N ? '\n' : ' ');
    }
    std::cout << "R:\n";
    for (int row = 0; row < QRD_ATSA_PE_N; ++row) {
        for (int col = 0; col < QRD_ATSA_PE_N; ++col)
            std::cout << R_double[row][col] << (col + 1 == QRD_ATSA_PE_N ? '\n' : ' ');
    }

    check_metric(std::string(name) + " QR ~= A", max_qr_error, kQrTolerance);
    check_metric(std::string(name) + " Q^T Q ~= I",
                 max_orthogonality_error, kOrthogonalityTolerance);
    check_metric(std::string(name) + " lower-triangle R ~= 0",
                 max_lower_error, kLowerTriangleTolerance);
}

} // namespace

int main() {
    std::cout << std::scientific << std::setprecision(9);
    std::cout << "4x4 CORDIC QRD matrix testbench\n"
              << "Metric limits: QR " << kQrTolerance
              << ", Q^TQ " << kOrthogonalityTolerance
              << ", lower R " << kLowerTriangleTolerance << '\n';

    // Sample_matrix_project_5.txt, entered row1 first at the top of the array.
    const double sample_matrix[QRD_ATSA_PE_N][QRD_ATSA_PE_N] = {
        {0.6900, 0.5054, 0.5914, 0.5547},
        {0.3784, 0.2577, 0.2073, 0.6262},
        {0.3401, 0.8438, 0.0687, 0.4099},
        {0.8799, 0.3194, 0.9805, 0.0850}
    };

    // Additional well-conditioned matrix with mixed signs and nonzero entries.
    const double additional_matrix[QRD_ATSA_PE_N][QRD_ATSA_PE_N] = {
        { 2.00,  0.50,  0.25, -0.25},
        { 0.50,  1.75, -0.50,  0.25},
        {-0.25,  0.50,  1.50,  0.50},
        { 0.25, -0.50,  0.75,  1.75}
    };

    run_matrix("Project 5 sample", sample_matrix);
    run_matrix("additional mixed-sign matrix", additional_matrix);

    std::cout << "\nSUMMARY failures=" << failures << '\n';
    return failures == 0 ? 0 : 1;
}
