// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XP6_MATVEC_H
#define XP6_MATVEC_H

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
#include "xp6_matvec_hw.h"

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
} XP6_matvec_Config;
#endif

typedef struct {
    u64 Ctrl_BaseAddress;
    u32 IsReady;
} XP6_matvec;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XP6_matvec_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XP6_matvec_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XP6_matvec_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XP6_matvec_ReadReg(BaseAddress, RegOffset) \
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
int XP6_matvec_Initialize(XP6_matvec *InstancePtr, UINTPTR BaseAddress);
XP6_matvec_Config* XP6_matvec_LookupConfig(UINTPTR BaseAddress);
#else
int XP6_matvec_Initialize(XP6_matvec *InstancePtr, u16 DeviceId);
XP6_matvec_Config* XP6_matvec_LookupConfig(u16 DeviceId);
#endif
int XP6_matvec_CfgInitialize(XP6_matvec *InstancePtr, XP6_matvec_Config *ConfigPtr);
#else
int XP6_matvec_Initialize(XP6_matvec *InstancePtr, const char* InstanceName);
int XP6_matvec_Release(XP6_matvec *InstancePtr);
#endif

void XP6_matvec_Start(XP6_matvec *InstancePtr);
u32 XP6_matvec_IsDone(XP6_matvec *InstancePtr);
u32 XP6_matvec_IsIdle(XP6_matvec *InstancePtr);
u32 XP6_matvec_IsReady(XP6_matvec *InstancePtr);
void XP6_matvec_EnableAutoRestart(XP6_matvec *InstancePtr);
void XP6_matvec_DisableAutoRestart(XP6_matvec *InstancePtr);

void XP6_matvec_Set_M_in(XP6_matvec *InstancePtr, u64 Data);
u64 XP6_matvec_Get_M_in(XP6_matvec *InstancePtr);
void XP6_matvec_Set_v_in(XP6_matvec *InstancePtr, u64 Data);
u64 XP6_matvec_Get_v_in(XP6_matvec *InstancePtr);
void XP6_matvec_Set_y_out(XP6_matvec *InstancePtr, u64 Data);
u64 XP6_matvec_Get_y_out(XP6_matvec *InstancePtr);
void XP6_matvec_Set_conv_mode(XP6_matvec *InstancePtr, u32 Data);
u32 XP6_matvec_Get_conv_mode(XP6_matvec *InstancePtr);

void XP6_matvec_InterruptGlobalEnable(XP6_matvec *InstancePtr);
void XP6_matvec_InterruptGlobalDisable(XP6_matvec *InstancePtr);
void XP6_matvec_InterruptEnable(XP6_matvec *InstancePtr, u32 Mask);
void XP6_matvec_InterruptDisable(XP6_matvec *InstancePtr, u32 Mask);
void XP6_matvec_InterruptClear(XP6_matvec *InstancePtr, u32 Mask);
u32 XP6_matvec_InterruptGetEnabled(XP6_matvec *InstancePtr);
u32 XP6_matvec_InterruptGetStatus(XP6_matvec *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
