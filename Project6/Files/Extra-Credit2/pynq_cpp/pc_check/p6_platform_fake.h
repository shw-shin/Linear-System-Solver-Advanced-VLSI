// ELEC 522 Project 6 - PC-only stand-in for p6_platform_linux.h (NOT for the board)
// File  : src/pynq_cpp/pc_check/p6_platform_fake.h
// Role  : Lets ../p6_linux.h and ../fpgautil/main_linux.cpp run on a PC:
//           - registers: a fake AXI-Lite register file per IP; ap_start runs the
//             real HLS C models (src/fpga_hls p6_qrd, p6_matvec, p6_backsub)
//           - DMA page: a CPU copy ("cache") and a separate DDR copy; the PL models
//             read and write only the DDR copy, so a missing flush or invalidate
//             gives wrong results, as on the non-coherent HP0 port
//         Env P6_FAKE_NOFLUSH=1 turns p6_cache_flush into a no-op (negative test).
// Origin: NEW. Same idea as src/arm_Vitis/Bare-metal/host_sim/fake_hw.cpp.
#ifndef P6_PLATFORM_FAKE_H
#define P6_PLATFORM_FAKE_H

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#include "p6_backsub.h"
#include "p6_matvec.h"
#include "p6_qrd.h"

static const size_t P6_CACHE_LINE = 64;
static const size_t P6_PAGE = 4096;

namespace p6fake {
struct Ip { int kind; uint32_t regs[0x4000]; uint32_t done; };
struct Page { uint8_t* va; uint64_t pa; uint8_t ddr[P6_PAGE]; };
inline std::map<const volatile uint32_t*, Ip*>& ips() { static std::map<const volatile uint32_t*, Ip*> m; return m; }
inline std::vector<Page*>& pages() { static std::vector<Page*> v; return v; }
inline long& flushes() { static long n = 0; return n; }
inline long& invalidates() { static long n = 0; return n; }

[[noreturn]] inline void die(const char* what, uint64_t a) {
    std::fprintf(stderr, "FAKE HW ERROR: %s 0x%llx\n", what, (unsigned long long)a);
    std::exit(2);
}
inline Page* page_of_va(const void* p) {
    const uint8_t* q = static_cast<const uint8_t*>(p);
    for (Page* pg : pages())
        if (q >= pg->va && q < pg->va + P6_PAGE) return pg;
    die("CPU access outside the DMA page", reinterpret_cast<uintptr_t>(p));
}
inline uint32_t* ddr_of_pa(uint64_t pa) {
    for (Page* pg : pages())
        if (pa >= pg->pa && pa + 64 <= pg->pa + P6_PAGE) return reinterpret_cast<uint32_t*>(pg->ddr + (pa - pg->pa));
    die("PL access to unknown physical address", pa);
}
inline uint64_t r64(const Ip* ip, uint32_t off) {
    return (uint64_t)ip->regs[off / 4] | ((uint64_t)ip->regs[off / 4 + 1] << 32);
}
inline void run(Ip* ip) {
    if (ip->kind == 0)
        p6_qrd(ddr_of_pa(r64(ip, 0x10)), ddr_of_pa(r64(ip, 0x1c)), ddr_of_pa(r64(ip, 0x28)), (int)ip->regs[0x34 / 4]);
    else if (ip->kind == 1)
        p6_matvec(ddr_of_pa(r64(ip, 0x10)), ddr_of_pa(r64(ip, 0x1c)), ddr_of_pa(r64(ip, 0x28)), (int)ip->regs[0x34 / 4]);
    else
        ip->regs[0x10 / 4] = (uint32_t)p6_backsub(ddr_of_pa(r64(ip, 0x18)), ddr_of_pa(r64(ip, 0x24)),
                                                  ddr_of_pa(r64(ip, 0x30)), (int)ip->regs[0x3c / 4]);
    ip->done = 1;
}
}  // namespace p6fake

inline volatile uint32_t* p6_map_regs(uint64_t phys, size_t) {
    const int kind = phys == 0x80020000ULL ? 0 : phys == 0x80010000ULL ? 1 : phys == 0x80000000ULL ? 2 : -1;
    if (kind < 0) return nullptr;
    p6fake::Ip* ip = new p6fake::Ip();
    ip->kind = kind;
    p6fake::ips()[ip->regs] = ip;
    return ip->regs;
}
inline void p6_unmap_regs(volatile uint32_t* base, size_t) {
    if (!base) return;
    auto it = p6fake::ips().find(base);
    if (it != p6fake::ips().end()) { delete it->second; p6fake::ips().erase(it); }
}
inline void p6_wr32(volatile uint32_t* base, uint32_t off, uint32_t v) {
    p6fake::Ip* ip = p6fake::ips().at(base);
    if (off == 0) { if (v & 1) p6fake::run(ip); return; }
    ip->regs[off / 4] = v;
}
inline uint32_t p6_rd32(volatile uint32_t* base, uint32_t off) {
    p6fake::Ip* ip = p6fake::ips().at(base);
    if (off == 0) { const uint32_t v = (ip->done << 1) | 0x4; ip->done = 0; return v; }   // done clears on read
    return ip->regs[off / 4];
}

inline void p6_cache_flush(const void* p, size_t n) {          // cache -> DDR
    static const bool skip = std::getenv("P6_FAKE_NOFLUSH") != nullptr;
    ++p6fake::flushes();
    if (skip) return;
    p6fake::Page* pg = p6fake::page_of_va(p);
    const size_t o = static_cast<const uint8_t*>(p) - pg->va;
    std::memcpy(pg->ddr + o, p, n);
}
inline void p6_cache_invalidate(void* p, size_t n) {           // DDR -> cache
    ++p6fake::invalidates();
    p6fake::Page* pg = p6fake::page_of_va(p);
    const size_t o = static_cast<uint8_t*>(p) - pg->va;
    std::memcpy(p, pg->ddr + o, n);
}

struct P6DmaPage { void* va; uint64_t pa; };

// Fake physical address in HP0_DDR_HIGH, so the high address words are used.
inline bool p6_alloc_dma_page(P6DmaPage& pg, std::string&) {
    p6fake::Page* fp = new p6fake::Page();
    uint8_t* raw = new uint8_t[2 * P6_PAGE];   // page-aligned inside (no aligned_alloc on Windows)
    fp->va = raw + ((P6_PAGE - (reinterpret_cast<uintptr_t>(raw) % P6_PAGE)) % P6_PAGE);
    std::memset(fp->va, 0, P6_PAGE);
    fp->pa = 0x812340000ULL + 0x1000ULL * p6fake::pages().size();
    p6fake::pages().push_back(fp);
    pg.va = fp->va;
    pg.pa = fp->pa;
    return true;
}
inline uint64_t p6_virt_to_phys(const void* va) {
    p6fake::Page* pg = p6fake::page_of_va(va);
    return pg->pa + (static_cast<const uint8_t*>(va) - pg->va);
}
inline void p6_free_dma_page(P6DmaPage& pg) {
    std::printf("[fake] cache flush calls %ld, invalidate calls %ld\n", p6fake::flushes(), p6fake::invalidates());
    pg.va = nullptr;   // kept until exit
}
inline std::string p6_fpga_state() { return "operating (PC fake)"; }

#endif  // P6_PLATFORM_FAKE_H
