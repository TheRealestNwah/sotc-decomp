/*
 * MC_SKIN and MC_SKIN_DISSOLVE, the VU1 microprogram sets for skinned
 * models (MicroCode[5] and [6]), translated by hand from the microcode
 * (docs/vu1-microprograms.md). MC_SKIN_DISSOLVE is MC_SKIN with fewer modes
 * and alpha scaled for fading; the two share this file, with a table of
 * entry and resume points for each.
 *
 * They share MC_SOLID's data memory map, entry points for constants and
 * matrices, end of batch, clipper and reflection passes (vu1_mc_common.c).
 * What is their own: every vertex is blended from bone matrices kept in
 * data memory, and the clipper keeps the clip-test matrix and the texture
 * coordinates as they are.
 *
 * A batch vertex is 5 qwords: position, normal and texture coordinates
 * (both 4.12 fixed point), colour, and the bones. The bones qword holds, in
 * x, y and z, a bone's matrix index (at qword 4 * index) in the integer part
 * and its weight in the fraction; its w is an integer, the number of extra
 * bones. The blend uses that many bones plus one, with the bones in x, y, z,
 * w, x, ... order (w's own index and weight come from w as a float). The
 * morph mode adds a sixth qword, a position offset scaled by 0x3E4 x.
 *
 * Besides VF01-VF17, the translation keeps VF18, VF24, VF26 and I as the
 * microcode leaves them (see vu1_mc_common.c): entry 0x2A stores VF26 as
 * the clipped polygons' GIF tag on every batch after the first, the sphere
 * reflection reads VF24, and MC_SKIN_DISSOLVE's reads VF18.
 */
#include "vu1_mc_skin.h"

#include "vu1_mc_common.h"

/* What a batch routine does, as flags. */
enum {
    SKIN_LIT = 1,      /* lit by the directional lights and ambient */
    SKIN_ALPHA = 2,    /* alpha scaled by 0x3F8 w once per extra bone (MC_SKIN) */
    SKIN_MORPH = 4,    /* a sixth qword: position offset */
    SKIN_DISSOLVE = 8, /* alpha scaled for fading (MC_SKIN_DISSOLVE) */
};

/*
 * Adds bone `k` (fields k mod 4 of the converted bones qword) to the
 * blended position (all four fields, w unweighted) and normal (x, y, z).
 * The position goes through the whole matrix, the normal through its first
 * three rows with VF00 as the fourth. Returns the bone's w for the
 * position.
 */
static float add_bone(const struct vu1 *vu, vu1_vec index, vu1_vec weight, int k, vu1_vec pos, vu1_vec nrm,
                      vu1_vec *bpos, vu1_vec *bnrm)
{
    uint16_t addr = (uint16_t)(index.u[k & 3] * 4u);
    vu1_vec m[4];
    for (int r = 0; r < 4; r++)
        m[r] = vu1_ld(vu, (uint32_t)(addr + r));
    vu1_vec p = vu1_xform1(m, pos);
    m[3] = vu->vf[0];
    vu1_vec n = vu1_xform(m, nrm);
    float w = weight.f[k & 3];
    for (int i = 0; i < 3; i++) {
        p.f[i] = p.f[i] * w;
        n.f[i] = n.f[i] * w;
    }
    for (int i = 0; i < 4; i++)
        bpos->f[i] = bpos->f[i] + p.f[i];
    for (int i = 0; i < 3; i++)
        bnrm->f[i] = bnrm->f[i] + n.f[i];
    return p.f[VW];
}

/* A vertex's position with the morph offset: (p + 0) + offset * 0x3E4 x (ADDAx, MADDx). */
static vu1_vec morph(const struct vu1 *vu, vu1_vec pos, uint16_t vertex)
{
    vu1_vec delta = vu1_ld(vu, (uint32_t)(vertex + 5)), weight = vu1_ld(vu, MEM_CONST2);
    for (int i = 0; i < 3; i++)
        pos.f[i] = (pos.f[i] + 0.0f) + delta.f[i] * weight.f[VX];
    return pos;
}

