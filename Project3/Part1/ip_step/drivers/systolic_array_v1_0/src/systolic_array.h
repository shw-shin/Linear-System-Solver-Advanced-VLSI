#ifndef SYSTOLIC_ARRAY__H
#define SYSTOLIC_ARRAY__H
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
#include "systolic_array_hw.h"
/**************************** Type Definitions ******************************/
#ifdef __linux__
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
#else
typedef struct {
    u16 DeviceId;
    u32 systolic_array_BaseAddress;
} systolic_array_Config;
#endif
/**
* The systolic_array driver instance data. The user is required to
* allocate a variable of this type for every systolic_array device in the system.
* A pointer to a variable of this type is then passed to the driver
* API functions.
*/
typedef struct {
    u32 systolic_array_BaseAddress;
    u32 IsReady;
} systolic_array;
/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define systolic_array_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define systolic_array_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define systolic_array_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define systolic_array_ReadReg(BaseAddress, RegOffset) \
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
int systolic_array_Initialize(systolic_array *InstancePtr, u16 DeviceId);
systolic_array_Config* systolic_array_LookupConfig(u16 DeviceId);
int systolic_array_CfgInitialize(systolic_array *InstancePtr, systolic_array_Config *ConfigPtr);
#else
int systolic_array_Initialize(systolic_array *InstancePtr, const char* InstanceName);
int systolic_array_Release(systolic_array *InstancePtr);
#endif
/**
* Write to gateway_in_unload gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_unload instance to operate on.
* @param	Data is value to be written to gateway gateway_in_unload.
*
* @return	None.
*
* @note    In_unload.
*
*/
void systolic_array_gateway_in_unload_write(systolic_array *InstancePtr, u32 Data);
/**
* Read from gateway_in_unload gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_unload instance to operate on.
*
* @return	u32
*
* @note    In_unload.
*
*/
u32 systolic_array_gateway_in_unload_read(systolic_array *InstancePtr);
/**
* Write to gateway_in_mode gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_mode instance to operate on.
* @param	Data is value to be written to gateway gateway_in_mode.
*
* @return	None.
*
* @note    In_mode.
*
*/
void systolic_array_gateway_in_mode_write(systolic_array *InstancePtr, u32 Data);
/**
* Read from gateway_in_mode gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_mode instance to operate on.
*
* @return	u32
*
* @note    In_mode.
*
*/
u32 systolic_array_gateway_in_mode_read(systolic_array *InstancePtr);
/**
* Write to gateway_in_clear gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_clear instance to operate on.
* @param	Data is value to be written to gateway gateway_in_clear.
*
* @return	None.
*
* @note    In_clear.
*
*/
void systolic_array_gateway_in_clear_write(systolic_array *InstancePtr, u32 Data);
/**
* Read from gateway_in_clear gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_clear instance to operate on.
*
* @return	u32
*
* @note    In_clear.
*
*/
u32 systolic_array_gateway_in_clear_read(systolic_array *InstancePtr);
/**
* Write to gateway_in_capture gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_capture instance to operate on.
* @param	Data is value to be written to gateway gateway_in_capture.
*
* @return	None.
*
* @note    In_capture.
*
*/
void systolic_array_gateway_in_capture_write(systolic_array *InstancePtr, u32 Data);
/**
* Read from gateway_in_capture gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_capture instance to operate on.
*
* @return	u32
*
* @note    In_capture.
*
*/
u32 systolic_array_gateway_in_capture_read(systolic_array *InstancePtr);
/**
* Write to gateway_in_b3 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_b3 instance to operate on.
* @param	Data is value to be written to gateway gateway_in_b3.
*
* @return	None.
*
* @note    In_b3.
*
*/
void systolic_array_gateway_in_b3_write(systolic_array *InstancePtr, int Data);
/**
* Read from gateway_in_b3 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_b3 instance to operate on.
*
* @return	int
*
* @note    In_b3.
*
*/
int systolic_array_gateway_in_b3_read(systolic_array *InstancePtr);
/**
* Write to gateway_in_b2 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_b2 instance to operate on.
* @param	Data is value to be written to gateway gateway_in_b2.
*
* @return	None.
*
* @note    In_b2.
*
*/
void systolic_array_gateway_in_b2_write(systolic_array *InstancePtr, int Data);
/**
* Read from gateway_in_b2 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_b2 instance to operate on.
*
* @return	int
*
* @note    In_b2.
*
*/
int systolic_array_gateway_in_b2_read(systolic_array *InstancePtr);
/**
* Write to gateway_in_b1 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_b1 instance to operate on.
* @param	Data is value to be written to gateway gateway_in_b1.
*
* @return	None.
*
* @note    In_b1.
*
*/
void systolic_array_gateway_in_b1_write(systolic_array *InstancePtr, int Data);
/**
* Read from gateway_in_b1 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_b1 instance to operate on.
*
* @return	int
*
* @note    In_b1.
*
*/
int systolic_array_gateway_in_b1_read(systolic_array *InstancePtr);
/**
* Write to gateway_in_b0 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_b0 instance to operate on.
* @param	Data is value to be written to gateway gateway_in_b0.
*
* @return	None.
*
* @note    In_b0.
*
*/
void systolic_array_gateway_in_b0_write(systolic_array *InstancePtr, int Data);
/**
* Read from gateway_in_b0 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_b0 instance to operate on.
*
* @return	int
*
* @note    In_b0.
*
*/
int systolic_array_gateway_in_b0_read(systolic_array *InstancePtr);
/**
* Write to gateway_in_a3 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_a3 instance to operate on.
* @param	Data is value to be written to gateway gateway_in_a3.
*
* @return	None.
*
* @note    In_a3.
*
*/
void systolic_array_gateway_in_a3_write(systolic_array *InstancePtr, int Data);
/**
* Read from gateway_in_a3 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_a3 instance to operate on.
*
* @return	int
*
* @note    In_a3.
*
*/
int systolic_array_gateway_in_a3_read(systolic_array *InstancePtr);
/**
* Write to gateway_in_a2 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_a2 instance to operate on.
* @param	Data is value to be written to gateway gateway_in_a2.
*
* @return	None.
*
* @note    In_a2.
*
*/
void systolic_array_gateway_in_a2_write(systolic_array *InstancePtr, int Data);
/**
* Read from gateway_in_a2 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_a2 instance to operate on.
*
* @return	int
*
* @note    In_a2.
*
*/
int systolic_array_gateway_in_a2_read(systolic_array *InstancePtr);
/**
* Write to gateway_in_a1 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_a1 instance to operate on.
* @param	Data is value to be written to gateway gateway_in_a1.
*
* @return	None.
*
* @note    In_a1.
*
*/
void systolic_array_gateway_in_a1_write(systolic_array *InstancePtr, int Data);
/**
* Read from gateway_in_a1 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_a1 instance to operate on.
*
* @return	int
*
* @note    In_a1.
*
*/
int systolic_array_gateway_in_a1_read(systolic_array *InstancePtr);
/**
* Write to gateway_in_a0 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_a0 instance to operate on.
* @param	Data is value to be written to gateway gateway_in_a0.
*
* @return	None.
*
* @note    In_a0.
*
*/
void systolic_array_gateway_in_a0_write(systolic_array *InstancePtr, int Data);
/**
* Read from gateway_in_a0 gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_in_a0 instance to operate on.
*
* @return	int
*
* @note    In_a0.
*
*/
int systolic_array_gateway_in_a0_read(systolic_array *InstancePtr);
/**
* Read from gateway_out_serial_c gateway of systolic_array. Assignments are LSB-justified.
*
* @param	InstancePtr is the gateway_out_serial_c instance to operate on.
*
* @return	int
*
* @note    Output_serial_c.
*
*/
int systolic_array_gateway_out_serial_c_read(systolic_array *InstancePtr);
#ifdef __cplusplus
}
#endif
#endif
