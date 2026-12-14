/*
 * MC_SOLID, the VU1 microprogram set for rigid models (MicroCode[0]),
 * translated by hand from the microcode (docs/vu1-microprograms.md).
 *
 * The program keeps its state in VU1 registers and data memory between
 * calls, so this translation works on the same `struct vu1`: VF01-VF17 hold
 * the matrices and constants that live across calls, `tpc` the point where
 * MSCNT resumes (the same values the hardware would hold), `clip` the
 * clipping flag. Other VU registers are not kept unless an entry reads them
 * without loading them (VF24, see lit_vf24); everything else the
 * microprogram writes to data memory is written here too, scratch areas
 * included, so memory stays identical to the reference interpreter's.
 * The data memory map and the pieces MC_SOLID shares with MC_SKIN (the end
 * of a batch with its clipper, the reflection passes, the matrix entries)
 * are in vu1_mc_common.c.
 *
 * A batch vertex is 3 qwords (position, texture coordinates as 4.12 fixed
 * point, colour) for the prelit modes, 4 (position, normal, texture
 * coordinates, colour) for the lit ones, and 3 or 2 without texture. Output
 * vertices are ST/Q, RGBA and XYZF2, packed for a triangle strip; the
 * transform loops also write the converted floats back into the batch,
 * where the clipper reads them.
 */
#include "vu1_mc_solid.h"

#include "vu1_mc_common.h"

/*
 * The end of a batch (vu1_mc_batch_end). While clipping textured
 * triangles, VF05-08 hold the clipping matrix instead of the clip-test one;
 * the untextured clip passes keep the clip-test matrix. The prelit layout
 * recentres the clipped texture coordinates in the pass's wrap mode, the lit
 * one as in mode 0.
 */
static void batch_end(struct vu1 *vu, const struct vu1_mc_batch *b, uint16_t ret, int in_stride, int out_stride,
                      int textured, int flat_layout)
{
    struct vu1_mc_strip s = {
        .in_stride = in_stride,
        .out_stride = out_stride,
        .textured = textured,
        .uv_slot = in_stride == 3 ? 1 : 2,
        .col_slot = in_stride == 3 ? 2 : 3,
        .swap_matrix = 1,
        .flat_layout = flat_layout,
    };
    if (textured && in_stride == 3)
        s.mode = (int)vu1_ilw(vu, MEM_MODE, VW);
    vu1_mc_batch_end(vu, b, ret, &s);
}

/* ---- transform loops ---- */

/* L228: prelit, textured (3 qwords in: position, ST, colour). */
static void batch_prelit(struct vu1 *vu, uint16_t ret)
{
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    float fog_scale = K.f[VX];

    /* The first vertex. */
    vu1_vec pos = vu1_ld(vu, in), rgba_in = vu1_ld(vu, (uint32_t)(in + 2));
    vu1_vec scr = vu1_xform1(M_SCREEN, pos);
    vu1_vec st = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 1)), 12);
    vu1_vec clp = vu1_xform1(M_CLIP, pos);
    float q = vu1_div(1.0f, scr.f[VW]);
    vu1_st(vu, (uint32_t)(in + 1), st, MXYZW);
    vu1_st(vu, (uint32_t)(in + 2), vu1_vitof(rgba_in, 0), MXYZW);
    in = (uint16_t)(in + 3);
    st.f[VZ] = 1.0f;
    st.f[VW] = 0.0f;
    vu1_vec xyz = { { scr.f[VX] * q, scr.f[VY] * q, scr.f[VZ] * q, 0.0f } };
    st.f[VX] = st.f[VX] * q;
    st.f[VY] = st.f[VY] * q;
    st.f[VZ] = st.f[VZ] * q;
    vu1_clip(vu, clp);

    int16_t first_two = 2;
    uint16_t left = b.count;
    do {
        /* This vertex's outputs, and the next vertex's transform. */
        float fog = vu1_mc_fog_base(vu) + fog_scale * q;
        vu1_vec next_pos = vu1_ld(vu, in);
        vu1_vec next_st_in = vu1_ld(vu, (uint32_t)(in + 1));
        vu1_st(vu, (uint32_t)(out + 1), rgba_in, MXYZW);
        first_two--;
        struct vu1_mc_mark m = vu1_mc_mark_triangle(vu, first_two);
        vu1_vec next_scr = vu1_xform1(M_SCREEN, next_pos);
        vu1_vec next_rgba_in = vu1_ld(vu, (uint32_t)(in + 2));
        vu1_st(vu, out, st, MXYZW);
        vu1_vec next_st = vu1_vitof(next_st_in, 12);
        out = (uint16_t)(out + 3);
        in = (uint16_t)(in + 3);
        vu1_vec next_rgba = vu1_vitof(next_rgba_in, 0);
        float next_q = vu1_div(1.0f, next_scr.f[VW]);
        left--;
        vu1_st(vu, (uint32_t)(in - 2), next_st, MXYZW);
        next_st.f[VZ] = 1.0f;
        next_st.f[VW] = 0.0f;
        vu1_vec next_clp = vu1_xform1(M_CLIP, next_pos);
        vu1_st(vu, (uint32_t)(in - 1), next_rgba, MXYZW);
        xyz.f[VW] = vu1_mc_fog_clamped(fog);
        vu1_vec xyzf = vu1_vftoi(xyz, 4);
        if (m.needs) {
            vu1_isw(vu, (uint32_t)(in - 6), VW, m.near);
            xyzf.u[VW] = vu1_mfir((uint16_t)((uint16_t)xyzf.u[VW] | 0x8000u));
            if (m.clip) {
                vu1_isw(vu, (uint32_t)(out - 3), VW, 0x8000);
                b.clips++;
            }
        }
        q = next_q;
        xyz.f[VX] = next_scr.f[VX] * q;
        xyz.f[VY] = next_scr.f[VY] * q;
        xyz.f[VZ] = next_scr.f[VZ] * q;
        for (int i = 0; i < 3; i++)
            next_st.f[i] = next_st.f[i] * q;
        vu1_clip(vu, next_clp);
        vu1_st(vu, (uint32_t)(out - 1), xyzf, MXYZW);
        st = next_st;
        rgba_in = next_rgba_in;
    } while (left != 0);

    batch_end(vu, &b, ret, 3, 3, 1, 0);
}