/*
 * MC_SKIN_DISSOLVE's fade: each vertex's alpha is scaled as its colour is
 * loaded, and the colour, still integer, written back over the batch's
 * (where the clamped float colour later replaces it). The lit mode scales
 * by 0x3E4 w; the morph mode does for its first vertex, but every later
 * vertex is scaled by the unweighted w of the previous vertex's last bone
 * (the register the lit mode reloads 0x3E4 into holds that there). The
 * vertex after the last one is loaded and scaled too, and its write is the
 * one that stays: it lands past the end of the batch.
 */
static vu1_vec fade_colour(vu1_vec col, float scale)
{
    col.f[VW] = col.f[VW] * scale;
    return col;
}

/*
 * The batch routines: MC_SKIN's L21C (lit), L302 (lit, alpha scaled), L3E9
 * (not lit), L4CF (lit, morphed) and MC_SKIN_DISSOLVE's L1DA (lit, fading)
 * and L2BE (lit, morphed, fading). Each blends every vertex's position and
 * normal from its bones, then transforms, lights and marks it like
 * MC_SOLID's lit mode. The blended position, normal (lit modes) and
 * texture coordinates as floats and the clamped colour go back into the
 * batch for the clipper and the reflection passes.
 *
 * Quirks kept on purpose: the blended position's w is 1 plus the sum of
 * every bone's unweighted w; the lit modes reload the light colour matrix
 * into VF09-12 for every vertex and use VF09-12 as temporaries, so after a
 * batch they hold the last vertex's colour, XYZF2 and RGBA and a prefetch.
 */
