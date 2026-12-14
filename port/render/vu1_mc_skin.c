/*
 * MC_SKIN, the VU1 microprogram set for skinned models (MicroCode[5]),
 * translated by hand from the microcode (docs/vu1-microprograms.md).
 *
 * It shares MC_SOLID's data memory map, entry points for constants and
 * matrices, end of batch, clipper and reflection passes (vu1_mc_common.c).
 * What is its own: every vertex is blended from bone matrices kept in data
 * memory, and the clipper keeps the clip-test matrix and the texture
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
 * Besides VF01-VF17, the translation keeps VF24, VF26 and I as the
 * microcode leaves them (see vu1_mc_common.c): entry 0x2A stores VF26 as the
 * clipped polygons' GIF tag on every batch after the first, and the sphere
 * reflection reads VF24.
 */
#include "vu1_mc_skin.h"

#include "vu1_mc_common.h"

enum skin { SKIN_LIT, SKIN_LIT_ALPHA, SKIN_UNLIT, SKIN_MORPH };

static const struct vu1_mc_strip skin_strip = { 5, 3, 1, 2, 3, -1, 0, 0 };

/*
 * Adds bone `k` (fields k mod 4 of the converted bones qword) to the
 * blended position (all four fields, w unweighted) and normal (x, y, z).
 * The position goes through the whole matrix, the normal through its first
 * three rows with VF00 as the fourth.
 */
static void add_bone(const struct vu1 *vu, vu1_vec index, vu1_vec weight, int k, vu1_vec pos, vu1_vec nrm,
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
}

/*
 * L21C (lit), L302 (lit, alpha scaled by 0x3F8 w once per extra bone), L3E9
 * (not lit), L4CF (lit, with a morph offset): blend each vertex's position
 * and normal from its bones, then transform, light and mark it like
 * MC_SOLID's lit mode. The blended position, normal (lit modes) and
 * texture coordinates as floats and the clamped colour go back into the
 * batch for the clipper and the reflection passes.
 *
 * Quirks kept on purpose: the blended position's w is 1 plus the sum of
 * every bone's unweighted w; the lit modes reload the light colour matrix
 * into VF09-12 for every vertex and use VF09-12 as temporaries, so after a
 * batch they hold the last vertex's colour, XYZF2 and RGBA and a prefetch.
 */
static void batch_skin(struct vu1 *vu, uint16_t ret, enum skin kind)
{
    int lit = kind != SKIN_UNLIT, stride = kind == SKIN_MORPH ? 6 : 5;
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
    do {
        vu1_vec bones = vu1_ld(vu, (uint32_t)(in + 4));
        vu1_vec pos = vu1_ld(vu, in), nrm = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 1)), 12);
        vu1_vec st = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 2)), 12);
        vu1_vec col = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 3)), 0);
        if (kind == SKIN_MORPH) {
            vu1_vec delta = vu1_ld(vu, (uint32_t)(in + 5)), weight = vu1_ld(vu, MEM_CONST2);
            for (int i = 0; i < 3; i++)
                pos.f[i] = (pos.f[i] + 0.0f) + delta.f[i] * weight.f[VX]; /* ADDAx, MADDx */
        }

        /* The blend. */
        vu1_vec index = vu1_vftoi(bones, 0), weight;
        for (int i = 0; i < 4; i++)
            weight.f[i] = bones.f[i] - vu1_itof((int32_t)index.u[i], 0);
        vu1_vec bpos = vu->vf[0], bnrm = vu->vf[0];
        uint16_t loops = (uint16_t)bones.u[VW]; /* a 16-bit loop counter: 0 means 65536 */
        int k = 0;
        do {
            if (kind == SKIN_LIT_ALPHA)
                col.f[VW] = col.f[VW] * vu1_ld(vu, MEM_ALPHA).f[VW];
            add_bone(vu, index, weight, k++, pos, nrm, &bpos, &bnrm);
        } while (--loops != 0);
        add_bone(vu, index, weight, k, pos, nrm, &bpos, &bnrm);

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

    /* What the last vertex leaves in registers, prefetches of the next included. */
    vu->vf[9] = kind == SKIN_MORPH ? vu1_ld(vu, (uint32_t)(in + 5)) : colc;
    vu->vf[10] = xyzf;
    vu->vf[11] = rgba;
    vu->vf[12] = kind == SKIN_MORPH ? vu1_ld(vu, MEM_CONST2) : vu1_ld(vu, in);
    vu1_vec next = vu1_vftoi(vu1_ld(vu, (uint32_t)(in + 4)), 0);
    vu1_vec rot = { { next.f[VZ], next.f[VW], next.f[VX], next.f[VY] } };
    vu->vf[24] = vu->vf[0];
    vu->vf[26] = rot;
    vu->i = 255.0f;

    struct vu1_mc_strip s = skin_strip;
    s.in_stride = stride;
    vu1_mc_batch_end(vu, &b, ret, &s);
}

