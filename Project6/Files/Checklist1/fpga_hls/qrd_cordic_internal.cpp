// ELEC 522 Project 6 - QRD CORDIC core
// File  : src/fpga_hls/qrd_cordic_internal.cpp
// Role  : CORDIC vectoring/rotation core used by the QRD PEs.
// Origin: FROM Reference/Ref_Project5/Part1/fpga_hls/qrd_cordic_internal.cpp
//         (code unchanged; only this header comment was added)
#include "qrd_cordic_internal.h"

namespace {

// 16 iterations: the final residual angle is ~atan(2^-15) = 3e-5 rad, well
// below the 12-bit output LSB. (14 iterations noticeably degrades large-|v|
// results; more than 16 gives no benefit at 12 output fractional bits.)
const int kIterations = 16;

// Constants are z_t (18 fractional bits, rounded) instead of data_t
// (12 fractional bits, truncated).
const z_t kPi     = 3.141592653589793238462643383279502884;
const z_t kTwoPi  = 6.283185307179586476925286766559005768;
const z_t kHalfPi = 1.570796326794896619231321691639751442;

// atan(2^-i), rounded to z_t.
const z_t kAngleLut[kIterations] = {
    0.7853981633974483,
    0.4636476090008061,
    0.2449786631268641,
    0.1243549945467614,
    0.0624188099959574,
    0.0312398334302683,
    0.0156237286204768,
    0.0078123410601011,
    0.0039062301319670,
    0.0019531225164788,
    0.0009765621895593,
    0.0004882812111949,
    0.0002441406201494,
    0.0001220703118937,
    0.0000610351561742,
    0.0000305175781155
};

// Accumulator for the scale correction: 10 more fractional bits than xy_t so
// the smallest term (value >> 16) is not discarded before the final rounding.
typedef ap_fixed<CORDIC_FRAC + 10, 6> scale_acc_t;

} // namespace

data_t cordic_scale_shift_add(xy_t value) {
#if CORDIC_ARCH == 1
    // Keep as a separate module so ALLOCATION can limit it to 1 instance.
#pragma HLS INLINE off
#endif
    const scale_acc_t w = value;

    // 1/G_16 = 0.6072529351...
    // 7-term signed-digit approximation (multiplier-free, 6 add/sub):
    //   1/2 + 1/8 - 1/64 - 1/512 - 1/4096 + 1/16384 + 1/65536 = 0.60725403
    // Coefficient error is 1.1e-6.
    const scale_acc_t positive = (w >> 1) + (w >> 3) + (w >> 14) + (w >> 16);
    const scale_acc_t negative = (w >> 6) + (w >> 9) + (w >> 12);

    // Single rounding + saturation to the 16-bit interface format.
    return data_t(positive - negative);
}