static void batch_skin(struct vu1 *vu, uint16_t ret, int kind, const struct vu1_mc_strip *strip)
{
    int lit = kind & SKIN_LIT, morphed = kind & SKIN_MORPH, stride = morphed ? 6 : 5;
    if (lit) {
        for (int i = 0; i < 3; i++)
            M_LIGHT[i].f[VW] = 1.0f * 0.0f; /* MULx.w VF13, VF00, VF00 */
        M_LIGHT[3].f[VW] = 1.0f + 0.0f;
    }
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    float fog_scale = K.f[VX];
    int16_t first_two = 2;
    uint16_t left = b.count;
    vu1_vec colc, xyzf, rgba;
    float fade = vu1_ld(vu, MEM_CONST2).f[VW]; /* MC_SKIN_DISSOLVE: the next vertex's alpha scale */
    do {
        vu1_vec bones = vu1_ld(vu, (uint32_t)(in + 4));
        vu1_vec pos = vu1_ld(vu, in), nrm = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 1)), 12);
        vu1_vec st = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 2)), 12);
        vu1_vec col = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 3)), 0);
        if (kind & SKIN_DISSOLVE)
            col = fade_colour(col, fade);
        if (morphed)
            pos = morph(vu, pos, in);

        /* The blend. */
        vu1_vec index = vu1_vftoi(bones, 0), weight;
        for (int i = 0; i < 4; i++)
            weight.f[i] = bones.f[i] - vu1_itof((int32_t)index.u[i], 0);
        vu1_vec bpos = vu->vf[0], bnrm = vu->vf[0];
        uint16_t loops = (uint16_t)bones.u[VW]; /* a 16-bit loop counter: 0 means 65536 */
        int k = 0;
        do {
            if (kind & SKIN_ALPHA)
                col.f[VW] = col.f[VW] * vu1_ld(vu, MEM_ALPHA).f[VW];
            add_bone(vu, index, weight, k++, pos, nrm, &bpos, &bnrm);
        } while (--loops != 0);
        float last_w = add_bone(vu, index, weight, k, pos, nrm, &bpos, &bnrm);
        fade = morphed ? last_w : vu1_ld(vu, MEM_CONST2).f[VW];

        vu1_st(vu, in, bpos, MXYZW);
        if (lit)
            vu1_st(vu, (uint32_t)(in + 1), bnrm, MXYZW);
        vu1_st(vu, (uint32_t)(in + 2), st, MXYZW);
        vu1_vec scr = vu1_xform1(M_SCREEN, bpos);
        vu1_vec light = lit ? vu1_xform(M_LIGHT, bnrm) : bnrm;
        float q = vu1_div(1.0f, scr.f[VW]);
        vu1_vec clp = vu1_xform1(M_CLIP, bpos);
        if (lit)
            for (int i = 0; i < 4; i++)
                light.f[i] = vu1_max(light.f[i], 0.0f);
        xyzf.f[VX] = scr.f[VX] * q;
        xyzf.f[VY] = scr.f[VY] * q;
        xyzf.f[VZ] = scr.f[VZ] * q;
        xyzf.f[VW] = vu1_mc_fog_base(vu) + fog_scale * q;
        vu1_clip(vu, clp);
        if (lit) {
            vu1_vec colour[4];
            for (int i = 0; i < 4; i++)
                colour[i] = vu1_ld(vu, (uint32_t)(MEM_COLOR + i));
            vu1_vec lc = vu1_xform(colour, light);
            for (int i = 0; i < 3; i++)
                col.f[i] = lc.f[i] * col.f[i];
        }
        xyzf.f[VW] = vu1_mc_fog_clamped(xyzf.f[VW]);
        st.f[VZ] = 1.0f;
        st.f[VW] = 0.0f;
        for (int i = 0; i < 3; i++)
            st.f[i] = st.f[i] * q;
        vu1_st(vu, out, st, MXYZW);
        for (int i = 0; i < 4; i++)
            colc.f[i] = vu1_min(col.f[i], 255.0f);
        xyzf = vu1_vftoi(xyzf, 4);
        rgba = vu1_vftoi(colc, 0);
        vu1_st(vu, (uint32_t)(in + 3), colc, MXYZW);
        vu1_st(vu, (uint32_t)(out + 2), xyzf, MXYZW);
        vu1_st(vu, (uint32_t)(out + 1), rgba, MXYZW);
        first_two--;
        struct vu1_mc_mark m = vu1_mc_mark_triangle(vu, first_two);
        if (m.needs) {
            vu1_isw(vu, in, VW, m.near);
            if (m.clip) {
                vu1_isw(vu, out, VW, 0x8000);
                b.clips++;
            }
            vu1_isw(vu, (uint32_t)(out + 2), VW, (uint16_t)((uint16_t)xyzf.u[VW] | 0x8000u));
        }
        in = (uint16_t)(in + stride);
        out = (uint16_t)(out + 3);
        left--;
    } while (left != 0);

    /* What the last vertex leaves behind, prefetches of the next included. */
    if (kind & SKIN_DISSOLVE) {
        vu1_vec next = fade_colour(vu1_vitof(vu1_ld(vu, (uint32_t)(in + 3)), 0), fade);
        vu1_st(vu, (uint32_t)(in + 3), vu1_vftoi(next, 0), MXYZW);
    }
    vu->vf[9] = morphed ? vu1_ld(vu, (uint32_t)(in + 5)) : colc;
    vu->vf[10] = xyzf;
    vu->vf[11] = rgba;
    vu->vf[12] = morphed ? vu1_ld(vu, MEM_CONST2) : vu1_ld(vu, in);
    vu->vf[18] = morphed ? morph(vu, vu1_ld(vu, in), in) : vu1_ld(vu, in);
    vu1_vec next = vu1_vftoi(vu1_ld(vu, (uint32_t)(in + 4)), 0);
    vu1_vec rot = { { next.f[VZ], next.f[VW], next.f[VX], next.f[VY] } };
    vu->vf[24] = vu->vf[0];
    vu->vf[26] = rot;
    vu->i = 255.0f;

    struct vu1_mc_strip s = *strip;
    s.in_stride = stride;
    vu1_mc_batch_end(vu, &b, ret, &s);
}

/*
 * L201 (L1BF in MC_SKIN_DISSOLVE): the second pass of a two-texture model. The second texture
 * coordinates are the z and w of the first ones (moved, not converted):
 * they are written over x and y for the clipper, and times Q into the
 * output's ST.
 */
static void batch_second_uv(struct vu1 *vu, uint16_t ret, const struct vu1_mc_strip *strip)
{
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    b.clips = vu1_ilw(vu, MEM_SCRATCH, VZ);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    uint16_t left = b.count;
    vu1_vec st;
    do {
        vu1_vec uv = vu1_ld(vu, (uint32_t)(in + 2));
        vu1_vec uv2 = uv;
        uv2.u[VX] = uv.u[VZ];
        uv2.u[VY] = uv.u[VW];
        vu1_st(vu, (uint32_t)(in + 2), uv2, MXY);
        st = vu1_ld(vu, out);
        st.f[VX] = uv2.f[VX] * st.f[VZ];
        st.f[VY] = uv2.f[VY] * st.f[VZ];
        vu1_st(vu, out, st, MXYZW);
        in = (uint16_t)(in + 5);
        out = (uint16_t)(out + 3);
        left--;
    } while (left != 0);
    vu->vf[26] = st;
    vu1_mc_batch_end(vu, &b, ret, strip);
}

