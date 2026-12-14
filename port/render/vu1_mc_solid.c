/*
 * MC_SOLID, the VU1 microprogram set for rigid models (MicroCode[0]),
 * translated by hand from the microcode (docs/vu1-microprograms.md).
 *
 * The program keeps its state in VU1 registers and data memory between
 * calls, so this translation works on the same `struct vu1`: VF01-VF17 hold
 * the matrices and constants that live across calls, `tpc` the point where
 * MSCNT resumes (the same values the hardware would hold), `clip` the
 * clipping flag. Other VU registers are not kept; everything else the
 * microprogram writes to data memory is written here too, scratch areas
 * included, so memory stays identical to the reference interpreter's.
 *
 * Data memory (qword addresses):
 *   TOP           batch: GIF tag (NLOOP in x, output address in w), then the vertices
 *   0x360, 0x380  clipping polygons (3 qwords a vertex, or 2 without texture)
 *   0x3A0         GIF tag for clipped polygons, followed by their vertices
 *   0x3C0-0x3C3   screen matrix          0x3C4-0x3C7  clip-test matrix
 *   0x3C8-0x3CB   clipping matrix        0x3CC-0x3CF  copy of the local matrix
 *   0x3D0         constants: x fog scale, y alpha scale, w fog base
 *   0x3D8-0x3DB   light direction matrix 0x3DC-0x3DF  light colour matrix
 *   0x3E4         y and z replace the constants' y and z
 *   0x3E8-0x3EB   clip-test x local      0x3EC-0x3EF  clipping x local
 *   0x3F0, 0x3F1  GIF tags for the two passes
 *   0x3F2         flat colour for the reflection passes
 *   0x3F3         x, y: texture wrap mode per pass; z: no culling; w: current mode
 *   0x3F4, 0x3F6  GS register packets for the two passes
 *   0x3F9         scratch: vertex count, output address, clip count, return address
 *
 * A batch vertex is 3 qwords (position, texture coordinates as 4.12 fixed
 * point, colour) for the prelit modes, 4 (position, normal, texture
 * coordinates, colour) for the lit ones, and 3 or 2 without texture. Output
 * vertices are ST/Q, RGBA and XYZF2, packed for a triangle strip; the
 * transform loops also write the converted floats back into the batch,
 * where the clipper reads them.
 */
#include "vu1_mc_solid.h"

#include "vu1_mc_util.h"

/* Registers that live across calls. */
#define M_SCREEN (&vu->vf[1]) /* VF01-04: screen x local */
#define M_CLIP (&vu->vf[5])   /* VF05-08: clip-test (or clipping) x local */
#define M_COLOR (&vu->vf[9])  /* VF09-12: light colours */
#define M_LIGHT (&vu->vf[13]) /* VF13-16: light directions x local */
#define K (vu->vf[17])        /* VF17: x fog scale, y alpha scale, z, w fog base */

enum {
    MEM_POLY_A = 0x360,
    MEM_POLY_B = 0x380,
    MEM_CLIP_TAG = 0x3A0,
    MEM_SCREEN = 0x3C0,
    MEM_CLIPTEST = 0x3C4,
    MEM_CLIPPING = 0x3C8,
    MEM_LOCAL = 0x3CC,
    MEM_CONST = 0x3D0,
    MEM_LIGHT = 0x3D8,
    MEM_COLOR = 0x3DC,
    MEM_CONST2 = 0x3E4,
    MEM_CLIPTEST_LOCAL = 0x3E8,
    MEM_CLIPPING_LOCAL = 0x3EC,
    MEM_TAG1 = 0x3F0,
    MEM_TAG2 = 0x3F1,
    MEM_FLAT = 0x3F2,
    MEM_MODE = 0x3F3,
    MEM_REGS1 = 0x3F4,
    MEM_REGS2 = 0x3F6,
    MEM_SCRATCH = 0x3F9
};

