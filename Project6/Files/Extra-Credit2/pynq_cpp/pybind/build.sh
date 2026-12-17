#!/bin/sh
# ELEC 522 Project 6 - extra (3a): build the pybind11 module on the AUP-ZU3 (PYNQ image).
# Run from the uploaded bundle (p6cpp/pybind/), as root:  sh build.sh
# Needs ../p6_linux.h, ../p6_platform_linux.h, ../p6_solver.h, ../datasets.h, ../ap_include/.
# -O2 as in the bare-metal report build; ap_*.h warnings are silenced with -isystem.
cd "$(dirname "$0")" || exit 1
EXT=$(python3 -c "import sysconfig; print(sysconfig.get_config_var('EXT_SUFFIX'))")
set -x
g++ -O2 -Wall -shared -std=c++17 -fPIC $(python3 -m pybind11 --includes) \
    -I.. -isystem ../ap_include \
    p6_pybind.cpp -o p6_cpp_driver$EXT
