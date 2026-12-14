/*
 * MC_LINE and MC_COLLISION, the VU1 microprogram sets for debug lines and
 * triangles (MicroCode[11]) and for collision triangles (MicroCode[12]),
 * translated by hand from the microcode (docs/vu1-microprograms.md). They
 * share a clipper of their own, simpler than the other sets': a segment
 * clipper and a polygon clipper that work on positions in model space and
 * test each point against the clip-test matrix (VF05-VF08) plane by plane.
 *
 * MC_LINE has MC_SOLID's entries for constants and matrices (0x00-0x08,
 * the same code 0x14 pairs earlier), one more matrix entry (0x09-0x10) and
 * two draw modes: lines (0x11, 0x12) and triangles (0x13, 0x14). A batch is
 * a GIF tag (x: the vertex count; w: where the output goes, relative to TOP
 * for lines and absolute for triangles) and one position per vertex. The
 * batch goes out as a copy of the tag and one screen position per vertex,
 * the vertices near a clipped one with ADC set; each line or triangle with
 * a vertex outside is marked in the batch and drawn clipped first, from
 * 0x3A0 with the tag copied there.
 *
 * MC_COLLISION has three entries: 0x00 loads two GIF tags, two more and the
 * screen and clip-test matrices from TOP (VF09, VF10, VF23, VF24, VF01-VF08);
 * 0x02 the fill and outline colours (VF17, VF18, integers to floats); 0x04
 * draws the triangle at TOP: filled in the fill colour, then outlined. With
 * a vertex outside (or a stale judgement, see the doc) the outline's three
 * edges are clipped and drawn, then the filled polygon.
 */
#include "vu1_mc_line.h"

#include "vu1_mc_common.h"

#include <math.h>

/* ---- the shared clipper ---- */

/* One clipping plane: the judgement bits of the first and second point, the axis, and +1 or -1 for the side. */
struct plane {
    uint32_t first, second;
    int axis;
    float sign;
};

/* In the order both programs clip: -z, +z, -y, +y, -x, +x. Polygons skip +z. */
static const struct plane planes[6] = {
    { 0x800, 0x20, VZ, -1.0f }, { 0x400, 0x10, VZ, 1.0f }, { 0x200, 0x08, VY, -1.0f },
    { 0x100, 0x04, VY, 1.0f },  { 0x080, 0x02, VX, -1.0f }, { 0x040, 0x01, VX, 1.0f },
};
static const int polygon_planes[5] = { 0, 2, 3, 4, 5 };

/* How far along a -> b the plane is: |da / (db - da)| or, with `first_out`, |db / (db - da)|. */
static float crossing(vu1_vec ca, vu1_vec cb, const struct plane *pl, int first_out)
{
    float wa = ca.f[VW] * pl->sign, wb = cb.f[VW] * pl->sign;
    float da = ca.f[pl->axis] - wa, db = cb.f[pl->axis] - wb;
    float q = vu1_div(first_out ? db : da, db - da);
    return fabsf(1.0f * q);
}

/* from + (to - from) * t, in all four fields. */
static vu1_vec toward(vu1_vec from, vu1_vec to, float t)
{
    vu1_vec r;
    for (int i = 0; i < 4; i++) {
        r.f[i] = to.f[i] - from.f[i];
        r.f[i] = r.f[i] * t;
        r.f[i] = from.f[i] + r.f[i];
    }
    return r;
}

/* The two points' judgements against the clip-test matrix; returns the plane's bits of them. */
static uint32_t judge(struct vu1 *vu, vu1_vec a, vu1_vec b, const struct plane *pl, vu1_vec *ca, vu1_vec *cb)
{
    *ca = vu1_xform(M_CLIP, a);
    *cb = vu1_xform(M_CLIP, b);
    vu1_clip(vu, *ca);
    vu1_clip(vu, *cb);
    return vu->clip & (pl->first | pl->second);
}

/*
 * The segment at src (two positions) against one plane, into dst; returns
 * how many points it wrote (0 or 2). `last` gets the second point as loaded
 * (MC_COLLISION's VF21, whose w it sends later).
 */
