// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XMULTIPLYMATRICES_HW_H
#define XMULTIPLYMATRICES_HW_H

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
#include "xmultiplymatrices_hw_hw.h"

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
    u64 Bus_a_BaseAddress;
    u64 Bus_b_BaseAddress;
    u64 Bus_c_BaseAddress;
    u64 Control_BaseAddress;
} XMultiplymatrices_hw_Config;
#endif

typedef struct {
    u64 Bus_a_BaseAddress;
    u64 Bus_b_BaseAddress;
    u64 Bus_c_BaseAddress;
    u64 Control_BaseAddress;
    u32 IsReady;
} XMultiplymatrices_hw;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XMultiplymatrices_hw_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XMultiplymatrices_hw_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XMultiplymatrices_hw_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XMultiplymatrices_hw_ReadReg(BaseAddress, RegOffset) \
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
int XMultiplymatrices_hw_Initialize(XMultiplymatrices_hw *InstancePtr, UINTPTR BaseAddress);
XMultiplymatrices_hw_Config* XMultiplymatrices_hw_LookupConfig(UINTPTR BaseAddress);
#else
int XMultiplymatrices_hw_Initialize(XMultiplymatrices_hw *InstancePtr, u16 DeviceId);
XMultiplymatrices_hw_Config* XMultiplymatrices_hw_LookupConfig(u16 DeviceId);
#endif
int XMultiplymatrices_hw_CfgInitialize(XMultiplymatrices_hw *InstancePtr, XMultiplymatrices_hw_Config *ConfigPtr);
#else
int XMultiplymatrices_hw_Initialize(XMultiplymatrices_hw *InstancePtr, const char* InstanceName);
int XMultiplymatrices_hw_Release(XMultiplymatrices_hw *InstancePtr);
#endif

void XMultiplymatrices_hw_Start(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_IsDone(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_IsIdle(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_IsReady(XMultiplymatrices_hw *InstancePtr);
void XMultiplymatrices_hw_EnableAutoRestart(XMultiplymatrices_hw *InstancePtr);
void XMultiplymatrices_hw_DisableAutoRestart(XMultiplymatrices_hw *InstancePtr);

void XMultiplymatrices_hw_Set_mode(XMultiplymatrices_hw *InstancePtr, u32 Data);
u32 XMultiplymatrices_hw_Get_mode(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_done(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_done_vld(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_A_BaseAddress(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_A_HighAddress(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_A_TotalBytes(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_A_BitWidth(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_A_Depth(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Write_A_Words(XMultiplymatrices_hw *InstancePtr, int offset, word_type *data, int length);
u32 XMultiplymatrices_hw_Read_A_Words(XMultiplymatrices_hw *InstancePtr, int offset, word_type *data, int length);
u32 XMultiplymatrices_hw_Write_A_Bytes(XMultiplymatrices_hw *InstancePtr, int offset, char *data, int length);
u32 XMultiplymatrices_hw_Read_A_Bytes(XMultiplymatrices_hw *InstancePtr, int offset, char *data, int length);
u32 XMultiplymatrices_hw_Get_B_BaseAddress(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_B_HighAddress(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_B_TotalBytes(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_B_BitWidth(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_B_Depth(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Write_B_Words(XMultiplymatrices_hw *InstancePtr, int offset, word_type *data, int length);
u32 XMultiplymatrices_hw_Read_B_Words(XMultiplymatrices_hw *InstancePtr, int offset, word_type *data, int length);
u32 XMultiplymatrices_hw_Write_B_Bytes(XMultiplymatrices_hw *InstancePtr, int offset, char *data, int length);
u32 XMultiplymatrices_hw_Read_B_Bytes(XMultiplymatrices_hw *InstancePtr, int offset, char *data, int length);
u32 XMultiplymatrices_hw_Get_C_BaseAddress(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_C_HighAddress(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_C_TotalBytes(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_C_BitWidth(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Get_C_Depth(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_Write_C_Words(XMultiplymatrices_hw *InstancePtr, int offset, word_type *data, int length);
u32 XMultiplymatrices_hw_Read_C_Words(XMultiplymatrices_hw *InstancePtr, int offset, word_type *data, int length);
u32 XMultiplymatrices_hw_Write_C_Bytes(XMultiplymatrices_hw *InstancePtr, int offset, char *data, int length);
u32 XMultiplymatrices_hw_Read_C_Bytes(XMultiplymatrices_hw *InstancePtr, int offset, char *data, int length);

void XMultiplymatrices_hw_InterruptGlobalEnable(XMultiplymatrices_hw *InstancePtr);
void XMultiplymatrices_hw_InterruptGlobalDisable(XMultiplymatrices_hw *InstancePtr);
void XMultiplymatrices_hw_InterruptEnable(XMultiplymatrices_hw *InstancePtr, u32 Mask);
void XMultiplymatrices_hw_InterruptDisable(XMultiplymatrices_hw *InstancePtr, u32 Mask);
void XMultiplymatrices_hw_InterruptClear(XMultiplymatrices_hw *InstancePtr, u32 Mask);
u32 XMultiplymatrices_hw_InterruptGetEnabled(XMultiplymatrices_hw *InstancePtr);
u32 XMultiplymatrices_hw_InterruptGetStatus(XMultiplymatrices_hw *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
