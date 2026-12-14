/*
 * MC_SOLID_DISSOLVE, the VU1 microprogram set for rigid models fading out
 * (MicroCode[3]), translated by hand from the microcode
 * (docs/vu1-microprograms.md).
 *
 * MC_SOLID's data memory map and entries for constants and matrices, with
 * fewer draw modes: prelit (one or two textures) and lit (alone or followed
 * by a reflection pass), every one textured. Each vertex's alpha is scaled
 * by 0x3E4 w, the fade. Its clipper is MC_SOLID's (vu1_mc_common.c) with
 * MC_MESH's recentring and no back-face culling, and its reflection passes
 * are MC_SKIN's, built on an identity matrix from VF00.
 *
 * Only VF01-VF17 live across calls: every other register an entry reads is
 * written first.
 */
#include "vu1_mc_solid_dissolve.h"

#include "vu1_mc_common.h"

/*
 * The clipper for both layouts: the clip-test matrix (no switch to the
 * clipping matrix), texture coordinates recentred as in wrap mode 0 with a
 * 1/3 one ulp below 0.333333313, and no culling.
 */
static const struct vu1_mc_strip prelit_strip = {
    .in_stride = 3, .out_stride = 3, .textured = 1, .uv_slot = 1, .col_slot = 2, .never_cull = 1,
    .third = 0.333332986f, /* LOI 0.333332986 */
};

static const struct vu1_mc_strip lit_strip = {
    .in_stride = 4, .out_stride = 3, .textured = 1, .uv_slot = 2, .col_slot = 3, .never_cull = 1,
    .third = 0.333332986f,
};

/* Converts a prelit vertex's ST and colour (alpha faded) and writes them back to the batch. */
static void prelit_fetch(struct vu1 *vu, uint16_t in, float fade, vu1_vec *st, vu1_vec *col)
{
    *st = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 1)), 12);
    *col = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 2)), 0);
    vu1_st(vu, (uint32_t)(in + 1), *st, MXYZW);
    col->f[VW] = col->f[VW] * fade;
    vu1_st(vu, (uint32_t)(in + 2), *col, MXYZW);
}

static void batch_prelit(struct vu1 *vu, uint16_t ret)
{
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    float fade = vu1_ld(vu, MEM_CONST2).f[VW];
    float fog_scale = K.f[VX];
    vu->i = 255.0f; /* LOI 255 */
    int16_t first_two = 2;
    uint16_t left = b.count;
    vu1_vec st, col;
    prelit_fetch(vu, in, fade, &st, &col);
    do {
        vu1_vec pos = vu1_ld(vu, in);
        vu1_vec scr = vu1_xform1(M_SCREEN, pos), clp = vu1_xform1(M_CLIP, pos);
        float q = vu1_div(1.0f, scr.f[VW]);
        st.f[VZ] = 1.0f; /* MR32.zw from VF00 */
        st.f[VW] = 0.0f;
        for (int i = 0; i < 3; i++)
            st.f[i] = st.f[i] * q;
        vu1_vec xyzf = { { scr.f[VX] * q, scr.f[VY] * q, scr.f[VZ] * q, 0.0f } };
        xyzf.f[VW] = vu1_mc_fog_clamped(vu1_mc_fog_base(vu) + fog_scale * q);
        vu1_clip(vu, clp);
        vu1_st(vu, (uint32_t)(out + 1), vu1_vftoi(col, 0), MXYZW);
        vu1_st(vu, out, st, MXYZW);
        out = (uint16_t)(out + 3);
        vu1_st(vu, (uint32_t)(out - 1), vu1_vftoi(xyzf, 4), MXYZW);
        in = (uint16_t)(in + 3);
        prelit_fetch(vu, in, fade, &st, &col); /* the last pass's lands past the end */
        left--;
        first_two--;
        vu1_mc_mark_vertex(vu, out, first_two, &b.clips);
    } while (left != 0);
    vu1_mc_batch_end(vu, &b, ret, &prelit_strip);
}

/*
 * L261: lit by three directional lights and an ambient term, textured (4
 * qwords in: position, normal, ST, colour). The lit colour is clamped to
 * 255 (alpha too) and then its alpha multiplied by the fade; that colour
 * goes back to the batch as floats. The ST of the vertex after the last is
 * converted and written past the end of the batch.
 */
