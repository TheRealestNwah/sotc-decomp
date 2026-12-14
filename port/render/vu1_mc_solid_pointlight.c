/*
 * MC_SOLID_POINTLIGHT, the VU1 microprogram set for rigid models lit by one
 * point light (MicroCode[4]), translated by hand from the microcode
 * (docs/vu1-microprograms.md).
 *
 * MC_SOLID's data memory map and entries for constants and matrices, and
 * one textured draw mode, alone or followed by MC_SOLID's second texture
 * pass. A batch vertex is 4 qwords: position, normal, texture coordinates
 * (4.12 fixed point, x and y only) and colour. The light comes from where
 * the other sets keep their light matrices: 0x3D8 xyz is its position in
 * model space and w its range, 0x3DC xyz its colour. The clipper is
 * MC_SOLID_DISSOLVE's (no culling, MC_MESH's recentring).
 *
 * Besides VF01-VF17 (of which the batch uses VF09-VF11, VF13 and VF14 as
 * temporaries) the translation keeps VF25 as the microcode leaves it: every
 * vertex's ST w is VF25 w, never written by this set except through the
 * clipper.
 */
#include "vu1_mc_solid_pointlight.h"

#include "vu1_mc_common.h"

static const struct vu1_mc_strip strip = {
    .in_stride = 4, .out_stride = 3, .textured = 1, .uv_slot = 2, .col_slot = 3, .never_cull = 1,
    .third = 0.333332986f, /* LOI 0.333332986 */
};

/* What the transform of one vertex leaves in the registers. */
struct transformed {
    vu1_vec scr; /* VF11: screen position times Q, w the fog before clamping */
    vu1_vec st;  /* VF21: ST as floats, z 1, w 0 */
    vu1_vec d;   /* VF14: light position - vertex position, w its squared length */
    float q;
};

/* 1.0 * a.x + 1.0 * b.y + 1.0 * c.z, accumulated in that order (MULAx.w, MADDAy.w, MADDz.w with VF00). */
static float sum3(vu1_vec v)
{
    float acc = 1.0f * v.f[VX];
    acc = acc + 1.0f * v.f[VY];
    return acc + 1.0f * v.f[VZ];
}

static struct transformed transform(struct vu1 *vu, uint16_t in)
{
    struct transformed t;
    vu1_vec pos = vu1_ld(vu, in), raw = vu1_ld(vu, (uint32_t)(in + 2)), sq;
    for (int i = 0; i < 3; i++)
        t.d.f[i] = vu->vf[13].f[i] - pos.f[i];
    for (int i = 0; i < 3; i++)
        sq.f[i] = t.d.f[i] * t.d.f[i];
    t.d.f[VW] = sum3(sq);
    vu1_vec scr = vu1_xform1(M_SCREEN, pos);
    t.q = vu1_div(1.0f, scr.f[VW]);
    for (int i = 0; i < 3; i++)
        t.scr.f[i] = scr.f[i] * t.q;
    t.scr.f[VW] = vu1_mc_fog_base(vu) + K.f[VX] * t.q;
    t.st.f[VX] = vu1_itof((int32_t)raw.u[VX], 12); /* LQ.xy, ITOF12.xy */
    t.st.f[VY] = vu1_itof((int32_t)raw.u[VY], 12);
    t.st.f[VZ] = 1.0f; /* MR32.zw from VF00 */
    t.st.f[VW] = 0.0f;
    for (int i = 0; i < 3; i++)
        vu->vf[25].f[i] = t.st.f[i] * t.q; /* MULq.xyz: w stays */
    return t;
}

/*
 * L0D4: the point light. For each vertex, d = light - position, then
 *   intensity = max(n . d / |d|, 0) * max(1 - |d| / range, 0)
 * and the colour is the vertex colour plus light colour * intensity * 255,
 * clamped to 255 in all four fields (alpha too). The loop transforms the
 * vertex after the last one too, which only shows in VF11, VF14 and VF25.
 */
