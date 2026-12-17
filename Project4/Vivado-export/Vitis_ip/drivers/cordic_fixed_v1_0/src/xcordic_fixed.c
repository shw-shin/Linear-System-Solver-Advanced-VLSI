// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
/***************************** Include Files *********************************/
#include "xcordic_fixed.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XCordic_fixed_CfgInitialize(XCordic_fixed *InstancePtr, XCordic_fixed_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Ctrl_BaseAddress = ConfigPtr->Ctrl_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XCordic_fixed_Start(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_AP_CTRL) & 0x80;
    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XCordic_fixed_IsDone(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XCordic_fixed_IsIdle(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XCordic_fixed_IsReady(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XCordic_fixed_EnableAutoRestart(XCordic_fixed *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_AP_CTRL, 0x80);
}

void XCordic_fixed_DisableAutoRestart(XCordic_fixed *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_AP_CTRL, 0);
}

void XCordic_fixed_Set_x_in(XCordic_fixed *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_X_IN_DATA, Data);
}

u32 XCordic_fixed_Get_x_in(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_X_IN_DATA);
    return Data;
}

void XCordic_fixed_Set_y_in(XCordic_fixed *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_Y_IN_DATA, Data);
}

u32 XCordic_fixed_Get_y_in(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_Y_IN_DATA);
    return Data;
}

void XCordic_fixed_Set_theta_in(XCordic_fixed *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_THETA_IN_DATA, Data);
}

u32 XCordic_fixed_Get_theta_in(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_THETA_IN_DATA);
    return Data;
}

void XCordic_fixed_Set_rotate_mode(XCordic_fixed *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_ROTATE_MODE_DATA, Data);
}

u32 XCordic_fixed_Get_rotate_mode(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_ROTATE_MODE_DATA);
    return Data;
}

u32 XCordic_fixed_Get_x_out(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_X_OUT_DATA);
    return Data;
}

u32 XCordic_fixed_Get_x_out_vld(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_X_OUT_CTRL);
    return Data & 0x1;
}

u32 XCordic_fixed_Get_y_out(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_Y_OUT_DATA);
    return Data;
}

u32 XCordic_fixed_Get_y_out_vld(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_Y_OUT_CTRL);
    return Data & 0x1;
}

u32 XCordic_fixed_Get_z_out(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_Z_OUT_DATA);
    return Data;
}

u32 XCordic_fixed_Get_z_out_vld(XCordic_fixed *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_Z_OUT_CTRL);
    return Data & 0x1;
}

void XCordic_fixed_InterruptGlobalEnable(XCordic_fixed *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_GIE, 1);
}

void XCordic_fixed_InterruptGlobalDisable(XCordic_fixed *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_GIE, 0);
}

void XCordic_fixed_InterruptEnable(XCordic_fixed *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_IER);
    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_IER, Register | Mask);
}

void XCordic_fixed_InterruptDisable(XCordic_fixed *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_IER);
    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_IER, Register & (~Mask));
}

void XCordic_fixed_InterruptClear(XCordic_fixed *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCordic_fixed_WriteReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_ISR, Mask);
}

u32 XCordic_fixed_InterruptGetEnabled(XCordic_fixed *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_IER);
}

u32 XCordic_fixed_InterruptGetStatus(XCordic_fixed *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCordic_fixed_ReadReg(InstancePtr->Ctrl_BaseAddress, XCORDIC_FIXED_CTRL_ADDR_ISR);
}