// ---------------------------------------------------------------------------
// Single shared iteration datapath for both modes.
//
// Rotation and vectoring use identical arithmetic in the loop body (two
// shifts, two add/subs on x/y, one add/sub on z, one LUT read). They differ
// only in how the rotation direction is chosen:
//     rotation : positive when z >= 0   (drive z    -> 0)
//     vectoring: positive when y <  0   (drive y    -> 0)
// so there is now ONE loop whose direction bit is selected by rotate_mode.
// Mode-specific work is limited to pre-processing before the loop (range
// reduction / quadrant pre-rotation) and light post-processing after it.
// ---------------------------------------------------------------------------
void cordic_fixed_core(data_t x_in, data_t y_in, data_t theta_in, bool rotate_mode,
                  data_t& x_out, data_t& y_out, data_t& z_out) {

    // Architecture pragmas (selected by CORDIC_ARCH, see header).
#if CORDIC_ARCH == 1
    // Share one scale-correction unit between x and y (area down, +1 cycle).
#pragma HLS ALLOCATION function instances=cordic_scale_shift_add limit=1
#elif CORDIC_ARCH == 2
    // Pipeline the whole function: the iteration loop is fully unrolled, so
    // each stage has fixed shifts (no barrel shifter) and a new input can be
    // accepted every clock cycle.
#pragma HLS PIPELINE II=1
#endif

    // Vectoring special cases that the iteration cannot represent.
    if (!rotate_mode) {
        if (x_in == 0 && y_in == 0) {
            x_out = 0;
            y_out = 0;
            z_out = 0;
            return;
        }
        // The interface defines atan2(0, negative x) as +pi.
        if (x_in < 0 && y_in == 0) {
            x_out = data_t(-x_in);   // saturates for x_in = -8
            y_out = 0;
            z_out = data_t(kPi);
            return;
        }
    }

    xy_t x = x_in;               // widening conversions are exact
    xy_t y = y_in;
    z_t  z = 0;
    z_t  angle_offset = 0;       // vectoring only (stays 0 in rotation mode)
    bool negate_result = false;  // rotation only (stays false in vectoring)

    // ------------------------- mode-specific pre-processing -----------------
    if (rotate_mode) {
        z = theta_in;

        // Normalize one full turn, then map to the basic circular CORDIC
        // convergence interval. A half-turn is restored by flipping x and y.
        if (z > kPi) {
            z = z - kTwoPi;
        } else if (z < -kPi) {
            z = z + kTwoPi;
        }
        if (z > kHalfPi) {
            z = z - kPi;
            negate_result = true;
        } else if (z < -kHalfPi) {
            z = z + kPi;
            negate_result = true;
        }
    } else {
        // Pre-rotate by +/-90 degrees so x >= 0 (CORDIC converges within
        // ~99.9 degrees).
        if (x < 0) {
            const xy_t old_x = x;
            if (y >= 0) {
                x = y;
                y = -old_x;
                angle_offset = kHalfPi;
            } else {
                x = -y;
                y = old_x;
                angle_offset = -kHalfPi;
            }
        }
    }

    // ------------------------- shared iteration datapath --------------------
    for (int i = 0; i < kIterations; ++i) {
#if CORDIC_ARCH == 2
#pragma HLS UNROLL
#else
#pragma HLS PIPELINE II=1
#endif
        const bool positive = rotate_mode ? (z >= 0) : (y < 0);
        const xy_t shifted_x = x >> i;
        const xy_t shifted_y = y >> i;
        xy_t next_x;
        xy_t next_y;
        if (positive) {
            next_x = x - shifted_y;
            next_y = y + shifted_x;
            z = z - kAngleLut[i];
        } else {
            next_x = x + shifted_y;
            next_y = y - shifted_x;
            z = z + kAngleLut[i];
        }
        x = next_x;
        y = next_y;
    }

    // ------------------------- shared post-processing -----------------------
    // Half-turn restoration (rotation only). Done in the wide domain, before
    // scaling/rounding, so the result is symmetric.
    if (negate_result) {
        x = -x;
        y = -y;
    }

    // Final angle: in vectoring mode this is z + quadrant offset wrapped to
    // (-pi, pi]; in rotation mode the offset is 0 and |z| (residual, ~3e-5)
    // never triggers the wrap, so this reduces to the residual angle.
    z_t angle = z + angle_offset;
    if (angle <= -kPi) {
        angle = angle + kTwoPi;
    } else if (angle > kPi) {
        angle = angle - kTwoPi;
    }

    // x always gets scale correction (rotated x or vectoring radius).
    // y gets it only in rotation mode; in vectoring y is the residual and is
    // passed through. Two scale units total (was three call sites).
    x_out = cordic_scale_shift_add(x);
    y_out = rotate_mode ? cordic_scale_shift_add(y) : data_t(y);
    z_out = data_t(angle);
}

// These wrappers expose the two QRD operations as separate call sites while
// keeping the shared Project 4 datapath free of AXI interfaces.
void cordic_vectoring(data_t x_in, data_t y_in,
                      data_t& radius_out, data_t& residual_y_out,
                      data_t& theta_out) {
    cordic_fixed_core(x_in, y_in, data_t(0), false,
                      radius_out, residual_y_out, theta_out);
}

void cordic_rotation(data_t x_in, data_t y_in, data_t theta_in,
                     data_t& x_out, data_t& y_out,
                     data_t& residual_theta_out) {
    cordic_fixed_core(x_in, y_in, theta_in, true,
                      x_out, y_out, residual_theta_out);
}