static int clip_segment(struct vu1 *vu, uint16_t src, uint16_t dst, const struct plane *pl, vu1_vec *last)
{
    vu1_vec a = vu1_ld(vu, src), b = vu1_ld(vu, (uint32_t)(src + 1)), ca, cb;
    *last = b;
    uint32_t c = judge(vu, a, b, pl, &ca, &cb);
    if (c == (pl->first | pl->second))
        return 0;
    if (c == 0) {
        vu1_st(vu, dst, a, MXYZW);
        vu1_st(vu, (uint32_t)(dst + 1), b, MXYZW);
    } else if (c == pl->first) {
        float t = crossing(ca, cb, pl, 1);
        vu1_st(vu, (uint32_t)(dst + 1), b, MXYZW);
        vu1_st(vu, dst, toward(b, a, t), MXYZW);
    } else {
        float t = crossing(ca, cb, pl, 0);
        vu1_st(vu, dst, a, MXYZW);
        vu1_st(vu, (uint32_t)(dst + 1), toward(a, b, t), MXYZW);
    }
    return 2;
}

/* Copies the polygon's first vertex after its last, as the buffer swaps do before each plane. */
static void close_polygon(struct vu1 *vu, uint16_t src, int n, int stride)
{
    for (int k = 0; k < stride; k++)
        vu1_st(vu, (uint32_t)(src + n * stride + k), vu1_ld(vu, (uint32_t)(src + k)), MXYZW);
}

/*
 * The closed polygon of n vertices at src (a position, and with stride 2 a
 * colour, per vertex) against one plane, into dst; returns the new count.
 * `last` gets the last position loaded (MC_COLLISION's VF21).
 */
static int clip_polygon(struct vu1 *vu, uint16_t src, uint16_t dst, int n, int stride, const struct plane *pl,
                        vu1_vec *last)
{
    int out = 0;
    vu1_vec b = vu1_ld(vu, src), bc = stride == 2 ? vu1_ld(vu, (uint32_t)(src + 1)) : b;
    for (int i = 0; i < n; i++) {
        vu1_vec a = b, ac = bc, ca, cb;
        uint16_t next = (uint16_t)(src + (i + 1) * stride);
        b = vu1_ld(vu, next);
        if (stride == 2)
            bc = vu1_ld(vu, (uint32_t)(next + 1));
        uint32_t c = judge(vu, a, b, pl, &ca, &cb);
        uint16_t o = (uint16_t)(dst + out * stride);
        if (c == (pl->first | pl->second))
            continue;
        if (c == 0) {
            vu1_st(vu, o, a, MXYZW);
            if (stride == 2)
                vu1_st(vu, (uint32_t)(o + 1), ac, MXYZW);
            out++;
        } else if (c == pl->first) {
            float t = crossing(ca, cb, pl, 1);
            vu1_st(vu, o, toward(b, a, t), MXYZW);
            if (stride == 2)
                vu1_st(vu, (uint32_t)(o + 1), toward(bc, ac, t), MXYZW);
            out++;
        } else {
            float t = crossing(ca, cb, pl, 0);
            vu1_st(vu, o, a, MXYZW);
            vu1_st(vu, (uint32_t)(o + stride), toward(a, b, t), MXYZW);
            if (stride == 2) {
                vu1_st(vu, (uint32_t)(o + 1), ac, MXYZW);
                vu1_st(vu, (uint32_t)(o + 3), toward(ac, bc, t), MXYZW);
            }
            out += 2;
        }
    }
    *last = b;
    return out;
}

/* Runs the polygon at 0x360 through the five planes; returns its final count (0: gone) and leaves it at 0x380. */
static int clip_polygon_all(struct vu1 *vu, int stride, vu1_vec *last)
{
    uint16_t src = MEM_POLY_A, dst = MEM_POLY_B;
    int n = 3;
    for (int p = 0; p < 5; p++) {
        close_polygon(vu, src, n, stride);
        n = clip_polygon(vu, src, dst, n, stride, &planes[polygon_planes[p]], last);
        if (n == 0)
            return 0;
        uint16_t t = src;
        src = dst;
        dst = t;
    }
    return n;
}

