#include "sdk_kernel.h"

#include "arena.h"
#include "sdk_alloc.h"

#include <string.h>

void ee_FlushCache(int operation)
{
    (void)operation;
}

void ee_iFlushCache(int operation)
{
    (void)operation;
}

void *ee_SetDebugHandler(int cause, void (*handler)(void))
{
    (void)cause;
    (void)handler;
    return NULL;
}

uint32_t ee_iGetCop0(int reg)
{
    (void)reg;
    return 0;
}

/* EE heap. newlib's malloc aligns to 8 bytes; 16 keeps quadword loads of
 * the game's structures aligned too. */
#define HEAP_GRANULE 16u

static struct {
    int ready;
    uint32_t size;
    SdkAlloc alloc;
    SdkBlock blocks[EE_HEAP_MAX_BLOCKS];
} heap;

int ee_heap_init(uint32_t size)
{
    if (heap.ready || !arena_base_ptr)
        return -1;
    if (size == 0)
        size = EE_HEAP_DEFAULT_SIZE;
    if (size > ARENA_HOST_SIZE || arena_commit(EE_HEAP_BASE, size) != ARENA_OK)
        return -1;
    sdk_alloc_init(&heap.alloc, EE_HEAP_BASE, EE_HEAP_BASE + size, HEAP_GRANULE, heap.blocks, EE_HEAP_MAX_BLOCKS);
    heap.size = size;
    heap.ready = 1;
    return 0;
}

void ee_heap_shutdown(void)
{
    if (heap.ready && arena_base_ptr)
        arena_decommit(EE_HEAP_BASE, heap.size);
    memset(&heap, 0, sizeof(heap));
}

void *ee_memalign(size_t align, size_t size)
{
    uint32_t at;

    if (!heap.ready || size > heap.size || align > heap.size)
        return NULL;
    if (align < HEAP_GRANULE)
        align = HEAP_GRANULE;
    at = sdk_alloc(&heap.alloc, size ? (uint32_t)size : 1u, (uint32_t)align, 0);
    return at ? arena_ptr(at) : NULL;
}

void *ee_malloc(size_t size)
{
    return ee_memalign(HEAP_GRANULE, size);
}

void ee_free(void *p)
{
    if (!p || !heap.ready)
        return;
    sdk_free(&heap.alloc, arena_offset(p));
}

uint32_t ee_heap_free_total(void)
{
    return heap.ready ? sdk_alloc_free_total(&heap.alloc) : 0;
}
