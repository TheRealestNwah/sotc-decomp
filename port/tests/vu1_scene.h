/*
 * Scene generation for the VU1 microprogram tests (test_vu1_mc_*.c): the
 * constant area the rigid and skinned sets share (vu1_mc_common.h), GIF
 * tags and matrices.
 */
#ifndef SOTC_PORT_TESTS_VU1_SCENE_H
#define SOTC_PORT_TESTS_VU1_SCENE_H

#include "vu1_compare.h"
#include "vu1_mc_util.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static inline void put_vec(struct vu1 *vu, uint32_t qw, float x, float y, float z, float w)
{
    vu1_vec v = { { x, y, z, w } };
    vu1_st(vu, qw, v, MXYZW);
}

static inline void put_ints(struct vu1 *vu, uint32_t qw, uint32_t x, uint32_t y, uint32_t z, uint32_t w)
{
    vu1_vec v;
    v.u[0] = x;
    v.u[1] = y;
    v.u[2] = z;
    v.u[3] = w;
    vu1_st(vu, qw, v, MXYZW);
}

/* GIF tag: NLOOP n with EOP, PRE + PRIM, PACKED with NREG registers; w = an output address. */
static inline void put_tag(struct vu1 *vu, uint32_t qw, uint32_t nloop, uint32_t prim, uint32_t nreg, uint32_t regs,
                    uint32_t out)
{
    uint64_t lo = nloop | 1u << 15 | (uint64_t)1 << 46 | (uint64_t)prim << 47 | (uint64_t)nreg << 60;
    put_ints(vu, qw, (uint32_t)lo, (uint32_t)(lo >> 32), regs, out);
}

/*
 * The constant area: a pinhole camera looking down +z. Screen: 2048 +
 * 400 x / z; clip test: |x|, |y| <= z with z in 1..(far); clipping matrix
 * the same with a guard band. `jitter` perturbs every matrix entry a little
 * so the arithmetic is not too regular.
 */
static inline void setup_constants(struct vu1 *vu, float jitter)
{
    float j[4][4];
    for (int c = 0; c < 4; c++)
        for (int r = 0; r < 4; r++)
            j[c][r] = jitter ? rngf(-jitter, jitter) : 0.0f;
    /* screen, columns for x, y, z, w */
    put_vec(vu, 0x3C0, 400 + j[0][0], j[0][1], j[0][2], j[0][3]);
    put_vec(vu, 0x3C1, j[1][0], 400 + j[1][1], j[1][2], j[1][3]);
    put_vec(vu, 0x3C2, 2048 + j[2][0], 2048 + j[2][1], 100 + j[2][2], 1);
    put_vec(vu, 0x3C3, j[3][0], j[3][1], 65536 + j[3][2], j[3][3]);
    /* clip test: x, y, z - 6 against w = z (inside when |z - 6| <= z, z >= 3) */
    put_vec(vu, 0x3C4, 1, 0, 0, 0);
    put_vec(vu, 0x3C5, 0, 1, 0, 0);
    put_vec(vu, 0x3C6, j[2][0] * 0.01f, 0, 1, 1);
    put_vec(vu, 0x3C7, 0, 0, -6, 0);
    /* clipping: a guard band 1.25 times wider */
    put_vec(vu, 0x3C8, 0.8f, 0, 0, 0);
    put_vec(vu, 0x3C9, 0, 0.8f, 0, 0);
    put_vec(vu, 0x3CA, 0, 0, 1, 1);
    put_vec(vu, 0x3CB, 0, 0, -6, 0);
    /* constants: fog scale, alpha scale, -, fog base */
    put_vec(vu, 0x3D0, -900.0f + j[0][0], 0.5f, 7.0f, 300.0f);
    /* light directions (rows of three lights plus ambient) and colours */
    put_vec(vu, 0x3D8, 0.6f, -0.3f, 0.2f, 0);
    put_vec(vu, 0x3D9, 0.5f, 0.8f, -0.4f, 0);
    put_vec(vu, 0x3DA, -0.6f, 0.5f, 0.9f, 0);
    put_vec(vu, 0x3DB, 0.1f, 0.2f, 0.3f, 1);
    put_vec(vu, 0x3DC, 0.9f, 0.8f, 0.7f, 0);
    put_vec(vu, 0x3DD, 0.2f, 0.3f, 0.6f, 0);
    put_vec(vu, 0x3DE, 0.4f, 0.1f, 0.2f, 0);
    put_vec(vu, 0x3DF, 0.3f, 0.3f, 0.35f, 1);
    put_vec(vu, 0x3E4, 0, 0.75f, 3.0f, 0);
    /* tags for clipped polygons: triangle fans */
    put_tag(vu, 0x3F0, 0, 0x5D, 3, 0x412, 0);
    put_tag(vu, 0x3F1, 0, 0x15D, 3, 0x412, 0);
    put_ints(vu, 0x3F2, 0x41000000u, 0x42000000u, 0x43000000u, 0);
    put_ints(vu, 0x3F3, 0, 1, 0, 0);
    /* register packets: A+D, one register each */
    put_tag(vu, 0x3F4, 1, 0, 1, 0xE, 0);
    put_ints(vu, 0x3F5, 0x12345678u, 0x9ABCDEF0u, 0x06, 0);
    put_tag(vu, 0x3F6, 1, 0, 1, 0xE, 0);
    put_ints(vu, 0x3F7, 0x0FEDCBA9u, 0x87654321u, 0x07, 0);
}

/* A local matrix: a small rotation about y and a translation. */
static inline void put_local_matrix(struct vu1 *vu, uint32_t qw, float angle, float tx, float ty, float tz)
{
    float c = cosf(angle), s = sinf(angle);
    put_vec(vu, qw, c, 0, -s, 0);
    put_vec(vu, qw + 1, 0, 1, 0, 0);
    put_vec(vu, qw + 2, s, 0, c, 0);
    put_vec(vu, qw + 3, tx, ty, tz, 1);
}

/* A reset VU that logs its kicks into `kicks` (for the CI checks). */
static inline struct vu1 *fresh_vu(struct kick_log *kicks)
{
    struct vu1 *vu = calloc(1, sizeof(*vu));
    if (!vu)
        abort();
    vu1_reset(vu);
    memset(kicks, 0, sizeof(*kicks));
    vu->kick = kick_log_add;
    vu->kick_ctx = kicks;
    return vu;
}

/* The k-th kicked packet's qword q, as four words. */
static inline const uint32_t *kicked(const struct kick_log *kicks, int k, int q, uint32_t *size)
{
    size_t pos = 0;
    uint32_t n = 0;
    for (int i = 0; i <= k; i++) {
        memcpy(&n, kicks->data + pos, 4);
        if (i < k)
            pos += 4 + n;
    }
    *size = n;
    return (const uint32_t *)(kicks->data + pos + 4 + 16 * q);
}

#endif
