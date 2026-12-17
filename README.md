# Linear System Solver – Advanced VLSI Design

Coursework for **ELEC 522 Advanced VLSI Design** (Rice University, Fall 2026) by Seunghwan Shin.

The six projects build on each other. The early projects cover hardware design flows and systolic
arrays. The later ones build CORDIC and QR-decomposition accelerators, and the final project
integrates them on a Zynq UltraScale+ board as a **4x4 linear system solver (Ax = b)** that uses
QRD, matrix-vector multiplication, and back substitution in hardware.

| | Topic | Main tools |
|---|---|---|
| [Project 1](Project1) | Model Composer labs, Verilog adder, CUDA introduction | Vitis Model Composer, Vivado, CUDA |
| [Project 2](Project2) | Systolic-array (snake-chain) matrix multiplication, CUDA matrix multiplication | Vitis Model Composer, MATLAB, CUDA |
| [Project 3](Project3) | Matrix multiplication accelerator on ARM + FPGA (Model Composer and HLS) | Model Composer, Vitis HLS, Vivado, Vitis |
| [Project 4](Project4) | CORDIC accelerator (rotation and vectoring modes) over AXI4-Lite | Vitis HLS, Vivado, Vitis |
| [Project 5](Project5) | 4x4 QR decomposition with CORDIC arithmetic; ASIC flow for CORDIC | Vitis HLS, Vivado, Vitis, MATLAB, Catapult, Genus, Innovus |
| [Project 6](Project6) | **4x4 linear system solver** with ARM, CORDIC QRD, and matrix-multiplication accelerators | Vitis HLS, Vivado, Vitis, PYNQ, CUDA |

**Target platform:** AUP-ZU3 (Zynq UltraScale+ `xczu3eg-sfvc784-2-e`), PL clock 100 MHz.
**Tool version:** AMD Vivado / Vitis / Vitis HLS 2024.2 (Projects 3–6).

## Final project: 4x4 linear system solver (Project 6)

The solver computes x from Ax = b in three hardware steps:

1. **QR decomposition** (`p6_qrd`): CORDIC-based QRD of A.
2. **Matrix-vector multiplication** (`p6_matvec`): computes Qᵀb.
3. **Back substitution** (`p6_backsub`): solves Rx = Qᵀb.

The three Vitis HLS IPs are placed in one Vivado block design and read their data from DDR
through m_axi. Data are stored as `ap_fixed<16,4>`. Each IP also accepts float input and converts
it in hardware (`conv_mode`). The same bitstream is run in several ways:

- Bare-metal ARM C++ with fixed-point data sent to the PL (Checklist 3)
- Bare-metal ARM C++ with float data sent to the PL (Checklist 4)
- Python on PYNQ (Checklist 5)
- GPU version in CUDA (Extra Credit 1)
- Linux C++ control under PYNQ, with pybind11 and as a stand-alone app loaded with FPGA Manager (Extra Credit 2)

The report, slides, and presentation script are at the top of [Project6](Project6). Sources,
reports, and board outputs are in [Project6/Files](Project6/Files), in folders that follow the
report chapters.

## Repository layout

Each project folder contains:

- `Seunghwan-Shin_ELEC522-ProjectN.pdf`: the final report
- `ELEC_522_Proj_N_*.pdf`: the assignment description
- `Project_N_Evaluation.pdf`: the evaluation sheet
- `Figure/`: screenshots and figures used in the report
- Source code, exported hardware (`.xsa`, `.bit`), and tool reports

Projects 3–6 have a `README.txt` that lists the files and explains how to reproduce the results.

## Note

This repository is shared as a record of coursework. If you are taking ELEC 522, follow the
course's academic integrity policy.