/* ---- the two sets: entry and resume points ---- */

/* One step of what the microcode does between two E bits. */
enum op {
    OP_END,
    OP_KICK_TOP,  /* send the GIF packet at TOP */
    OP_CONST,     /* VF17 = the constants */
    OP_TAG1,      /* VF26 = the first pass's GIF tag */
    OP_TAG2,      /* VF26 = the second pass's GIF tag */
    OP_COPY,      /* VF26 -> the clipped polygons' GIF tag */
    OP_REGS1,     /* send the first pass's GS register packet */
    OP_REGS2,     /* send the second pass's */
    OP_MATRICES,  /* the local matrix at TOP (VF26 is one of its temporaries) */
    OP_CAMERA,    /* the camera matrices themselves */
    OP_CONST_YZ,  /* VF17 y and z from 0x3E4 (through VF26) */
    OP_BATCH,     /* a batch routine (arg: SKIN_ flags) */
    OP_SECOND_UV, /* the second texture pass */
    OP_REFLECT,   /* a reflection pass (arg: enum vu1_mc_reflection) */
};

struct step {
    uint8_t op, arg;
    uint16_t ret; /* the batch routine's return address, kept in the scratch qword */
};

/* A place MSCAL or MSCNT starts: what runs until the next E bit, and where MSCNT resumes after it. */
struct resume {
    uint16_t pc, tpc;
    struct step steps[5];
};

struct skin_set {
    uint16_t entries[0x2C]; /* MSCAL operand -> program address (the entry table) */
    const struct resume *resumes;
    size_t count;
    struct vu1_mc_strip strip;
    float facing_scale;   /* the facing reflection's uv scale */
    int facing_alpha;     /* and its alpha constant */
    int stale_sphere;     /* the sphere reflection's first position is VF18 */
};

#define S(o, a, r) { o, a, r }
#define LIT_PASS S(OP_TAG1, 0, 0), S(OP_CONST, 0, 0)
/*
 * Lit, then a reflection pass: the call ends at once; then one MSCNT for
 * the lit batch, one that ends at once, and one for the reflection batch.
 */
#define REFLECTION(start, batch, kind)                                                                          \
    { start, start + 2, { { 0 } } },                                                                           \
    { start + 2, start + 10,                                                                                   \
      { LIT_PASS, S(OP_REGS1, 0, 0), S(OP_COPY, 0, 0), S(OP_BATCH, batch, start + 8) } },                     \
    { start + 10, start + 12, { { 0 } } },                                                                     \
    { start + 12, start + 2,                                                                                   \
      { S(OP_TAG2, 0, 0), S(OP_REGS2, 0, 0), S(OP_COPY, 0, 0), S(OP_REFLECT, kind, start + 17) } }