/*
 * L303: lit by three directional lights and an ambient term, textured (4
 * qwords in).
 *
 * lit_vf24: the reflection pass L1A3 reads VF24 without loading it, so the
 * translation keeps VF24 as the microcode leaves it after this batch: the
 * last vertex's integer colour, or, if the clipper ran, the colour it last
 * loaded (the clipped polygon's output loop prefetches one past its end).
 */
static void batch_lit(struct vu1 *vu, uint16_t ret)
{
    for (int i = 0; i < 3; i++)
        M_LIGHT[i].f[VW] = 0.0f * 0.0f;
    M_LIGHT[3].f[VW] = 1.0f + 0.0f;

    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out);
    float fog_scale = K.f[VX];

    vu1_vec pos = vu1_ld(vu, in), nrm = vu1_ld(vu, (uint32_t)(in + 1));
    vu1_vec st_in = vu1_ld(vu, (uint32_t)(in + 2)), rgba_in = vu1_ld(vu, (uint32_t)(in + 3));
    vu1_vec scr = vu1_xform1(M_SCREEN, pos);
    vu1_vec st = vu1_vitof(st_in, 12);
    vu1_vec clp = vu1_xform1(M_CLIP, pos);
    float q = vu1_div(1.0f, scr.f[VW]);
    vu1_vec light = vu1_xform1(M_LIGHT, nrm);
    int16_t first_two = 2;
    uint16_t left = b.count;
    out = (uint16_t)(out + 1);

    for (;;) {
        /* L320: this vertex's ST and colour. */
        vu1_st(vu, (uint32_t)(in + 2), st, MXYZW);
        vu1_vec rgba = vu1_vitof(rgba_in, 0);
        st.f[VZ] = 1.0f;
        st.f[VW] = 0.0f;
        vu1_vec xyzf = { { scr.f[VX] * q, scr.f[VY] * q, scr.f[VZ] * q, 0.0f } };
        out = (uint16_t)(out + 3);
        for (int i = 0; i < 4; i++)
            light.f[i] = vu1_max(light.f[i], 0.0f);
        in = (uint16_t)(in + 4);
        for (int i = 0; i < 3; i++)
            st.f[i] = st.f[i] * q;
        left--;
        xyzf.f[VW] = vu1_mc_fog_base(vu) + fog_scale * q;
        first_two--;
        vu1_clip(vu, clp);
        vu1_vec next_pos = vu1_ld(vu, in), next_nrm = vu1_ld(vu, (uint32_t)(in + 1));
        vu1_vec next_st_in = vu1_ld(vu, (uint32_t)(in + 2));
        vu1_vec lit = vu1_xform1(M_COLOR, light);
        vu1_st(vu, (uint32_t)(out - 3), st, MXYZW);
        struct vu1_mc_mark m = vu1_mc_mark_triangle(vu, first_two);
        xyzf.f[VW] = vu1_mc_fog_clamped(xyzf.f[VW]);
        vu1_vec next_scr = vu1_xform1(M_SCREEN, next_pos);
        for (int i = 0; i < 3; i++)
            rgba.f[i] = lit.f[i] * rgba.f[i];
        for (int i = 0; i < 4; i++)
            rgba.f[i] = vu1_min(rgba.f[i], 255.0f);
        vu1_vec xyzf_i = vu1_vftoi(xyzf, 4);
        vu1_vec next_clp = vu1_xform1(M_CLIP, next_pos);
        float next_q = vu1_div(1.0f, next_scr.f[VW]);
        vu1_vec rgba_i = vu1_vftoi(rgba, 0);
        vu1_st(vu, (uint32_t)(in - 1), rgba, MXYZW);
        vu1_vec next_st = vu1_vitof(next_st_in, 12);
        vu1_vec next_rgba_in = vu1_ld(vu, (uint32_t)(in + 3));
        vu1_st(vu, (uint32_t)(out - 1), xyzf_i, MXYZW);
        vu1_st(vu, (uint32_t)(out - 2), rgba_i, MXYZW);
        if (m.needs) {
            uint16_t w = vu1_ilw(vu, (uint32_t)(out - 1), VW);
            vu1_isw(vu, (uint32_t)(in - 4), VW, m.near);
            vu1_isw(vu, (uint32_t)(out - 1), VW, (uint16_t)(w | 0x8000u));
            if (m.clip) {
                vu1_isw(vu, (uint32_t)(out - 3), VW, 0x8000);
                b.clips++;
            }
        }
        light = vu1_xform1(M_LIGHT, next_nrm);
        scr = next_scr;
        clp = next_clp;
        q = next_q;
        st = next_st;
        rgba_in = next_rgba_in;
        vu->vf[24] = rgba_i;
        if (left == 0)
            break;
    }
    batch_end(vu, &b, ret, 4, 3, 1, 0);
}

