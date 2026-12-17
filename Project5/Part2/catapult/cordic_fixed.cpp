#include "cordic_fixed.h"

namespace {

const int kIterations = 16;

const z_t kPi     = 3.141592653589793238462643383279502884;
const z_t kTwoPi  = 6.283185307179586476925286766559005768;
const z_t kHalfPi = 1.570796326794896619231321691639751442;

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

typedef ac_fixed<CORDIC_FRAC + 10, 6, true> scale_acc_t;

} // namespace

data_t cordic_scale_shift_add(xy_t value) {
    const scale_acc_t w = value;

    // 1/G_16 ~= 0.6072540283 using seven signed powers of two.
    const scale_acc_t positive = (w >> 1) + (w >> 3) + (w >> 14) + (w >> 16);
    const scale_acc_t negative = (w >> 6) + (w >> 9) + (w >> 12);

    // Convert once to the rounded, saturating 16-bit interface type.
    return data_t(positive - negative);
}

#pragma hls_design top
void cordic_fixed(data_t x_in, data_t y_in, data_t theta_in, bool rotate_mode,
                  data_t& x_out, data_t& y_out, data_t& z_out) {
    // Catapult creates the top-level ports from this function signature.
    // The Vitis AXI-Lite interface pragmas are intentionally absent.

    if (!rotate_mode) {
        if (x_in == 0 && y_in == 0) {
            x_out = 0;
            y_out = 0;
            z_out = 0;
            return;
        }
        if (x_in < 0 && y_in == 0) {
            x_out = data_t(-x_in);
            y_out = 0;
            z_out = data_t(kPi);
            return;
        }
    }

    xy_t x = x_in;
    xy_t y = y_in;
    z_t z = 0;
    z_t angle_offset = 0;
    bool negate_result = false;

    if (rotate_mode) {
        z = theta_in;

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

    // Catapult unroll directive is placed before the loop (unlike Vitis HLS).
    // This preserves the fully unrolled 16-stage CORDIC datapath of ARCH=2.
#pragma hls_unroll yes
    cordic_iteration: for (int i = 0; i < kIterations; ++i) {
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

    if (negate_result) {
        x = -x;
        y = -y;
    }

    z_t angle = z + angle_offset;
    if (angle <= -kPi) {
        angle = angle + kTwoPi;
    } else if (angle > kPi) {
        angle = angle - kTwoPi;
    }

    x_out = cordic_scale_shift_add(x);
    y_out = rotate_mode ? cordic_scale_shift_add(y) : data_t(y);
    z_out = data_t(angle);
}