static const struct resume skin_resumes[] = {
    { 0x02C, 0x031, { S(OP_KICK_TOP, 0, 0) } },
    { 0x031, 0x037, { S(OP_CONST, 0, 0) } },
    { 0x037, 0x03E, { S(OP_TAG1, 0, 0), S(OP_COPY, 0, 0) } },
    { 0x03E, 0x08A, { S(OP_MATRICES, 0, 0) } },
    { 0x08A, 0x09D, { S(OP_CAMERA, 0, 0) } },
    { 0x09D, 0x0A2, { S(OP_CONST_YZ, 0, 0) } },
    /* lit, without a register packet */
    { 0x0A2, 0x0A7, { LIT_PASS, S(OP_COPY, 0, 0) } },
    { 0x0A7, 0x0A7, { S(OP_BATCH, SKIN_LIT, 0x0A9) } },
    /* lit */
    { 0x0AB, 0x0B3, { LIT_PASS, S(OP_COPY, 0, 0), S(OP_REGS1, 0, 0) } },
    { 0x0B3, 0x0B3, { S(OP_BATCH, SKIN_LIT, 0x0B5) } },
    /* lit, two textures */
    { 0x0B7, 0x0B9, { { 0 } } },
    { 0x0B9, 0x0C4, { LIT_PASS, S(OP_COPY, 0, 0), S(OP_REGS1, 0, 0), S(OP_BATCH, SKIN_LIT, 0x0C2) } },
    { 0x0C4, 0x0C6, { { 0 } } },
    { 0x0C6, 0x0B9, { S(OP_TAG2, 0, 0), S(OP_COPY, 0, 0), S(OP_REGS2, 0, 0), S(OP_SECOND_UV, 0, 0x0CE) } },
    /* lit, alpha scaled */
    { 0x0D0, 0x0D8, { LIT_PASS, S(OP_COPY, 0, 0), S(OP_REGS1, 0, 0) } },
    { 0x0D8, 0x0D8, { S(OP_BATCH, SKIN_LIT | SKIN_ALPHA, 0x0DA) } },
    /* lit and alpha scaled, two textures */
    { 0x0DC, 0x0DE, { { 0 } } },
    { 0x0DE, 0x0E6, { LIT_PASS, S(OP_REGS1, 0, 0), S(OP_COPY, 0, 0), S(OP_BATCH, SKIN_LIT | SKIN_ALPHA, 0x0E4) } },
    { 0x0E6, 0x0E8, { { 0 } } },
    { 0x0E8, 0x0DE, { S(OP_TAG2, 0, 0), S(OP_REGS2, 0, 0), S(OP_COPY, 0, 0), S(OP_SECOND_UV, 0, 0x0ED) } },
    /* lit, morphed */
    { 0x0F0, 0x0F8, { LIT_PASS, S(OP_COPY, 0, 0), S(OP_REGS1, 0, 0) } },
    { 0x0F8, 0x0F8, { S(OP_BATCH, SKIN_LIT | SKIN_MORPH, 0x0FA) } },
    /* lit, then a reflection pass */
    REFLECTION(0x0FC, SKIN_LIT, VU1_MC_REFLECT_LOCAL),
    REFLECTION(0x10F, SKIN_LIT, VU1_MC_REFLECT_FACING),
    REFLECTION(0x122, SKIN_LIT, VU1_MC_REFLECT_SPHERE),
    REFLECTION(0x135, SKIN_LIT, VU1_MC_REFLECT_VIEW),
    /* lit; the tag copy waits for MSCNT and then uses whatever VF26 holds */
    { 0x148, 0x14E, { LIT_PASS, S(OP_REGS1, 0, 0) } },
    { 0x14E, 0x153, { S(OP_COPY, 0, 0), S(OP_BATCH, SKIN_LIT, 0x151) } },
    { 0x153, 0x155, { { 0 } } },
    { 0x155, 0x14E, { { 0 } } },
    /* not lit */
    { 0x157, 0x15F, { LIT_PASS, S(OP_COPY, 0, 0), S(OP_REGS1, 0, 0) } },
    { 0x15F, 0x15F, { S(OP_BATCH, 0, 0x161) } },
};