/* Runs the segment at 0x360 through the six planes; returns 0 if nothing is left (else it is at 0x360). */
static int clip_segment_all(struct vu1 *vu, vu1_vec *last)
{
    uint16_t src = MEM_POLY_A, dst = MEM_POLY_B;
    for (int p = 0; p < 6; p++) {
        if (!clip_segment(vu, src, dst, &planes[p], last))
            return 0;
        uint16_t t = src;
        src = dst;
        dst = t;
    }
    return 1;
}

/* The clipped piece's packet at 0x3A0: first the tag alone with NLOOP 0, then with the vertices. */
static void kick_clip_tag(struct vu1 *vu, int n, const vu1_vec *tag)
{
    vu1_isw(vu, MEM_CLIP_TAG, VX, 0x8000);
    vu1_xgkick(vu, MEM_CLIP_TAG);
    if (tag)
        vu1_st(vu, MEM_CLIP_TAG, *tag, MXYZW);
    vu1_isw(vu, MEM_CLIP_TAG, VX, (uint16_t)(n | 0x8000));
}

/* ---- MC_LINE ---- */

/* Entry 0x09-0x10: the local matrix at TOP with its rows' w forced to (0, 0, 0, 1), then the constants. */
static void line_matrices(struct vu1 *vu)
{
    vu1_vec local[4], m[4];
    uint16_t top = (uint16_t)(vu->top & 0x3FFu);
    for (int i = 0; i < 4; i++)
        local[i] = vu1_ld(vu, (uint32_t)(top + i));
    for (int i = 0; i < 3; i++)
        local[i].f[VW] = 0.0f; /* MR32.w from VF00: its x */
    local[3].f[VW] = 1.0f;
    for (int i = 0; i < 4; i++)
        m[i] = vu1_ld(vu, (uint32_t)(MEM_SCREEN + i));
    for (int i = 0; i < 4; i++)
        M_SCREEN[i] = vu1_xform(m, local[i]);
    for (int i = 0; i < 4; i++)
        m[i] = vu1_ld(vu, (uint32_t)(MEM_CLIPTEST + i));
    for (int i = 0; i < 4; i++)
        M_CLIP[i] = vu1_xform(m, local[i]);
    for (int i = 0; i < 4; i++)
        m[i] = vu1_ld(vu, (uint32_t)(MEM_LIGHT + i));
    for (int i = 0; i < 3; i++)
        M_LIGHT[i] = vu1_xform(m, local[i]);
    for (int i = 0; i < 4; i++)
        vu1_st(vu, (uint32_t)(MEM_LOCAL + i), local[i], MXYZW);
    M_LIGHT[3] = vu1_xform(m, vu->vf[0]);
    for (int i = 0; i < 4; i++)
        M_COLOR[i] = vu1_ld(vu, (uint32_t)(MEM_COLOR + i));
    K = vu1_ld(vu, MEM_CONST);
}

/* A vertex's screen position in 12.4 fixed point (w too). */
static vu1_vec line_screen(vu1_vec scr, float q)
{
    for (int i = 0; i < 4; i++)
        scr.f[i] = scr.f[i] * q;
    return vu1_vftoi(scr, 4);
}

/* The vertex near a clipped one is not drawn: ADC into w's low 16 bits (the high ones cleared). */
static void set_adc(struct vu1 *vu, uint16_t qw)
{
    vu1_isw(vu, qw, VW, (uint16_t)(vu1_ilw(vu, qw, VW) | 0x8000u));
}

/* The pieces of a clipped line or triangle at 0x380 or 0x360, n positions, through 0x3A0. */
static void line_kick_piece(struct vu1 *vu, uint16_t src, int n, int full_xform)
{
    kick_clip_tag(vu, n, NULL);
    for (int i = 0; i < n; i++) {
        vu1_vec p = vu1_ld(vu, (uint32_t)(src + i));
        vu1_vec scr = full_xform ? vu1_xform(M_SCREEN, p) : vu1_xform1(M_SCREEN, p);
        vu1_st(vu, (uint32_t)(MEM_CLIP_TAG + 1 + i), line_screen(scr, vu1_div(1.0f, scr.f[VW])), MXYZW);
    }
    vu1_xgkick(vu, MEM_CLIP_TAG);
}

