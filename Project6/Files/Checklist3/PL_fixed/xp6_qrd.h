// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XP6_QRD_H
#define XP6_QRD_H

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
#include "xp6_qrd_hw.h"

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
} XP6_qrd_Config;
#endif

typedef struct {
    u64 Ctrl_BaseAddress;
    u32 IsReady;
} XP6_qrd;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XP6_qrd_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XP6_qrd_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XP6_qrd_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XP6_qrd_ReadReg(BaseAddress, RegOffset) \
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
int XP6_qrd_Initialize(XP6_qrd *InstancePtr, UINTPTR BaseAddress);
XP6_qrd_Config* XP6_qrd_LookupConfig(UINTPTR BaseAddress);
#else
int XP6_qrd_Initialize(XP6_qrd *InstancePtr, u16 DeviceId);
XP6_qrd_Config* XP6_qrd_LookupConfig(u16 DeviceId);
#endif
int XP6_qrd_CfgInitialize(XP6_qrd *InstancePtr, XP6_qrd_Config *ConfigPtr);
#else
int XP6_qrd_Initialize(XP6_qrd *InstancePtr, const char* InstanceName);
int XP6_qrd_Release(XP6_qrd *InstancePtr);
#endif

void XP6_qrd_Start(XP6_qrd *InstancePtr);
u32 XP6_qrd_IsDone(XP6_qrd *InstancePtr);
u32 XP6_qrd_IsIdle(XP6_qrd *InstancePtr);
u32 XP6_qrd_IsReady(XP6_qrd *InstancePtr);
void XP6_qrd_EnableAutoRestart(XP6_qrd *InstancePtr);
void XP6_qrd_DisableAutoRestart(XP6_qrd *InstancePtr);

void XP6_qrd_Set_A_in(XP6_qrd *InstancePtr, u64 Data);
u64 XP6_qrd_Get_A_in(XP6_qrd *InstancePtr);
void XP6_qrd_Set_QT_out(XP6_qrd *InstancePtr, u64 Data);
u64 XP6_qrd_Get_QT_out(XP6_qrd *InstancePtr);
void XP6_qrd_Set_R_out(XP6_qrd *InstancePtr, u64 Data);
u64 XP6_qrd_Get_R_out(XP6_qrd *InstancePtr);
void XP6_qrd_Set_conv_mode(XP6_qrd *InstancePtr, u32 Data);
u32 XP6_qrd_Get_conv_mode(XP6_qrd *InstancePtr);

void XP6_qrd_InterruptGlobalEnable(XP6_qrd *InstancePtr);
void XP6_qrd_InterruptGlobalDisable(XP6_qrd *InstancePtr);
void XP6_qrd_InterruptEnable(XP6_qrd *InstancePtr, u32 Mask);
void XP6_qrd_InterruptDisable(XP6_qrd *InstancePtr, u32 Mask);
void XP6_qrd_InterruptClear(XP6_qrd *InstancePtr, u32 Mask);
u32 XP6_qrd_InterruptGetEnabled(XP6_qrd *InstancePtr);
u32 XP6_qrd_InterruptGetStatus(XP6_qrd *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