static const struct resume dissolve_resumes[] = {
    { 0x02C, 0x031, { S(OP_KICK_TOP, 0, 0) } },
    { 0x031, 0x037, { S(OP_CONST, 0, 0) } },
    { 0x037, 0x03E, { S(OP_TAG1, 0, 0), S(OP_COPY, 0, 0) } },
    { 0x03E, 0x08A, { S(OP_MATRICES, 0, 0) } },
    { 0x08A, 0x09D, { S(OP_CAMERA, 0, 0) } },
    { 0x09D, 0x0A2, { S(OP_CONST_YZ, 0, 0) } },
    /* lit */
    { 0x0A2, 0x0AA, { LIT_PASS, S(OP_COPY, 0, 0), S(OP_REGS1, 0, 0) } },
    { 0x0AA, 0x0AA, { S(OP_BATCH, SKIN_LIT | SKIN_DISSOLVE, 0x0AC) } },
    /* lit, two textures */
    { 0x0AE, 0x0B0, { { 0 } } },
    { 0x0B0, 0x0BB, { LIT_PASS, S(OP_COPY, 0, 0), S(OP_REGS1, 0, 0), S(OP_BATCH, SKIN_LIT | SKIN_DISSOLVE, 0x0B9) } },
    { 0x0BB, 0x0BD, { { 0 } } },
    { 0x0BD, 0x0B0, { S(OP_TAG2, 0, 0), S(OP_COPY, 0, 0), S(OP_REGS2, 0, 0), S(OP_SECOND_UV, 0, 0x0C5) } },
    /* lit, then a reflection pass */
    REFLECTION(0x0C7, SKIN_LIT | SKIN_DISSOLVE, VU1_MC_REFLECT_LOCAL),
    REFLECTION(0x0DA, SKIN_LIT | SKIN_DISSOLVE, VU1_MC_REFLECT_FACING),
    REFLECTION(0x0ED, SKIN_LIT | SKIN_DISSOLVE, VU1_MC_REFLECT_SPHERE),
    REFLECTION(0x100, SKIN_LIT | SKIN_DISSOLVE, VU1_MC_REFLECT_VIEW),
    /* lit; the tag copy waits for MSCNT */
    { 0x113, 0x119, { S(OP_CONST, 0, 0), S(OP_TAG1, 0, 0), S(OP_REGS1, 0, 0) } },
    { 0x119, 0x11E, { S(OP_COPY, 0, 0), S(OP_BATCH, SKIN_LIT | SKIN_DISSOLVE, 0x11C) } },
    { 0x11E, 0x120, { { 0 } } },
    { 0x120, 0x119, { { 0 } } },
    /* lit, morphed */
    { 0x122, 0x12A, { LIT_PASS, S(OP_COPY, 0, 0), S(OP_REGS1, 0, 0) } },
    { 0x12A, 0x12A, { S(OP_BATCH, SKIN_LIT | SKIN_MORPH | SKIN_DISSOLVE, 0x12C) } },
};

#undef REFLECTION
#undef LIT_PASS
#undef S

static const struct skin_set skin_set = {
    .entries = {
        0x02C, 0x031, 0x031, 0x037, 0x037, 0x08A, 0x08A, 0x09D, 0x09D, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB,
        0x0AB, 0x0AB, 0x0B7, 0x0B7, 0x0D0, 0x0D0, 0x0DC, 0x0DC, 0x0A2, 0x0A2, 0x0A2, 0x0A2, 0x157, 0x157, 0x0F0,
        0x0F0, 0x0FC, 0x0FC, 0x10F, 0x10F, 0x122, 0x122, 0x122, 0x122, 0x135, 0x135, 0x148, 0x148, 0x02C,
    },
    .resumes = skin_resumes,
    .count = sizeof(skin_resumes) / sizeof(skin_resumes[0]),
    .strip = { .in_stride = 5, .out_stride = 3, .textured = 1, .uv_slot = 2, .col_slot = 3, .mode = -1 },
    .facing_scale = 0.5f,
    .facing_alpha = VY,
};

/* MC_SKIN_DISSOLVE culls clipped triangles even when 0x3F3 z asks for no culling. */
static const struct skin_set dissolve_set = {
    .entries = {
        0x02C, 0x031, 0x031, 0x037, 0x037, 0x08A, 0x08A, 0x09D, 0x09D, 0x0A2, 0x0A2, 0x0A2, 0x0A2, 0x0A2, 0x0A2,
        0x0A2, 0x0A2, 0x0AE, 0x0AE, 0x122, 0x122, 0x122, 0x122, 0x122, 0x122, 0x122, 0x122, 0x122, 0x122, 0x122,
        0x122, 0x0C7, 0x0C7, 0x0DA, 0x0DA, 0x0ED, 0x0ED, 0x0ED, 0x0ED, 0x100, 0x100, 0x113, 0x113, 0x02C,
    },
    .resumes = dissolve_resumes,
    .count = sizeof(dissolve_resumes) / sizeof(dissolve_resumes[0]),
    .strip = { .in_stride = 5, .out_stride = 3, .textured = 1, .uv_slot = 2, .col_slot = 3, .mode = -1,
               .always_cull = 1 },
    .facing_scale = 0.400000006f, /* LOI 0.4 */
    .facing_alpha = VZ,
    .stale_sphere = 1,
};

/*
 * The reflection passes (vu1_mc_reflection), in the space the batch's
 * blended normals are already in (an identity matrix the microcode builds
 * from VF00), sending the whole RGBA. The sphere map adds VF24 as
 * MC_SOLID's does: the blend leaves it (0, 0, 0, 1), the clipper a colour.
 * MC_SKIN scales alpha by the constants' y in all four, MC_SKIN_DISSOLVE's
 * facing pass by z, with u and v times 0.4 instead of 0.5; its sphere pass
 * never loads the first vertex's position and uses what VF18 holds.
 */