/*
 * L1F0 and L20C: the second pass of a two-texture model. The batch was
 * transformed by the first pass; this pass takes the second texture
 * coordinates from the z and w of the first ones, writes them over x and y
 * (for the clipper) and replaces the output's ST with them times Q.
 *
 * L20C (the lit layout) never loads the output's Q: it multiplies by the
 * z word of the batch's GIF tag instead (the register-descriptor word, read
 * as a float). That word is a denormal, which VU1 reads as zero, so on the
 * console this pass gets ST = 0. With native floats (ADR 0018) the product
 * is a tiny denormal, the same in the reference interpreter.
 */
static void batch_second_uv(struct vu1 *vu, uint16_t ret, int stride)
{
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    int uv_slot = stride == 3 ? 1 : 2;
    b.clips = vu1_ilw(vu, MEM_SCRATCH, VZ);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    float tag_z = vu1_ld(vu, b.top).f[VZ];
    uint16_t left = b.count;
    do {
        vu1_vec uv = vu1_ld(vu, (uint32_t)(in + uv_slot));
        float q = stride == 3 ? vu1_ld(vu, out).f[VZ] : tag_z;
        vu1_vec uv2 = { { 0.0f + uv.f[VZ], 0.0f + uv.f[VW], uv.f[VZ], uv.f[VW] } };
        vu1_st(vu, (uint32_t)(in + uv_slot), uv2, MXY);
        float s = (uv2.f[VX] * 1.0f) * q, t = (uv2.f[VY] * 1.0f) * q;
        vu1_vec st = { { s, t, 0.0f, 0.0f } };
        vu1_st(vu, out, st, MXY);
        in = (uint16_t)(in + stride);
        out = (uint16_t)(out + 3);
        left--;
    } while (left != 0);
    batch_end(vu, &b, ret, stride, 3, 1, 0);
}

