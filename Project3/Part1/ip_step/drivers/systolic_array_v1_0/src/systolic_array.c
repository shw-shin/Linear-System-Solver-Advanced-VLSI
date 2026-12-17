#include "systolic_array.h"
#ifndef __linux__
int systolic_array_CfgInitialize(systolic_array *InstancePtr, systolic_array_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->systolic_array_BaseAddress = ConfigPtr->systolic_array_BaseAddress;

    InstancePtr->IsReady = 1;
    return XST_SUCCESS;
}
#endif
void systolic_array_gateway_in_unload_write(systolic_array *InstancePtr, u32 Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 0, Data);
}
u32 systolic_array_gateway_in_unload_read(systolic_array *InstancePtr) {

    u32 Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 0);
    return Data;
}
void systolic_array_gateway_in_mode_write(systolic_array *InstancePtr, u32 Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 4, Data);
}
u32 systolic_array_gateway_in_mode_read(systolic_array *InstancePtr) {

    u32 Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 4);
    return Data;
}
void systolic_array_gateway_in_clear_write(systolic_array *InstancePtr, u32 Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 8, Data);
}
u32 systolic_array_gateway_in_clear_read(systolic_array *InstancePtr) {

    u32 Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 8);
    return Data;
}
void systolic_array_gateway_in_capture_write(systolic_array *InstancePtr, u32 Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 12, Data);
}
u32 systolic_array_gateway_in_capture_read(systolic_array *InstancePtr) {

    u32 Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 12);
    return Data;
}
void systolic_array_gateway_in_b3_write(systolic_array *InstancePtr, int Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 16, Data);
}
int systolic_array_gateway_in_b3_read(systolic_array *InstancePtr) {

    int Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 16);
    return Data;
}
void systolic_array_gateway_in_b2_write(systolic_array *InstancePtr, int Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 20, Data);
}
int systolic_array_gateway_in_b2_read(systolic_array *InstancePtr) {

    int Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 20);
    return Data;
}
void systolic_array_gateway_in_b1_write(systolic_array *InstancePtr, int Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 24, Data);
}
int systolic_array_gateway_in_b1_read(systolic_array *InstancePtr) {

    int Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 24);
    return Data;
}
void systolic_array_gateway_in_b0_write(systolic_array *InstancePtr, int Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 28, Data);
}
int systolic_array_gateway_in_b0_read(systolic_array *InstancePtr) {

    int Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 28);
    return Data;
}
void systolic_array_gateway_in_a3_write(systolic_array *InstancePtr, int Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 32, Data);
}
int systolic_array_gateway_in_a3_read(systolic_array *InstancePtr) {

    int Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 32);
    return Data;
}
void systolic_array_gateway_in_a2_write(systolic_array *InstancePtr, int Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 36, Data);
}
int systolic_array_gateway_in_a2_read(systolic_array *InstancePtr) {

    int Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 36);
    return Data;
}
void systolic_array_gateway_in_a1_write(systolic_array *InstancePtr, int Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 40, Data);
}
int systolic_array_gateway_in_a1_read(systolic_array *InstancePtr) {

    int Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 40);
    return Data;
}
void systolic_array_gateway_in_a0_write(systolic_array *InstancePtr, int Data) {

    Xil_AssertVoid(InstancePtr != NULL);

    systolic_array_WriteReg(InstancePtr->systolic_array_BaseAddress, 44, Data);
}
int systolic_array_gateway_in_a0_read(systolic_array *InstancePtr) {

    int Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 44);
    return Data;
}
int systolic_array_gateway_out_serial_c_read(systolic_array *InstancePtr) {

    int Data;
    Xil_AssertVoid(InstancePtr != NULL);

    Data = systolic_array_ReadReg(InstancePtr->systolic_array_BaseAddress, 48);
    return Data;
}
