// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef __linux__

#include "xstatus.h"
#ifdef SDT
#include "xparameters.h"
#endif
#include "xcordic_fixed.h"

extern XCordic_fixed_Config XCordic_fixed_ConfigTable[];

#ifdef SDT
XCordic_fixed_Config *XCordic_fixed_LookupConfig(UINTPTR BaseAddress) {
	XCordic_fixed_Config *ConfigPtr = NULL;

	int Index;

	for (Index = (u32)0x0; XCordic_fixed_ConfigTable[Index].Name != NULL; Index++) {
		if (!BaseAddress || XCordic_fixed_ConfigTable[Index].Ctrl_BaseAddress == BaseAddress) {
			ConfigPtr = &XCordic_fixed_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XCordic_fixed_Initialize(XCordic_fixed *InstancePtr, UINTPTR BaseAddress) {
	XCordic_fixed_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XCordic_fixed_LookupConfig(BaseAddress);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XCordic_fixed_CfgInitialize(InstancePtr, ConfigPtr);
}
#else
XCordic_fixed_Config *XCordic_fixed_LookupConfig(u16 DeviceId) {
	XCordic_fixed_Config *ConfigPtr = NULL;

	int Index;

	for (Index = 0; Index < XPAR_XCORDIC_FIXED_NUM_INSTANCES; Index++) {
		if (XCordic_fixed_ConfigTable[Index].DeviceId == DeviceId) {
			ConfigPtr = &XCordic_fixed_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XCordic_fixed_Initialize(XCordic_fixed *InstancePtr, u16 DeviceId) {
	XCordic_fixed_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XCordic_fixed_LookupConfig(DeviceId);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XCordic_fixed_CfgInitialize(InstancePtr, ConfigPtr);
}
#endif

#endif

