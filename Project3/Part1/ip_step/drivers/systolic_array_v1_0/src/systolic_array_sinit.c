/**
* @file systolic_array_sinit.c
*
* The implementation of the systolic_array driver's static initialzation
* functionality.
*
* @note
*
* None
*
*/
#ifndef __linux__
#include "xstatus.h"
#include "xparameters.h"
#include "systolic_array.h"
extern systolic_array_Config systolic_array_ConfigTable[];
/**
* Lookup the device configuration based on the unique device ID.  The table
* ConfigTable contains the configuration info for each device in the system.
*
* @param DeviceId is the device identifier to lookup.
*
* @return
*     - A pointer of data type systolic_array_Config which
*    points to the device configuration if DeviceID is found.
*    - NULL if DeviceID is not found.
*
* @note    None.
*
*/
systolic_array_Config *systolic_array_LookupConfig(u16 DeviceId) {
    systolic_array_Config *ConfigPtr = NULL;
    int Index;
    for (Index = 0; Index < XPAR_SYSTOLIC_ARRAY_NUM_INSTANCES; Index++) {
        if (systolic_array_ConfigTable[Index].DeviceId == DeviceId) {
            ConfigPtr = &systolic_array_ConfigTable[Index];
            break;
        }
    }
    return ConfigPtr;
}
int systolic_array_Initialize(systolic_array *InstancePtr, u16 DeviceId) {
    systolic_array_Config *ConfigPtr;
    Xil_AssertNonvoid(InstancePtr != NULL);
    ConfigPtr = systolic_array_LookupConfig(DeviceId);
    if (ConfigPtr == NULL) {
        InstancePtr->IsReady = 0;
        return (XST_DEVICE_NOT_FOUND);
    }
    return systolic_array_CfgInitialize(InstancePtr, ConfigPtr);
}
#endif
