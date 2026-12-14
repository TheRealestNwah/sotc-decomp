#if !defined(_WIN32)
#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE /* MAP_ANONYMOUS, MAP_NORESERVE */
#endif
#endif

#include "arena.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/mman.h>
#endif

#define PAGE_COUNT ((uint32_t)(ARENA_SIZE / ARENA_PAGE_SIZE))

unsigned char *arena_base_ptr;

/* One bit per ARENA_PAGE_SIZE page: set when committed. */
static uint8_t committed[PAGE_COUNT / 8];

static int page_test(uint32_t page)
{
    return (committed[page >> 3] >> (page & 7)) & 1;
}

static void page_set(uint32_t page, int on)
{
    if (on)
        committed[page >> 3] |= (uint8_t)(1u << (page & 7));
    else
        committed[page >> 3] &= (uint8_t)~(1u << (page & 7));
}

/* Rounds [offset, offset + size) out to whole pages. Returns 0 if the range
 * is empty or leaves the arena. */
static int page_range(uint32_t offset, uint32_t size, uint32_t *first, uint32_t *count)
{
    uint64_t end = (uint64_t)offset + size;
    if (size == 0 || end > ARENA_SIZE)
        return 0;
    *first = offset / ARENA_PAGE_SIZE;
    *count = (uint32_t)((end + ARENA_PAGE_SIZE - 1) / ARENA_PAGE_SIZE) - *first;
    return 1;
}

static void *os_reserve(void)
{
#ifdef _WIN32
    return VirtualAlloc(NULL, (SIZE_T)ARENA_SIZE, MEM_RESERVE, PAGE_NOACCESS);
#else
    void *p = mmap(NULL, (size_t)ARENA_SIZE, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    return p == MAP_FAILED ? NULL : p;
#endif
}

static void os_release(void *base)
{
#ifdef _WIN32
    VirtualFree(base, 0, MEM_RELEASE);
#else
    munmap(base, (size_t)ARENA_SIZE);
#endif
}

static int os_commit(void *p, size_t size)
{
#ifdef _WIN32
    return VirtualAlloc(p, size, MEM_COMMIT, PAGE_READWRITE) != NULL;
#else
    return mprotect(p, size, PROT_READ | PROT_WRITE) == 0;
#endif
}

static int os_decommit(void *p, size_t size)
{
#ifdef _WIN32
    return VirtualFree(p, size, MEM_DECOMMIT) != 0;
#else
    /* Replacing the mapping drops the pages, so a later commit reads zero. */
    return mmap(p, size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED, -1, 0) != MAP_FAILED;
#endif
}

ArenaStatus arena_init(void)
{
    ArenaStatus status;

    if (arena_base_ptr)
        return ARENA_ERR_STATE;
    arena_base_ptr = os_reserve();
    if (!arena_base_ptr)
        return ARENA_ERR_RESERVE;
    memset(committed, 0, sizeof(committed));

    status = arena_commit(ARENA_EE_RAM_BASE, ARENA_EE_RAM_SIZE);
    if (status == ARENA_OK)
        status = arena_commit(ARENA_SCRATCHPAD_BASE, ARENA_SCRATCHPAD_SIZE);
    if (status != ARENA_OK)
        arena_shutdown();
    return status;
}

void arena_shutdown(void)
{
    if (!arena_base_ptr)
        return;
    os_release(arena_base_ptr);
    arena_base_ptr = NULL;
    memset(committed, 0, sizeof(committed));
}

ArenaStatus arena_commit(uint32_t offset, uint32_t size)
{
    uint32_t first, count;

    if (!arena_base_ptr)
        return ARENA_ERR_STATE;
    if (!page_range(offset, size, &first, &count))
        return ARENA_ERR_RANGE;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t page = first + i;
        uint32_t run = 1;
        if (page_test(page))
            continue;
        /* Commit each run of uncommitted pages in one call. */
        while (i + run < count && !page_test(page + run))
            run++;
        if (!os_commit(arena_base_ptr + (uint64_t)page * ARENA_PAGE_SIZE, (size_t)run * ARENA_PAGE_SIZE))
            return ARENA_ERR_COMMIT;
        for (uint32_t j = 0; j < run; j++)
            page_set(page + j, 1);
        i += run - 1;
    }
    return ARENA_OK;
}

ArenaStatus arena_decommit(uint32_t offset, uint32_t size)
{
    uint32_t first, count;

    if (!arena_base_ptr)
        return ARENA_ERR_STATE;
    if (!page_range(offset, size, &first, &count))
        return ARENA_ERR_RANGE;
    if (!os_decommit(arena_base_ptr + (uint64_t)first * ARENA_PAGE_SIZE, (size_t)count * ARENA_PAGE_SIZE))
        return ARENA_ERR_COMMIT;
    for (uint32_t i = 0; i < count; i++)
        page_set(first + i, 0);
    return ARENA_OK;
}

int arena_is_committed(uint32_t offset, uint32_t size)
{
    uint32_t first, count;

    if (!arena_base_ptr || !page_range(offset, size, &first, &count))
        return 0;
    for (uint32_t i = 0; i < count; i++)
        if (!page_test(first + i))
            return 0;
    return 1;
}

uint32_t arena_offset(const void *p)
{
    if (!p)
        return 0;
    if (!arena_contains(p)) {
        fprintf(stderr, "arena_offset: %p is outside the arena\n", p);
        abort();
    }
    return (uint32_t)((uintptr_t)p - (uintptr_t)arena_base_ptr);
}

int arena_ps2_to_offset(uint32_t address, uint32_t *offset)
{
    uint32_t segment = address & 0xF0000000u;
    uint32_t low = address & 0x0FFFFFFFu;

    switch (segment) {
    case 0x00000000u: /* kuseg */
    case 0x20000000u: /* uncached */
    case 0x30000000u: /* uncached accelerated */
    case 0x80000000u: /* kseg0 */
    case 0xA0000000u: /* kseg1 */
        if (low < ARENA_EE_RAM_SIZE) {
            *offset = ARENA_EE_RAM_BASE + low;
            return 1;
        }
        return 0;
    case 0x70000000u:
        if (low < ARENA_SCRATCHPAD_SIZE) {
            *offset = address;
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}
