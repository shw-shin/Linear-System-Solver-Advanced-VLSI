ELEC 522 PROJECT 3
Reproduction README
===================

1. Purpose
----------

This package contains the source files, modified IP, exported hardware
platforms, test benches, and Vitis applications for Project 3.

The target board is the AUP-ZU3. The target device is
xczu3eg-sfvc784-2-e. The PL clock used for both projects is 100 MHz
(10 ns period). The reference tool version is AMD Vivado/Vitis/Vitis HLS
2024.2. The Part 1 Model Composer model was created with MATLAB R2024a.

The package has two reproduction paths:

- Part 1: rebuild or reuse the manually modified Model Composer IP, then
  run the ARM application on the board.
- Part 2: rerun HLS simulation/synthesis from the C++ sources, or use the
  supplied final XSA to rebuild and run the Vitis application.

2. Part 1: Model Composer, AXI-Lite, and Vitis
----------------------------------------------

Package contents:

- Part1/systolic_array.slx
  Model Composer source design.
- Part1/ip_step/
  The exported Model Composer IP after the manual step-register and
  clock-enable HDL modifications. This is the IP repository to use for the
  final Part 1 hardware design.
- Part1/design_2_wrapper.xsa
  Exported Vivado hardware platform. Use this to recreate the Vitis platform
  for the tested hardware design.
- Part1/main.cpp
  ARM software reference, AXI-Lite control, FPGA execution, and result checks.
- Part1/driver/
  AXI-Lite driver headers used by the application.
- Part1/PE_matrix_matrix.m, Part1/PE_matrix_vector.m, and
  Part1/PE_two_matrix_pipeline.m
  Model Composer test data/scripts.

Important: The final Part 1 IP includes manual HDL edits. Re-exporting an IP
from the SLX file alone does not recreate those edits. Use Part1/ip_step as
the final IP source, or use the supplied XSA to run the already integrated
hardware design.

To rebuild the Vivado design from the modified IP:

1. Open Vivado 2024.2 and create a project for the AUP-ZU3 target device.
2. Add Part1/ip_step as an IP repository in Project Settings. Make sure the
   modified repository is selected instead of a duplicate unmodified copy.
3. Create a block design with the Zynq UltraScale+ MPSoC and the
   systolic_array IP. Connect AXI-Lite, clock, and reset, then validate the
   design.
4. Assign the IP address range 0x80000000-0x80000FFF.
5. Generate output products, create the HDL wrapper, run synthesis and
   implementation, and generate the bitstream.
6. Export hardware as an XSA with the bitstream included.

To run the supplied Part 1 hardware in Vitis:

1. Create a platform from Part1/design_2_wrapper.xsa.
2. Create a standalone domain for psu_cortexa53_0.
3. Create an application and add Part1/main.cpp. Use the matching driver
   headers from Part1/driver; if the platform regenerates drivers, use the
   generated driver for the systolic_array IP.
4. Build the application, connect the AUP-ZU3 over JTAG, and run it.
5. Open a UART terminal at 115200 baud. Confirm the matrix-matrix,
   matrix-vector, and pipeline test output and PASS results.

The Part 1 application uses the step register at offset 0x34. The modified
IP detects each toggle and generates a one-cycle clock-enable pulse, allowing
the ARM application to advance the array one logical cycle at a time.

3. Part 2: Vitis HLS, Vivado, and Vitis
---------------------------------------

Package contents:

- Part2/HLS/Original/
  Original HLS source, header, and test bench.
- Part2/HLS/Opt1/
  Pipelined HLS source, header, and test bench.
- Part2/HLS/Opt2/
  Unrolled HLS source, header, and test bench.
- Part2/HLS/Opt3_Final/
  Final pipelined HLS source, header, test bench, and exported
  Part 2 XSA.
- Part2/Vitis_App/main.cpp
  ARM application for matrix-matrix and matrix-vector tests, including
  software reference calculations, result comparison, and timing.
- Part2/Vitis_App/driver/
  HLS driver header files.
- Part2/HLS/Opt3_Final/Simulation_Results/C_Simulation.log
  Copy of the final HLS C Simulation log.