static void batch(struct vu1 *vu, uint16_t ret)
{
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    vu->vf[13] = vu1_ld(vu, MEM_LIGHT);
    float inv_range = vu1_div(1.0f, vu->vf[13].f[VW]);
    vu->vf[13].f[VW] = 1.0f * inv_range; /* MULq.w VF13, VF00, Q */
    vu->vf[9] = vu1_ld(vu, MEM_COLOR);
    vu->i = 255.0f; /* LOI 255 */
    int16_t first_two = 2;
    uint16_t left = b.count;
    struct transformed t = transform(vu, in);
    do {
        vu1_vec nrm = vu1_ld(vu, (uint32_t)(in + 1));
        vu1_vec col = vu1_vitof(vu1_ld(vu, (uint32_t)(in + 3)), 0);
        vu1_vec xyzf = t.scr;
        xyzf.f[VW] = vu1_mc_fog_clamped(xyzf.f[VW]);
        vu1_clip(vu, vu1_xform1(M_CLIP, vu1_ld(vu, in)));
        vu1_vec st_out = vu->vf[25];

        float rinv = vu1_rsqrt(1.0f, t.d.f[VW]);
        vu1_vec dn = t.d, nl;
        for (int i = 0; i < 3; i++)
            dn.f[i] = dn.f[i] * rinv;
        float dist = vu1_sqrt(t.d.f[VW]);
        for (int i = 0; i < 3; i++)
            nl.f[i] = dn.f[i] * nrm.f[i];
        float att = vu->vf[13].f[VW] * dist;
        float ndotl = sum3(nl);
        att = 1.0f - att;
        ndotl = vu1_max(ndotl, 0.0f);
        att = vu1_max(att, 0.0f);
        float intensity = ndotl * att;
        vu1_vec add;
        for (int i = 0; i < 3; i++)
            add.f[i] = vu->vf[9].f[i] * intensity;
        for (int i = 0; i < 3; i++)
            add.f[i] = add.f[i] * vu->i;
        for (int i = 0; i < 3; i++)
            col.f[i] = add.f[i] + col.f[i];
        for (int i = 0; i < 4; i++)
            col.f[i] = vu1_min(col.f[i], 255.0f);

        vu1_st(vu, (uint32_t)(in + 2), t.st, MXYZW);
        vu1_st(vu, out, st_out, MXYZW);
        in = (uint16_t)(in + 4);
        out = (uint16_t)(out + 3);
        vu1_st(vu, (uint32_t)(in - 1), col, MXYZW);
        vu1_st(vu, (uint32_t)(out - 1), vu1_vftoi(xyzf, 4), MXYZW);
        vu1_st(vu, (uint32_t)(out - 2), vu1_vftoi(col, 0), MXYZW);
        vu->vf[10] = col;

        t = transform(vu, in); /* the next vertex, or the one after the last */
        left--;
        first_two--;
        vu1_mc_mark_vertex(vu, out, first_two, &b.clips);
    } while (left != 0);
    vu->vf[11] = t.scr;
    vu->vf[14] = t.d;
    vu1_mc_batch_end(vu, &b, ret, &strip);
}

/* The draw mode's GS state: its GIF tag for clipped polygons, the constants, the register packet. */
static void begin_pass(struct vu1 *vu, int second)
{
    vu1_vec tag = vu1_ld(vu, second ? MEM_TAG2 : MEM_TAG1);
    if (!second)
        K = vu1_ld(vu, MEM_CONST);
    vu1_st(vu, MEM_CLIP_TAG, tag, MXYZW);
    vu1_xgkick(vu, second ? MEM_REGS2 : MEM_REGS1);
}

/* MSCAL operand -> program address, from the entry table at the start of the program. */
static const uint16_t entries[0x20] = {
    0x020, 0x025, 0x025, 0x02B, 0x02B, 0x032, 0x032, 0x091, 0x091, 0x096, 0x096, 0x096, 0x096, 0x096, 0x096, 0x096,
    0x096, 0x096, 0x096, 0x096, 0x096, 0x0A1, 0x0A1, 0x020, 0x020, 0x020, 0x020, 0x020, 0x020, 0x020, 0x020, 0x020,
};

/* Runs from program address `pc` to the next E bit; leaves `tpc` where MSCNT resumes. */
static void run(struct vu1 *vu, uint16_t pc)
{
    for (;;) {
        switch (pc) {
        case 0x020: /* send the GIF packet at TOP */
            vu1_xgkick(vu, vu->top & 0x3FFu);
            vu->tpc = 0x025;
            return;
        case 0x025: /* load the constants */
            K = vu1_ld(vu, MEM_CONST);
            vu->tpc = 0x02B;
            return;
        case 0x02B: /* copy the first pass's GIF tag */
            vu1_st(vu, MEM_CLIP_TAG, vu1_ld(vu, MEM_TAG1), MXYZW);
            vu->tpc = 0x032;
            return;
        case 0x032: /* the local matrix at TOP */
            vu1_mc_load_matrices(vu);
            vu->tpc = 0x07E;
            return;
        case 0x07E: /* the camera matrices themselves (no local matrix) */
            vu1_mc_camera_matrices(vu);
            vu->tpc = 0x091;
            return;
        case 0x091: /* refresh the constants' y and z */
            vu1_ld_mask(vu, MEM_CONST2, &K, MY | MZ);
            vu->tpc = 0x096;
            return;

        case 0x096: /* one pass */
            begin_pass(vu, 0);
            vu->tpc = 0x09D;
            return;
        case 0x09D:
            batch(vu, 0x09F);
            vu->tpc = 0x09D;
            return;

        case 0x0A1: /* two textures */
            begin_pass(vu, 0);
            vu->tpc = 0x0A8;
            return;
        case 0x0A8:
            batch(vu, 0x0AA);
            vu->tpc = 0x0AC;
            return;
        case 0x0AC:
            begin_pass(vu, 1);
            vu->tpc = 0x0B2;
            return;
        case 0x0B2:
            vu1_mc_second_uv(vu, 0x0B4, &strip, 1);
            pc = 0x0A1;
            continue;
        default:
            /* Not a place the game starts or resumes this program. */
            vu->tpc = pc;
            return;
        }
    }
}

void vu1_mc_solid_pointlight_call(struct vu1 *vu, uint32_t addr)
{
    addr &= 0x7FFu;
    run(vu, addr < 0x20 ? entries[addr] : (uint16_t)addr);
}

void vu1_mc_solid_pointlight_continue(struct vu1 *vu)
{
    run(vu, (uint16_t)vu->tpc);
}