/* The clipping flag bits of the last three vertices, and per plane. */
#define CLIP_LAST3 0x03FFFFu
#define CLIP_NEAR3 0x020820u /* -z */
#define CLIP_PLANES3 5

static const uint32_t all_outside[CLIP_PLANES3] = {
    0x008208u, /* -y */
    0x004104u, /* +y */
    0x002082u, /* -x */
    0x001041u, /* +x */
    0x020820u, /* -z */
};

static int triangle_outside_one_plane(const struct vu1 *vu)
{
    for (int i = 0; i < CLIP_PLANES3; i++)
        if (vu1_clip_all(vu, all_outside[i]))
            return 1;
    return 0;
}

static float fog_base(const struct vu1 *vu)
{
    return K.f[VW] * 1.0f; /* MULA.w ACC, VF17, VF00 */
}

/* A fog value clamped to 0..255 (MINIi, then MAXx). */
static float fog_clamped(float fog)
{
    return vu1_max(vu1_min(fog, 255.0f), 0.0f);
}

/* ---- the batch header and the end of a batch ---- */

struct batch {
    uint16_t top;   /* VI11: the batch */
    uint16_t count; /* vertices */
    uint16_t out;   /* VI06: output buffer */
    uint16_t clips; /* VI08: triangles left for the clipper */
};

/* Reads the GIF tag at TOP and copies it to the output buffer. */
static struct batch batch_begin(struct vu1 *vu)
{
    struct batch b;
    b.top = (uint16_t)(vu->top & 0x3FFu);
    b.count = vu1_ilw(vu, b.top, VX) & 0x7FFFu;
    b.out = vu1_ilw(vu, b.top, VW);
    b.clips = 0;
    vu1_st(vu, b.out, vu1_ld(vu, b.top), MXYZW);
    return b;
}

/* ---- the clipper (textured: position, ST, colour) ---- */

/* Copies a polygon's first vertex after its last, so its edges close. */
static void close_polygon(struct vu1 *vu, uint16_t src, uint16_t end, int stride, vu1_vec *v)
{
    for (int i = 0; i < stride; i++) {
        v[i] = vu1_ld(vu, (uint32_t)(src + i));
        vu1_st(vu, (uint32_t)(end + i), v[i], MXYZW);
    }
}

struct clip_plane {
    float sign;     /* -1: against -w, +1: against +w */
    uint16_t first; /* flag bit of the edge's first vertex */
    uint16_t both;  /* flag bits of both */
    int axis;       /* 0 x, 1 y, 2 z */
};

static const struct clip_plane planes[5] = {
    { -1.0f, 0x800, 0x820, 2 },
    { -1.0f, 0x200, 0x208, 1 },
    { 1.0f, 0x100, 0x104, 1 },
    { -1.0f, 0x080, 0x082, 0 },
    { 1.0f, 0x040, 0x041, 0 },
};

/* Rotates a vector left by `n` fields with MR32. */
static vu1_vec rotate(vu1_vec v, int n)
{
    for (int k = 0; k < n; k++) {
        vu1_vec r = { { v.f[1], v.f[2], v.f[3], v.f[0] } };
        v = r;
    }
    return v;
}

/*
 * Clips the edge from `cur` to `next` (vertices of `stride` qwords: position
 * first) against one plane, appending what is inside to the polygon at
 * *dst. Returns the number of vertices appended.
 */
