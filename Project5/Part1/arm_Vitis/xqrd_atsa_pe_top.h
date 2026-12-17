// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XQRD_ATSA_PE_TOP_H
#define XQRD_ATSA_PE_TOP_H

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
#include "xqrd_atsa_pe_top_hw.h"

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
} XQrd_atsa_pe_top_Config;
#endif

typedef struct {
    u64 Ctrl_BaseAddress;
    u32 IsReady;
} XQrd_atsa_pe_top;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XQrd_atsa_pe_top_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XQrd_atsa_pe_top_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XQrd_atsa_pe_top_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XQrd_atsa_pe_top_ReadReg(BaseAddress, RegOffset) \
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
int XQrd_atsa_pe_top_Initialize(XQrd_atsa_pe_top *InstancePtr, UINTPTR BaseAddress);
XQrd_atsa_pe_top_Config* XQrd_atsa_pe_top_LookupConfig(UINTPTR BaseAddress);
#else
int XQrd_atsa_pe_top_Initialize(XQrd_atsa_pe_top *InstancePtr, u16 DeviceId);
XQrd_atsa_pe_top_Config* XQrd_atsa_pe_top_LookupConfig(u16 DeviceId);
#endif
int XQrd_atsa_pe_top_CfgInitialize(XQrd_atsa_pe_top *InstancePtr, XQrd_atsa_pe_top_Config *ConfigPtr);
#else
int XQrd_atsa_pe_top_Initialize(XQrd_atsa_pe_top *InstancePtr, const char* InstanceName);
int XQrd_atsa_pe_top_Release(XQrd_atsa_pe_top *InstancePtr);
#endif

void XQrd_atsa_pe_top_Start(XQrd_atsa_pe_top *InstancePtr);
u32 XQrd_atsa_pe_top_IsDone(XQrd_atsa_pe_top *InstancePtr);
u32 XQrd_atsa_pe_top_IsIdle(XQrd_atsa_pe_top *InstancePtr);
u32 XQrd_atsa_pe_top_IsReady(XQrd_atsa_pe_top *InstancePtr);
void XQrd_atsa_pe_top_EnableAutoRestart(XQrd_atsa_pe_top *InstancePtr);
void XQrd_atsa_pe_top_DisableAutoRestart(XQrd_atsa_pe_top *InstancePtr);

void XQrd_atsa_pe_top_Set_A_in(XQrd_atsa_pe_top *InstancePtr, u64 Data);
u64 XQrd_atsa_pe_top_Get_A_in(XQrd_atsa_pe_top *InstancePtr);
void XQrd_atsa_pe_top_Set_Q_out(XQrd_atsa_pe_top *InstancePtr, u64 Data);
u64 XQrd_atsa_pe_top_Get_Q_out(XQrd_atsa_pe_top *InstancePtr);
void XQrd_atsa_pe_top_Set_R_out(XQrd_atsa_pe_top *InstancePtr, u64 Data);
u64 XQrd_atsa_pe_top_Get_R_out(XQrd_atsa_pe_top *InstancePtr);

void XQrd_atsa_pe_top_InterruptGlobalEnable(XQrd_atsa_pe_top *InstancePtr);
void XQrd_atsa_pe_top_InterruptGlobalDisable(XQrd_atsa_pe_top *InstancePtr);
void XQrd_atsa_pe_top_InterruptEnable(XQrd_atsa_pe_top *InstancePtr, u32 Mask);
void XQrd_atsa_pe_top_InterruptDisable(XQrd_atsa_pe_top *InstancePtr, u32 Mask);
void XQrd_atsa_pe_top_InterruptClear(XQrd_atsa_pe_top *InstancePtr, u32 Mask);
u32 XQrd_atsa_pe_top_InterruptGetEnabled(XQrd_atsa_pe_top *InstancePtr);
u32 XQrd_atsa_pe_top_InterruptGetStatus(XQrd_atsa_pe_top *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
