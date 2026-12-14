/*
 * MC_MESH, the VU1 microprogram set for meshes (MicroCode[10]), translated
 * by hand from the microcode (docs/vu1-microprograms.md).
 *
 * It has MC_SOLID's data memory map, entries for constants and matrices and
 * clipper (vu1_mc_common.c), with a batch of its own. A batch vertex is 4
 * qwords: position, normal, texture coordinates and colour, all floats.
 * Every other vertex of a batch comes from data memory instead of the
 * packet: a mode's entry keeps a header at 0x000 (copied to 0x1A6) and the
 * vertices after it, and every batch copies the even vertices from there
 * (from the vertex after the first, in one of two buffers in turn) before
 * drawing the batch as a triangle strip. The lit modes light the odd
 * vertices of the kept vertices once, at the entry, and the batch's odd
 * vertices as it draws them.
 *
 * Besides VF01-VF17 the translation keeps VF25 as the microcode leaves it:
 * the textured strips send its w as every vertex's ST w.
 */
#include "vu1_mc_mesh.h"

#include "vu1_mc_common.h"

enum {
    MEM_KEPT = 0x000,   /* the kept vertices' header (count in x) */
    MEM_KEPT_2 = 0x1A6, /* where each mode's entry copies that header */
    MEM_SOURCE = MEM_TAG1, /* x, y, z, w: where the next batches copy from, turn by turn */
    MESH_OUT = 0xF1,    /* the output buffer, after TOP */
};

enum { MESH_TEXTURED = 1, MESH_LIT = 2 };

/* The clipper: ST at slot 2 and colour at 3, recentred with a 1/3 one ulp below 0.333333313. */
static const struct vu1_mc_strip mesh_strip = {
    .in_stride = 4,
    .out_stride = 3,
    .textured = 1,
    .uv_slot = 2,
    .col_slot = 3,
    .third = 0.333332986f, /* LOI 0.333332986 */
};

/* The lit colour: the light matrices on the normal (w 1), then times the colour, clamped to 255 (alpha too). */
static vu1_vec light(const struct vu1 *vu, vu1_vec nrm, vu1_vec col)
{
    vu1_vec l = vu1_xform1(M_LIGHT, nrm);
    for (int i = 0; i < 4; i++)
        l.f[i] = vu1_max(l.f[i], 0.0f);
    vu1_vec lc = vu1_xform1(M_COLOR, l);
    for (int i = 0; i < 3; i++)
        col.f[i] = lc.f[i] * col.f[i];
    for (int i = 0; i < 4; i++)
        col.f[i] = vu1_min(col.f[i], 255.0f);
    return col;
}

/*
 * Every mode's entry: the kept vertices' header copied to 0x1A6, and the
 * copy sources set to 0x005 and 0x1AB (the second vertex after either
 * header) in turn.
 */
static void begin_mode(struct vu1 *vu)
{
    vu1_st(vu, MEM_KEPT_2, vu1_ld(vu, MEM_KEPT), MXYZW);
    vu1_isw(vu, MEM_SOURCE, VX, 0x005);
    vu1_isw(vu, MEM_SOURCE, VZ, 0x005);
    vu1_isw(vu, MEM_SOURCE, VY, 0x1AB);
    vu1_isw(vu, MEM_SOURCE, VW, 0x1AB);
}

/*
 * The lit modes' entry: lights every odd vertex after TOP + 1 in place, as
 * many pairs as the header at 0x000 (not at TOP) counts. The count is
 * taken down two at a time, so an odd one runs on through the 16 bits. (The
 * first lit mode also transforms each position and divides by its w, then
 * uses neither.)
 */
static void light_kept(struct vu1 *vu)
{
    uint16_t left = vu1_ilw(vu, MEM_KEPT, VX) & 0x7FFFu;
    uint16_t v = (uint16_t)((vu->top & 0x3FFu) + 1);
    do {
        v = (uint16_t)(v + 4);
        vu1_vec col = light(vu, vu1_ld(vu, (uint32_t)(v + 1)), vu1_ld(vu, (uint32_t)(v + 3)));
        v = (uint16_t)(v + 4);
        left = (uint16_t)(left - 2);
        vu1_st(vu, (uint32_t)(v - 1), col, MXYZW);
    } while (left != 0);
}

/*
 * Before each batch: the source for this batch is 0x3F0 x, and 0x3F0
 * rotates (MR32) so the next batch takes the other one. Every even vertex
 * of the batch at TOP is copied from the source's vertex of the same
 * number (4 qwords, every 8), two at a time as in the strip.
 */