/* The line from the vertex before `in` - 1 to `in` - 1. */
static void line_clip_line(struct vu1 *vu, uint16_t in)
{
    for (int k = 0; k < 2; k++) {
        vu1_vec p = vu1_ld(vu, (uint32_t)(in - 2 + k));
        p.f[VW] = 1.0f;
        vu1_st(vu, (uint32_t)(MEM_POLY_A + k), p, MXYZW);
    }
    vu1_vec last;
    if (clip_segment_all(vu, &last))
        line_kick_piece(vu, MEM_POLY_A, 2, 0);
}

/* The triangle of the two vertices before `in` - 1 and `in` - 1. */
static void line_clip_triangle(struct vu1 *vu, uint16_t in)
{
    for (int k = 0; k < 3; k++) {
        vu1_vec p = vu1_ld(vu, (uint32_t)(in - 3 + k));
        p.f[VW] = 1.0f;
        vu1_st(vu, (uint32_t)(MEM_POLY_A + k), p, MXYZW);
    }
    vu1_vec last;
    int n = clip_polygon_all(vu, 1, &last);
    if (n)
        line_kick_piece(vu, MEM_POLY_B, n, 1);
}

/*
 * FCOR with each mask: the trivial rejects. The line mode's were written
 * for a 12-bit clipping flag and never fire (see the doc); the triangle
 * mode's have no +z.
 */
static const uint32_t line_rejects[6] = { 0x0007DF, 0x000BEF, 0x000DF7, 0x000EFB, 0x000F7D, 0x000FBE };
static const uint32_t triangle_rejects[5] = { 0xFDF7DF, 0xFF7DF7, 0xFFBEFB, 0xFFDF7D, 0xFFEFBE };

static int rejected(const struct vu1 *vu, const uint32_t *masks, int n)
{
    for (int i = 0; i < n; i++)
        if (vu1_clip_all(vu, ~masks[i] & 0xFFFFFFu))
            return 1;
    return 0;
}

/*
 * One batch of lines (`triangles` 0) or triangles; `ret` is the address the
 * microcode saves at 0x3F9 w (its own return address).
 */
