#!/bin/sh
# ELEC 522 Project 6 - extra (3b): run the stand-alone app (root needed for /dev/mem
# and /proc/self/pagemap) and keep the output in p6_linux_result.txt.
cd "$(dirname "$0")" || exit 1
./p6_linux_app 2>&1 | tee p6_linux_result.txt
