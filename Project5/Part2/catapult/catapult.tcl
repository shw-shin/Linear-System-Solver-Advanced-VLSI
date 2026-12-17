#############################################################
# Catapult CORDIC: C++ -> RTL HLS flow
#############################################################

set TOP "cordic_fixed"
set CLK_PERIOD 10.0
set RUNDIR [file dirname [file normalize [info script]]]
cd $RUNDIR

puts "=== CATAPULT CORDIC: Initializing Solution ==="
solution new -state initial
solution options set /Input/CppStandard c++11
solution options set /Input/CompilerFlags -DUSE_CATAPULT

# The function is also marked with #pragma hls_design top in cordic_fixed.cpp.
solution design set $TOP -top

# Generate Catapult SCVerify collateral. The optional testbench below is not
# part of synthesis; enable it only after converting its ap_fixed types to AC.
solution options set /Flows/SCVerify/USE_NCSIM true

solution file add "$RUNDIR/cordic_fixed.cpp" -type C++
solution file add "$RUNDIR/cordic_fixed.h" -type C++
# solution file add "$RUNDIR/cordic_fixed_tb.cpp" -type C++ -exclude true

puts "=== CATAPULT CORDIC: Compile ==="
go compile

puts "=== CATAPULT CORDIC: Technology Library Setup ==="
options set /ComponentLibs/TechLibSearchPath \
    "/clear/apps/siemens-2023/catapult/2022.2_1/Mgc_home/pkgs/siflibs/nangate"
solution library add nangate-45nm_beh
go libraries

puts "=== CATAPULT CORDIC: Clock Setup & Assembly ==="
directive set -CLOCKS [list clk [list -CLOCK_PERIOD $CLK_PERIOD]]
go assembly

puts "=== CATAPULT CORDIC: Architect ==="
go architect

puts "=== CATAPULT CORDIC: Allocate ==="
go allocate

puts "=== CATAPULT CORDIC: Extract RTL ==="
go extract

puts "========================================================="
puts "=== CATAPULT CORDIC RTL GENERATION COMPLETE ==="
puts "========================================================="
