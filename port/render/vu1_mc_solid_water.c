/*
 * MC_SOLID_WATER and MC_SOLID_WATER_REFRACT, the VU1 microprogram sets for
 * water surfaces (MicroCode[1] and [2]), translated by hand from the
 * microcode (docs/vu1-microprograms.md). The two differ only in how a
 * vertex's colour is made, so they share this file.
 *
 * MC_SOLID's data memory map and entries for constants and matrices, and
 * one draw mode. A batch vertex is 3 qwords: position, an unused qword, and
 * colour (integers). The texture coordinates are screen positions: x and y
 * after the divide by w, minus 0x3D2 x and y, times 0x3D2 z and w, with
 * Q 1, for a texture of what was drawn behind the water. Clipped triangles
 * go through the triangle clipper (vu1_mc_clip_polygon) with position and
 * colour only, and are sent with texture coordinates made the same way.
 *
 * MC_SOLID_WATER fades the water by the view angle: alpha is scaled by
 * 0x3F3 w / 128 and by 0.2 + 0.8 (1 - |n . up|), where n is the direction
 * from the model's origin to the vertex in the space of the local matrix
 * kept at 0x3CC, and up that matrix's second row (plus w 1). It reloads that
 * matrix into VF13-VF16 for every vertex. MC_SOLID_WATER_REFRACT sends
 * every vertex grey (128, 128, 128) with its own alpha.
 *
 * Only VF01-VF17 live across calls: every other register an entry reads is
 * written first.
 */
#include "vu1_mc_solid_water.h"

#include "vu1_mc_common.h"

enum { MEM_SCREEN_UV = 0x3D2 }; /* x, y: subtracted from the screen position; z, w: then multiplied */

/* Texture coordinates from a screen position: ((x - c.x) c.z, (y - c.y) c.w, 1, 0). */
static vu1_vec screen_uv(vu1_vec xyz, vu1_vec c)
{
    vu1_vec st = { { xyz.f[VX] - c.f[VX], xyz.f[VY] - c.f[VY], 1.0f, 0.0f } };
    st.f[VX] = st.f[VX] * c.f[VZ];
    st.f[VY] = st.f[VY] * c.f[VW];
    return st;
}

/* The screen position times Q, w the clamped fog. */
static vu1_vec screen_xyzf(const struct vu1 *vu, vu1_vec scr)
{
    float q = vu1_div(1.0f, scr.f[VW]);
    vu1_vec xyzf = { { scr.f[VX] * q, scr.f[VY] * q, scr.f[VZ] * q, 0.0f } };
    xyzf.f[VW] = vu1_mc_fog_clamped(vu1_mc_fog_base(vu) + K.f[VX] * q);
    return xyzf;
}

/*
 * MC_SOLID_WATER's alpha scale: 0x3F3 w / 128 times the view-angle term
 * 0.2 + 0.8 (1 - |n . up|), n the normalised local-space position.
 */
static float water_fade(struct vu1 *vu, vu1_vec pos)
{
    vu1_vec *local = &vu->vf[13]; /* VF13-16: the local matrix, reloaded for every vertex */
    for (int i = 0; i < 4; i++)
        local[i] = vu1_ld(vu, (uint32_t)(MEM_LOCAL + i));
    float fade = vu1_itof((int32_t)vu1_ld(vu, MEM_MODE).u[VW], 0);
    vu1_vec p = vu1_xform1(local, pos);
    fade = fade * 0.0078125f; /* MULi.w, I = 1/128 */
    float sx = p.f[VX] * p.f[VX], sy = p.f[VY] * p.f[VY], sz = p.f[VZ] * p.f[VZ];
    sx = sx + sz;
    sx = sx + sy;
    float r = vu1_rsqrt(1.0f, sx);
    /* up = local[1] + (0, 0, 0, 1), through the matrix on (0, 1, 0, 1) */
    vu1_vec axis = { { 0.0f, 1.0f, 0.0f, 1.0f } }, up;
    for (int i = 0; i < 4; i++) {
        float acc = local[0].f[i] * axis.f[VX];
        acc = acc + local[1].f[i] * axis.f[VY];
        acc = acc + local[2].f[i] * axis.f[VZ];
        up.f[i] = acc + vu->vf[0].f[i] * 1.0f;
    }
    const float lo = 0.200000003f; /* LOI 0.2 */
    float scale = 1.0f - lo, base = 0.0f + lo;
    float d[3];
    for (int i = 0; i < 3; i++)
        d[i] = p.f[i] * r;
    for (int i = 0; i < 3; i++)
        d[i] = d[i] * up.f[i];
    float dot = d[0] + d[2];
    dot = dot + d[1];
    float w = 1.0f - fabsf(dot);
    w = w * scale;
    w = w + base;
    return fade * w;
}

