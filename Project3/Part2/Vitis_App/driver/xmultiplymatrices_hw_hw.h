// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
// BUS_A
// 0x40 ~
// 0x7f : Memory 'A' (16 * 32b)
//        Word n : bit [31:0] - A[n]
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XMULTIPLYMATRICES_HW_BUS_A_ADDR_A_BASE 0x40
#define XMULTIPLYMATRICES_HW_BUS_A_ADDR_A_HIGH 0x7f
#define XMULTIPLYMATRICES_HW_BUS_A_WIDTH_A     32
#define XMULTIPLYMATRICES_HW_BUS_A_DEPTH_A     16

// BUS_B
// 0x40 ~
// 0x7f : Memory 'B' (16 * 32b)
//        Word n : bit [31:0] - B[n]
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XMULTIPLYMATRICES_HW_BUS_B_ADDR_B_BASE 0x40
#define XMULTIPLYMATRICES_HW_BUS_B_ADDR_B_HIGH 0x7f
#define XMULTIPLYMATRICES_HW_BUS_B_WIDTH_B     32
#define XMULTIPLYMATRICES_HW_BUS_B_DEPTH_B     16

// BUS_C
// 0x40 ~
// 0x7f : Memory 'C' (16 * 32b)
//        Word n : bit [31:0] - C[n]
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XMULTIPLYMATRICES_HW_BUS_C_ADDR_C_BASE 0x40
#define XMULTIPLYMATRICES_HW_BUS_C_ADDR_C_HIGH 0x7f
#define XMULTIPLYMATRICES_HW_BUS_C_WIDTH_C     32
#define XMULTIPLYMATRICES_HW_BUS_C_DEPTH_C     16

// CONTROL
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
// 0x10 : Data signal of mode
//        bit 31~0 - mode[31:0] (Read/Write)
// 0x14 : reserved
// 0x18 : Data signal of done
//        bit 31~0 - done[31:0] (Read)
// 0x1c : Control signal of done
//        bit 0  - done_ap_vld (Read/COR)
//        others - reserved
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XMULTIPLYMATRICES_HW_CONTROL_ADDR_AP_CTRL   0x00
#define XMULTIPLYMATRICES_HW_CONTROL_ADDR_GIE       0x04
#define XMULTIPLYMATRICES_HW_CONTROL_ADDR_IER       0x08
#define XMULTIPLYMATRICES_HW_CONTROL_ADDR_ISR       0x0c
#define XMULTIPLYMATRICES_HW_CONTROL_ADDR_MODE_DATA 0x10
#define XMULTIPLYMATRICES_HW_CONTROL_BITS_MODE_DATA 32
#define XMULTIPLYMATRICES_HW_CONTROL_ADDR_DONE_DATA 0x18
#define XMULTIPLYMATRICES_HW_CONTROL_BITS_DONE_DATA 32
#define XMULTIPLYMATRICES_HW_CONTROL_ADDR_DONE_CTRL 0x1c

