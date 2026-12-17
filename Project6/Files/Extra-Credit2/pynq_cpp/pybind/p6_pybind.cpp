// ELEC 522 Project 6 - extra credit (3a): pybind11 module, C++ control of the PL under PYNQ
// File  : src/pynq_cpp/pybind/p6_pybind.cpp
// Role  : Python module `p6_cpp_driver`.  Python (p6_pynq_cpp.ipynb) loads the
//         Overlay and allocates the six DDR buffers with pynq.allocate; this
//         module gets the buffers (CPU pointers through the buffer protocol, no
//         copy) and their physical addresses, then runs the whole measurement in
//         C++ (../p6_linux.h, shared with 3b).  Python is outside the timed code.
// Origin: NEW. Module shape follows
//         Reference/Ref_example/PYNQ_t_fixed_pybind11_Examples/t_fixed_wrapper.cpp.
// Build (on the board): sh build.sh
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <string>
#include <vector>

#include "p6_linux.h"

namespace py = pybind11;

static py::dict run(py::list bufs, std::vector<uint64_t> phys, uint64_t qrd_pa, uint64_t matvec_pa,
                    uint64_t backsub_pa) {
    if (bufs.size() != p6::BN || phys.size() != p6::BN)
        throw std::runtime_error("need 6 buffers and 6 physical addresses (A, b, QT, R, y, x)");
    p6::Buffers b;
    for (int k = 0; k < p6::BN; ++k) {
        py::buffer pb = bufs[k].cast<py::buffer>();
        py::buffer_info info = pb.request(true);   // writable, the DMA memory itself
        if (info.itemsize != 4 || info.size < 16)
            throw std::runtime_error(std::string("buffer ") + p6::kBufName[k] + " must hold at least 16 uint32");
        if (reinterpret_cast<uintptr_t>(info.ptr) % 64 != 0 || phys[k] % 64 != 0)
            throw std::runtime_error(std::string("buffer ") + p6::kBufName[k] + " is not 64-byte aligned");
        b.va[k] = static_cast<uint32_t*>(info.ptr);
        b.pa[k] = phys[k];
    }
    p6::Accel acc(b, qrd_pa, matvec_pa, backsub_pa);
    p6::Summary sm;
    const std::string report = p6::run_report(acc, "PYNQ C++ (pybind11)", sm);

    py::dict r;
    r["report"] = report;
    r["fails"] = sm.fails;
    r["sw_avg"] = std::vector<double>(sm.sw_avg, sm.sw_avg + P6_NUM_DATASETS);
    r["pl_avg"] = std::vector<double>(sm.pl_avg, sm.pl_avg + P6_NUM_DATASETS);
    r["pl_min"] = std::vector<double>(sm.pl_min, sm.pl_min + P6_NUM_DATASETS);
    r["sw_total"] = sm.sum_sw;
    r["pl_total"] = sm.sum_pl;
    r["pl_min_total"] = sm.sum_pl_min;
    r["stage_totals"] = std::vector<double>(sm.sum_stage, sm.sum_stage + p6::ST_N);
    return r;
}

PYBIND11_MODULE(p6_cpp_driver, m) {
    m.doc() = "ELEC 522 Project 6: C++ control of the QRD -> mat-vec -> back-sub PL chain (conv_mode 1)";
    m.def("run", &run, py::arg("bufs"), py::arg("phys"), py::arg("qrd_pa") = p6::kQrdBase,
          py::arg("matvec_pa") = p6::kMatvecBase, py::arg("backsub_pa") = p6::kBacksubBase,
          "Self-test, then 3 datasets x (SW float, PL conv_mode 1) with timing; returns a dict with 'report'");
}