- Part2/HLS/Opt3_Final/Simulation_Results/C_RTL_CoSimulation.log
  Copy of the final HLS C/RTL Co-Simulation log.
- Part2/Vitis_App/Hardware_Results/Vitis_UART_Output.txt
  Optional text capture of the AUP-ZU3 Vitis UART output.

HLS configuration:

- Top function: multiplyMatrices_hw
- Target part: xczu3eg-sfvc784-2-e
- Clock period: 10 ns
- Clock uncertainty: 2 ns
- Original: inner loops are not pipelined.
- Opt1: inner product loops use PIPELINE II=1.
- Opt2: inner product loops use UNROLL factor=4.
- Opt3_Final: Opt1 computation pipeline with separate AXI4-Lite bundles
  BUS_A, BUS_B, BUS_C, and CONTROL.

Simulation and hardware result logs:

1. Copy the final HLS C Simulation log from
   multiplyMatrices_hw/multiplyMatrices_hw/logs/hls_run_csim.log to
   Part2/HLS/Opt3_Final/Simulation_Results/C_Simulation.log.
2. Copy the final C/RTL Co-Simulation log from
   multiplyMatrices_hw/multiplyMatrices_hw/logs/hls_run_cosim.log to
   Part2/HLS/Opt3_Final/Simulation_Results/C_RTL_CoSimulation.log.
3. If logs for Original, Opt1, or Opt2 are included, place each in that
   configuration's own Simulation_Results folder and label it by simulation
   type.
4. If a text transcript of the board run is included, save it as
   Part2/Vitis_App/Hardware_Results/Vitis_UART_Output.txt. The report PDF
   also contains the hardware console screenshots.

To rerun HLS simulation and synthesis:

1. In Vitis HLS 2024.2, create a project/component for one configuration.
2. Add that configuration's multiplyMatrices_hw.cpp and
   multiplyMatrices_hw.h as design sources.
3. Add multiplyMatrices_test.cpp as a test bench.
4. Select multiplyMatrices_hw as the top function and set the target part,
   clock period, and uncertainty listed above.
5. Run C Simulation. Then run C Synthesis. For the final design, also run
   C/RTL Co-Simulation.
6. Repeat for Original, Opt1, Opt2, and Opt3_Final. Keep each configuration
   in its own project or solution directory so the reports remain distinct.
   Copy the resulting final-design logs to the paths listed above.

To run the supplied final Part 2 hardware in Vitis:

1. Create a platform from Part2/HLS/Opt3_Final/design_1_wrapper.xsa.
2. Use a standalone domain for psu_cortexa53_0 and generate/build the
   platform so the HLS IP driver is available.
3. Create an application using Part2/Vitis_App/main.cpp. Use the generated
   multiplyMatrices_hw driver. The supplied headers are included as driver
   references; if a fresh platform generates a driver, use that matching
   generated driver and its source files.
4. Build the application, connect the AUP-ZU3 over JTAG, and run it.
5. Open a UART terminal at 115200 baud. Confirm both modes report PASSED
   and the final output reports ALL TESTS PASSED. If saving a text transcript,
   place it at Part2/Vitis_App/Hardware_Results/Vitis_UART_Output.txt.

The supplied XSA is the ready-to-use final hardware platform. It supports
rebuilding and running the Vitis application without rerunning Vivado.

4. Reproduction scope and notes
-------------------------------

The Part 1 ip_step repository preserves the manual HDL changes that are not
produced by exporting the SLX file again.

The Part 2 source folders contain the C++ design and test bench files. To
reproduce the HLS reports, recreate each HLS project with the settings above.
The supplied final XSA supports the final board application flow. The XSA
does not replace the HLS source or an exported HLS IP repository when
rebuilding the Part 2 Vivado design from source.

Generated BSP files such as xparameters.h depend on the platform generated
from the selected XSA. Do not copy an xparameters.h from another platform.

The report PDF contains the screenshots, timing/resource summaries, and
measured board results. Use the report together with this README when
reviewing the expected outputs.
