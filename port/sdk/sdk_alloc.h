/*
 * A first-fit range allocator over a span of 32-bit addresses, shared by the
 * IOP heap (sdk_sif.c) and the EE heap (sdk_kernel.c). It hands out
 * addresses only; the blocks' bookkeeping lives outside the memory they
 * describe, so game data never sits next to allocator headers it could
 * overwrite.
 */
#ifndef SOTC_PORT_SDK_ALLOC_H
#define SOTC_PORT_SDK_ALLOC_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SdkBlock {
    uint32_t addr, size;
} SdkBlock;

typedef struct SdkAlloc {
    uint32_t base, end; /* the span [base, end) */
    uint32_t granule;   /* sizes round up to this; a power of two */
    SdkBlock *blocks;   /* sorted by address */
    int count, max;
} SdkAlloc;

/* Uses `blocks` (room for `max`) as the block table. */
void sdk_alloc_init(SdkAlloc *a, uint32_t base, uint32_t end, uint32_t granule, SdkBlock *blocks, int max);

/* Frees every block. */
void sdk_alloc_reset(SdkAlloc *a);

/* Lowest (top 0) or highest (top 1) free address of `size` bytes, aligned to
 * `align` (a power of two, at least the granule); 0 if none. */
uint32_t sdk_alloc(SdkAlloc *a, uint32_t size, uint32_t align, int top);

/* Exactly at `addr`, which must be granule-aligned; 0 if taken. */
uint32_t sdk_alloc_at(SdkAlloc *a, uint32_t addr, uint32_t size);

/* Frees the block starting at `addr`. Returns its size, or 0 if no block
 * starts there. */
uint32_t sdk_free(SdkAlloc *a, uint32_t addr);

/* The size of the block starting at `addr`, or 0. */
uint32_t sdk_block_size(const SdkAlloc *a, uint32_t addr);

uint32_t sdk_alloc_free_total(const SdkAlloc *a);

#ifdef __cplusplus
}
#endif

#endif
