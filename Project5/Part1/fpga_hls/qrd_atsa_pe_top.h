#ifndef QRD_ATSA_PE_TOP_H
#define QRD_ATSA_PE_TOP_H

#include "qrd_cordic_internal.h"

static const int QRD_ATSA_PE_N = 4;

// PE-level ATSA candidate. The external AXI interface remains at this top.
void qrd_atsa_pe_top(const data_t A_in[QRD_ATSA_PE_N][QRD_ATSA_PE_N],
                     data_t Q_out[QRD_ATSA_PE_N][QRD_ATSA_PE_N],
                     data_t R_out[QRD_ATSA_PE_N][QRD_ATSA_PE_N]);

#endif
