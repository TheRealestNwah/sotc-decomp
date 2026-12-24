/*
 * Runs a C translation of a VU1 microprogram next to the reference
 * interpreter on the original microcode (local only: the microcode comes
 * from the owner's MANAGER.XFF) and compares what they leave behind:
 * every XGKICK packet, all of data memory, the registers that live across
 * calls, the clipping flag and the MSCNT resume point.
 */
#ifndef SOTC_PORT_TESTS_VU1_COMPARE_H
#define SOTC_PORT_TESTS_VU1_COMPARE_H

#include "check.h"
#include "vu1.h"
#include "vu1_mc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct kick_log {
    uint8_t *data;
    size_t size, cap;
    int count;
};

static void kick_log_add(void *ctx, const uint8_t *packet, size_t size)
{
    struct kick_log *k = ctx;
    if (k->size + size + 4 > k->cap) {
        size_t cap = k->cap ? k->cap * 2 : 1 << 16;
        while (cap < k->size + size + 4)
            cap *= 2;
        uint8_t *p = realloc(k->data, cap);
        if (!p)
            abort();
        k->data = p;
        k->cap = cap;
    }
    uint32_t n = (uint32_t)size;
    memcpy(k->data + k->size, &n, 4);
    memcpy(k->data + k->size + 4, packet, size);
    k->size += size + 4;
    k->count++;
}

/* A deterministic generator for test data. */
static uint32_t rng_state = 12345;

