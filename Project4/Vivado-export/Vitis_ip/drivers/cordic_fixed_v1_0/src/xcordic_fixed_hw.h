// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
// CTRL
// 0x00 : Control signals
//        bit 0  - ap_start (Read/Write/COH)
//        bit 1  - ap_done (Read/COR)
//        bit 2  - ap_idle (Read)
//        bit 3  - ap_ready (Read/COR)
//        bit 7  - auto_restart (Read/Write)
//        bit 9  - interrupt (Read)
//        others - reserved
// 0x04 : Global Interrupt Enable Register
//        bit 0  - Global Interrupt Enable (Read/Write)
//        others - reserved
// 0x08 : IP Interrupt Enable Register (Read/Write)
//        bit 0 - enable ap_done interrupt (Read/Write)
//        bit 1 - enable ap_ready interrupt (Read/Write)
//        others - reserved
// 0x0c : IP Interrupt Status Register (Read/TOW)
//        bit 0 - ap_done (Read/TOW)
//        bit 1 - ap_ready (Read/TOW)
//        others - reserved
// 0x10 : Data signal of x_in
//        bit 15~0 - x_in[15:0] (Read/Write)
//        others   - reserved
// 0x14 : reserved
// 0x18 : Data signal of y_in
//        bit 15~0 - y_in[15:0] (Read/Write)
//        others   - reserved
// 0x1c : reserved
// 0x20 : Data signal of theta_in
//        bit 15~0 - theta_in[15:0] (Read/Write)
//        others   - reserved
// 0x24 : reserved
// 0x28 : Data signal of rotate_mode
//        bit 0  - rotate_mode[0] (Read/Write)
//        others - reserved
// 0x2c : reserved
// 0x30 : Data signal of x_out
//        bit 15~0 - x_out[15:0] (Read)
//        others   - reserved
// 0x34 : Control signal of x_out
//        bit 0  - x_out_ap_vld (Read/COR)
//        others - reserved
// 0x40 : Data signal of y_out
//        bit 15~0 - y_out[15:0] (Read)
//        others   - reserved
// 0x44 : Control signal of y_out
//        bit 0  - y_out_ap_vld (Read/COR)
//        others - reserved
// 0x50 : Data signal of z_out
//        bit 15~0 - z_out[15:0] (Read)
//        others   - reserved
// 0x54 : Control signal of z_out
//        bit 0  - z_out_ap_vld (Read/COR)
//        others - reserved
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XCORDIC_FIXED_CTRL_ADDR_AP_CTRL          0x00
#define XCORDIC_FIXED_CTRL_ADDR_GIE              0x04
#define XCORDIC_FIXED_CTRL_ADDR_IER              0x08
#define XCORDIC_FIXED_CTRL_ADDR_ISR              0x0c
#define XCORDIC_FIXED_CTRL_ADDR_X_IN_DATA        0x10
#define XCORDIC_FIXED_CTRL_BITS_X_IN_DATA        16
#define XCORDIC_FIXED_CTRL_ADDR_Y_IN_DATA        0x18
#define XCORDIC_FIXED_CTRL_BITS_Y_IN_DATA        16
#define XCORDIC_FIXED_CTRL_ADDR_THETA_IN_DATA    0x20
#define XCORDIC_FIXED_CTRL_BITS_THETA_IN_DATA    16
#define XCORDIC_FIXED_CTRL_ADDR_ROTATE_MODE_DATA 0x28
#define XCORDIC_FIXED_CTRL_BITS_ROTATE_MODE_DATA 1
#define XCORDIC_FIXED_CTRL_ADDR_X_OUT_DATA       0x30
#define XCORDIC_FIXED_CTRL_BITS_X_OUT_DATA       16
#define XCORDIC_FIXED_CTRL_ADDR_X_OUT_CTRL       0x34
#define XCORDIC_FIXED_CTRL_ADDR_Y_OUT_DATA       0x40
#define XCORDIC_FIXED_CTRL_BITS_Y_OUT_DATA       16
#define XCORDIC_FIXED_CTRL_ADDR_Y_OUT_CTRL       0x44
#define XCORDIC_FIXED_CTRL_ADDR_Z_OUT_DATA       0x50
#define XCORDIC_FIXED_CTRL_BITS_Z_OUT_DATA       16
#define XCORDIC_FIXED_CTRL_ADDR_Z_OUT_CTRL       0x54