static void copy_kept(struct vu1 *vu)
{
    uint16_t top = (uint16_t)(vu->top & 0x3FFu);
    uint16_t dst = (uint16_t)(top + 1), left = vu1_ilw(vu, top, VX) & 0x7FFFu;
    uint16_t src = vu1_ilw(vu, MEM_SOURCE, VX);
    vu1_vec s = vu1_ld(vu, MEM_SOURCE), rot = { { 0 } };
    rot.u[VX] = s.u[VY];
    rot.u[VY] = s.u[VZ];
    rot.u[VZ] = s.u[VW];
    rot.u[VW] = s.u[VX];
    vu1_st(vu, MEM_SOURCE, rot, MXYZW);
    do {
        for (int i = 0; i < 4; i++)
            vu1_st(vu, (uint32_t)(dst + i), vu1_ld(vu, (uint32_t)(src + i)), MXYZW);
        left = (uint16_t)(left - 2);
        dst = (uint16_t)(dst + 8);
        src = (uint16_t)(src + 8);
    } while (left != 0);
}

/* Where the strip loop is. */
struct strip {
    uint16_t in, out; /* the next vertex in the batch; the end of the output so far */
    uint16_t left;    /* vertices left (VI03) */
    int16_t first_two; /* counts down the strip's first two vertices, which start no triangle */
    uint16_t clips;   /* triangles marked for the clipper */
    int textured;
};

/*
 * One strip vertex: transformed, its colour from the batch (lit: lit, and
 * written back), and the triangle it ends marked. A vertex outside the
 * clip-test box sets ADC on its own XYZF2 (OR into the fog word). If the
 * triangle is not wholly outside one plane (the far one too), 0x8000 goes
 * into the w of the output qword three back: the vertex's ST w with
 * texture, but without texture the previous vertex's XYZF2 w, while the
 * clipper looks for it in each vertex's RGBAQ w.
 */
static void strip_vertex(struct vu1 *vu, struct strip *s, int lit)
{
    uint16_t in = s->in;
    vu1_vec pos = vu1_ld(vu, in), col = vu1_ld(vu, (uint32_t)(in + 3));
    s->in = (uint16_t)(in + 4);
    s->out = (uint16_t)(s->out + (s->textured ? 3 : 2));
    s->left--;
    s->first_two--;
    vu1_vec scr = vu1_xform1(M_SCREEN, pos), clp = vu1_xform1(M_CLIP, pos);
    float q = vu1_div(1.0f, scr.f[VW]);
    if (lit) {
        col = light(vu, vu1_ld(vu, (uint32_t)(in + 1)), col);
        vu1_st(vu, (uint32_t)(in + 3), col, MXYZW);
    }
    vu1_clip(vu, clp);
    vu1_vec xyzf;
    xyzf.f[VX] = scr.f[VX] * q;
    xyzf.f[VY] = scr.f[VY] * q;
    xyzf.f[VZ] = scr.f[VZ] * q;
    xyzf.f[VW] = vu1_mc_fog_clamped(vu1_mc_fog_base(vu) + K.f[VX] * q);
    xyzf = vu1_vftoi(xyzf, 4);
    if (s->textured) {
        vu1_vec uv = vu1_ld(vu, (uint32_t)(in + 2)), st = vu->vf[25];
        for (int i = 0; i < 3; i++)
            st.f[i] = uv.f[i] * q; /* MULq.xyz VF25: w stays */
        vu->vf[25] = st;
        vu1_st(vu, (uint32_t)(s->out - 3), st, MXYZW);
    }
    vu1_st(vu, (uint32_t)(s->out - 2), vu1_vftoi(col, 0), MXYZW);
    vu1_st(vu, (uint32_t)(s->out - 1), xyzf, MXYZW);
    if ((vu->clip & 0x03FFFFu) == 0)
        return;
    vu1_isw(vu, (uint32_t)(s->out - 1), VW, (uint16_t)(vu1_ilw(vu, (uint32_t)(s->out - 1), VW) | 0x8000u));
    if (s->first_two < 0 && !vu1_mc_triangle_outside_one_plane(vu, 1)) {
        vu1_isw(vu, (uint32_t)(s->out - 3), VW, 0x8000);
        s->clips++;
    }
}

/*
 * L0B5 (not lit), L179 (textured), L264 (lit), L353 (lit, textured): draw
 * the batch at TOP into TOP + 0xF1 (not where its GIF tag says), two
 * vertices a pass, the second one lit in the lit modes. Then the clipper
 * for each vertex whose RGBAQ (without texture) or ST (with) has w 0x8000,
 * and the strip is sent.
 */
