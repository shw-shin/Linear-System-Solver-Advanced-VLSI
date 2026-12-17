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
// 0x10 : Data signal of M_in
//        bit 31~0 - M_in[31:0] (Read/Write)
// 0x14 : Data signal of M_in
//        bit 31~0 - M_in[63:32] (Read/Write)
// 0x18 : reserved
// 0x1c : Data signal of v_in
//        bit 31~0 - v_in[31:0] (Read/Write)
// 0x20 : Data signal of v_in
//        bit 31~0 - v_in[63:32] (Read/Write)
// 0x24 : reserved
// 0x28 : Data signal of y_out
//        bit 31~0 - y_out[31:0] (Read/Write)
// 0x2c : Data signal of y_out
//        bit 31~0 - y_out[63:32] (Read/Write)
// 0x30 : reserved
// 0x34 : Data signal of conv_mode
//        bit 31~0 - conv_mode[31:0] (Read/Write)
// 0x38 : reserved
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XP6_MATVEC_CTRL_ADDR_AP_CTRL        0x00
#define XP6_MATVEC_CTRL_ADDR_GIE            0x04
#define XP6_MATVEC_CTRL_ADDR_IER            0x08
#define XP6_MATVEC_CTRL_ADDR_ISR            0x0c
#define XP6_MATVEC_CTRL_ADDR_M_IN_DATA      0x10
#define XP6_MATVEC_CTRL_BITS_M_IN_DATA      64
#define XP6_MATVEC_CTRL_ADDR_V_IN_DATA      0x1c
#define XP6_MATVEC_CTRL_BITS_V_IN_DATA      64
#define XP6_MATVEC_CTRL_ADDR_Y_OUT_DATA     0x28
#define XP6_MATVEC_CTRL_BITS_Y_OUT_DATA     64
#define XP6_MATVEC_CTRL_ADDR_CONV_MODE_DATA 0x34
#define XP6_MATVEC_CTRL_BITS_CONV_MODE_DATA 32

