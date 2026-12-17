ELEC 522 Project 4 - CORDIC on Zynq
======================================

Overview
--------
This package contains the report and implementation artifacts for an AXI4-Lite
CORDIC accelerator implemented with Vitis HLS and tested on an AUP-ZU3 board.
The core supports rotation mode (sine/cosine and vector rotation) and vectoring
mode (inverse tangent and vector magnitude).

Folder contents
---------------
Seunghwan-Shin_ELEC522-Project4.pdf
    Final project report.

arm_Vitis/
    main.cpp                    ARM application used to control and test the IP.
    result-log-main-cpp.txt    Captured output from the board application.
    xcordic_fixed*.h/.c        Generated Vitis driver files used by the application.

fpga_hls/
    cordic_fixed.cpp/.h       HLS CORDIC implementation.
    cordic_fixed_tb.cpp       C/C++ test bench.
    Vitis_hls_report/         C simulation, synthesis, co-simulation, package,
                              and implementation logs.

Vivado-export/
    design_1_wrapper.bit      FPGA bitstream exported for the board design.
    design_1_wrapper.xsa      Hardware platform handoff for Vitis.
    Vitis_ip/                 Packaged HLS IP, driver sources, and IP metadata.

Implementation settings
-----------------------
Board:                 AUP-ZU3 (Zynq UltraScale+)
HLS top function:      cordic_fixed
Architecture:          CORDIC_ARCH=2 (fully unrolled iteration loop and
                       function-level pipeline, II=1)
Board implementation:  Solution D, 10 ns target period (100 MHz)
Solution E:             5 ns HLS comparison result; it was not used for the
                       final board implementation.
Iterations:             16
I/O data type:          ap_fixed<16, 4, AP_RND, AP_SAT>
Internal precision:    6 guard fractional bits for x/y and angle datapaths
Interface:              AXI4-Lite

The architecture selector is set through the HLS compile definition
syn.cflags=-DCORDIC_ARCH=2. Solutions A-E are performance/resource comparison
configurations described in the report; Solution D is the configuration used
for the final Vivado and board implementation.

Build and run outline
---------------------
1. Open the HLS project in Vitis HLS and use cordic_fixed as the top function.
   Use the selected architecture and clock settings above. Run C simulation,
   C synthesis, C/RTL co-simulation, package, and implementation as needed.
2. Add the packaged CORDIC IP to the Vivado block design with the Zynq
   Processing System and AXI4-Lite connection. The exported .bit and .xsa are
   the hardware outputs included in this package.
3. Create or update the Vitis platform from the .xsa, build the ARM application
   with the generated driver, program the AUP-ZU3, and capture the UART output
   at 115200 baud.

The exported bitstream and XSA support board programming and Vitis platform
setup. Recreating the Vivado block design from source requires the Vivado
project/block-design files or a Tcl script that rebuilds the design; those
files are separate from the packaged HLS IP.
