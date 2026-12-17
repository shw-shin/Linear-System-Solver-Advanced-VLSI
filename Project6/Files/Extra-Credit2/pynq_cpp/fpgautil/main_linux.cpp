// ELEC 522 Project 6 - extra credit (3b): stand-alone Linux C++ app (bitstream loaded by fpgautil)
// File  : src/pynq_cpp/fpgautil/main_linux.cpp
// Role  : Runs the item 4/5 work (3 datasets x (SW float, PL conv_mode 1)) as a
//         plain Linux program, without PYNQ:
//           - bitstream: loaded beforehand with `fpgautil -b design_1.bit.bin`
//           - registers: /dev/mem mmap (p6_platform_linux.h)
//           - DDR buffers: one locked 4 KB page, physical address from
//             /proc/self/pagemap; six 64-byte buffers inside it
//         All solving, checking and timing is in ../p6_linux.h (shared with 3a).
// Origin: NEW. Program shape follows
//         Reference/Ref_example/t_fixed_C++_Linux_fpgautil/main_linux.cpp.
// Build/run (on the board, as root): sh build.sh && sh run.sh
#include <iostream>

#include "p6_linux.h"

int main() {
    using namespace std;
    cout << "FPGA manager state: " << p6_fpga_state() << "\n";

    P6DmaPage pg = {nullptr, 0};
    string err;
    if (!p6_alloc_dma_page(pg, err)) {
        cout << "ERROR: DMA page: " << err << "\n";
        return 1;
    }
    p6::Buffers b;
    for (int k = 0; k < p6::BN; ++k) {
        b.va[k] = reinterpret_cast<uint32_t*>(static_cast<char*>(pg.va) + k * p6::kBufBytes);
        b.pa[k] = pg.pa + k * p6::kBufBytes;
    }
    // The data port (S_AXI_HP0_FPD) reaches HP0_DDR_LOW 0x0-0x7FFF_FFFF and
    // HP0_DDR_HIGH from 0x8_0000_0000 (Vivado Address Editor).
    const bool in_window = (pg.pa + P6_PAGE <= 0x80000000ULL) ||
                           (pg.pa >= 0x800000000ULL && pg.pa + P6_PAGE <= 0x1000000000ULL);
    cout << "DMA page: phys 0x" << hex << pg.pa << dec << " (inside HP0 DDR window: "
         << (in_window ? "yes" : "NO") << ")\n";

    int fails = 0;
    {
        p6::Accel acc(b);
        p6::Summary sm;
        cout << p6::run_report(acc, "Linux C++ (fpgautil)", sm);
        fails = sm.fails;
    }

    // The page must not have moved during the run (it is locked; checked anyway).
    const uint64_t pa_after = p6_virt_to_phys(pg.va);
    cout << "DMA page physical address unchanged after the run: " << (pa_after == pg.pa ? "yes" : "NO") << "\n";
    if (pa_after != pg.pa || !in_window) ++fails;
    if (fails) cout << "FINAL: FAILED\n";
    p6_free_dma_page(pg);
    return fails ? 1 : 0;
}