static void batch_lit(struct vu1 *vu, uint16_t ret)
{
    for (int i = 0; i < 3; i++)
        M_LIGHT[i].f[VW] = 0.0f * 0.0f; /* MULx.w VF13, VF00, VF00 */
    M_LIGHT[3].f[VW] = 1.0f + 0.0f;
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    float fade = vu1_ld(vu, MEM_CONST2).f[VW];
    float fog_scale = K.f[VX];
    int16_t first_two = 2;
    uint16_t left = b.count;
    do {
        vu1_vec pos = vu1_ld(vu, in), nrm = vu1_ld(vu, (uint32_t)(in + 1));
        vu1_vec st = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 2)), 12);
        vu1_vec col = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 3)), 0);
        vu1_st(vu, (uint32_t)(in + 2), st, MXYZW);
        vu1_vec scr = vu1_xform1(M_SCREEN, pos), clp = vu1_xform1(M_CLIP, pos);
        float q = vu1_div(1.0f, scr.f[VW]);
        vu1_vec light = vu1_xform1(M_LIGHT, nrm);
        st.f[VZ] = 1.0f;
        st.f[VW] = 0.0f;
        vu1_vec xyzf = { { scr.f[VX] * q, scr.f[VY] * q, scr.f[VZ] * q, 0.0f } };
        vu->i = 255.0f; /* LOI 255 */
        for (int i = 0; i < 4; i++)
            light.f[i] = vu1_max(light.f[i], 0.0f);
        for (int i = 0; i < 3; i++)
            st.f[i] = st.f[i] * q;
        xyzf.f[VW] = vu1_mc_fog_base(vu) + fog_scale * q;
        vu1_clip(vu, clp);
        vu1_vec lit = vu1_xform1(M_COLOR, light);
        vu1_st(vu, out, st, MXYZW);
        xyzf.f[VW] = vu1_mc_fog_clamped(xyzf.f[VW]);
        for (int i = 0; i < 3; i++)
            col.f[i] = lit.f[i] * col.f[i];
        for (int i = 0; i < 4; i++)
            col.f[i] = vu1_min(col.f[i], 255.0f);
        col.f[VW] = col.f[VW] * fade;
        in = (uint16_t)(in + 4);
        out = (uint16_t)(out + 3);
        vu1_st(vu, (uint32_t)(out - 1), vu1_vftoi(xyzf, 4), MXYZW);
        vu1_st(vu, (uint32_t)(in - 1), col, MXYZW);
        vu1_st(vu, (uint32_t)(out - 2), vu1_vftoi(col, 0), MXYZW);
        left--;
        first_two--;
        vu1_mc_mark_vertex(vu, out, first_two, &b.clips);
    } while (left != 0);
    /* The prefetch of the vertex after the last. */
    vu1_st(vu, (uint32_t)(in + 2), vu1_vitof(vu1_ld(vu, (uint32_t)(in + 2)), 12), MXYZW);
    vu1_mc_batch_end(vu, &b, ret, &lit_strip);
}

/*
 * L127, L144, L167, L194: a reflection pass over a lit batch
 * (vu1_mc_reflection) in an identity matrix built from VF00 with MR32, as
 * in MC_SKIN; alpha scaled and RGBA sent as in MC_SOLID. The sphere map
 * builds its matrix from VF24 = MR32(VF00) = (0, 0, 1, 0), which it also
 * adds to the eye vector, one MR32 further along: its rows are (0, 0, 0, 1),
 * (1, 0, 0, 0) and (0, 1, 0, 0), so it maps (x, y, z) to (y, z, 0) before
 * adding (0, 0, 1).
 */
static void batch_reflection(struct vu1 *vu, uint16_t ret, enum vu1_mc_reflection kind)
{
    static const vu1_vec identity[3] = {
        { { 1.0f, 0.0f, 0.0f, 0.0f } },
        { { 0.0f, 1.0f, 0.0f, 0.0f } },
        { { 0.0f, 0.0f, 1.0f, 0.0f } },
    };
    static const vu1_vec shifted[3] = {
        { { 0.0f, 0.0f, 0.0f, 1.0f } },
        { { 1.0f, 0.0f, 0.0f, 0.0f } },
        { { 0.0f, 1.0f, 0.0f, 0.0f } },
    };
    int sphere = kind == VU1_MC_REFLECT_SPHERE;
    if (sphere) {
        vu1_vec eye = { { 0.0f, 0.0f, 1.0f, 0.0f } };
        vu->vf[24] = eye;
    }
    struct vu1_mc_reflection_pass p = {
        .kind = kind,
        .view = sphere ? shifted : identity,
        .alpha_field = kind == VU1_MC_REFLECT_FACING ? VZ : VY,
        .rgba_mask = kind == VU1_MC_REFLECT_LOCAL ? MXYZW : MXYZ,
        .uv_scale = 0.5f,
        .strip = lit_strip,
    };
    vu1_mc_reflection(vu, ret, &p);
}

