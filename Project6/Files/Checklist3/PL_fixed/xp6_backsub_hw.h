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
// 0x10 : Data signal of ap_return
//        bit 31~0 - ap_return[31:0] (Read)
// 0x18 : Data signal of R_in
//        bit 31~0 - R_in[31:0] (Read/Write)
// 0x1c : Data signal of R_in
//        bit 31~0 - R_in[63:32] (Read/Write)
// 0x20 : reserved
// 0x24 : Data signal of y_in
//        bit 31~0 - y_in[31:0] (Read/Write)
// 0x28 : Data signal of y_in
//        bit 31~0 - y_in[63:32] (Read/Write)
// 0x2c : reserved
// 0x30 : Data signal of x_out
//        bit 31~0 - x_out[31:0] (Read/Write)
// 0x34 : Data signal of x_out
//        bit 31~0 - x_out[63:32] (Read/Write)
// 0x38 : reserved
// 0x3c : Data signal of conv_mode
//        bit 31~0 - conv_mode[31:0] (Read/Write)
// 0x40 : reserved
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XP6_BACKSUB_CTRL_ADDR_AP_CTRL        0x00
#define XP6_BACKSUB_CTRL_ADDR_GIE            0x04
#define XP6_BACKSUB_CTRL_ADDR_IER            0x08
#define XP6_BACKSUB_CTRL_ADDR_ISR            0x0c
#define XP6_BACKSUB_CTRL_ADDR_AP_RETURN      0x10
#define XP6_BACKSUB_CTRL_BITS_AP_RETURN      32
#define XP6_BACKSUB_CTRL_ADDR_R_IN_DATA      0x18
#define XP6_BACKSUB_CTRL_BITS_R_IN_DATA      64
#define XP6_BACKSUB_CTRL_ADDR_Y_IN_DATA      0x24
#define XP6_BACKSUB_CTRL_BITS_Y_IN_DATA      64
#define XP6_BACKSUB_CTRL_ADDR_X_OUT_DATA     0x30
#define XP6_BACKSUB_CTRL_BITS_X_OUT_DATA     64
#define XP6_BACKSUB_CTRL_ADDR_CONV_MODE_DATA 0x3c
#define XP6_BACKSUB_CTRL_BITS_CONV_MODE_DATA 32