static void batch(struct vu1 *vu, uint16_t ret, int kind)
{
    uint16_t top = (uint16_t)(vu->top & 0x3FFu), base = (uint16_t)(top + MESH_OUT);
    struct strip s = { (uint16_t)(top + 1), (uint16_t)(base + 1), vu1_ilw(vu, top, VX) & 0x7FFFu, 2, 0,
                       kind & MESH_TEXTURED };
    vu1_st(vu, base, vu1_ld(vu, top), MXYZW);
    vu->i = 255.0f; /* LOI 255 */
    do {
        strip_vertex(vu, &s, 0);
        strip_vertex(vu, &s, kind & MESH_LIT);
    } while (s.left != 0);

    vu1_isw(vu, MEM_SCRATCH, VY, base);
    vu1_isw(vu, MEM_SCRATCH, VZ, s.clips);
    vu1_isw(vu, MEM_SCRATCH, VW, ret);
    if (s.clips) {
        uint16_t left = vu1_ilw(vu, top, VX) & 0x7FFFu;
        uint16_t p = (uint16_t)(base + 1), in = (uint16_t)(top + 1);
        do {
            uint16_t flag = vu1_ilw(vu, p, VW);
            p = (uint16_t)(p + (s.textured ? 3 : 2));
            in = (uint16_t)(in + 4);
            left--;
            if (flag == 0x8000)
                vu1_mc_clip_textured_triangle(vu, in, &mesh_strip);
        } while (left != 0);
    }
    vu1_xgkick(vu, vu1_ilw(vu, MEM_SCRATCH, VY));
}

/* MSCAL operand -> program address, from the entry table at the start of the program. */
static const uint16_t entries[0x18] = {
    0x018, 0x01D, 0x01D, 0x023, 0x023, 0x02A, 0x02A, 0x089, 0x089, 0x08E, 0x08E, 0x08E,
    0x08E, 0x08E, 0x08E, 0x08E, 0x08E, 0x14E, 0x14E, 0x219, 0x219, 0x304, 0x304, 0x018,
};

/* Runs from program address `pc` to the next E bit; leaves `tpc` where MSCNT resumes. */
static void run(struct vu1 *vu, uint16_t pc)
{
    switch (pc) {
    case 0x018: /* send the GIF packet at TOP */
        vu1_xgkick(vu, vu->top & 0x3FFu);
        vu->tpc = 0x01D;
        return;
    case 0x01D: /* load the constants */
        K = vu1_ld(vu, MEM_CONST);
        vu->tpc = 0x023;
        return;
    case 0x023: /* copy the GIF tag for clipped polygons */
        vu->vf[26] = vu1_ld(vu, MEM_TAG1);
        vu1_st(vu, MEM_CLIP_TAG, vu->vf[26], MXYZW);
        vu->tpc = 0x02A;
        return;
    case 0x02A: /* the local matrix at TOP (VF26 is one of its temporaries) */
        vu1_mc_load_matrices(vu);
        vu->vf[26] = vu1_ld(vu, MEM_LIGHT);
        vu->tpc = 0x076;
        return;
    case 0x076: /* the camera matrices themselves */
        vu1_mc_camera_matrices(vu);
        vu->tpc = 0x089;
        return;
    case 0x089: /* refresh the constants' y and z */
        vu->vf[26] = vu1_ld(vu, MEM_CONST2);
        vu1_ld_mask(vu, MEM_CONST2, &K, MY | MZ);
        vu->tpc = 0x08E;
        return;

    case 0x08E: /* not lit (this one reloads the constants) */
        K = vu1_ld(vu, MEM_CONST);
        begin_mode(vu);
        vu->tpc = 0x09A;
        return;
    case 0x09A:
    case 0x0B3:
        copy_kept(vu);
        batch(vu, 0x0B1, 0);
        vu->tpc = 0x0B3;
        return;

    case 0x14E: /* textured */
        begin_mode(vu);
        vu1_xgkick(vu, MEM_REGS1);
        vu->tpc = 0x15C;
        return;
    case 0x15C:
    case 0x177:
        copy_kept(vu);
        batch(vu, 0x175, MESH_TEXTURED);
        vu->tpc = 0x177;
        return;

    case 0x219: /* lit */
        begin_mode(vu);
        light_kept(vu);
        vu->tpc = 0x249;
        return;
    case 0x249:
    case 0x262:
        copy_kept(vu);
        batch(vu, 0x260, MESH_LIT);
        vu->tpc = 0x262;
        return;

    case 0x304: /* lit, textured */
        begin_mode(vu);
        vu1_xgkick(vu, MEM_REGS1);
        light_kept(vu);
        vu->tpc = 0x336;
        return;
    case 0x336:
    case 0x351:
        copy_kept(vu);
        batch(vu, 0x34F, MESH_LIT | MESH_TEXTURED);
        vu->tpc = 0x351;
        return;

    default:
        vu->tpc = pc; /* not a place the game starts or resumes this program */
        return;
    }
}

void vu1_mc_mesh_call(struct vu1 *vu, uint32_t addr)
{
    addr &= 0x7FFu;
    run(vu, addr < 0x18 ? entries[addr] : (uint16_t)addr);
}

void vu1_mc_mesh_continue(struct vu1 *vu)
{
    run(vu, (uint16_t)vu->tpc);
}