/*
 * Sends the clipped polygon in MEM_POLY_B (position and colour, `n`
 * vertices) as a fan after a lone EOP tag, with texture coordinates from
 * the screen positions. The tags are written into x only.
 */
static void emit_polygon(struct vu1 *vu, int n)
{
    uint16_t tag = MEM_CLIP_TAG, out = MEM_CLIP_TAG + 1, src = MEM_POLY_B;
    vu1_isw(vu, tag, VX, 0x8000);
    vu1_xgkick(vu, tag);
    vu1_isw(vu, tag, VX, (uint16_t)(n | 0x8000));
    vu1_vec c = vu1_ld(vu, MEM_SCREEN_UV);
    for (int i = 0; i < n; i++) {
        vu1_vec pos = vu1_ld(vu, (uint32_t)(src + 2 * i)), col = vu1_ld(vu, (uint32_t)(src + 2 * i + 1));
        vu1_vec xyzf = screen_xyzf(vu, vu1_xform(M_SCREEN, pos));
        vu1_st(vu, out, screen_uv(xyzf, c), MXYZW);
        vu1_st(vu, (uint32_t)(out + 1), vu1_vftoi(col, 0), MXYZW);
        vu1_st(vu, (uint32_t)(out + 2), vu1_vftoi(xyzf, 4), MXYZW);
        out = (uint16_t)(out + 3);
    }
    vu1_xgkick(vu, tag);
}

/*
 * L0C9: one batch. Each vertex is transformed and its colour made (see the
 * top of the file) and written back to the batch as floats. A triangle
 * with a vertex outside the clip-test box gets ADC, the near flag goes into
 * its position's w (nothing reads it), and unless it is wholly outside one
 * plane its ST w is marked for the clipper. The clipper takes every marked
 * triangle, without culling (the count it would cull by is still stored at
 * 0x3F9 x).
 */
static void batch(struct vu1 *vu, uint16_t ret, int refract)
{
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    vu1_vec c = vu1_ld(vu, MEM_SCREEN_UV);
    int16_t first_two = 2;
    uint16_t left = b.count;
    do {
        vu1_vec pos = vu1_ld(vu, in), raw = vu1_ld(vu, (uint32_t)(in + 2)), col, rgba;
        vu1_vec xyzf = screen_xyzf(vu, vu1_xform1(M_SCREEN, pos));
        vu1_clip(vu, vu1_xform1(M_CLIP, pos));
        if (refract) {
            col.f[VW] = vu1_itof((int32_t)raw.u[VW], 0);
            for (int i = 0; i < 3; i++)
                col.f[i] = 0.0f + 128.0f; /* ADDi.xyz VF20, VF00, I = 128 */
            rgba = vu1_vftoi(col, 0);
        } else {
            /* only alpha goes through floats; red, green and blue are sent as loaded */
            float alpha = water_fade(vu, pos) * vu1_itof((int32_t)raw.u[VW], 0);
            rgba = raw;
            rgba.u[VW] = (uint32_t)vu1_ftoi(alpha, 0);
            col = vu1_vitof(rgba, 0);
        }
        vu1_st(vu, (uint32_t)(in + 2), col, MXYZW);
        vu1_st(vu, (uint32_t)(out + 1), rgba, MXYZW);
        vu1_st(vu, (uint32_t)(out + 2), vu1_vftoi(xyzf, 4), MXYZW);
        vu1_st(vu, out, screen_uv(xyzf, c), MXYZW);
        first_two--;
        struct vu1_mc_mark m = vu1_mc_mark_triangle(vu, first_two);
        if (m.needs) {
            uint16_t w = vu1_ilw(vu, (uint32_t)(out + 2), VW);
            vu1_isw(vu, in, VW, m.near);
            vu1_isw(vu, (uint32_t)(out + 2), VW, (uint16_t)(w | 0x8000u));
            if (m.clip) {
                vu1_isw(vu, out, VW, 0x8000);
                b.clips++;
            }
        }
        in = (uint16_t)(in + 3);
        out = (uint16_t)(out + 3);
        left--;
    } while (left != 0);

    vu1_isw(vu, MEM_SCRATCH, VY, b.out);
    vu1_isw(vu, MEM_SCRATCH, VZ, b.clips);
    vu1_isw(vu, MEM_SCRATCH, VW, ret);
    if (b.clips) {
        left = vu1_ilw(vu, b.top, VX) & 0x7FFFu;
        vu1_isw(vu, MEM_SCRATCH, VX, left);
        out = (uint16_t)(b.out + 1);
        in = (uint16_t)(b.top + 1);
        do {
            uint16_t flag = vu1_ilw(vu, out, VW);
            out = (uint16_t)(out + 3);
            in = (uint16_t)(in + 3);
            left--;
            if (flag != 0x8000)
                continue;
            for (int k = 0; k < 3; k++) {
                uint16_t v = (uint16_t)(in - 3 * (3 - k));
                vu1_vec p = vu1_ld(vu, v);
                p.f[VW] = 1.0f; /* MOVE.w from VF00 */
                vu1_st(vu, (uint32_t)(MEM_POLY_A + 2 * k), p, MXYZW);
                vu1_st(vu, (uint32_t)(MEM_POLY_A + 2 * k + 1), vu1_ld(vu, (uint32_t)(v + 2)), MXYZW);
            }
            vu1_vec last[2];
            int n = vu1_mc_clip_polygon(vu, 3, 2, 0, last);
            if (n)
                emit_polygon(vu, n);
        } while (left != 0);
    }
    vu1_xgkick(vu, vu1_ilw(vu, MEM_SCRATCH, VY));
}

