#!/bin/sh
# ELEC 522 Project 6 - extra (3b): load the bitstream through the Linux FPGA Manager.
# Needs ../design_1.bit.bin (made on the PC with bootgen, see design_1.bif) and the
# fpgautil tool (Reference/Ref_example/t_fixed_C++_Linux_fpgautil/fpgautil_compile.bash).
# Run as root:  sh load_bitstream.sh
cd "$(dirname "$0")/.." || exit 1
fpgautil -b design_1.bit.bin
cat /sys/class/fpga_manager/fpga0/state