/*
 * L201: the second pass of a two-texture model. The second texture
 * coordinates are the z and w of the first ones (moved, not converted):
 * they are written over x and y for the clipper, and times Q into the
 * output's ST.
 */
static void batch_second_uv(struct vu1 *vu, uint16_t ret)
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
    vu1_mc_batch_end(vu, &b, ret, &skin_strip);
}

/*
 * L163, L180, L1A2, L1DA: the reflection passes (vu1_mc_reflection), in the
 * space the batch's blended normals are already in (an identity matrix the
 * microcode builds from VF00), all with alpha scaled by the constants' y and
 * the whole RGBA sent. The sphere map adds VF24 as MC_SOLID's does: the
 * blend leaves it (0, 0, 0, 1), the clipper a colour.
 */
static void batch_reflection(struct vu1 *vu, uint16_t ret, enum vu1_mc_reflection kind)
{
    static const vu1_vec identity[3] = {
        { { 1.0f, 0.0f, 0.0f, 0.0f } },
        { { 0.0f, 1.0f, 0.0f, 0.0f } },
        { { 0.0f, 0.0f, 1.0f, 0.0f } },
    };
    struct vu1_mc_reflection_pass p = { kind, identity, VY, MXYZW, { 5, 3, 1, 2, 3, -1, 0, 0 } };
    vu1_mc_reflection(vu, ret, &p);
}

/* ---- entry points and MSCNT resume points ---- */

/* The GS state for a pass: its GIF tag (into VF26) and, for the first pass, the constants. */
static void load_pass(struct vu1 *vu, int second)
{
    vu->vf[26] = vu1_ld(vu, second ? MEM_TAG2 : MEM_TAG1);
    if (!second)
        K = vu1_ld(vu, MEM_CONST);
}

static void copy_tag(struct vu1 *vu)
{
    vu1_st(vu, MEM_CLIP_TAG, vu->vf[26], MXYZW);
}

static void kick_regs(struct vu1 *vu, int second)
{
    vu1_xgkick(vu, second ? MEM_REGS2 : MEM_REGS1);
}

/* MSCAL operand -> program address, from the entry table at the start of the program. */
static const uint16_t entries[0x2C] = {
    0x02C, 0x031, 0x031, 0x037, 0x037, 0x08A, 0x08A, 0x09D, 0x09D, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB, 0x0AB,
    0x0AB, 0x0AB, 0x0B7, 0x0B7, 0x0D0, 0x0D0, 0x0DC, 0x0DC, 0x0A2, 0x0A2, 0x0A2, 0x0A2, 0x157, 0x157, 0x0F0,
    0x0F0, 0x0FC, 0x0FC, 0x10F, 0x10F, 0x122, 0x122, 0x122, 0x122, 0x135, 0x135, 0x148, 0x148, 0x02C,
};

/*
 * Lit, then a reflection pass (entries 0x20-0x28): the call ends at once;
 * then one MSCNT for the lit batch, one that ends at once, and one for the
 * reflection batch. Returns 0 if `pc` is none of these resume points.
 */
static int lit_and_reflection(struct vu1 *vu, uint16_t pc)
{
    static const uint16_t starts[4] = { 0x0FC, 0x10F, 0x122, 0x135 };
    for (int r = 0; r < 4; r++) {
        uint16_t start = starts[r];
        switch (pc - start) {
        case 0:
            vu->tpc = (uint16_t)(start + 2);
            return 1;
        case 2:
            load_pass(vu, 0);
            kick_regs(vu, 0);
            copy_tag(vu);
            batch_skin(vu, (uint16_t)(start + 8), SKIN_LIT);
            vu->tpc = (uint16_t)(start + 10);
            return 1;
        case 10:
            vu->tpc = (uint16_t)(start + 12);
            return 1;
        case 12:
            load_pass(vu, 1);
            kick_regs(vu, 1);
            copy_tag(vu);
            batch_reflection(vu, (uint16_t)(start + 17), (enum vu1_mc_reflection)r);
            vu->tpc = (uint16_t)(start + 2);
            return 1;
        default:
            break;
        }
    }
    return 0;
}