/* The draw mode's entry: the GIF tag for clipped polygons and the constants (no register packet). */
static void begin_pass(struct vu1 *vu)
{
    K = vu1_ld(vu, MEM_CONST);
    vu1_st(vu, MEM_CLIP_TAG, vu1_ld(vu, MEM_TAG1), MXYZW);
}

/* MSCAL operand -> program address, from the entry table at the start of the program (the same in both sets). */
static const uint16_t entries[0x2A] = {
    0x02A, 0x02F, 0x02F, 0x035, 0x035, 0x03C, 0x03C, 0x09B, 0x09B, 0x0A0, 0x0A0, 0x0A0, 0x0A0, 0x0A0,
    0x0A0, 0x0A0, 0x0A0, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB,
    0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x02A,
};

/* Runs from program address `pc` to the next E bit; leaves `tpc` where MSCNT resumes. */
static void run(struct vu1 *vu, uint16_t pc, int refract)
{
    switch (pc) {
    case 0x02A: /* send the GIF packet at TOP */
        vu1_xgkick(vu, vu->top & 0x3FFu);
        vu->tpc = 0x02F;
        return;
    case 0x02F: /* load the constants */
        K = vu1_ld(vu, MEM_CONST);
        vu->tpc = 0x035;
        return;
    case 0x035: /* copy the GIF tag for clipped polygons */
        vu1_st(vu, MEM_CLIP_TAG, vu1_ld(vu, MEM_TAG1), MXYZW);
        vu->tpc = 0x03C;
        return;
    case 0x03C: /* the local matrix at TOP */
        vu1_mc_load_matrices(vu);
        vu->tpc = 0x088;
        return;
    case 0x088: /* the camera matrices themselves (no local matrix) */
        vu1_mc_camera_matrices(vu);
        vu->tpc = 0x09B;
        return;
    case 0x09B: /* refresh the constants' y and z */
        vu1_ld_mask(vu, MEM_CONST2, &K, MY | MZ);
        vu->tpc = 0x0A0;
        return;

    case 0x0A0: /* one batch per MSCNT */
        begin_pass(vu);
        vu->tpc = 0x0A7;
        return;
    case 0x0A7:
        batch(vu, 0x0A9, refract);
        vu->tpc = 0x0A7;
        return;

    /*
     * The same, with two more MSCNTs after each batch that do nothing (0x0AB from the entry table;
     * 0x0BA is the same code, reached by no entry).
     */
    case 0x0AB:
    case 0x0BA:
        begin_pass(vu);
        vu->tpc = (uint16_t)(pc + 7);
        return;
    case 0x0B2:
    case 0x0C1:
        batch(vu, (uint16_t)(pc + 2), refract);
        vu->tpc = (uint16_t)(pc + 4);
        return;
    case 0x0B6:
    case 0x0C5:
        vu->tpc = (uint16_t)(pc + 2);
        return;
    case 0x0B8:
    case 0x0C7:
        vu->tpc = (uint16_t)(pc - 6);
        return;
    default:
        vu->tpc = pc; /* not a place the game starts or resumes this program */
        return;
    }
}

static uint16_t entry(uint32_t addr)
{
    addr &= 0x7FFu;
    return addr < 0x2A ? entries[addr] : (uint16_t)addr;
}

void vu1_mc_solid_water_call(struct vu1 *vu, uint32_t addr)
{
    run(vu, entry(addr), 0);
}

void vu1_mc_solid_water_continue(struct vu1 *vu)
{
    run(vu, (uint16_t)vu->tpc, 0);
}

void vu1_mc_solid_water_refract_call(struct vu1 *vu, uint32_t addr)
{
    run(vu, entry(addr), 1);
}

void vu1_mc_solid_water_refract_continue(struct vu1 *vu)
{
    run(vu, (uint16_t)vu->tpc, 1);
}