static int clip_edge(struct vu1 *vu, const struct clip_plane *pl, const vu1_vec *cur, const vu1_vec *next, int stride,
                     uint16_t *dst, uint32_t scratch_diff)
{
    vu1_vec a = vu1_xform(M_CLIP, cur[0]), b = vu1_xform(M_CLIP, next[0]);
    vu1_clip(vu, a);
    vu1_clip(vu, b);
    uint16_t flags = (uint16_t)((vu->clip & 0xFFFu) & pl->both);
    if (flags == pl->both)
        return 0;
    if (flags == 0) {
        for (int i = 0; i < stride; i++)
            vu1_st(vu, (uint32_t)(*dst + i), cur[i], MXYZW);
        *dst = (uint16_t)(*dst + stride);
        return 1;
    }
    /* Signed distances to the plane: x - (sign * w) for each field. */
    a.f[VW] = a.f[VW] * pl->sign;
    b.f[VW] = b.f[VW] * pl->sign;
    float aw = a.f[VW], bw = b.f[VW];
    for (int i = 0; i < 4; i++) {
        a.f[i] = a.f[i] - aw;
        b.f[i] = b.f[i] - bw;
    }
    a = rotate(a, pl->axis);
    b = rotate(b, pl->axis);
    vu1_vec d;
    for (int i = 0; i < 4; i++)
        d.f[i] = b.f[i] - a.f[i];
    if (scratch_diff)
        vu1_st(vu, scratch_diff, d, MXYZW);

    int emitted;
    const vu1_vec *from, *to;
    float t;
    if (flags == pl->first) {
        /* Entering: only the intersection, measured from the inside vertex. */
        t = vu1_div(b.f[VX], d.f[VX]);
        from = next;
        to = cur;
        emitted = 1;
    } else {
        /* Leaving: this vertex, then the intersection. */
        t = vu1_div(a.f[VX], d.f[VX]);
        from = cur;
        to = next;
        for (int i = 0; i < stride; i++)
            vu1_st(vu, (uint32_t)(*dst + i), cur[i], MXYZW);
        *dst = (uint16_t)(*dst + stride);
        emitted = 2;
    }
    t = fabsf(1.0f * t); /* MULq.w VF27, VF00, Q; ABS */
    for (int i = 0; i < stride; i++) {
        vu1_vec v;
        for (int f = 0; f < 4; f++) {
            float diff = to[i].f[f] - from[i].f[f];
            diff = diff * t;
            v.f[f] = from[i].f[f] + diff;
        }
        vu1_st(vu, (uint32_t)(*dst + i), v, MXYZW);
    }
    *dst = (uint16_t)(*dst + stride);
    return emitted;
}

/*
 * Clips the polygon in MEM_POLY_A (`n` vertices, `stride` qwords each)
 * against the five planes, ping-ponging between the two polygon buffers.
 * Returns the vertex count left in MEM_POLY_B (0 if nothing is left), and
 * in *last the vertex the hardware's registers hold afterwards.
 */
static int clip_polygon(struct vu1 *vu, int n, int stride, uint32_t scratch_diff, vu1_vec *last)
{
    uint16_t src = MEM_POLY_A, dst = MEM_POLY_B;
    int count = n;
    vu1_vec next[3];
    for (int p = 0; p < 5; p++) {
        close_polygon(vu, src, (uint16_t)(src + count * stride), stride, next);
        int edges = count, out = 0;
        uint16_t read = src, write = dst;
        for (int e = 0; e < edges; e++) {
            vu1_vec cur[3];
            for (int i = 0; i < stride; i++)
                cur[i] = next[i];
            read = (uint16_t)(read + stride);
            for (int i = 0; i < stride; i++)
                next[i] = vu1_ld(vu, (uint32_t)(read + i));
            out += clip_edge(vu, &planes[p], cur, next, stride, &write, scratch_diff);
        }
        count = out;
        if (stride == 3)
            vu->vf[24] = next[2]; /* see lit_vf24 */
        if (count == 0)
            return 0;
        uint16_t t = src;
        src = dst;
        dst = t;
    }
    for (int i = 0; i < stride; i++)
        last[i] = next[i];
    return count;
}

/*
 * Draws a clipped polygon from MEM_POLY_B as a fan: first a lone tag that
 * starts a new primitive, then the tag with NLOOP = n and the vertices.
 * The ST register's w is never rewritten in the loop: every vertex gets
 * `st_w`, the w of the last texture coordinates the clipper loaded.
 */
