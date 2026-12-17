#!/bin/sh
# ELEC 522 Project 6 - extra (3): build the board upload bundle on the PC (not for the board).
# Output: <Project6>/PYNQ-cpp/p6cpp_upload.zip, which unpacks to p6cpp/:
#   design_1.bit, design_1.hwh          (this folder; same as the Vivado outputs)
#   design_1.bit.bin                    (only if PYNQ-cpp/design_1.bit.bin exists; bootgen output)
#   p6_linux.h, p6_platform_linux.h     (this folder)
#   p6_solver.h, datasets.h             (src/arm_Vitis/Bare-metal/PL_float, unchanged)
#   ap_include/                         (the Vitis ap_*.h headers p6_solver.h needs; build only)
#   pybind/   (3a)  p6_pybind.cpp build.sh p6_pynq_cpp.ipynb
#   fpgautil/ (3b)  main_linux.cpp build.sh run.sh load_bitstream.sh design_1.bif
# On the board (Jupyter terminal):  unzip p6cpp_upload.zip
# Usage: sh make_bundle.sh   (MSYS2 ucrt64 g++ and python)
H=$(cd "$(dirname "$0")" && pwd); P=$H/../..; V=C:/Xilinx/Vitis/2024.2/include
OUT=$P/PYNQ-cpp; ST=$OUT/p6cpp
set -e
rm -rf "$ST"; mkdir -p "$ST/pybind" "$ST/fpgautil" "$ST/ap_include"
cp "$H/design_1.bit" "$H/design_1.hwh" "$H/p6_linux.h" "$H/p6_platform_linux.h" "$ST/"
cp "$P/src/arm_Vitis/Bare-metal/PL_float/p6_solver.h" "$P/src/arm_Vitis/Bare-metal/PL_float/datasets.h" "$ST/"
cp "$H/pybind/p6_pybind.cpp" "$H/pybind/build.sh" "$H/pybind/p6_pynq_cpp.ipynb" "$ST/pybind/"
cp "$H/fpgautil/main_linux.cpp" "$H/fpgautil/build.sh" "$H/fpgautil/run.sh" \
   "$H/fpgautil/load_bitstream.sh" "$H/fpgautil/design_1.bif" "$ST/fpgautil/"
[ -f "$OUT/design_1.bit.bin" ] && cp "$OUT/design_1.bit.bin" "$ST/"
# Only the ap_*.h files that p6_solver.h really includes (from the compiler's dependency list)
echo '#include "p6_solver.h"' > "$OUT/dep.cpp"
g++ -std=c++17 -I"$ST" -I"$V" -M "$OUT/dep.cpp" | tr ' ' '\n' | sed 's/\\$//' | grep "^$V/" | sort -u | \
while read -r f; do r=${f#"$V"/}; mkdir -p "$ST/ap_include/$(dirname "$r")"; cp "$f" "$ST/ap_include/$r"; done
rm -f "$OUT/dep.cpp"
python - "$OUT" <<'EOF'
import os, sys, zipfile
out = sys.argv[1]
z = zipfile.ZipFile(os.path.join(out, "p6cpp_upload.zip"), "w", zipfile.ZIP_DEFLATED)
for root, _, files in os.walk(os.path.join(out, "p6cpp")):
    for f in sorted(files):
        full = os.path.join(root, f)
        z.write(full, os.path.relpath(full, out).replace(os.sep, "/"))
z.close()
print("wrote", os.path.join(out, "p6cpp_upload.zip"))
EOF
find "$ST" -type f | sed "s|$OUT/||" | sort
