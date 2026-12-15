#include "sdk_alloc.h"

#include <string.h>

void sdk_alloc_init(SdkAlloc *a, uint32_t base, uint32_t end, uint32_t granule, SdkBlock *blocks, int max)
{
    a->base = base;
    a->end = end;
    a->granule = granule;
    a->blocks = blocks;
    a->max = max;
    a->count = 0;
}

void sdk_alloc_reset(SdkAlloc *a)
{
    a->count = 0;
}

static uint32_t round_up(uint32_t v, uint32_t to)
{
    return (v + to - 1) & ~(to - 1);
}

/* The gap before block i (i == count: the gap at the top). */
static void gap(const SdkAlloc *a, int i, uint32_t *start, uint32_t *end)
{
    *start = i == 0 ? a->base : a->blocks[i - 1].addr + a->blocks[i - 1].size;
    *end = i == a->count ? a->end : a->blocks[i].addr;
}

static uint32_t insert(SdkAlloc *a, int at, uint32_t addr, uint32_t size)
{
    memmove(&a->blocks[at + 1], &a->blocks[at], (size_t)(a->count - at) * sizeof(SdkBlock));
    a->blocks[at].addr = addr;
    a->blocks[at].size = size;
    a->count++;
    return addr;
}

uint32_t sdk_alloc(SdkAlloc *a, uint32_t size, uint32_t align, int top)
{
    uint32_t start, end, at;

    if (align < a->granule)
        align = a->granule;
    if (size == 0 || size > a->end - a->base || a->count == a->max || (align & (align - 1)))
        return 0;
    size = round_up(size, a->granule);
    if (!top) {
        for (int i = 0; i <= a->count; i++) {
            gap(a, i, &start, &end);
            at = round_up(start, align);
            if (at >= start && at < end && end - at >= size)
                return insert(a, i, at, size);
        }
    } else {
        for (int i = a->count; i >= 0; i--) {
            gap(a, i, &start, &end);
            if (end - start < size)
                continue;
            at = (end - size) & ~(align - 1);
            if (at >= start)
                return insert(a, i, at, size);
        }
    }
    return 0;
}

uint32_t sdk_alloc_at(SdkAlloc *a, uint32_t addr, uint32_t size)
{
    uint32_t start, end;

    if (size == 0 || size > a->end - a->base || a->count == a->max || addr % a->granule)
        return 0;
    size = round_up(size, a->granule);
    for (int i = 0; i <= a->count; i++) {
        gap(a, i, &start, &end);
        if (addr >= start && addr < end)
            return end - addr >= size ? insert(a, i, addr, size) : 0;
    }
    return 0;
}

uint32_t sdk_free(SdkAlloc *a, uint32_t addr)
{
    for (int i = 0; i < a->count; i++) {
        if (a->blocks[i].addr == addr) {
            uint32_t size = a->blocks[i].size;
            memmove(&a->blocks[i], &a->blocks[i + 1], (size_t)(a->count - i - 1) * sizeof(SdkBlock));
            a->count--;
            return size;
        }
    }
    return 0;
}

uint32_t sdk_block_size(const SdkAlloc *a, uint32_t addr)
{
    for (int i = 0; i < a->count; i++)
        if (a->blocks[i].addr == addr)
            return a->blocks[i].size;
    return 0;
}

uint32_t sdk_alloc_free_total(const SdkAlloc *a)
{
    uint32_t total = 0, start, end;

    for (int i = 0; i <= a->count; i++) {
        gap(a, i, &start, &end);
        total += end - start;
    }
    return total;
}