static void emit_polygon(struct vu1 *vu, int n, int textured, float st_w)
{
    uint16_t tag = MEM_CLIP_TAG, out = MEM_CLIP_TAG + 1, src = MEM_POLY_B;
    int stride = textured ? 3 : 2;
    vu1_isw(vu, tag, VX, 0x8000);
    vu1_xgkick(vu, tag);
    vu1_isw(vu, tag, VX, (uint16_t)(n | 0x8000));
    float fog_scale = K.f[VX];
    for (int i = 0; i < n; i++) {
        vu1_vec pos = vu1_ld(vu, (uint32_t)(src + stride * i));
        vu1_vec uv = textured ? vu1_ld(vu, (uint32_t)(src + stride * i + 1)) : pos;
        vu1_vec col = vu1_ld(vu, (uint32_t)(src + stride * i + stride - 1));
        vu1_vec s = vu1_xform(M_SCREEN, pos);
        vu1_vec rgba = vu1_vftoi(col, 0);
        float q = vu1_div(1.0f, s.f[VW]);
        vu1_vec xyzf;
        xyzf.f[VX] = s.f[VX] * q;
        xyzf.f[VY] = s.f[VY] * q;
        xyzf.f[VZ] = s.f[VZ] * q;
        xyzf.f[VW] = fog_clamped(fog_base(vu) + fog_scale * q);
        xyzf = vu1_vftoi(xyzf, 4);
        if (textured) {
            vu1_vec st = { { uv.f[VX] * q, uv.f[VY] * q, uv.f[VZ] * q, st_w } };
            vu1_st(vu, out, st, MXYZW);
            vu1_st(vu, (uint32_t)(out + 1), rgba, MXYZW);
            vu1_st(vu, (uint32_t)(out + 2), xyzf, MXYZW);
        } else {
            vu1_st(vu, out, rgba, MXYZW);
            vu1_st(vu, (uint32_t)(out + 1), xyzf, MXYZW);
        }
        out = (uint16_t)(out + (textured ? 3 : 2));
    }
    if (textured) /* the loop's last prefetch, one vertex past the end */
        vu->vf[24] = vu1_vftoi(vu1_ld(vu, (uint32_t)(src + 3 * n + 2)), 0);
    vu1_xgkick(vu, tag);
}

/* ---- back-face culling of a strip triangle ---- */

/*
 * Decides whether a strip triangle that needs clipping is drawn at all:
 * not when it faces away. `near` is the -z flag the transform stored for it;
 * a triangle crossing the near plane is always clipped. xyzf points at the
 * XYZF2 qword of its last vertex in the output; `left` is how many
 * vertices remained after it.
 */
static int triangle_faces_camera(const struct vu1 *vu, uint16_t xyzf, uint16_t near, uint16_t left, int stride)
{
    if (vu1_ilw(vu, MEM_MODE, VZ) != 0 || near != 0)
        return 1;
    vu1_vec p0 = vu1_vitof(vu1_ld(vu, (uint32_t)(xyzf - 2 * stride)), 12);
    vu1_vec p1 = vu1_vitof(vu1_ld(vu, (uint32_t)(xyzf - stride)), 12);
    vu1_vec p2 = vu1_vitof(vu1_ld(vu, xyzf), 12);
    float e1x = p1.f[VX] - p0.f[VX], e1y = p1.f[VY] - p0.f[VY];
    float e2x = p2.f[VX] - p1.f[VX], e2y = p2.f[VY] - p1.f[VY];
    float acc = e1x * e2y;
    float cross = acc - e2x * e1y;
    int negative = (vu1_bits(cross) & 0x80000000u) != 0;
    uint16_t index = (uint16_t)(vu1_ilw(vu, MEM_SCRATCH, VX) - left);
    int odd = (index & 1u) != 0;
    return negative ? !odd : odd;
}

