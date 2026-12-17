ELEC 522 Advanced VLSI Design
Project 5: QR Decomposition Using CORDIC Arithmetic

This folder contains the source files, test results, Vivado project files,
final reports, and figures for Project 5.

Folder Contents
===============
Seunghwan-Shin_ELEC522-Project5.pdf
    Final report for Project5.

folder-structure.txt
    Directory listing of the submitted files and folders.

Figure/
    Screenshots and figures used in the report, including the QRD
    architecture, Vitis HLS test results, Vivado block diagram,
    AUP-ZU3 board results, MATLAB error plots, and Catapult/Genus/
    Innovus results.

Part1/
    QR decomposition accelerator implemented with Vitis HLS and
    integrated with the ARM processor through Vivado and Vitis.

    project_1.xpr
        Vivado project file.

    design_1_wrapper.bit
        Exported bitstream for generating .xsa file.

    design_1_wrapper.xsa
        Exported hardware platform for use in Vitis.

    arm_Vitis/
        main.cpp
            Vitis application source code for controlling and testing
            the QRD accelerator on the AUP-ZU3 board.

        xqrd_atsa_pe_top.h
        xqrd_atsa_pe_top_hw.h
            Driver and hardware definition headers for the QRD IP.

    fpga_hls/
        qrd_atsa_pe_top.cpp
        qrd_atsa_pe_top.h
            Top-level QRD accelerator source files.

        qrd_cordic_internal.cpp
        qrd_cordic_internal.h
            Internal CORDIC processing-element source files.

        qrd_atsa_pe_matrix_tb.cpp
            Vitis HLS testbench for the Project 5 sample matrix and
            an additional mixed-sign matrix.

        4x4 CORDIC QRD matrix testbench result.txt
            Detailed Vitis HLS testbench output.

    MATLAB verification/
        board_result.txt
            Board output used for offline MATLAB verification.

        qrd_verify.m
            MATLAB script for comparing the hardware results with
            MATLAB QR decomposition results.

        qrd_verify_results.txt
            MATLAB verification output.

    Vivado report for checklist5/
        Synthesis and implementation timing and utilization reports,
        including screenshots and text report files.

Part2/
    CORDIC implementation using Catapult C, followed by Genus synthesis
    and Innovus place-and-route.

    cycle.rpt
        Catapult scheduling and cycle report.

    rtl.rpt
        Catapult RTL report, including the timing report.

    catapult/
        Catapult C source files and the TCL script used to generate RTL.

    genus/
        Genus synthesis script, reports, and generated netlist.

    innovus/
        Innovus reports, final GDS layout, and final Verilog netlist.

The report contains the discussion of the design, test results, timing,
resource utilization, and implementation results. Figures are stored
separately in the Figure folder.