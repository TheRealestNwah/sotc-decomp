/*
 * The game's 4 GB memory arena (ADR 0015).
 *
 * The Native port reserves one 4 GB block of address space at boot and keeps
 * all game memory inside it, so a 32-bit value stored in game data or in a
 * structure that mirrors it can still be a pointer: it is an offset from the
 * arena base. Offsets are the PS2's own canonical addresses, which means
 * pointers the game fixes up inside asset data stay valid unchanged:
 *
 *   0x00000000-0x01FFFFFF  EE RAM (32 MB), committed by arena_init
 *   0x02000000-0x1FFFFFFF  Host region: free for port-side allocations,
 *                          committed on demand with arena_commit
 *   0x70000000-0x70003FFF  scratchpad (16 KB), committed by arena_init
 *
 * Everything else stays reserved but inaccessible, so a stray access faults.
 * The EE's mirrors of RAM (kseg0 at 0x80000000, kseg1 at 0xA0000000, uncached
 * at 0x20000000 and uncached-accelerated at 0x30000000) are not mapped as
 * aliases: arena_ps2_to_offset folds them onto the canonical offset instead.
 * Hardware registers (0x10000000, 0x12000000) are not part of the arena;
 * Game code that touches them goes behind the build macro (ADR 0011).
 *
 * Offset 0 is the null pointer in both directions, as it is in game data.
 *
 * There is one arena per process, because Game code converts offsets without
 * passing a handle around.
 */
#ifndef SOTC_PORT_ARENA_H
#define SOTC_PORT_ARENA_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ARENA_SIZE (UINT64_C(1) << 32)

#define ARENA_EE_RAM_BASE 0x00000000u
#define ARENA_EE_RAM_SIZE 0x02000000u
#define ARENA_HOST_BASE 0x02000000u
#define ARENA_HOST_SIZE 0x1E000000u
#define ARENA_SCRATCHPAD_BASE 0x70000000u
#define ARENA_SCRATCHPAD_SIZE 0x00004000u

/* Commit granularity: offsets and sizes passed to arena_commit and
 * arena_decommit are rounded out to this. */
#define ARENA_PAGE_SIZE 0x10000u

typedef enum ArenaStatus {
    ARENA_OK = 0,
    ARENA_ERR_RESERVE,  /* the OS refused the 4 GB reservation */
    ARENA_ERR_COMMIT,   /* the OS refused to commit pages */
    ARENA_ERR_STATE,    /* already initialized, or not initialized */
    ARENA_ERR_RANGE     /* a range outside the arena */
} ArenaStatus;

/* Host address of offset 0, or NULL before arena_init. Exposed so the
 * conversions below inline to one add. */
extern unsigned char *arena_base_ptr;

/* Reserves the arena and commits EE RAM and the scratchpad, zero-filled. */
ArenaStatus arena_init(void);

/* Releases the whole arena. Every pointer into it becomes invalid. */
void arena_shutdown(void);

/* Makes [offset, offset + size) readable and writable. New pages read as
 * zero; pages already committed keep their contents. */
ArenaStatus arena_commit(uint32_t offset, uint32_t size);

/* Returns [offset, offset + size) to the reserved state. Its contents are
 * lost and accessing it faults. */
ArenaStatus arena_decommit(uint32_t offset, uint32_t size);

/* Whether every byte of [offset, offset + size) is committed. */
int arena_is_committed(uint32_t offset, uint32_t size);

/* Whether p points into the arena (committed or not). */
static inline int arena_contains(const void *p)
{
    uintptr_t base = (uintptr_t)arena_base_ptr;
    return arena_base_ptr != NULL && (uintptr_t)p >= base && (uintptr_t)p - base < ARENA_SIZE;
}

/* Offset to host pointer; offset 0 gives NULL. */
static inline void *arena_ptr(uint32_t offset)
{
    return offset ? (void *)(arena_base_ptr + offset) : NULL;
}

/* Host pointer to offset; NULL gives 0. p must point into the arena
 * (checked with an abort, since a truncated pointer would corrupt game data
 * silently). */
uint32_t arena_offset(const void *p);

/* Folds an EE virtual address onto its arena offset: RAM mirrors map to the
 * canonical RAM offset, and the scratchpad maps to itself. Returns 1 and
 * stores the offset, or returns 0 for addresses outside RAM and the
 * scratchpad (hardware registers, BIOS, unmapped space). */
int arena_ps2_to_offset(uint32_t address, uint32_t *offset);

#ifdef __cplusplus
}
#endif

#endif