/* Texture coordinates of a clipped triangle, shifted by their truncated mean so they stay small. */
static void recentre_uv(vu1_vec *uv, int mode)
{
    float sx = uv[0].f[VX] + uv[1].f[VX], sy = uv[0].f[VY] + uv[1].f[VY];
    sx = sx + uv[2].f[VX];
    sy = sy + uv[2].f[VY];
    sx = sx * 0.333333313f;
    sy = sy * 0.333333313f;
    sx = vu1_itof(vu1_ftoi(sx, 0), 0);
    sy = vu1_itof(vu1_ftoi(sy, 0), 0);
    for (int k = 0; k < 3; k++) {
        uv[k].f[VZ] = 1.0f;
        uv[k].f[VW] = 0.0f;
        if (mode == 0 || mode == 2)
            uv[k].f[VX] = uv[k].f[VX] - sx;
        if (mode == 0 || mode == 1)
            uv[k].f[VY] = uv[k].f[VY] - sy;
    }
}

/*
 * Clips one strip triangle of a textured batch. `in` points at the batch
 * slot after the triangle's last vertex (`stride` qwords a vertex, ST at
 * `uv_slot`, colour at `col_slot`), `out` likewise in the output.
 */
static void clip_strip_triangle(struct vu1 *vu, uint16_t in, uint16_t out, uint16_t left, int stride, int uv_slot,
                                int col_slot, int mode)
{
    uint16_t near = vu1_ilw(vu, (uint32_t)(in - stride), VW);
    if (!triangle_faces_camera(vu, (uint16_t)(out - 1), near, left, 3))
        return;
    vu1_vec pos[3], uv[3], col[3];
    for (int k = 0; k < 3; k++) {
        uint16_t v = (uint16_t)(in - stride * (3 - k));
        pos[k] = vu1_ld(vu, v);
        pos[k].f[VW] = 1.0f;
        uv[k] = vu1_ld(vu, (uint32_t)(v + uv_slot));
        col[k] = vu1_ld(vu, (uint32_t)(v + col_slot));
    }
    recentre_uv(uv, mode);
    for (int k = 0; k < 3; k++) {
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 3 * k), pos[k], MXYZW);
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 3 * k + 1), uv[k], MXYZW);
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 3 * k + 2), col[k], MXYZW);
    }
    vu1_vec last[3];
    int n = clip_polygon(vu, 3, 3, 0, last);
    if (n)
        emit_polygon(vu, n, 1, last[1].f[VW]);
}

/*
 * Without texture: position and colour, never culled. `in` points after the
 * triangle's last vertex in the batch; the output has 2 qwords a vertex.
 * The lit mode takes the lit colours back from the output, the prelit one
 * the batch's colours.
 */
static void clip_strip_triangle_flat(struct vu1 *vu, uint16_t in, uint16_t out, int stride, int col_from_out)
{
    for (int k = 0; k < 3; k++) {
        uint16_t v = (uint16_t)(in - stride * (3 - k));
        vu1_vec pos = vu1_ld(vu, v);
        pos.f[VW] = 1.0f;
        vu1_vec c = col_from_out ? vu1_vitof(vu1_ld(vu, (uint32_t)(out - 2 * (3 - k))), 0)
                                 : vu1_vitof(vu1_ld(vu, (uint32_t)(v + 1)), 0);
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 2 * k), pos, MXYZW);
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 2 * k + 1), c, MXYZW);
    }
    vu1_vec last[3];
    int n = clip_polygon(vu, 3, 2, 0x37F, last);
    if (n)
        emit_polygon(vu, n, 0, 0.0f);
}

/*
 * The end of a batch: remember where things are, clip the triangles the
 * transform marked (their ST w is 0x8000), then send the strip. While
 * clipping textured triangles, VF05-08 hold the clipping matrix instead of
 * the clip-test one; the untextured clip passes keep the clip-test matrix.
 */