static void reflection(struct vu1 *vu, const struct skin_set *set, uint16_t ret, enum vu1_mc_reflection kind)
{
    static const vu1_vec identity[3] = {
        { { 1.0f, 0.0f, 0.0f, 0.0f } },
        { { 0.0f, 1.0f, 0.0f, 0.0f } },
        { { 0.0f, 0.0f, 1.0f, 0.0f } },
    };
    int facing = kind == VU1_MC_REFLECT_FACING;
    struct vu1_mc_reflection_pass p = {
        .kind = kind,
        .view = identity,
        .alpha_field = facing ? set->facing_alpha : VY,
        .rgba_mask = MXYZW,
        .uv_scale = facing ? set->facing_scale : 0.5f,
        .stale_first_position = kind == VU1_MC_REFLECT_SPHERE && set->stale_sphere,
        .strip = set->strip,
    };
    vu1_mc_reflection(vu, ret, &p);
}

static void step(struct vu1 *vu, const struct skin_set *set, const struct step *s)
{
    switch (s->op) {
    case OP_KICK_TOP:
        vu1_xgkick(vu, vu->top & 0x3FFu);
        break;
    case OP_CONST:
        K = vu1_ld(vu, MEM_CONST);
        break;
    case OP_TAG1:
        vu->vf[26] = vu1_ld(vu, MEM_TAG1);
        break;
    case OP_TAG2:
        vu->vf[26] = vu1_ld(vu, MEM_TAG2);
        break;
    case OP_COPY:
        vu1_st(vu, MEM_CLIP_TAG, vu->vf[26], MXYZW);
        break;
    case OP_REGS1:
        vu1_xgkick(vu, MEM_REGS1);
        break;
    case OP_REGS2:
        vu1_xgkick(vu, MEM_REGS2);
        break;
    case OP_MATRICES:
        vu1_mc_load_matrices(vu);
        vu->vf[26] = vu1_ld(vu, MEM_LIGHT);
        break;
    case OP_CAMERA:
        vu1_mc_camera_matrices(vu);
        break;
    case OP_CONST_YZ:
        vu->vf[26] = vu1_ld(vu, MEM_CONST2);
        vu1_ld_mask(vu, MEM_CONST2, &K, MY | MZ);
        break;
    case OP_BATCH:
        batch_skin(vu, s->ret, s->arg, &set->strip);
        break;
    case OP_SECOND_UV:
        batch_second_uv(vu, s->ret, &set->strip);
        break;
    case OP_REFLECT:
        reflection(vu, set, s->ret, (enum vu1_mc_reflection)s->arg);
        break;
    default:
        break;
    }
}

/* Runs from program address `pc` to the next E bit; leaves `tpc` where MSCNT resumes. */
static void run(struct vu1 *vu, const struct skin_set *set, uint16_t pc)
{
    for (size_t i = 0; i < set->count; i++) {
        const struct resume *r = &set->resumes[i];
        if (r->pc != pc)
            continue;
        for (int k = 0; k < 5 && r->steps[k].op != OP_END; k++)
            step(vu, set, &r->steps[k]);
        vu->tpc = r->tpc;
        return;
    }
    vu->tpc = pc; /* not a place the game starts or resumes this program */
}

static void call(struct vu1 *vu, const struct skin_set *set, uint32_t addr)
{
    addr &= 0x7FFu;
    run(vu, set, addr < 0x2C ? set->entries[addr] : (uint16_t)addr);
}

void vu1_mc_skin_call(struct vu1 *vu, uint32_t addr)
{
    call(vu, &skin_set, addr);
}

void vu1_mc_skin_continue(struct vu1 *vu)
{
    run(vu, &skin_set, (uint16_t)vu->tpc);
}

void vu1_mc_skin_dissolve_call(struct vu1 *vu, uint32_t addr)
{
    call(vu, &dissolve_set, addr);
}

void vu1_mc_skin_dissolve_continue(struct vu1 *vu)
{
    run(vu, &dissolve_set, (uint16_t)vu->tpc);
}
