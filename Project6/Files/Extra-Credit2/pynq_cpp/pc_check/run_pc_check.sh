#!/bin/sh
# PC check of the Linux C++ core (not for the board): fake platform + HLS C models.
# Builds ../fpgautil/main_linux.cpp with -DP6_PC_FAKE, runs it, then runs it again
# with the input flush disabled, which must FAIL (shows the check sees cache bugs).
# The pybind11 wrapper itself is not built here (no pybind11 on the PC); it only
# passes buffers to the same p6::run_report() used below.
# Usage: sh run_pc_check.sh   (MSYS2 ucrt64 g++, C:/Xilinx/Vitis/2024.2/include)
H=$(cd "$(dirname "$0")" && pwd); S=$H/..; P=$S/..; V=C:/Xilinx/Vitis/2024.2/include
OUT=${TMPDIR:-/tmp}/p6_pynq_cpp_pc_check; mkdir -p "$OUT" && cd "$OUT" || exit 1
set -e
for f in p6_qrd qrd_cordic_internal p6_matvec p6_backsub; do
  g++ -O2 -std=c++17 -w -I$P/fpga_hls -isystem $V -c $P/fpga_hls/$f.cpp -o $f.o
done
g++ -O2 -std=c++17 -Wall -DP6_PC_FAKE -I$S -I$H -I$P/arm_Vitis/Bare-metal/PL_float -isystem $P/fpga_hls -isystem $V \
    -c $S/fpgautil/main_linux.cpp -o main_linux.o
g++ -o p6_linux_app_fake.exe main_linux.o p6_qrd.o qrd_cordic_internal.o p6_matvec.o p6_backsub.o
set +e
echo "===== normal run ====="
./p6_linux_app_fake.exe; rc=$?
echo "exit code $rc (expected 0)"
echo "===== negative test: input flush disabled (must FAIL) ====="
P6_FAKE_NOFLUSH=1 ./p6_linux_app_fake.exe | grep -E "PASS|FAIL"
[ $rc -eq 0 ]