/*
 * L163, L180, L1A3, L1D0: a reflection pass over a lit batch. It draws the
 * strip again with a flat colour (MEM_FLAT), alpha from the first pass's
 * colour times a constant, and both texture coordinates from one value
 * mapped from -1..1 to 0..1:
 *   L163  the normal's x and y (u and v differ)
 *   L180  the view-space normal's z (alpha scaled by the constants' z)
 *   L1A3  the view-space normal along the normalised view-space position
 *   L1D0  the view-space normal's x and y (u and v differ)
 * L163 sends the new alpha, the others keep the first pass's in the packet.
 *
 * L1A3 adds VF24 to the transformed position as if it held a translation,
 * but nothing loads it: it holds what the lit pass before it left there
 * (see lit_vf24). The translation reproduces that.
 */

/*
 * L163, L180, L1A3, L1D0: a reflection pass over a lit batch
 * (vu1_mc_reflection), in the space of the local matrix the matrix entry
 * kept at MEM_LOCAL. L163 sends the new alpha, the others keep the first
 * pass's in the packet; L180 scales alpha by the constants' z.
 *
 * L1A3 adds VF24 to the transformed position as if it held a translation,
 * but nothing loads it: it holds what the lit pass before it left there
 * (see lit_vf24). The translation reproduces that.
 */
static void batch_reflection(struct vu1 *vu, uint16_t ret, enum vu1_mc_reflection kind)
{
    vu1_vec lm[3];
    for (int i = 0; i < 3; i++)
        lm[i] = vu1_ld(vu, (uint32_t)(MEM_LOCAL + i));
    struct vu1_mc_reflection_pass p = {
        .kind = kind,
        .view = lm,
        .alpha_field = kind == VU1_MC_REFLECT_FACING ? VZ : VY,
        .rgba_mask = kind == VU1_MC_REFLECT_LOCAL ? MXYZW : MXYZ,
        .uv_scale = 0.5f,
        .strip = { .in_stride = 4, .out_stride = 3, .textured = 1, .uv_slot = 2, .col_slot = 3, .swap_matrix = 1 },
    };
    vu1_mc_reflection(vu, ret, &p);
}


/* L3DB: lit, no texture (3 qwords in: position, normal, colour; 2 out). */
static void batch_lit_flat(struct vu1 *vu, uint16_t ret)
{
    for (int i = 0; i < 3; i++)
        M_LIGHT[i].f[VW] = 0.0f * 0.0f;
    M_LIGHT[3].f[VW] = 1.0f + 0.0f;
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    float fog_scale = K.f[VX];
    int16_t first_two = 2;
    uint16_t left = b.count;
    do {
        vu1_vec pos = vu1_ld(vu, in), nrm = vu1_ld(vu, (uint32_t)(in + 1)), col_in = vu1_ld(vu, (uint32_t)(in + 2));
        vu1_vec scr = vu1_xform1(M_SCREEN, pos);
        vu1_vec light = vu1_xform1(M_LIGHT, nrm);
        float q = vu1_div(1.0f, scr.f[VW]);
        vu1_vec clp = vu1_xform1(M_CLIP, pos);
        for (int i = 0; i < 4; i++)
            light.f[i] = vu1_max(light.f[i], 0.0f);
        vu1_vec col = vu1_vitof(col_in, 0);
        vu1_vec xyzf = { { scr.f[VX] * q, scr.f[VY] * q, scr.f[VZ] * q, 0.0f } };
        vu1_vec lit = vu1_xform1(M_COLOR, light);
        xyzf.f[VW] = vu1_mc_fog_base(vu) + fog_scale * q;
        vu1_clip(vu, clp);
        for (int i = 0; i < 3; i++)
            lit.f[i] = vu1_min(lit.f[i], 1.0f);
        xyzf.f[VW] = vu1_min(xyzf.f[VW], 255.0f);
        first_two--;
        struct vu1_mc_mark m = vu1_mc_mark_triangle(vu, first_two);
        for (int i = 0; i < 3; i++)
            col.f[i] = col.f[i] * lit.f[i];
        xyzf.f[VW] = vu1_max(xyzf.f[VW], 0.0f);
        vu1_isw(vu, in, VW, 0);
        vu1_vec rgba = vu1_vftoi(col, 0);
        out = (uint16_t)(out + 2);
        left--;
        xyzf = vu1_vftoi(xyzf, 4);
        in = (uint16_t)(in + 3);
        vu1_st(vu, (uint32_t)(out - 2), rgba, MXYZW);
        vu1_st(vu, (uint32_t)(out - 1), xyzf, MXYZW);
        if (m.needs) {
            uint16_t w = vu1_ilw(vu, (uint32_t)(out - 1), VW);
            vu1_isw(vu, (uint32_t)(out - 1), VW, (uint16_t)(w | 0x8000u));
            if (m.clip) {
                vu1_isw(vu, (uint32_t)(in - 3), VW, 0x8000);
                b.clips++;
            }
        }
    } while (left != 0);
    batch_end(vu, &b, ret, 3, 2, 0, 1);
}