/* Runs from program address `pc` to the next E bit; leaves `tpc` where MSCNT resumes. */
static void run(struct vu1 *vu, uint16_t pc)
{
    switch (pc) {
    case 0x02C: /* send the GIF packet at TOP */
        vu1_xgkick(vu, vu->top & 0x3FFu);
        vu->tpc = 0x031;
        return;
    case 0x031: /* load the constants */
        K = vu1_ld(vu, MEM_CONST);
        vu->tpc = 0x037;
        return;
    case 0x037: /* copy the first pass's GIF tag */
        vu->vf[26] = vu1_ld(vu, MEM_TAG1);
        copy_tag(vu);
        vu->tpc = 0x03E;
        return;
    case 0x03E: /* the local matrix at TOP (VF26 is one of its temporaries) */
        vu1_mc_load_matrices(vu);
        vu->vf[26] = vu1_ld(vu, MEM_LIGHT);
        vu->tpc = 0x08A;
        return;
    case 0x08A: /* the camera matrices themselves (no local matrix) */
        vu1_mc_camera_matrices(vu);
        vu->tpc = 0x09D;
        return;
    case 0x09D: /* refresh the constants' y and z */
        vu->vf[26] = vu1_ld(vu, MEM_CONST2);
        vu1_ld_mask(vu, MEM_CONST2, &K, MY | MZ);
        vu->tpc = 0x0A2;
        return;

    case 0x0A2: /* lit, without a register packet */
        load_pass(vu, 0);
        copy_tag(vu);
        vu->tpc = 0x0A7;
        return;
    case 0x0A7:
        batch_skin(vu, 0x0A9, SKIN_LIT);
        vu->tpc = 0x0A7;
        return;

    case 0x0AB: /* lit */
        load_pass(vu, 0);
        copy_tag(vu);
        kick_regs(vu, 0);
        vu->tpc = 0x0B3;
        return;
    case 0x0B3:
        batch_skin(vu, 0x0B5, SKIN_LIT);
        vu->tpc = 0x0B3;
        return;

    case 0x0B7: /* lit, two textures: ends at once */
        vu->tpc = 0x0B9;
        return;
    case 0x0B9:
        load_pass(vu, 0);
        copy_tag(vu);
        kick_regs(vu, 0);
        batch_skin(vu, 0x0C2, SKIN_LIT);
        vu->tpc = 0x0C4;
        return;
    case 0x0C4:
        vu->tpc = 0x0C6;
        return;
    case 0x0C6:
        load_pass(vu, 1);
        copy_tag(vu);
        kick_regs(vu, 1);
        batch_second_uv(vu, 0x0CE);
        vu->tpc = 0x0B9;
        return;

    case 0x0D0: /* lit, alpha scaled */
        load_pass(vu, 0);
        copy_tag(vu);
        kick_regs(vu, 0);
        vu->tpc = 0x0D8;
        return;
    case 0x0D8:
        batch_skin(vu, 0x0DA, SKIN_LIT_ALPHA);
        vu->tpc = 0x0D8;
        return;

    case 0x0DC: /* lit and alpha scaled, two textures: ends at once */
        vu->tpc = 0x0DE;
        return;
    case 0x0DE:
        load_pass(vu, 0);
        kick_regs(vu, 0);
        copy_tag(vu);
        batch_skin(vu, 0x0E4, SKIN_LIT_ALPHA);
        vu->tpc = 0x0E6;
        return;
    case 0x0E6:
        vu->tpc = 0x0E8;
        return;
    case 0x0E8:
        load_pass(vu, 1);
        kick_regs(vu, 1);
        copy_tag(vu);
        batch_second_uv(vu, 0x0ED);
        vu->tpc = 0x0DE;
        return;

    case 0x0F0: /* lit, morphed */
        load_pass(vu, 0);
        copy_tag(vu);
        kick_regs(vu, 0);
        vu->tpc = 0x0F8;
        return;
    case 0x0F8:
        batch_skin(vu, 0x0FA, SKIN_MORPH);
        vu->tpc = 0x0F8;
        return;

    case 0x157: /* not lit */
        load_pass(vu, 0);
        copy_tag(vu);
        kick_regs(vu, 0);
        vu->tpc = 0x15F;
        return;
    case 0x15F:
        batch_skin(vu, 0x161, SKIN_UNLIT);
        vu->tpc = 0x15F;
        return;

    case 0x148: /* lit; the tag copy waits for MSCNT and then uses whatever VF26 holds */
        load_pass(vu, 0);
        kick_regs(vu, 0);
        vu->tpc = 0x14E;
        return;
    case 0x14E:
        copy_tag(vu);
        batch_skin(vu, 0x151, SKIN_LIT);
        vu->tpc = 0x153;
        return;
    case 0x153:
        vu->tpc = 0x155;
        return;
    case 0x155:
        vu->tpc = 0x14E;
        return;

    default:
        break;
    }

    if (!lit_and_reflection(vu, pc))
        vu->tpc = pc; /* not a place the game starts or resumes this program */
}

void vu1_mc_skin_call(struct vu1 *vu, uint32_t addr)
{
    addr &= 0x7FFu;
    run(vu, addr < 0x2C ? entries[addr] : (uint16_t)addr);
}

void vu1_mc_skin_continue(struct vu1 *vu)
{
    run(vu, (uint16_t)vu->tpc);
}
