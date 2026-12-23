#if !defined(_WIN32)
#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE /* MAP_ANONYMOUS */
#endif
#endif

#include "lowmem.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/mman.h>
#endif

/* As large as PS2 RAM, so it reaches the 32 MB mark from any low base. */
static unsigned char ee_ram[LOWMEM_EE_RAM_END];

static int map_scratchpad(void)
{
    void *want = (void *)(uintptr_t)LOWMEM_SCRATCHPAD_BASE;
#ifdef _WIN32
    return VirtualAlloc(want, LOWMEM_SCRATCHPAD_SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) == want;
#else
    /* Only a hint without MAP_FIXED: an address already in use is never replaced. */
    void *got = mmap(want, LOWMEM_SCRATCHPAD_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (got == want)
        return 1;
    if (got != MAP_FAILED)
        munmap(got, LOWMEM_SCRATCHPAD_SIZE);
    return 0;
#endif
}

uint32_t lowmem_init(void)
{
    static uint32_t ram_start;
    uintptr_t start = ((uintptr_t)ee_ram + 0xFFFFu) & ~(uintptr_t)0xFFFFu;

    if (ram_start)
        return ram_start;
    if (start >= LOWMEM_EE_RAM_END || (uintptr_t)ee_ram + sizeof(ee_ram) < LOWMEM_EE_RAM_END)
        return 0;
    if (!map_scratchpad())
        return 0;
    ram_start = (uint32_t)start;
    return ram_start;
}
