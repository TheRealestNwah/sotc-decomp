/*
 * Building blocks for the C translations of the VU1 microprograms
 * (vu1_mc_*.c, docs/vu1-microprograms.md). Each one spells out a VU
 * operation the way the hardware rounds it, so a translation that calls them
 * in the microprogram's order gives the same bits as the reference
 * interpreter. Data memory addresses are in qwords and wrap at 1024, as on
 * VU1.
 */
#ifndef SOTC_PORT_RENDER_VU1_MC_UTIL_H
#define SOTC_PORT_RENDER_VU1_MC_UTIL_H

#include "vu1.h"
#include "vu1_ops.h"

#include <string.h>

typedef union vu1_reg vu1_vec;

enum { VX = 0, VY = 1, VZ = 2, VW = 3 };

/* A dest mask as in VU assembly: bit 3 = x ... bit 0 = w. */
enum { MX = 8, MY = 4, MZ = 2, MW = 1, MXY = 12, MXYZ = 14, MZW = 3, MXYZW = 15 };

static inline vu1_vec vu1_ld(const struct vu1 *vu, uint32_t qw)
{
    vu1_vec v;
    memcpy(v.u, vu->mem + (qw & 0x3FFu) * 16u, 16);
    return v;
}

/* LQ with a dest mask: only the masked fields of `v` change. */
static inline void vu1_ld_mask(const struct vu1 *vu, uint32_t qw, vu1_vec *v, unsigned mask)
{
    vu1_vec m = vu1_ld(vu, qw);
    for (int i = 0; i < 4; i++)
        if (mask & (8u >> i))
            v->u[i] = m.u[i];
}

static inline void vu1_st(struct vu1 *vu, uint32_t qw, vu1_vec v, unsigned mask)
{
    uint8_t *p = vu->mem + (qw & 0x3FFu) * 16u;
    for (int i = 0; i < 4; i++)
        if (mask & (8u >> i))
            memcpy(p + 4 * i, &v.u[i], 4);
}

/* ILW: the low 16 bits of one field. */
static inline uint16_t vu1_ilw(const struct vu1 *vu, uint32_t qw, int field)
{
    const uint8_t *p = vu->mem + (qw & 0x3FFu) * 16u + 4 * field;
    return (uint16_t)(p[0] | p[1] << 8);
}

/* ISW: a VI register zero-extended into one 32-bit field. */
static inline void vu1_isw(struct vu1 *vu, uint32_t qw, int field, uint16_t value)
{
    uint32_t v = value;
    memcpy(vu->mem + (qw & 0x3FFu) * 16u + 4 * field, &v, 4);
}

/* MULAx/MADDAy/MADDAz/MADDw: m[0]*v.x + m[1]*v.y + m[2]*v.z + m[3]*v.w, accumulated in that order. */
static inline vu1_vec vu1_xform(const vu1_vec *m, vu1_vec v)
{
    vu1_vec r;
    for (int i = 0; i < 4; i++) {
        float acc = m[0].f[i] * v.f[0];
        acc = acc + m[1].f[i] * v.f[1];
        acc = acc + m[2].f[i] * v.f[2];
        r.f[i] = acc + m[3].f[i] * v.f[3];
    }
    return r;
}

/* The same with MADDw by VF00 (w taken as 1.0). */
static inline vu1_vec vu1_xform1(const vu1_vec *m, vu1_vec v)
{
    vu1_vec r;
    for (int i = 0; i < 4; i++) {
        float acc = m[0].f[i] * v.f[0];
        acc = acc + m[1].f[i] * v.f[1];
        acc = acc + m[2].f[i] * v.f[2];
        r.f[i] = acc + m[3].f[i] * 1.0f;
    }
    return r;
}

static inline vu1_vec vu1_vitof(vu1_vec v, int shift)
{
    vu1_vec r;
    for (int i = 0; i < 4; i++)
        r.f[i] = vu1_itof((int32_t)v.u[i], shift);
    return r;
}

static inline vu1_vec vu1_vftoi(vu1_vec v, int shift)
{
    vu1_vec r;
    for (int i = 0; i < 4; i++)
        r.u[i] = (uint32_t)vu1_ftoi(v.f[i], shift);
    return r;
}

/* CLIP: shifts this vertex's judgement into the clipping flag. */
static inline void vu1_clip(struct vu1 *vu, vu1_vec v)
{
    vu->clip = ((vu->clip << 6) | vu1_clip_bits(v.f[0], v.f[1], v.f[2], v.f[3])) & 0xFFFFFFu;
}

/* FCOR with ~mask: every bit of `mask` is set in the clipping flag. */
static inline int vu1_clip_all(const struct vu1 *vu, uint32_t mask)
{
    return (vu->clip & mask) == mask;
}

/* MFIR: a VI register sign-extended into a 32-bit field. */
static inline uint32_t vu1_mfir(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

#endif