static void batch_end(struct vu1 *vu, const struct batch *b, uint16_t ret, int in_stride, int out_stride, int textured,
                      int flat_layout)
{
    vu1_isw(vu, MEM_SCRATCH, VY, b->out);
    vu1_isw(vu, MEM_SCRATCH, VZ, b->clips);
    vu1_isw(vu, MEM_SCRATCH, VW, ret);
    if (b->clips) {
        if (textured)
            for (int i = 0; i < 4; i++)
                M_CLIP[i] = vu1_ld(vu, (uint32_t)(MEM_CLIPPING_LOCAL + i));
        uint16_t left = vu1_ilw(vu, b->top, VX) & 0x7FFFu;
        uint16_t out = (uint16_t)(b->out + 1), in = (uint16_t)(b->top + 1);
        if (textured) {
            vu1_isw(vu, MEM_SCRATCH, VX, left);
            int mode = in_stride == 3 ? (int)vu1_ilw(vu, MEM_MODE, VW) : 0;
            do {
                uint16_t flag = vu1_ilw(vu, out, VW);
                out = (uint16_t)(out + out_stride);
                in = (uint16_t)(in + in_stride);
                left--;
                if (flag == 0x8000)
                    clip_strip_triangle(vu, in, out, left, in_stride, in_stride == 3 ? 1 : 2, in_stride == 3 ? 2 : 3,
                                        mode);
            } while (left != 0);
        } else {
            /* The flat loops test the vertex's flag one slot ahead, after a first step. */
            uint16_t start_out = (uint16_t)(b->out + 5), start_in = (uint16_t)(b->top + (flat_layout ? 7 : 5));
            out = start_out;
            in = start_in;
            left = (uint16_t)(left - 2);
            do {
                uint16_t flag = vu1_ilw(vu, in, VW);
                out = (uint16_t)(out + 2);
                left--;
                in = (uint16_t)(in + in_stride);
                if (flag == 0x8000)
                    clip_strip_triangle_flat(vu, in, out, in_stride, flat_layout);
            } while (left != 0);
        }
        if (textured)
            for (int i = 0; i < 4; i++)
                M_CLIP[i] = vu1_ld(vu, (uint32_t)(MEM_CLIPTEST_LOCAL + i));
    }
    vu1_xgkick(vu, vu1_ilw(vu, MEM_SCRATCH, VY));
}

/* ---- transform loops ---- */

/*
 * The part of every transform loop that decides how a strip triangle ending
 * at this vertex is drawn: if any of the last three vertices is outside the
 * clip-test box, the GS skips it (ADC), and unless it is wholly outside one
 * plane it is marked for the clipper. Returns the -z flag the clipper needs.
 */
struct mark {
    int needs; /* any of the last three outside */
    uint16_t near;
    int clip;  /* marked for clipping */
};

static struct mark mark_triangle(const struct vu1 *vu, int16_t first_two)
{
    struct mark m = { 0, 0, 0 };
    m.needs = (vu->clip & CLIP_LAST3) != 0;
    if (!m.needs)
        return m;
    m.near = (vu->clip & CLIP_NEAR3) != 0;
    m.clip = first_two < 0 && !triangle_outside_one_plane(vu);
    return m;
}

