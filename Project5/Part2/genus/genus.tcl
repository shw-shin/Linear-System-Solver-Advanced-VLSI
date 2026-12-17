# Genus synthesis script for the Catapult C CORDIC RTL.
# Adapted from the ELEC 522 Sky130 lecture script.
# Run from the directory containing rtl.v and the course Sky130 setup.

set rtlFiles [list rtl.v]
set top cordic_fixed_core
set runname genus

set frequency    100.0  ;# MHz (100 MHz target)
set input_setup  0.0    ;# ns, same assumption as the lecture script
set output_delay 0.0    ;# ns, same assumption as the lecture script

set_db common_ui false
set clock_period [expr 1000.0 / $frequency]
set half_period  [expr $clock_period / 2.0]

# Course machine Sky130 PDK path. Change only if the PDK is installed elsewhere.
set skywater "/clear/courses/elec422/s130/sky130_scl_9T_0.1.2"

set_attr init_hdl_search_path {./}
set_attr init_lib_search_path "$skywater/sky130_scl_9T/lib"
set_attribute library {sky130_tt_1.8_25_nldm.lib}
set_attribute information_level 6

read_hdl -sv $rtlFiles
elaborate $top

# Catapult top-level clock is named clk. rst is a data/control input.
create_clock -name clk -period $clock_period \
    -waveform [list 0 $half_period] [get_ports clk]

set data_inputs  [remove_from_collection [all_inputs] [get_ports clk]]
set data_outputs [all_outputs]
set_drive      2.0 $data_inputs
set_load       4.0 $data_outputs
set_max_fanout 5   $data_inputs
set_input_delay  $input_setup  -clock clk $data_inputs
set_output_delay $output_delay -clock clk $data_outputs

check_design -unresolved
report timing -lint

# Synthesis
set_attribute syn_generic_effort medium
set_attribute syn_map_effort medium
set_attribute syn_opt_effort medium
syn_generic
syn_map
syn_opt

# Project 5 Catapult/Genus deliverables
report_timing -num_paths 1 > genus_timing.rep
report gates > genus_cell.rep
report power > genus_power.rep
report clocks > genus_clocks.rep
write_hdl -mapped > ${top}_${runname}.vh
write_sdc > ${top}_${runname}.sdc

gui_show