static void line_batch(struct vu1 *vu, int triangles, uint16_t ret)
{
    uint16_t top = (uint16_t)(vu->top & 0x3FFu), in = (uint16_t)(top + 1);
    uint16_t count = vu1_ilw(vu, top, VX) & 0x7FFFu;
    uint16_t out = vu1_ilw(vu, top, VW);
    if (!triangles)
        out = (uint16_t)(out + top);
    vu1_st(vu, out, vu1_ld(vu, top), MXYZW);
    uint16_t o = (uint16_t)(out + 1), marked = 0;
    int16_t left = triangles ? 2 : 1; /* vertices before the first line or triangle ends */
    if (!triangles) {
        vu1_vec p = vu1_ld(vu, in);
        vu1_vec scr = vu1_xform1(M_SCREEN, p), cl = vu1_xform1(M_CLIP, p);
        float q = vu1_div(1.0f, scr.f[VW]);
        do {
            in++;
            p = vu1_ld(vu, in);
            vu1_clip(vu, cl);
            left--;
            vu1_vec xyz = line_screen(scr, q);
            uint32_t near = vu->clip & 0xFFFu; /* this vertex or the one before */
            scr = vu1_xform1(M_SCREEN, p);
            q = vu1_div(1.0f, scr.f[VW]);
            cl = vu1_xform1(M_CLIP, p);
            vu1_st(vu, o, xyz, MXYZW);
            if (near) {
                set_adc(vu, o);
                if (left < 0 && !rejected(vu, line_rejects, 6)) {
                    vu1_isw(vu, (uint16_t)(in - 1), VW, 1);
                    marked++;
                }
            }
            o++;
        } while (--count != 0);
    } else {
        do {
            vu1_vec p = vu1_ld(vu, in);
            vu1_vec scr = vu1_xform1(M_SCREEN, p);
            vu1_isw(vu, in, VW, 0);
            vu1_vec cl = vu1_xform1(M_CLIP, p);
            in++;
            left--;
            vu1_clip(vu, cl);
            vu1_st(vu, o, line_screen(scr, vu1_div(1.0f, scr.f[VW])), MXYZW);
            if (vu->clip & 0x3FFFFu) { /* this vertex or one of the two before */
                set_adc(vu, o);
                if (left < 0 && !rejected(vu, triangle_rejects, 5)) {
                    marked++;
                    vu1_isw(vu, (uint16_t)(in - 1), VW, 0x8000);
                }
            }
            o++;
        } while (--count != 0);
    }
    vu1_isw(vu, MEM_SCRATCH, VY, out);
    vu1_isw(vu, MEM_SCRATCH, VZ, marked);
    vu1_isw(vu, MEM_SCRATCH, VW, ret);
    if (marked) {
        /*
         * The marked ones again, clipped. Lines test bit 0 of the batch's w,
         * which the loop above sets but never clears; triangles bit 15,
         * which it clears for every vertex first.
         */
        count = vu1_ilw(vu, top, VX) & 0x7FFFu;
        in = (uint16_t)(top + 1);
        do {
            uint16_t w = vu1_ilw(vu, in, VW);
            in++;
            if (!triangles && (w & 1u))
                line_clip_line(vu, in);
            if (triangles && (w & 0x8000u))
                line_clip_triangle(vu, in);
        } while (--count != 0);
    }
    vu1_xgkick(vu, vu1_ilw(vu, MEM_SCRATCH, VY));
}

/* MSCAL operand -> program address: MC_SOLID's table moved 0x14 pairs down, and the line modes. */
static const uint16_t line_entries[0x16] = {
    0x016, 0x01B, 0x01B, 0x021, 0x021, 0x028, 0x028, 0x087, 0x087, 0x08C, 0x08C,
    0x08C, 0x08C, 0x08C, 0x08C, 0x08C, 0x08C, 0x0CB, 0x0CB, 0x0D1, 0x0D1, 0x016,
};

static void line_run(struct vu1 *vu, uint16_t pc)
{
    switch (pc) {
    case 0x016: /* send the GIF packet at TOP */
        vu1_xgkick(vu, vu->top & 0x3FFu);
        vu->tpc = 0x01B;
        return;
    case 0x01B: /* load the constants */
        K = vu1_ld(vu, MEM_CONST);
        vu->tpc = 0x021;
        return;
    case 0x021: /* copy the GIF tag for clipped pieces */
        vu1_st(vu, MEM_CLIP_TAG, vu1_ld(vu, MEM_TAG1), MXYZW);
        vu->tpc = 0x028;
        return;
    case 0x028: /* the local matrix at TOP */
        vu1_mc_load_matrices(vu);
        vu->tpc = 0x074;
        return;
    case 0x074: /* the camera matrices themselves */
        vu1_mc_camera_matrices(vu);
        vu->tpc = 0x087;
        return;
    case 0x087: /* refresh the constants' y and z */
        vu1_ld_mask(vu, MEM_CONST2, &K, MY | MZ);
        vu->tpc = 0x08C;
        return;
    case 0x08C: /* the local matrix at TOP, w column forced */
        line_matrices(vu);
        vu->tpc = 0x0CB;
        return;
    case 0x0CB:
        line_batch(vu, 0, 0x0CD);
        vu->tpc = 0x0CF;
        return;
    case 0x0CF: /* B back to 0x0CB */
        line_batch(vu, 0, 0x0CD);
        vu->tpc = 0x0CF;
        return;
    case 0x0D1:
    case 0x0D5:
        line_batch(vu, 1, 0x0D3);
        vu->tpc = 0x0D5;
        return;
    default:
        vu->tpc = pc; /* not a place the game starts or resumes this program */
        return;
    }
}

