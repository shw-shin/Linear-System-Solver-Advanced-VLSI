// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XCORDIC_FIXED_H
#define XCORDIC_FIXED_H

#ifdef __cplusplus
extern "C" {
#endif

/***************************** Include Files *********************************/
#ifndef __linux__
#include "xil_types.h"
#include "xil_assert.h"
#include "xstatus.h"
#include "xil_io.h"
#else
#include <stdint.h>
#include <assert.h>
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stddef.h>
#endif
#include "xcordic_fixed_hw.h"

/**************************** Type Definitions ******************************/
#ifdef __linux__
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#else
typedef struct {
#ifdef SDT
    char *Name;
#else
    u16 DeviceId;
#endif
    u64 Ctrl_BaseAddress;
} XCordic_fixed_Config;
#endif

typedef struct {
    u64 Ctrl_BaseAddress;
    u32 IsReady;
} XCordic_fixed;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XCordic_fixed_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XCordic_fixed_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XCordic_fixed_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XCordic_fixed_ReadReg(BaseAddress, RegOffset) \
    *(volatile u32*)((BaseAddress) + (RegOffset))

#define Xil_AssertVoid(expr)    assert(expr)
#define Xil_AssertNonvoid(expr) assert(expr)

#define XST_SUCCESS             0
#define XST_DEVICE_NOT_FOUND    2
#define XST_OPEN_DEVICE_FAILED  3
#define XIL_COMPONENT_IS_READY  1
#endif

/************************** Function Prototypes *****************************/
#ifndef __linux__
#ifdef SDT
int XCordic_fixed_Initialize(XCordic_fixed *InstancePtr, UINTPTR BaseAddress);
XCordic_fixed_Config* XCordic_fixed_LookupConfig(UINTPTR BaseAddress);
#else
int XCordic_fixed_Initialize(XCordic_fixed *InstancePtr, u16 DeviceId);
XCordic_fixed_Config* XCordic_fixed_LookupConfig(u16 DeviceId);
#endif
int XCordic_fixed_CfgInitialize(XCordic_fixed *InstancePtr, XCordic_fixed_Config *ConfigPtr);
#else
int XCordic_fixed_Initialize(XCordic_fixed *InstancePtr, const char* InstanceName);
int XCordic_fixed_Release(XCordic_fixed *InstancePtr);
#endif

void XCordic_fixed_Start(XCordic_fixed *InstancePtr);
u32 XCordic_fixed_IsDone(XCordic_fixed *InstancePtr);
u32 XCordic_fixed_IsIdle(XCordic_fixed *InstancePtr);
u32 XCordic_fixed_IsReady(XCordic_fixed *InstancePtr);
void XCordic_fixed_EnableAutoRestart(XCordic_fixed *InstancePtr);
void XCordic_fixed_DisableAutoRestart(XCordic_fixed *InstancePtr);

void XCordic_fixed_Set_x_in(XCordic_fixed *InstancePtr, u32 Data);
u32 XCordic_fixed_Get_x_in(XCordic_fixed *InstancePtr);
void XCordic_fixed_Set_y_in(XCordic_fixed *InstancePtr, u32 Data);
u32 XCordic_fixed_Get_y_in(XCordic_fixed *InstancePtr);
void XCordic_fixed_Set_theta_in(XCordic_fixed *InstancePtr, u32 Data);
u32 XCordic_fixed_Get_theta_in(XCordic_fixed *InstancePtr);
void XCordic_fixed_Set_rotate_mode(XCordic_fixed *InstancePtr, u32 Data);
u32 XCordic_fixed_Get_rotate_mode(XCordic_fixed *InstancePtr);
u32 XCordic_fixed_Get_x_out(XCordic_fixed *InstancePtr);
u32 XCordic_fixed_Get_x_out_vld(XCordic_fixed *InstancePtr);
u32 XCordic_fixed_Get_y_out(XCordic_fixed *InstancePtr);
u32 XCordic_fixed_Get_y_out_vld(XCordic_fixed *InstancePtr);
u32 XCordic_fixed_Get_z_out(XCordic_fixed *InstancePtr);
u32 XCordic_fixed_Get_z_out_vld(XCordic_fixed *InstancePtr);

void XCordic_fixed_InterruptGlobalEnable(XCordic_fixed *InstancePtr);
void XCordic_fixed_InterruptGlobalDisable(XCordic_fixed *InstancePtr);
void XCordic_fixed_InterruptEnable(XCordic_fixed *InstancePtr, u32 Mask);
void XCordic_fixed_InterruptDisable(XCordic_fixed *InstancePtr, u32 Mask);
void XCordic_fixed_InterruptClear(XCordic_fixed *InstancePtr, u32 Mask);
u32 XCordic_fixed_InterruptGetEnabled(XCordic_fixed *InstancePtr);
u32 XCordic_fixed_InterruptGetStatus(XCordic_fixed *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
