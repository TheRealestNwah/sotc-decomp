/*
 * A VU1 reference interpreter and disassembler, used to check the Render
 * translator's hand-written C versions of the game's VU1 microprograms
 * (docs/vu1-microprograms.md). It is a test oracle, not part of the port's
 * frame path: the port runs the C translations.
 *
 * It executes one instruction pair per cycle and models the timing that
 * scheduled VU code depends on (VU User's Manual, chapter 4 and 6):
 * - FMAC results (upper pipe, and the lower pipe's register moves and loads)
 *   arrive 4 cycles after issue; reading a field still in flight stalls.
 * - MAC, status and clipping flags arrive with the same 4-cycle latency and
 *   never stall: a flag read sees the newest result already arrived.
 * - Q arrives 7 cycles after DIV/SQRT, 13 after RSQRT; P after the EFU's
 *   latency. Reading Q or P never stalls (WAITQ/WAITP and a second DIV or
 *   EFU op do; WAITQ stalls its whole pair, so the upper
 *   instruction beside it sees the new Q). The I bit loads I after the upper instruction beside it
 *   has read the old value, as in PCSX2.
 * - A conditional branch or jump that reads a VI register written by the
 *   immediately preceding integer instruction sees the old value, as PCSX2
 *   does (and documents as tested on hardware). As in PCSX2, a write by a
 *   flag-reading instruction (FCAND and the like) and a branch whose pair
 *   stalls are exempt.
 * - XGKICK sends the GIF packet at the given address when it issues.
 *
 * Floats are native IEEE singles (ADR 0018) with no FMA contraction, so the
 * interpreter and a C translation that does the same operations in the same
 * order agree bit for bit. PS2 float clamping is not modelled.
 */
#ifndef SOTC_PORT_RENDER_VU1_H
#define SOTC_PORT_RENDER_VU1_H

#include <stddef.h>
#include <stdint.h>

#define VU1_MEM_SIZE 0x4000u   /* data memory, 1024 qwords */
#define VU1_MICRO_SIZE 0x4000u /* micro memory, 2048 instruction pairs */

/* Called for every XGKICK with the packet (up to and including its EOP tag's data). */
typedef void (*vu1_kick_fn)(void *ctx, const uint8_t *packet, size_t size);

union vu1_reg {
    float f[4]; /* x, y, z, w */
    uint32_t u[4];
};

struct vu1_pending_flags {
    uint64_t ready;
    uint32_t mac, status; /* status: the non-sticky Z/S/U/O bits */
};

struct vu1 {
    union vu1_reg vf[32];
    union vu1_reg acc;
    uint16_t vi[16];
    float q, p, i, r;
    uint32_t mac, status, clip;
    uint32_t top, itop; /* VIF1 TOP/ITOP, read by XTOP/XITOP */
    uint32_t tpc;       /* where MSCNT resumes: the pair after the last E bit's delay slot */
    uint8_t mem[VU1_MEM_SIZE];
    uint8_t micro[VU1_MICRO_SIZE];

    vu1_kick_fn kick;
    void *kick_ctx;

    /* Pipeline state (see the header comment). */
    uint64_t cycle;
    uint64_t vf_ready[32][4];
    struct vu1_pending_flags flags_q[16];
    unsigned flags_head, flags_count;
    uint64_t clip_ready[8];
    uint32_t clip_value[8];
    unsigned clip_head, clip_count;
    float q_next, p_next;
    uint64_t q_ready, p_ready;
    int q_pending, p_pending;

    /* Statistics, for tests and for noticing timing-sensitive code. */
    uint64_t executed;      /* instruction pairs executed */
    uint64_t vi_branch_old; /* branches that read a VI register's old value */
    uint64_t unknown;       /* undecodable instructions (executed as NOP) */
};

/* Clears registers, memory, flags and the pipeline (VF0 = (0,0,0,1)). */
void vu1_reset(struct vu1 *vu);

/* Clears the pipeline state only, as between two microprogram calls. */
void vu1_reset_pipeline(struct vu1 *vu);

/*
 * Runs from instruction pair `pc` (the MSCAL operand: an address in 8-byte
 * units) until an E-bit instruction and its delay slot have executed.
 * Returns 0, or -1 if `max_pairs` instruction pairs ran without ending.
 * On return every result in flight has arrived.
 */
int vu1_run(struct vu1 *vu, uint32_t pc, uint64_t max_pairs);

/* MSCNT: runs from `tpc`, where the last program ended. */
int vu1_continue(struct vu1 *vu, uint64_t max_pairs);

/*
 * Size in bytes of the GIF packet at `addr` (a byte address into data
 * memory): every GIF tag and its data up to the tag with EOP set. Wraps at
 * the end of data memory. Returns 0 if no EOP is found within data memory.
 */
size_t vu1_gif_packet_size(const uint8_t *mem, uint32_t addr);

/* XGKICK: sends the GIF packet at `qword` (a data memory address in qwords) to the kick callback. */
void vu1_xgkick(struct vu1 *vu, uint32_t qword);

/* Disassembles one instruction pair at `pc` (8-byte units) into `out`. */
void vu1_disasm(uint64_t pair, uint32_t pc, char *out, size_t size);

/* Reads the instruction pair at `pc` from micro memory. */
uint64_t vu1_fetch(const struct vu1 *vu, uint32_t pc);

#endif
