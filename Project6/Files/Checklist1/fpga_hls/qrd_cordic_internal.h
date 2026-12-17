// ELEC 522 Project 6 - QRD CORDIC core
// File  : src/fpga_hls/qrd_cordic_internal.h
// Role  : data_t / CORDIC types and core declarations for the QRD.
// Origin: FROM Reference/Ref_Project5/Part1/fpga_hls/qrd_cordic_internal.h
//         (code unchanged; only this header comment was added)
#ifndef QRD_CORDIC_INTERNAL_H
#define QRD_CORDIC_INTERNAL_H

#include <ap_fixed.h>

// Preserve the Project 4 fixed-point interface as the initial QRD baseline.
// Revisit integer width after checking the QRD input range and intermediate values.
typedef ap_fixed<16, 4, AP_RND, AP_SAT> data_t;

#ifndef CORDIC_ARCH
#define CORDIC_ARCH 2
#endif

const int CORDIC_IO_FRAC = 12;
const int CORDIC_GUARD   = 6;
const int CORDIC_FRAC    = CORDIC_IO_FRAC + CORDIC_GUARD;

typedef ap_fixed<CORDIC_FRAC + 6, 6> xy_t;
typedef ap_fixed<CORDIC_FRAC + 4, 4, AP_RND> z_t;

// Exposed core for standalone PE C simulation/synthesis. In the final QRD component,
// select the QRD top and call the vectoring/rotation wrappers below.
void cordic_fixed_core(data_t x_in, data_t y_in, data_t theta_in, bool rotate_mode,
                       data_t& x_out, data_t& y_out, data_t& z_out);

// Internal vectoring call: returns corrected radius and atan2(y, x).
void cordic_vectoring(data_t x_in, data_t y_in,
                      data_t& radius_out, data_t& residual_y_out,
                      data_t& theta_out);

// Internal rotation call: rotates (x_in, y_in) by theta_in using the
// Project 4 CORDIC sign convention, then returns the scaled coordinates.
void cordic_rotation(data_t x_in, data_t y_in, data_t theta_in,
                     data_t& x_out, data_t& y_out,
                     data_t& residual_theta_out);

data_t cordic_scale_shift_add(xy_t value);

#endif // QRD_CORDIC_INTERNAL_H