/* L45B: prelit, no texture (2 qwords in: position, colour; 2 out). */
static void batch_flat(struct vu1 *vu, uint16_t ret)
{
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    float fog_scale = K.f[VX];
    int16_t first_two = 2;
    uint16_t left = b.count;
    do {
        vu1_vec pos = vu1_ld(vu, in), rgba = vu1_ld(vu, (uint32_t)(in + 1));
        out = (uint16_t)(out + 2);
        in = (uint16_t)(in + 2);
        left--;
        first_two--;
        vu1_vec scr = vu1_xform1(M_SCREEN, pos);
        vu1_vec clp = vu1_xform1(M_CLIP, pos);
        float q = vu1_div(1.0f, scr.f[VW]);
        vu1_clip(vu, clp);
        vu1_vec xyzf = { { scr.f[VX] * q, scr.f[VY] * q, scr.f[VZ] * q, 0.0f } };
        struct vu1_mc_mark m = vu1_mc_mark_triangle(vu, first_two);
        xyzf.f[VW] = vu1_mc_fog_clamped(vu1_mc_fog_base(vu) + fog_scale * q);
        xyzf = vu1_vftoi(xyzf, 4);
        vu1_st(vu, (uint32_t)(out - 2), rgba, MXYZW);
        vu1_st(vu, (uint32_t)(out - 1), xyzf, MXYZW);
        if (m.needs) {
            uint16_t w = vu1_ilw(vu, (uint32_t)(out - 1), VW);
            vu1_isw(vu, (uint32_t)(out - 1), VW, (uint16_t)(w | 0x8000u));
            if (m.clip) {
                vu1_isw(vu, (uint32_t)(in - 2), VW, 0x8000);
                b.clips++;
            }
        }
    } while (left != 0);
    batch_end(vu, &b, ret, 2, 2, 0, 0);
}

/* ---- entry points and MSCNT resume points ---- */

/* The GS state for a draw mode: copy the pass's GIF tag, refresh the constants, send the register packet. */
static void begin_pass(struct vu1 *vu, int second, int set_mode, int reload_const)
{
    if (set_mode)
        vu1_isw(vu, MEM_MODE, VW, vu1_ilw(vu, MEM_MODE, second ? VY : VX));
    vu1_vec tag = vu1_ld(vu, second ? MEM_TAG2 : MEM_TAG1);
    if (reload_const) {
        vu1_ld_mask(vu, MEM_CONST, &K, MX | MW);
        vu1_ld_mask(vu, MEM_CONST2, &K, MY | MZ);
    }
    vu1_st(vu, MEM_CLIP_TAG, tag, MXYZW);
    vu1_xgkick(vu, second ? MEM_REGS2 : MEM_REGS1);
}

/* MSCAL operand -> program address, from the entry table at the start of the program. */
static const uint16_t entries[0x2A] = {
    0x02A, 0x02F, 0x02F, 0x035, 0x035, 0x03C, 0x03C, 0x09B, 0x09B, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB,
    0x0AB, 0x0AB, 0x0AB, 0x0BA, 0x0BA, 0x0D7, 0x0D7, 0x0E6, 0x0E6, 0x3D2, 0x3D2, 0x3C9, 0x3C9, 0x0A0,
    0x0A0, 0x103, 0x103, 0x103, 0x103, 0x11B, 0x11B, 0x133, 0x133, 0x133, 0x133, 0x14B, 0x14B, 0x02A,
};