void vu1_mc_line_call(struct vu1 *vu, uint32_t addr)
{
    addr &= 0x7FFu;
    line_run(vu, addr < 0x16 ? line_entries[addr] : (uint16_t)addr);
}

void vu1_mc_line_continue(struct vu1 *vu)
{
    line_run(vu, (uint16_t)vu->tpc);
}

/* ---- MC_COLLISION ---- */

#define TAG_FILL (vu->vf[9])   /* the filled triangle's GIF tag */
#define TAG_LINE (vu->vf[10])  /* the outline's */
#define TAG_CLIPPED_FILL (vu->vf[23])
#define TAG_CLIPPED_LINE (vu->vf[24])
#define COL_FILL (vu->vf[17])  /* colours as floats */
#define COL_LINE (vu->vf[18])

static const float z_scale = 1.08000004f; /* LOI 1.08: every screen z is scaled by it */

/* One clipped outline edge, at 0x360. */
static void collision_edge(struct vu1 *vu)
{
    vu1_vec w; /* VF21: only its w survives into the output, first as a float, then as ftoi4's bits */
    if (!clip_segment_all(vu, &w))
        return;
    kick_clip_tag(vu, 2, &TAG_CLIPPED_LINE);
    for (int i = 0; i < 2; i++) {
        vu1_vec scr = vu1_xform(M_SCREEN, vu1_ld(vu, (uint32_t)(MEM_POLY_A + i)));
        float q = vu1_div(1.0f, scr.f[VW]);
        for (int k = 0; k < 3; k++)
            w.f[k] = scr.f[k] * q;
        w.f[VZ] = w.f[VZ] * z_scale;
        vu1_vec col = vu1_vftoi(COL_LINE, 0);
        w = vu1_vftoi(w, 4);
        vu1_st(vu, (uint32_t)(MEM_CLIP_TAG + 1 + 2 * i), col, MXYZW);
        vu1_st(vu, (uint32_t)(MEM_CLIP_TAG + 2 + 2 * i), w, MXYZW);
    }
    vu1_xgkick(vu, MEM_CLIP_TAG);
}

/* The clipped filled triangle, positions and colours at 0x360. */
static void collision_polygon(struct vu1 *vu)
{
    vu1_vec w; /* VF21, as above; its w is clamped to 0..255 for each vertex */
    int n = clip_polygon_all(vu, 2, &w);
    if (!n)
        return;
    kick_clip_tag(vu, n, &TAG_CLIPPED_FILL);
    for (int i = 0; i < n; i++) {
        vu1_vec p = vu1_ld(vu, (uint32_t)(MEM_POLY_B + 2 * i)), c = vu1_ld(vu, (uint32_t)(MEM_POLY_B + 2 * i + 1));
        vu1_vec scr = vu1_xform(M_SCREEN, p);
        vu1_vec col = vu1_vftoi(c, 0);
        float q = vu1_div(1.0f, scr.f[VW]);
        for (int k = 0; k < 3; k++)
            w.f[k] = scr.f[k] * q;
        w.f[VW] = vu1_min(w.f[VW], 255.0f);
        w.f[VW] = vu1_max(w.f[VW], 0.0f);
        w.f[VZ] = w.f[VZ] * z_scale;
        w = vu1_vftoi(w, 4);
        vu1_st(vu, (uint32_t)(MEM_CLIP_TAG + 1 + 2 * i), col, MXYZW);
        vu1_st(vu, (uint32_t)(MEM_CLIP_TAG + 2 + 2 * i), w, MXYZW);
    }
    vu1_xgkick(vu, MEM_CLIP_TAG);
}

