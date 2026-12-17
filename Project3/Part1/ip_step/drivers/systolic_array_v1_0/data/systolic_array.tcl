proc generate {drv_handle} {
    xdefine_include_file $drv_handle "xparameters.h" "systolic_array" "NUM_INSTANCES" "DEVICE_ID" "C_SYSTOLIC_ARRAY_S_AXI_BASEADDR" "C_SYSTOLIC_ARRAY_S_AXI_HIGHADDR" 
    xdefine_config_file $drv_handle "systolic_array_g.c" "systolic_array" "DEVICE_ID" "C_SYSTOLIC_ARRAY_S_AXI_BASEADDR" 
    xdefine_canonical_xpars $drv_handle "xparameters.h" "systolic_array" "DEVICE_ID" "C_SYSTOLIC_ARRAY_S_AXI_BASEADDR" "C_SYSTOLIC_ARRAY_S_AXI_HIGHADDR" 

}