/* A draw mode's GS state: the pass's GIF tag for clipped polygons, the constants, the register packet. */
static void begin_pass(struct vu1 *vu, int second)
{
    vu1_vec tag = vu1_ld(vu, second ? MEM_TAG2 : MEM_TAG1);
    if (!second) {
        vu1_ld_mask(vu, MEM_CONST, &K, MX | MW);
        vu1_ld_mask(vu, MEM_CONST2, &K, MY | MZ);
    }
    vu1_st(vu, MEM_CLIP_TAG, tag, MXYZW);
    vu1_xgkick(vu, second ? MEM_REGS2 : MEM_REGS1);
}

/* MSCAL operand -> program address, from the entry table at the start of the program. */
static const uint16_t entries[0x2A] = {
    0x02A, 0x02F, 0x02F, 0x035, 0x035, 0x03C, 0x03C, 0x09B, 0x09B, 0x0A0, 0x0A0, 0x0A0, 0x0A0, 0x0A0,
    0x0A0, 0x0A0, 0x0A0, 0x0AD, 0x0AD, 0x0C3, 0x0C3, 0x0CF, 0x0CF, 0x0CF, 0x0CF, 0x0CF, 0x0CF, 0x0CF,
    0x0CF, 0x0CF, 0x0CF, 0x0CF, 0x0CF, 0x0E5, 0x0E5, 0x0FB, 0x0FB, 0x0FB, 0x0FB, 0x111, 0x111, 0x02A,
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

        case 0x0A0: /* prelit, one pass */
            begin_pass(vu, 0);
            vu->tpc = 0x0A9;
            return;
        case 0x0A9:
            batch_prelit(vu, 0x0AB);
            vu->tpc = 0x0A9;
            return;

        case 0x0AD: /* prelit, two textures */
            begin_pass(vu, 0);
            vu->tpc = 0x0B5;
            return;
        case 0x0B5:
            batch_prelit(vu, 0x0B7);
            vu->tpc = 0x0B9;
            return;
        case 0x0B9:
            begin_pass(vu, 1);
            vu->tpc = 0x0BF;
            return;
        case 0x0BF:
            vu1_mc_second_uv(vu, 0x0C1, &prelit_strip, 1);
            pc = 0x0AD;
            continue;

        case 0x0C3: /* lit, one pass */
            begin_pass(vu, 0);
            vu->tpc = 0x0CB;
            return;
        case 0x0CB:
            batch_lit(vu, 0x0CD);
            vu->tpc = 0x0CB;
            return;

        case 0x0CF: /* lit, then a reflection pass */
        case 0x0E5:
        case 0x0FB:
        case 0x111:
            begin_pass(vu, 0);
            vu->tpc = (uint16_t)(pc + 8);
            return;
        case 0x0D7:
        case 0x0ED:
        case 0x103:
        case 0x119:
            batch_lit(vu, (uint16_t)(pc + 2));
            vu->tpc = (uint16_t)(pc + 4);
            return;
        case 0x0DB:
        case 0x0F1:
        case 0x107:
        case 0x11D:
            begin_pass(vu, 1);
            vu->tpc = (uint16_t)(pc + 6);
            return;
        case 0x0E1:
            batch_reflection(vu, 0x0E3, VU1_MC_REFLECT_LOCAL);
            pc = 0x0CF;
            continue;
        case 0x0F7:
            batch_reflection(vu, 0x0F9, VU1_MC_REFLECT_FACING);
            pc = 0x0E5;
            continue;
        case 0x10D:
            batch_reflection(vu, 0x10F, VU1_MC_REFLECT_SPHERE);
            pc = 0x0FB;
            continue;
        case 0x123:
            batch_reflection(vu, 0x125, VU1_MC_REFLECT_VIEW);
            pc = 0x111;
            continue;
        default:
            /* Not a place the game starts or resumes this program. */
            vu->tpc = pc;
            return;
        }
    }
}

void vu1_mc_solid_dissolve_call(struct vu1 *vu, uint32_t addr)
{
    addr &= 0x7FFu;
    run(vu, addr < 0x2A ? entries[addr] : (uint16_t)addr);
}

void vu1_mc_solid_dissolve_continue(struct vu1 *vu)
{
    run(vu, (uint16_t)vu->tpc);
}
