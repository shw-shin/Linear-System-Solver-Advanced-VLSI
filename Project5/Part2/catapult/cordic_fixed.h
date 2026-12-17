#ifndef CORDIC_FIXED_CATAPULT_H
#define CORDIC_FIXED_CATAPULT_H

#include <ac_fixed.h>

// Catapult equivalents of the Project 4 Vitis HLS fixed-point formats.
// data_t: ap_fixed<16,4,AP_RND,AP_SAT>
// xy_t:   ap_fixed<CORDIC_FRAC + 6,6> (default truncation/wrap)
// z_t:    ap_fixed<CORDIC_FRAC + 4,4,AP_RND> (default wrap)
typedef ac_fixed<16, 4, true, AC_RND, AC_SAT> data_t;

const int CORDIC_IO_FRAC = 12;
const int CORDIC_GUARD   = 6;
const int CORDIC_FRAC    = CORDIC_IO_FRAC + CORDIC_GUARD;

typedef ac_fixed<CORDIC_FRAC + 6, 6, true> xy_t;
typedef ac_fixed<CORDIC_FRAC + 4, 4, true, AC_RND> z_t;

// Parameterized circular CORDIC.
// rotate_mode=true: rotate (x_in,y_in); outputs x, y, residual angle.
// rotate_mode=false: vector; outputs corrected radius, residual y, atan2.
void cordic_fixed(data_t x_in, data_t y_in, data_t theta_in, bool rotate_mode,
                  data_t& x_out, data_t& y_out, data_t& z_out);

// Shift-add inverse-gain correction. Kept as a helper in the design source.
data_t cordic_scale_shift_add(xy_t value);

#endif // CORDIC_FIXED_CATAPULT_H
