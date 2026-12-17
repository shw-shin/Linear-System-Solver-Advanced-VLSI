#include "cordic_fixed.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

constexpr double kPi = 3.141592653589793238462643383279502884;
constexpr double kInverseGain = 0.6072529351031394; // finite 16-iteration K_16
// ap_fixed<16,4> has 12 fractional bits, so one representable step is 2^-12.
constexpr double kLsb = 1.0 / 4096.0;

// Tolerances are expressed in LSBs (was 5e-3 absolute, ~20 LSB, which
// made PASS meaningless). Python bit-accurate model: max error ~1.15 LSB over
// 15k random cases, so 1.5 LSB leaves a small margin.
constexpr double kToleranceLsb = 1.5;
// Scale correction: shift-add vs. exact K16 product. Ideal rounding is 0.5 LSB.
constexpr double kScaleExactLsb = 0.6;
// Scale correction: shift-add vs. correctly rounded K16 product (tie cases).
constexpr double kScaleRoundedLsb = 1.0;

int failures = 0;

// Error statistics in LSB, reported at the end for the project report.
double max_err_lsb = 0.0;
double sum_err_lsb = 0.0;
int    num_checks  = 0;

void check_near(const std::string& label, double actual, double expected,
                double tolerance_lsb = kToleranceLsb) {
    const double error = std::fabs(actual - expected);
    const double error_lsb = error / kLsb;
    const bool passed = std::isfinite(actual) && error_lsb <= tolerance_lsb;
    std::cout << (passed ? "PASS " : "FAIL ") << label
              << ": expected=" << expected
              << ", actual=" << actual
              << ", abs_error=" << error
              << ", err_lsb=" << error_lsb << '\n';
    if (std::isfinite(error_lsb)) {
        if (error_lsb > max_err_lsb) max_err_lsb = error_lsb;
        sum_err_lsb += error_lsb;
        ++num_checks;
    }
    if (!passed) {
        ++failures;
    }
}

void test_scale_correction(const std::string& label, double input) {
    const data_t fixed_input = input;
    const data_t shift_add_output = cordic_scale_shift_add(xy_t(fixed_input));

    // Baselines are computed in double (no data_t multiplier path):
    // exact product with K16, and the same product rounded once to data_t.
    const double exact_reference = double(fixed_input) * kInverseGain;
    const data_t rounded_reference = exact_reference;

    std::cout << "INPUT scale correction " << label
              << ": input=" << double(fixed_input) << '\n';
    check_near(label + " shift-add vs rounded K16",
               double(shift_add_output), double(rounded_reference),
               kScaleRoundedLsb);
    check_near(label + " shift-add vs K16 reference",
               double(shift_add_output), exact_reference, kScaleExactLsb);
}

void test_rotation(const std::string& label, double x, double y, double theta) {
    const data_t x_fixed = x;
    const data_t y_fixed = y;
    const data_t theta_fixed = theta;
    data_t x_result = 0;
    data_t y_result = 0;
    data_t z_result = 0;

    std::cout << "INPUT " << label << ": x=" << x << ", y=" << y
              << ", theta=" << theta
              << ", theta_fixed=" << double(theta_fixed) << '\n';

    cordic_fixed(x_fixed, y_fixed, theta_fixed, true,
                 x_result, y_result, z_result);

    // Reference uses the *quantized* inputs actually seen by the
    // core, so input quantization error is not blamed on the CORDIC.
    const double xq = double(x_fixed);
    const double yq = double(y_fixed);
    const double tq = double(theta_fixed);
    const double expected_x = xq * std::cos(tq) - yq * std::sin(tq);
    const double expected_y = xq * std::sin(tq) + yq * std::cos(tq);
    check_near(label + " x", double(x_result), expected_x);
    check_near(label + " y", double(y_result), expected_y);
    check_near(label + " residual z", double(z_result), 0.0);
}

double test_vector(const std::string& label, double x, double y) {
    const data_t x_fixed = x;
    const data_t y_fixed = y;
    data_t radius = 0;
    data_t residual_y = 0;
    data_t angle = 0;

    std::cout << "INPUT " << label << ": x=" << x << ", y=" << y
              << ", x_fixed=" << double(x_fixed)
              << ", y_fixed=" << double(y_fixed) << '\n';

    cordic_fixed(x_fixed, y_fixed, data_t(0), false,
                 radius, residual_y, angle);

    // Reference from quantized inputs.
    const double xq = double(x_fixed);
    const double yq = double(y_fixed);
    const double expected_radius = std::hypot(xq, yq);
    const double expected_angle = (xq == 0.0 && yq == 0.0)
        ? 0.0
        : std::atan2(yq, xq);
    check_near(label + " radius", double(radius), expected_radius);
    check_near(label + " angle", double(angle), expected_angle);
    if (xq != 0.0 || yq != 0.0) {
        check_near(label + " residual y", double(residual_y), 0.0);
    }
    return double(angle);
}

void check_angle_side(const std::string& label, double actual,
                      double boundary, bool expected_above) {
    const bool passed = expected_above ? actual > boundary : actual < boundary;
    std::cout << (passed ? "PASS " : "FAIL ") << label
              << ": actual=" << actual << (expected_above ? " > " : " < ")
              << "boundary=" << boundary << '\n';
    if (!passed) {
        ++failures;
    }
}

} // namespace

