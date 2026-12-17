#ifndef CORDIC_FIXED_H
#define CORDIC_FIXED_H

#include <ap_fixed.h>

// ---------------------------------------------------------------------------
// Architecture selector for pragma experiments. Set per HLS solution
// with  syn.cflags=-DCORDIC_ARCH=<n>  (hls_config.cfg) -- no source edits are
// needed to compare architectures. The arithmetic is identical for all values,
// so C-simulation results must be bit-identical.
//   0 : iterative, loop pipelined (II=1), scale correction inlined (2 units)
//   1 : iterative, area-optimized: ONE shared scale-correction unit
//   2 : fully unrolled + pipelined (II=1), fixed shifts, 1 result / clock
// ---------------------------------------------------------------------------
#ifndef CORDIC_ARCH
#define CORDIC_ARCH 2
#endif

// ---------------------------------------------------------------------------
// Interface (I/O) format: 16-bit signed, 4 integer bits (incl. sign), 12
// fractional bits. Range is [-8, 8), enough for angles through +/- 2*pi.
// AP_RND/AP_SAT enabled (was default AP_TRN/AP_WRAP). Rounding halves
// the quantization error of every double->data_t conversion (e.g. pi now maps
// to 3.1416016 instead of 3.1413574) and saturation avoids silent wrap-around.
// ---------------------------------------------------------------------------
typedef ap_fixed<16, 4, AP_RND, AP_SAT> data_t;

// ---------------------------------------------------------------------------
// Internal (datapath) formats with guard bits. The 16-bit interface is
// unchanged; only the iteration datapath is widened. Sweep CORDIC_GUARD
// (0,2,4,6) to study the accuracy / area trade-off.
// ---------------------------------------------------------------------------
const int CORDIC_IO_FRAC = 12;                          // fractional bits of data_t
const int CORDIC_GUARD   = 6;                           // extra fractional bits
const int CORDIC_FRAC    = CORDIC_IO_FRAC + CORDIC_GUARD;

// x/y: 6 integer bits (+/-32). Worst case |v| = 8*sqrt(2) ~= 11.3, times the
// CORDIC gain 1.647 ~= 18.6, so the datapath cannot overflow.
typedef ap_fixed<CORDIC_FRAC + 6, 6> xy_t;

// z (angle): 4 integer bits (+/-8). AP_RND so that the LUT and the pi
// constants are rounded (not truncated) when initialized from double.
typedef ap_fixed<CORDIC_FRAC + 4, 4, AP_RND> z_t;

// One parameterized circular CORDIC core.
// rotate_mode=true : rotate (x_in,y_in) by theta_in; outputs x, y, residual angle.
// rotate_mode=false: vectoring; outputs corrected radius, residual y, atan2 angle.
void cordic_fixed(data_t x_in, data_t y_in, data_t theta_in, bool rotate_mode,
                  data_t& x_out, data_t& y_out, data_t& z_out);

// Shift-add inverse-gain correction (multiplier-free), used by cordic_fixed and
// exposed so the C testbench can check it directly.
// Argument is now the wide xy_t (was data_t) so the scale correction
// is applied before the single final rounding to the 16-bit interface format.
data_t cordic_scale_shift_add(xy_t value);

#endif // CORDIC_FIXED_H