/* L228: prelit, textured (3 qwords in: position, ST, colour). */
static void batch_prelit(struct vu1 *vu, uint16_t ret)
{
    struct batch b = batch_begin(vu);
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
        float fog = fog_base(vu) + fog_scale * q;
        vu1_vec next_pos = vu1_ld(vu, in);
        vu1_vec next_st_in = vu1_ld(vu, (uint32_t)(in + 1));
        vu1_st(vu, (uint32_t)(out + 1), rgba_in, MXYZW);
        first_two--;
        struct mark m = mark_triangle(vu, first_two);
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
        xyz.f[VW] = fog_clamped(fog);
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

    struct batch b = batch_begin(vu);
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
        xyzf.f[VW] = fog_base(vu) + fog_scale * q;
        first_two--;
        vu1_clip(vu, clp);
        vu1_vec next_pos = vu1_ld(vu, in), next_nrm = vu1_ld(vu, (uint32_t)(in + 1));
        vu1_vec next_st_in = vu1_ld(vu, (uint32_t)(in + 2));
        vu1_vec lit = vu1_xform1(M_COLOR, light);
        vu1_st(vu, (uint32_t)(out - 3), st, MXYZW);
        struct mark m = mark_triangle(vu, first_two);
        xyzf.f[VW] = fog_clamped(xyzf.f[VW]);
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
    struct batch b = batch_begin(vu);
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
enum reflection { REFLECT_LOCAL, REFLECT_FACING, REFLECT_SPHERE, REFLECT_VIEW };

/* ACC = m[0]*v.x + m[1]*v.y + m[2]*v.z, then + add (MADDw by VF00). */
static float row_dot(const vu1_vec *m, vu1_vec v, int i, float add)
{
    float acc = m[0].f[i] * v.f[VX];
    acc = acc + m[1].f[i] * v.f[VY];
    acc = acc + m[2].f[i] * v.f[VZ];
    return acc + add * 1.0f;
}

static void batch_reflection(struct vu1 *vu, uint16_t ret, enum reflection kind)
{
    struct batch b = batch_begin(vu);
    b.clips = vu1_ilw(vu, MEM_SCRATCH, VZ);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    vu1_vec col = vu1_ld(vu, MEM_FLAT);
    vu1_vec rgba = vu1_vftoi(col, 0);
    vu1_vec lm[3];
    for (int i = 0; i < 3; i++)
        lm[i] = vu1_ld(vu, (uint32_t)(MEM_LOCAL + i));
    float alpha_scale = kind == REFLECT_FACING ? K.f[VZ] : K.f[VY];
    vu1_vec eye_offset = vu->vf[24];
    uint16_t left = b.count;
    do {
        vu1_vec n = vu1_ld(vu, (uint32_t)(in + 1));
        vu1_vec stq = vu1_ld(vu, out);
        float u, v;
        if (kind == REFLECT_LOCAL) {
            u = n.f[VX] + 1.0f;
            v = n.f[VY] + 1.0f;
        } else if (kind == REFLECT_VIEW) {
            u = row_dot(lm, n, VX, 0.0f) + 1.0f;
            v = row_dot(lm, n, VY, 0.0f) + 1.0f;
        } else {
            float r[3], e[3] = { 0.0f, 0.0f, 1.0f };
            for (int i = 0; i < 3; i++)
                r[i] = row_dot(lm, n, i, 0.0f);
            if (kind == REFLECT_SPHERE) {
                vu1_vec p = vu1_ld(vu, in);
                for (int i = 0; i < 3; i++)
                    e[i] = row_dot(lm, p, i, eye_offset.f[i]);
                float sx = e[0] * e[0], sy = e[1] * e[1], sz = e[2] * e[2];
                sy = sy + sz;
                sx = sx + sy;
                float q = vu1_rsqrt(1.0f, sx);
                for (int i = 0; i < 3; i++)
                    e[i] = e[i] * q;
            }
            float px = e[0] * r[0], py = e[1] * r[1], pz = e[2] * r[2];
            float d = py + pz;
            d = d + px;
            u = d + 1.0f;
            v = d + 1.0f;
        }
        u = u * 0.5f;
        v = v * 0.5f;
        vu1_vec uv = { { u, v, 1.0f, 0.0f } };
        col.f[VW] = vu1_ld(vu, (uint32_t)(in + 3)).f[VW] * alpha_scale;
        rgba.u[VW] = (uint32_t)vu1_ftoi(col.f[VW], 0);
        vu1_vec st = { { u * stq.f[VZ], v * stq.f[VZ], stq.f[VZ], stq.f[VW] } };
        vu1_st(vu, (uint32_t)(in + 3), col, MXYZW);
        vu1_st(vu, (uint32_t)(in + 2), uv, MXYZW);
        vu1_st(vu, (uint32_t)(out + 1), rgba, kind == REFLECT_LOCAL ? MXYZW : MXYZ);
        vu1_st(vu, out, st, MXYZW);
        in = (uint16_t)(in + 4);
        out = (uint16_t)(out + 3);
        left--;
    } while (left != 0);
    batch_end(vu, &b, ret, 4, 3, 1, 0);
}

/* L3DB: lit, no texture (3 qwords in: position, normal, colour; 2 out). */
static void batch_lit_flat(struct vu1 *vu, uint16_t ret)
{
    for (int i = 0; i < 3; i++)
        M_LIGHT[i].f[VW] = 0.0f * 0.0f;
    M_LIGHT[3].f[VW] = 1.0f + 0.0f;
    struct batch b = batch_begin(vu);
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
        xyzf.f[VW] = fog_base(vu) + fog_scale * q;
        vu1_clip(vu, clp);
        for (int i = 0; i < 3; i++)
            lit.f[i] = vu1_min(lit.f[i], 1.0f);
        xyzf.f[VW] = vu1_min(xyzf.f[VW], 255.0f);
        first_two--;
        struct mark m = mark_triangle(vu, first_two);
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
    struct batch b = batch_begin(vu);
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
        struct mark m = mark_triangle(vu, first_two);
        xyzf.f[VW] = fog_clamped(fog_base(vu) + fog_scale * q);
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

static void load_matrices(struct vu1 *vu)
{
    vu1_vec local[4], m[4];
    uint16_t top = (uint16_t)(vu->top & 0x3FFu);
    for (int i = 0; i < 4; i++)
        local[i] = vu1_ld(vu, (uint32_t)(top + i));
    for (int i = 0; i < 4; i++)
        m[i] = vu1_ld(vu, (uint32_t)(MEM_SCREEN + i));
    for (int i = 0; i < 4; i++)
        M_SCREEN[i] = vu1_xform(m, local[i]);
    for (int i = 0; i < 4; i++)
        m[i] = vu1_ld(vu, (uint32_t)(MEM_CLIPPING + i));
    for (int i = 0; i < 4; i++)
        vu1_st(vu, (uint32_t)(MEM_CLIPPING_LOCAL + i), vu1_xform(m, local[i]), MXYZW);
    for (int i = 0; i < 4; i++)
        m[i] = vu1_ld(vu, (uint32_t)(MEM_CLIPTEST + i));
    for (int i = 0; i < 4; i++) {
        M_CLIP[i] = vu1_xform(m, local[i]);
        vu1_st(vu, (uint32_t)(MEM_CLIPTEST_LOCAL + i), M_CLIP[i], MXYZW);
    }
    for (int i = 0; i < 4; i++)
        m[i] = vu1_ld(vu, (uint32_t)(MEM_LIGHT + i));
    for (int i = 0; i < 3; i++)
        M_LIGHT[i] = vu1_xform(m, local[i]);
    M_LIGHT[3] = vu1_xform(m, vu->vf[0]);
    for (int i = 0; i < 4; i++)
        vu1_st(vu, (uint32_t)(MEM_LOCAL + i), local[i], MXYZW);
    for (int i = 0; i < 4; i++)
        M_COLOR[i] = vu1_ld(vu, (uint32_t)(MEM_COLOR + i));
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
            load_matrices(vu);
            vu->tpc = 0x088;
            return;
        case 0x088: /* the camera matrices themselves (no local matrix) */
            for (int i = 0; i < 4; i++) {
                M_SCREEN[i] = vu1_ld(vu, (uint32_t)(MEM_SCREEN + i));
                M_CLIP[i] = vu1_ld(vu, (uint32_t)(MEM_CLIPTEST + i));
                M_COLOR[i] = vu1_ld(vu, (uint32_t)(MEM_COLOR + i));
                M_LIGHT[i] = vu1_ld(vu, (uint32_t)(MEM_LIGHT + i));
            }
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
            batch_reflection(vu, 0x119, REFLECT_LOCAL);
            pc = 0x103;
            continue;
        case 0x12F:
            batch_reflection(vu, 0x131, REFLECT_FACING);
            pc = 0x11B;
            continue;
        case 0x147:
            batch_reflection(vu, 0x149, REFLECT_SPHERE);
            pc = 0x133;
            continue;
        case 0x15F:
            batch_reflection(vu, 0x161, REFLECT_VIEW);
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