/* Entry 0x04 and every MSCNT: the triangle at TOP. */
static void collision_draw(struct vu1 *vu)
{
    uint16_t top = (uint16_t)(vu->top & 0x3FFu), out = (uint16_t)(top + 3);
    vu1_vec v[3], xyz[3];
    uint32_t judged = 0;
    for (int i = 0; i < 3; i++) {
        v[i] = vu1_ld(vu, (uint32_t)(top + i));
        v[i].f[VW] = 1.0f;
    }
    for (int i = 0; i < 3; i++) {
        vu1_vec scr = vu1_xform1(M_SCREEN, v[i]), cl = vu1_xform1(M_CLIP, v[i]);
        float q = vu1_div(1.0f, scr.f[VW]);
        vu1_clip(vu, cl);
        for (int k = 0; k < 4; k++)
            scr.f[k] = scr.f[k] * q;
        /* the last 18 bits: this vertex and the two judged before it, from this triangle or earlier ones */
        judged |= vu->clip & 0x3FFFFu;
        scr.f[VZ] = scr.f[VZ] * z_scale;
        xyz[i] = vu1_vftoi(scr, 4);
    }
    if (!judged) {
        vu1_st(vu, out, TAG_FILL, MXYZW);
        vu1_st(vu, (uint32_t)(out + 1), vu1_vftoi(COL_FILL, 0), MXYZW);
        for (int i = 0; i < 3; i++)
            vu1_st(vu, (uint32_t)(out + 2 + i), xyz[i], MXYZW);
        vu1_xgkick(vu, out);
        out = (uint16_t)(out + 5);
        vu1_st(vu, out, TAG_LINE, MXYZW);
        vu1_isw(vu, out, VX, 0x8000);
        vu1_xgkick(vu, out);
        vu1_st(vu, out, TAG_LINE, MXYZW);
        vu1_st(vu, (uint32_t)(out + 1), vu1_vftoi(COL_LINE, 0), MXYZW);
        for (int i = 0; i < 4; i++)
            vu1_st(vu, (uint32_t)(out + 2 + i), xyz[i % 3], MXYZW);
        vu1_xgkick(vu, out);
        return;
    }
    if (rejected(vu, triangle_rejects, 5))
        return;
    static const int edges[3][2] = { { 0, 1 }, { 0, 2 }, { 1, 2 } };
    for (int e = 0; e < 3; e++) {
        vu1_st(vu, MEM_POLY_A, v[edges[e][0]], MXYZW);
        vu1_st(vu, MEM_POLY_A + 1, v[edges[e][1]], MXYZW);
        collision_edge(vu);
    }
    for (int i = 0; i < 3; i++) {
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 2 * i), v[i], MXYZW);
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 2 * i + 1), COL_FILL, MXYZW);
    }
    collision_polygon(vu);
}

static void collision_run(struct vu1 *vu, uint16_t pc)
{
    switch (pc) {
    case 0x006: { /* the tags and matrices at TOP */
        uint16_t top = (uint16_t)(vu->top & 0x3FFu);
        static const int regs[12] = { 9, 10, 23, 24, 1, 2, 3, 4, 5, 6, 7, 8 };
        for (int i = 0; i < 12; i++)
            vu->vf[regs[i]] = vu1_ld(vu, (uint32_t)(top + i));
        vu->tpc = 0x016;
        return;
    }
    case 0x018: { /* the colours at TOP */
        uint16_t top = (uint16_t)(vu->top & 0x3FFu);
        COL_FILL = vu1_vitof(vu1_ld(vu, top), 0);
        COL_LINE = vu1_vitof(vu1_ld(vu, (uint32_t)(top + 1)), 0);
        vu->tpc = 0x022;
        return;
    }
    case 0x016: /* B to 0x024 */
    case 0x022:
    case 0x024:
    case 0x032:
        collision_draw(vu);
        vu->tpc = 0x032;
        return;
    default:
        vu->tpc = pc; /* not a place the game starts or resumes this program */
        return;
    }
}

static const uint16_t collision_entries[6] = { 0x006, 0x018, 0x018, 0x024, 0x024, 0x006 };

void vu1_mc_collision_call(struct vu1 *vu, uint32_t addr)
{
    addr &= 0x7FFu;
    collision_run(vu, addr < 6 ? collision_entries[addr] : (uint16_t)addr);
}

void vu1_mc_collision_continue(struct vu1 *vu)
{
    collision_run(vu, (uint16_t)vu->tpc);
}