int main() {
    std::cout << std::scientific << std::setprecision(8);

    std::cout << "guard_bits=" << CORDIC_GUARD
              << ", internal_frac_bits=" << CORDIC_FRAC
              << ", K16=" << kInverseGain
              << ", shift-add K=0.6072540283203125"
              << ", coefficient_error="
              << std::fabs(0.6072540283203125 - kInverseGain) << '\n';

    const double max_data_value = 8.0 - kLsb;
    for (double value : {-max_data_value, -5.5, -2.5, -1.0, -0.5,
                          0.0, 0.5, 1.0, 2.5, 5.5, max_data_value}) {
        test_scale_correction("runtime input", value);
    }

    test_rotation("rotate (1,0) by 0", 1.0, 0.0, 0.0);
    test_rotation("rotate (1,0) by pi", 1.0, 0.0, kPi);
    test_rotation("rotate (2,1) by pi", 2.0, 1.0, kPi);
    test_rotation("general vector, positive angle", 2.0, -1.0, kPi / 3.0);
    test_rotation("general vector, negative angle", -1.0, 2.0, -3.0 * kPi / 4.0);

    // Probe both sides of each internal range-reduction boundary. Values are
    // one fixed-point LSB from the quantized boundary, not an arbitrary epsilon.
    const double half_pi_fixed = double(data_t(kPi / 2.0));
    const double pi_fixed = double(data_t(kPi));
    for (double boundary : {-half_pi_fixed, half_pi_fixed,
                            -pi_fixed, pi_fixed}) {
        test_rotation("boundary - 1 LSB", 0.75, -0.25, boundary - kLsb);
        test_rotation("boundary exact", 0.75, -0.25, boundary);
        test_rotation("boundary + 1 LSB", 0.75, -0.25, boundary + kLsb);
    }

    // The specified full-turn endpoints are +/-2*pi. Check each endpoint and
    // the adjacent representable input just inside the supported interval.
    const double two_pi_fixed = double(data_t(2.0 * kPi));
    test_rotation("-2pi + 1 LSB", 0.75, -0.25, -two_pi_fixed + kLsb);
    test_rotation("-2pi endpoint", 0.75, -0.25, -two_pi_fixed);
    test_rotation("+2pi endpoint", 0.75, -0.25, two_pi_fixed);
    test_rotation("+2pi - 1 LSB", 0.75, -0.25, two_pi_fixed - kLsb);

    for (double theta : {0.0, kPi / 6.0, kPi / 2.0, kPi, -kPi / 3.0}) {
        const data_t theta_fixed = theta;
        data_t cosine = 0;
        data_t sine = 0;
        data_t residual = 0;
        cordic_fixed(data_t(1), data_t(0), theta_fixed, true,
                     cosine, sine, residual);
        // Reference uses the quantized angle.
        const double tq = double(theta_fixed);
        check_near("sincos cosine", double(cosine), std::cos(tq));
        check_near("sincos sine", double(sine), std::sin(tq));
    }

    test_vector("vector QI", 1.0, 1.0);
    test_vector("vector QII", -1.0, 1.0);
    test_vector("vector QIII", -1.0, -1.0);
    test_vector("vector QIV", 1.0, -1.0);
    test_vector("vector 2- norm", 1.2, 1.6);
    test_vector("vector positive y axis", 0.0, 1.0);
    test_vector("vector negative y axis", 0.0, -1.0);
    test_vector("vector positive x axis", 1.0, 0.0);
    test_vector("vector negative x axis", -1.0, 0.0);
    test_vector("zero vector", 0.0, 0.0);

    // Probe both sides of every vectoring axis using the nearest nonzero
    // representable coordinate. Explicit ordering checks make the side of
    // each branch observable even when the absolute-error tolerance is wider.
    const double lsb_fixed = double(data_t(kLsb));
    const double half_pi_boundary = double(data_t(kPi / 2.0));
    check_angle_side("near +x, y positive", test_vector("near +x, y=+1 LSB", 1.0, lsb_fixed),
                     0.0, true);
    check_angle_side("near +x, y negative", test_vector("near +x, y=-1 LSB", 1.0, -lsb_fixed),
                     0.0, false);
    check_angle_side("near -x, y positive", test_vector("near -x, y=+1 LSB", -1.0, lsb_fixed),
                     0.0, true);
    check_angle_side("near -x, y negative", test_vector("near -x, y=-1 LSB", -1.0, -lsb_fixed),
                     0.0, false);
    check_angle_side("near +y, x positive", test_vector("near +y, x=+1 LSB", lsb_fixed, 1.0),
                     half_pi_boundary, false);
    check_angle_side("near +y, x negative", test_vector("near +y, x=-1 LSB", -lsb_fixed, 1.0),
                     half_pi_boundary, true);
    check_angle_side("near -y, x positive", test_vector("near -y, x=+1 LSB", lsb_fixed, -1.0),
                     -half_pi_boundary, true);
    check_angle_side("near -y, x negative", test_vector("near -y, x=-1 LSB", -lsb_fixed, -1.0),
                     -half_pi_boundary, false);

    // Accuracy summary for the report (all error checks above).
    std::cout << "\nACCURACY SUMMARY: checks=" << num_checks
              << ", max_err=" << max_err_lsb << " LSB ("
              << max_err_lsb * kLsb << ")"
              << ", mean_err="
              << (num_checks ? sum_err_lsb / num_checks : 0.0) << " LSB ("
              << (num_checks ? sum_err_lsb / num_checks * kLsb : 0.0) << ")\n";

    std::cout << "\n" << (failures == 0 ? "ALL CHECKS PASSED" : "CHECKS FAILED")
              << " (" << failures << " failures)\n";
    return failures == 0 ? 0 : 1;
}