#!/bin/sh
# ELEC 522 Project 6 - extra (3b): build the stand-alone Linux app on the AUP-ZU3.
# Run from the uploaded bundle (p6cpp/fpgautil/):  sh build.sh
# -O2 as in the bare-metal report build; ap_*.h warnings are silenced with -isystem.
cd "$(dirname "$0")" || exit 1
set -x
g++ -O2 -Wall -std=c++17 -D_FILE_OFFSET_BITS=64 -I.. -isystem ../ap_include \
    main_linux.cpp -o p6_linux_app
