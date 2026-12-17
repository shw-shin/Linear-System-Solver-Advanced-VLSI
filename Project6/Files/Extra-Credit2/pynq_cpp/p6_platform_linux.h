// ELEC 522 Project 6 - extra credit (3): Linux user-space hardware access on the AUP-ZU3
// File  : src/pynq_cpp/p6_platform_linux.h
// Role  : The few functions p6_linux.h needs from the platform:
//           - AXI-Lite registers: /dev/mem mmap of each IP's 64 KB control window
//           - D-cache maintenance by virtual address (dc cvac / dc civac + dsb sy)
//           - (fpgautil app only) one locked 4 KB page as DMA memory, with its
//             physical address from /proc/self/pagemap
//         The PC check replaces this file with pc_check/p6_platform_fake.h.
// Origin: NEW. /dev/mem mmap and register access follow
//         Reference/Ref_example/t_fixed_C++_Linux_fpgautil/main_linux.cpp and
//         Reference/Ref_example/PYNQ_t_fixed_pybind11_Examples/t_fixed_wrapper.cpp.
//         Cache maintenance and the pagemap DMA page are new (the references use
//         AXI-Lite registers only, no m_axi buffers).
//
// Cache maintenance from user space: arm64 Linux sets SCTLR_EL1.UCI, so EL0 may
// execute DC CVAC (clean) and DC CIVAC (clean + invalidate).  DC IVAC is not
// allowed at EL0, so "invalidate" uses CIVAC.  This is safe here because the PS
// never writes the PL output buffers after the first flush, so their lines are
// never dirty and CIVAC only drops them.
#ifndef P6_PLATFORM_LINUX_H
#define P6_PLATFORM_LINUX_H

#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <string>
#include <sys/mman.h>
#include <unistd.h>

static const size_t P6_CACHE_LINE = 64;   // Cortex-A53 D-cache line
static const size_t P6_PAGE = 4096;

// ---------------------------------------------------------------------------
// AXI-Lite registers
inline int p6_devmem_fd() {
    static int fd = -1;
    if (fd < 0) fd = open("/dev/mem", O_RDWR | O_SYNC);
    return fd;
}

inline volatile uint32_t* p6_map_regs(uint64_t phys, size_t size) {
    const int fd = p6_devmem_fd();
    if (fd < 0) return nullptr;
    void* p = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, (off_t)phys);
    return (p == MAP_FAILED) ? nullptr : static_cast<volatile uint32_t*>(p);
}

inline void p6_unmap_regs(volatile uint32_t* base, size_t size) {
    if (base) munmap(const_cast<uint32_t*>(base), size);
}

inline void p6_wr32(volatile uint32_t* base, uint32_t off, uint32_t v) { base[off / 4] = v; }
inline uint32_t p6_rd32(volatile uint32_t* base, uint32_t off) { return base[off / 4]; }

// ---------------------------------------------------------------------------
// D-cache maintenance by virtual address
inline void p6_cache_flush(const void* p, size_t n) {
    uintptr_t a = reinterpret_cast<uintptr_t>(p) & ~(uintptr_t)(P6_CACHE_LINE - 1);
    const uintptr_t e = reinterpret_cast<uintptr_t>(p) + n;
    for (; a < e; a += P6_CACHE_LINE) __asm__ __volatile__("dc cvac, %0" ::"r"(a) : "memory");
    __asm__ __volatile__("dsb sy" ::: "memory");
}

inline void p6_cache_invalidate(void* p, size_t n) {
    __asm__ __volatile__("dsb sy" ::: "memory");
    uintptr_t a = reinterpret_cast<uintptr_t>(p) & ~(uintptr_t)(P6_CACHE_LINE - 1);
    const uintptr_t e = reinterpret_cast<uintptr_t>(p) + n;
    for (; a < e; a += P6_CACHE_LINE) __asm__ __volatile__("dc civac, %0" ::"r"(a) : "memory");
    __asm__ __volatile__("dsb sy" ::: "memory");
}

// ---------------------------------------------------------------------------
// DMA page for the fpgautil app (no PYNQ allocator there).  One anonymous page,
// locked in RAM; a 4 KB page is physically contiguous, and the six 64-byte
// buffers fit in it.  Needs root (pagemap shows PFNs only to CAP_SYS_ADMIN).
inline uint64_t p6_virt_to_phys(const void* va) {
    const int fd = open("/proc/self/pagemap", O_RDONLY);
    if (fd < 0) return 0;
    const uintptr_t v = reinterpret_cast<uintptr_t>(va);
    uint64_t entry = 0;
    const ssize_t r = pread(fd, &entry, sizeof entry, (off_t)((v / P6_PAGE) * sizeof entry));
    close(fd);
    if (r != (ssize_t)sizeof entry || !((entry >> 63) & 1)) return 0;   // bit 63: page present
    const uint64_t pfn = entry & ((1ULL << 55) - 1);                     // bits 0..54: PFN
    if (pfn == 0) return 0;                                              // hidden (not root)
    return pfn * P6_PAGE + (v % P6_PAGE);
}

struct P6DmaPage { void* va; uint64_t pa; };

inline bool p6_alloc_dma_page(P6DmaPage& pg, std::string& err) {
    pg.va = mmap(nullptr, P6_PAGE, PROT_READ | PROT_WRITE,
                 MAP_PRIVATE | MAP_ANONYMOUS | MAP_POPULATE | MAP_LOCKED, -1, 0);
    if (pg.va == MAP_FAILED) { pg.va = nullptr; err = std::string("mmap: ") + strerror(errno); return false; }
    if (mlock(pg.va, P6_PAGE) != 0) { err = std::string("mlock: ") + strerror(errno); return false; }
    std::memset(pg.va, 0, P6_PAGE);
    pg.pa = p6_virt_to_phys(pg.va);
    if (pg.pa == 0) { err = "pagemap gave no physical address (run as root)"; return false; }
    return true;
}

inline void p6_free_dma_page(P6DmaPage& pg) {
    if (pg.va) { munlock(pg.va, P6_PAGE); munmap(pg.va, P6_PAGE); pg.va = nullptr; }
}

// FPGA manager state (e.g. "operating"), for the log only.
inline std::string p6_fpga_state() {
    FILE* f = fopen("/sys/class/fpga_manager/fpga0/state", "r");
    if (!f) return "unknown";
    char s[64] = {0};
    if (!fgets(s, sizeof s, f)) s[0] = 0;
    fclose(f);
    std::string r(s);
    while (!r.empty() && (r.back() == '\n' || r.back() == '\r')) r.pop_back();
    return r;
}

#endif  // P6_PLATFORM_LINUX_H