/* Runs from program address `pc` to the next E bit; leaves `tpc` where MSCNT resumes. */
static void run(struct vu1 *vu, uint16_t pc)
{
    for (;;) {
        switch (pc) {
        case 0x02A: /* send the GIF packet at TOP */
            vu1_xgkick(vu, vu->top & 0x3FFu);
            vu->tpc = 0x02F;
            return;
        case 0x02F: /* load the constants */
            K = vu1_ld(vu, MEM_CONST);
            vu->tpc = 0x035;
            return;
        case 0x035: /* copy the first pass's GIF tag */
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
        case 0x0A0: /* prelit mode without a register packet */
            vu1_ld_mask(vu, MEM_CONST, &K, MX | MW);
            vu1_ld_mask(vu, MEM_CONST2, &K, MY | MZ);
            vu1_st(vu, MEM_CLIP_TAG, vu1_ld(vu, MEM_TAG1), MXYZW);
            vu->tpc = 0x0A7;
            return;
        case 0x0A7:
            batch_prelit(vu, 0x0A9);
            vu->tpc = 0x0A7;
            return;

        case 0x0AB: /* prelit, one pass */
            begin_pass(vu, 0, 1, 1);
            vu->tpc = 0x0B6;
            return;
        case 0x0B6:
            batch_prelit(vu, 0x0B8);
            vu->tpc = 0x0B6;
            return;

        case 0x0BA: /* prelit, two textures */
            begin_pass(vu, 0, 1, 1);
            vu->tpc = 0x0C5;
            return;
        case 0x0C5:
            batch_prelit(vu, 0x0C7);
            vu->tpc = 0x0C9;
            return;
        case 0x0C9:
            begin_pass(vu, 1, 1, 0);
            vu->tpc = 0x0D3;
            return;
        case 0x0D3:
            batch_second_uv(vu, 0x0D5, 3);
            pc = 0x0BA;
            continue;

        case 0x0D7: /* lit, one pass */
            begin_pass(vu, 0, 1, 1);
            vu->tpc = 0x0E2;
            return;
        case 0x0E2:
            batch_lit(vu, 0x0E4);
            vu->tpc = 0x0E2;
            return;

        case 0x0E6: /* lit, two textures */
            begin_pass(vu, 0, 1, 1);
            vu->tpc = 0x0F1;
            return;
        case 0x0F1:
            batch_lit(vu, 0x0F3);
            vu->tpc = 0x0F5;
            return;
        case 0x0F5:
            begin_pass(vu, 1, 1, 0);
            vu->tpc = 0x0FF;
            return;
        case 0x0FF:
            batch_second_uv(vu, 0x101, 4);
            pc = 0x0E6;
            continue;

        case 0x103: /* lit, then a reflection pass */
        case 0x11B:
        case 0x133:
        case 0x14B:
            begin_pass(vu, 0, 0, 1);
            vu->tpc = (uint16_t)(pc + 9);
            return;
        case 0x10C:
        case 0x124:
        case 0x13C:
        case 0x154:
            batch_lit(vu, (uint16_t)(pc + 2));
            vu->tpc = (uint16_t)(pc + 4);
            return;
        case 0x110:
        case 0x128:
        case 0x140:
        case 0x158:
            begin_pass(vu, 1, 0, 0);
            vu->tpc = (uint16_t)(pc + 7);
            return;
        case 0x117:
            batch_reflection(vu, 0x119, VU1_MC_REFLECT_LOCAL);
            pc = 0x103;
            continue;
        case 0x12F:
            batch_reflection(vu, 0x131, VU1_MC_REFLECT_FACING);
            pc = 0x11B;
            continue;
        case 0x147:
            batch_reflection(vu, 0x149, VU1_MC_REFLECT_SPHERE);
            pc = 0x133;
            continue;
        case 0x15F:
            batch_reflection(vu, 0x161, VU1_MC_REFLECT_VIEW);
            pc = 0x14B;
            continue;

        case 0x3C9: /* lit without texture: ends at once, batches on MSCNT */
            vu->tpc = 0x3CB;
            return;
        case 0x3CB:
            K = vu1_ld(vu, MEM_CONST);
            vu1_st(vu, MEM_CLIP_TAG, vu1_ld(vu, MEM_TAG1), MXYZW);
            batch_lit_flat(vu, 0x3D0);
            vu->tpc = 0x3CB;
            return;
        case 0x3D2: /* prelit without texture */
            vu->tpc = 0x3D4;
            return;
        case 0x3D4:
            K = vu1_ld(vu, MEM_CONST);
            vu1_st(vu, MEM_CLIP_TAG, vu1_ld(vu, MEM_TAG1), MXYZW);
            batch_flat(vu, 0x3D9);
            vu->tpc = 0x3D4;
            return;
        default:
            /* Not a place the game starts or resumes this program. */
            vu->tpc = pc;
            return;
        }
    }
}

void vu1_mc_solid_call(struct vu1 *vu, uint32_t addr)
{
    addr &= 0x7FFu;
    run(vu, addr < 0x2A ? entries[addr] : (uint16_t)addr);
}

void vu1_mc_solid_continue(struct vu1 *vu)
{
    run(vu, (uint16_t)vu->tpc);
}