static uint32_t rng(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static float rngf(float lo, float hi)
{
    return lo + (hi - lo) * (float)(rng() & 0xFFFFFF) / 16777216.0f;
}

/* Equal bytes, or both words NaN as x86 reads them. Which operand's payload a
 * NaN result keeps depends on the order the compiler picks, and the PS2 has no
 * NaN, so neither is more right; integer words run through arithmetic make them. */
static int vu1_same(const void *a, const void *b, size_t size)
{
    const uint8_t *x = a, *y = b;
    for (size_t i = 0; i < size; i += 4) {
        uint32_t u, v;
        memcpy(&u, x + i, 4);
        memcpy(&v, y + i, 4);
        if (u != v && ((u & 0x7FFFFFFFu) <= 0x7F800000u || (v & 0x7FFFFFFFu) <= 0x7F800000u))
            return 0;
    }
    return 1;
}

struct vu1_pair {
    struct vu1 *ref, *c;
    struct kick_log ref_kicks, c_kicks;
    uint32_t live_vf; /* bit n: VFn lives across calls and is compared */
    uint16_t live_vi; /* bit n: VIn lives across calls and is compared */
    int scramble;     /* before each step, fill the translation's other VF and VI registers, ACC and I with garbage */
    int steps, mismatches;
};

static int vu1_pair_init(struct vu1_pair *p, const char *manager_xff, int set, uint32_t live_vf)
{
    memset(p, 0, sizeof(*p));
    size_t size;
    uint8_t *xff = vu1_mc_read_file(manager_xff, &size);
    if (!xff)
        return 0;
    p->ref = calloc(1, sizeof(struct vu1));
    p->c = calloc(1, sizeof(struct vu1));
    if (!p->ref || !p->c)
        abort();
    vu1_reset(p->ref);
    const uint8_t *packet;
    size_t packet_size;
    int ok = vu1_mc_find(xff, size, set, &packet, &packet_size) == 0 &&
             vu1_mc_upload(packet, packet_size, p->ref->micro) > 0;
    free(xff);
    if (!ok)
        return 0;
    p->ref->kick = kick_log_add;
    p->ref->kick_ctx = &p->ref_kicks;
    p->live_vf = live_vf;
    *p->c = *p->ref;
    p->c->kick_ctx = &p->c_kicks;
    return 1;
}

static void vu1_pair_free(struct vu1_pair *p)
{
    free(p->ref);
    free(p->c);
    free(p->ref_kicks.data);
    free(p->c_kicks.data);
}

static void vu1_pair_set_top(struct vu1_pair *p, uint32_t top)
{
    p->ref->top = p->c->top = top;
}

/* Compares the two after a step; reports the first few differences. */
static int vu1_pair_compare(struct vu1_pair *p, const char *what)
{
    int bad = 0;
    char where[160];
    snprintf(where, sizeof(where), "step %d (%s)", p->steps, what);
    if (p->ref_kicks.count != p->c_kicks.count || p->ref_kicks.size != p->c_kicks.size ||
        !vu1_same(p->ref_kicks.data, p->c_kicks.data, p->ref_kicks.size)) {
        fprintf(stderr, "%s: kicks differ: %d packets, %zu bytes vs %d, %zu\n", where, p->ref_kicks.count,
                p->ref_kicks.size, p->c_kicks.count, p->c_kicks.size);
        size_t n = p->ref_kicks.size < p->c_kicks.size ? p->ref_kicks.size : p->c_kicks.size;
        for (size_t i = 0; i < n; i++)
            if (p->ref_kicks.data[i] != p->c_kicks.data[i]) {
                fprintf(stderr, "  first difference at byte %zu of the kick log\n", i);
                break;
            }
        bad++;
    }
    for (uint32_t q = 0; q < VU1_MEM_SIZE / 16; q++) {
        if (!vu1_same(p->ref->mem + q * 16, p->c->mem + q * 16, 16)) {
            const uint32_t *a = (const uint32_t *)(p->ref->mem + q * 16), *b = (const uint32_t *)(p->c->mem + q * 16);
            if (bad < 8)
                fprintf(stderr, "%s: mem %03X: %08X %08X %08X %08X vs %08X %08X %08X %08X\n", where, q, a[0], a[1], a[2],
                        a[3], b[0], b[1], b[2], b[3]);
            bad++;
        }
    }
    for (int r = 1; r < 32; r++) {
        if (!(p->live_vf >> r & 1u))
            continue;
        if (!vu1_same(&p->ref->vf[r], &p->c->vf[r], 16)) {
            const uint32_t *a = p->ref->vf[r].u, *b = p->c->vf[r].u;
            fprintf(stderr, "%s: VF%02d: %08X %08X %08X %08X vs %08X %08X %08X %08X\n", where, r, a[0], a[1], a[2], a[3],
                    b[0], b[1], b[2], b[3]);
            bad++;
        }
    }
    for (int r = 1; r < 16; r++) {
        if ((p->live_vi >> r & 1u) && p->ref->vi[r] != p->c->vi[r]) {
            fprintf(stderr, "%s: VI%02d: %04X vs %04X\n", where, r, p->ref->vi[r], p->c->vi[r]);
            bad++;
        }
    }
    if (p->ref->clip != p->c->clip) {
        fprintf(stderr, "%s: clip flag %06X vs %06X\n", where, p->ref->clip, p->c->clip);
        bad++;
    }
    if (p->ref->tpc != p->c->tpc) {
        fprintf(stderr, "%s: tpc %03X vs %03X\n", where, p->ref->tpc, p->c->tpc);
        bad++;
    }
    p->steps++;
    if (bad) {
        p->mismatches++;
        check_failures++;
    }
    /* Start the next step from identical state, so one difference is reported once. */
    *p->c = *p->ref;
    p->c->kick_ctx = &p->c_kicks;
    p->c_kicks.size = p->ref_kicks.size;
    p->c_kicks.count = p->ref_kicks.count;
    if (p->c_kicks.cap < p->ref_kicks.size) {
        p->c_kicks.data = realloc(p->c_kicks.data, p->ref_kicks.cap);
        p->c_kicks.cap = p->ref_kicks.cap;
    }
    memcpy(p->c_kicks.data, p->ref_kicks.data, p->ref_kicks.size);
    if (p->scramble) {
        /* A translation that reads a register it does not keep gets garbage, not the interpreter's value. */
        for (int r = 1; r < 32; r++)
            if (!(p->live_vf >> r & 1u))
                for (int i = 0; i < 4; i++)
                    p->c->vf[r].u[i] = 0x7F8A5A5Au ^ (uint32_t)(r * 4 + i) * 0x9E3779B9u;
        for (int i = 0; i < 4; i++)
            p->c->acc.u[i] = 0x7FC0DEADu;
        p->c->i = 1234.5f;
        if (p->live_vi) /* sets that keep VI registers say which; the rest get garbage too */
            for (int r = 1; r < 16; r++)
                if (!(p->live_vi >> r & 1u))
                    p->c->vi[r] = (uint16_t)(0xA5A5u ^ (unsigned)r * 0x3C3Bu);
    }
    return bad == 0;
}

/* A translation's two entry points (vu1_mc_<set>_call and _continue). */
struct vu1_translation {
    void (*call)(struct vu1 *vu, uint32_t addr);
    void (*cont)(struct vu1 *vu);
};

/* MSCAL on both, then compare. */
static void vu1_pair_call(struct vu1_pair *p, const struct vu1_translation *t, uint32_t addr, const char *what)
{
    vu1_run(p->ref, addr, 2000000);
    t->call(p->c, addr);
    vu1_pair_compare(p, what);
}

/* MSCNT on both, then compare. */
static void vu1_pair_continue(struct vu1_pair *p, const struct vu1_translation *t, const char *what)
{
    vu1_continue(p->ref, 2000000);
    t->cont(p->c);
    vu1_pair_compare(p, what);
}

/* Copies the scene written into the reference VU's memory to the translation's. */
static void vu1_pair_sync_memory(struct vu1_pair *p)
{
    memcpy(p->c->mem, p->ref->mem, VU1_MEM_SIZE);
}

#endif
