/*
 * Pieces shared by the C translations of the VU1 microprogram sets; see
 * vu1_mc_common.h. Translated by hand from the microcode, where MC_SOLID and
 * MC_SKIN have the same code at different addresses.
 *
 * Besides the registers that live across calls (vu1_mc_common.h), these
 * pieces keep VF18, VF24, VF25, VF26 and I as the microcode leaves them,
 * because some entries read them without loading them first: MC_SOLID's and
 * MC_SKIN's sphere reflection adds VF24, MC_SKIN's entry 0x2A stores VF26 as
 * a GIF tag on every batch after the first, MC_SKIN_DISSOLVE's sphere
 * reflection takes its first vertex's position from VF18, and MC_MESH's and
 * MC_SOLID_POINTLIGHT's textured strips send VF25 w as every vertex's ST w.
 */
#include "vu1_mc_common.h"

/* The clipping flag bits of the last three vertices, and per plane. */
#define CLIP_LAST3 0x03FFFFu
#define CLIP_NEAR3 0x020820u /* -z */

static const uint32_t all_outside[6] = {
    0x008208u, /* -y */
    0x004104u, /* +y */
    0x002082u, /* -x */
    0x001041u, /* +x */
    0x020820u, /* -z */
    0x010410u, /* +z (MC_MESH only) */
};

int vu1_mc_triangle_outside_one_plane(const struct vu1 *vu, int far_plane)
{
    for (int i = 0; i < (far_plane ? 6 : 5); i++)
        if (vu1_clip_all(vu, all_outside[i]))
            return 1;
    return 0;
}

struct vu1_mc_mark vu1_mc_mark_triangle(const struct vu1 *vu, int16_t first_two)
{
    struct vu1_mc_mark m = { 0, 0, 0 };
    m.needs = (vu->clip & CLIP_LAST3) != 0;
    if (!m.needs)
        return m;
    m.near = (vu->clip & CLIP_NEAR3) != 0;
    m.clip = first_two < 0 && !vu1_mc_triangle_outside_one_plane(vu, 0);
    return m;
}

void vu1_mc_mark_vertex(struct vu1 *vu, uint16_t out, int16_t first_two, uint16_t *clips)
{
    struct vu1_mc_mark m = vu1_mc_mark_triangle(vu, first_two);
    if (!m.needs)
        return;
    uint16_t w = vu1_ilw(vu, (uint32_t)(out - 1), VW);
    vu1_isw(vu, (uint32_t)(out - 1), VW, (uint16_t)(w | 0x8000u));
    if (m.clip) {
        vu1_isw(vu, (uint32_t)(out - 3), VW, 0x8000);
        (*clips)++;
    }
}

struct vu1_mc_batch vu1_mc_batch_begin(struct vu1 *vu)
{
    struct vu1_mc_batch b;
    b.top = (uint16_t)(vu->top & 0x3FFu);
    b.count = vu1_ilw(vu, b.top, VX) & 0x7FFFu;
    b.out = vu1_ilw(vu, b.top, VW);
    b.clips = 0;
    vu1_st(vu, b.out, vu1_ld(vu, b.top), MXYZW);
    return b;
}

/* ---- the clipper (textured: position, ST, colour; untextured: position, colour) ---- */

/* Copies a polygon's first vertex after its last, so its edges close. */
static void close_polygon(struct vu1 *vu, uint16_t src, uint16_t end, int stride, vu1_vec *v)
{
    for (int i = 0; i < stride; i++) {
        v[i] = vu1_ld(vu, (uint32_t)(src + i));
        vu1_st(vu, (uint32_t)(end + i), v[i], MXYZW);
    }
}

struct clip_plane {
    float sign;     /* -1: against -w, +1: against +w (VF26 x) */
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

int vu1_mc_clip_polygon(struct vu1 *vu, int n, int stride, uint32_t scratch_diff, vu1_vec *last)
{
    uint16_t src = MEM_POLY_A, dst = MEM_POLY_B;
    int count = n;
    vu1_vec next[3];
    for (int p = 0; p < 5; p++) {
        vu->vf[26].f[VX] = planes[p].sign > 0 ? 0.0f + 1.0f : 0.0f - 1.0f; /* ADDw.x / SUBw.x VF26, VF00, VF00 */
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
            vu->vf[18] = cur[0];
            out += clip_edge(vu, &planes[p], cur, next, stride, &write, scratch_diff);
        }
        count = out;
        if (stride == 3) {
            vu->vf[24] = next[2]; /* the clipper's colour register; see the sphere reflection */
            vu->vf[25] = next[1]; /* and its ST register, whose w MC_MESH's strips send */
        }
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

void vu1_mc_emit_polygon(struct vu1 *vu, int n, int textured, float st_w)
{
    vu1_mc_emit_polygon_with(vu, n, textured, st_w, 17, 0x8000);
}

void vu1_mc_emit_polygon_with(struct vu1 *vu, int n, int textured, float st_w, int k_reg, uint16_t eop)
{
    uint16_t tag = MEM_CLIP_TAG, out = MEM_CLIP_TAG + 1, src = MEM_POLY_B;
    int stride = textured ? 3 : 2;
    vu1_isw(vu, tag, VX, eop);
    vu1_xgkick(vu, tag);
    vu1_isw(vu, tag, VX, (uint16_t)(n | eop));
    if (textured)
        vu->i = 255.0f; /* LOI 255 */
    float fog_scale = vu->vf[k_reg].f[VX];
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
        xyzf.f[VW] = vu1_mc_fog_clamped(vu->vf[k_reg].f[VW] * 1.0f + fog_scale * q);
        xyzf = vu1_vftoi(xyzf, 4);
        if (textured) {
            vu1_vec st = { { uv.f[VX] * q, uv.f[VY] * q, uv.f[VZ] * q, st_w } };
            vu1_st(vu, out, st, MXYZW);
            vu->vf[25] = st;
            vu1_st(vu, (uint32_t)(out + 1), rgba, MXYZW);
            vu1_st(vu, (uint32_t)(out + 2), xyzf, MXYZW);
        } else {
            vu1_st(vu, out, rgba, MXYZW);
            vu1_st(vu, (uint32_t)(out + 1), xyzf, MXYZW);
        }
        out = (uint16_t)(out + (textured ? 3 : 2));
    }
    /* The loop's last prefetch, one vertex past the end. */
    vu->vf[18] = vu1_xform(M_SCREEN, vu1_ld(vu, (uint32_t)(src + stride * n)));
    if (textured)
        vu->vf[24] = vu1_vftoi(vu1_ld(vu, (uint32_t)(src + 3 * n + 2)), 0);
    vu1_xgkick(vu, tag);
}

/* ---- back-face culling of a strip triangle ---- */

int vu1_mc_triangle_faces_camera(struct vu1 *vu, uint16_t xyzf, uint16_t near, uint16_t left, int stride,
                                 int always_cull)
{
    if ((!always_cull && vu1_ilw(vu, MEM_MODE, VZ) != 0) || near != 0)
        return 1;
    vu1_vec p0 = vu1_vitof(vu1_ld(vu, (uint32_t)(xyzf - 2 * stride)), 12);
    vu1_vec p1 = vu1_vitof(vu1_ld(vu, (uint32_t)(xyzf - stride)), 12);
    vu1_vec p2 = vu1_vitof(vu1_ld(vu, xyzf), 12);
    float e1x = p1.f[VX] - p0.f[VX], e1y = p1.f[VY] - p0.f[VY];
    float e2x = p2.f[VX] - p1.f[VX], e2y = p2.f[VY] - p1.f[VY];
    vu->vf[26].f[VX] = e1x; /* SUB.xy VF26 */
    vu->vf[26].f[VY] = e1y;
    float acc = e1x * e2y;
    float cross = acc - e2x * e1y;
    int negative = (vu1_bits(cross) & 0x80000000u) != 0;
    uint16_t index = (uint16_t)(vu1_ilw(vu, MEM_SCRATCH, VX) - left);
    int odd = (index & 1u) != 0;
    return negative ? !odd : odd;
}

/* Texture coordinates of a clipped triangle, shifted by their truncated mean so they stay small. */
static void recentre_uv(vu1_vec *uv, int mode, float third)
{
    float sx = uv[0].f[VX] + uv[1].f[VX], sy = uv[0].f[VY] + uv[1].f[VY];
    sx = sx + uv[2].f[VX];
    sy = sy + uv[2].f[VY];
    sx = sx * third;
    sy = sy * third;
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
 * slot after the triangle's last vertex, `out` likewise in the output.
 *
 * Without recentring (MC_SKIN) the microcode still adds up the three
 * texture coordinates and multiplies them by I, then never uses the sum:
 * it only shows in VF26.
 */
static void clip_strip_triangle(struct vu1 *vu, uint16_t in, uint16_t out, uint16_t left,
                                const struct vu1_mc_strip *s)
{
    if (s->never_cull) {
        vu1_mc_clip_textured_triangle(vu, in, s);
        return;
    }
    uint16_t near = vu1_ilw(vu, (uint32_t)(in - s->in_stride), VW);
    if (vu1_mc_triangle_faces_camera(vu, (uint16_t)(out - 1), near, left, 3, s->always_cull))
        vu1_mc_clip_textured_triangle(vu, in, s);
}

void vu1_mc_clip_textured_triangle(struct vu1 *vu, uint16_t in, const struct vu1_mc_strip *s)
{
    int stride = s->in_stride;
    vu1_vec pos[3], uv[3], col[3];
    for (int k = 0; k < 3; k++) {
        uint16_t v = (uint16_t)(in - stride * (3 - k));
        pos[k] = vu1_ld(vu, v);
        pos[k].f[VW] = 1.0f;
        uv[k] = vu1_ld(vu, (uint32_t)(v + s->uv_slot));
        col[k] = vu1_ld(vu, (uint32_t)(v + s->col_slot));
    }
    if (s->mode >= 0) {
        recentre_uv(uv, s->mode, s->third != 0.0f ? s->third : 0.333333313f);
    } else {
        float sx = uv[0].f[VX] + uv[1].f[VX], sy = uv[0].f[VY] + uv[1].f[VY];
        sx = sx + uv[2].f[VX];
        sy = sy + uv[2].f[VY];
        vu->vf[26].f[VX] = sx * vu->i;
        vu->vf[26].f[VY] = sy * vu->i;
        for (int k = 0; k < 3; k++) {
            uv[k].f[VZ] = 1.0f; /* MR32.zw from VF00 */
            uv[k].f[VW] = 0.0f;
        }
    }
    for (int k = 0; k < 3; k++) {
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 3 * k), pos[k], MXYZW);
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 3 * k + 1), uv[k], MXYZW);
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 3 * k + 2), col[k], MXYZW);
    }
    vu1_vec last[3];
    int n = vu1_mc_clip_polygon(vu, 3, 3, 0, last);
    if (n)
        vu1_mc_emit_polygon(vu, n, 1, last[1].f[VW]);
}

/*
 * Without texture: position and colour, never culled. `in` points after the
 * triangle's last vertex in the batch; the output has 2 qwords a vertex.
 * The lit layout takes the lit colours back from the output, the prelit one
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
    int n = vu1_mc_clip_polygon(vu, 3, 2, 0x37F, last);
    if (n)
        vu1_mc_emit_polygon(vu, n, 0, 0.0f);
}

void vu1_mc_batch_end(struct vu1 *vu, const struct vu1_mc_batch *b, uint16_t ret, const struct vu1_mc_strip *s)
{
    vu1_isw(vu, MEM_SCRATCH, VY, b->out);
    vu1_isw(vu, MEM_SCRATCH, VZ, b->clips);
    vu1_isw(vu, MEM_SCRATCH, VW, ret);
    if (b->clips) {
        int swap = s->textured && s->swap_matrix;
        if (swap)
            for (int i = 0; i < 4; i++)
                M_CLIP[i] = vu1_ld(vu, (uint32_t)(MEM_CLIPPING_LOCAL + i));
        uint16_t left = vu1_ilw(vu, b->top, VX) & 0x7FFFu;
        uint16_t out = (uint16_t)(b->out + 1), in = (uint16_t)(b->top + 1);
        if (s->textured) {
            if (!s->never_cull)
                vu1_isw(vu, MEM_SCRATCH, VX, left);
            do {
                uint16_t flag = vu1_ilw(vu, out, VW);
                out = (uint16_t)(out + s->out_stride);
                in = (uint16_t)(in + s->in_stride);
                left--;
                if (flag == 0x8000)
                    clip_strip_triangle(vu, in, out, left, s);
            } while (left != 0);
        } else {
            /* The flat loops test the vertex's flag one slot ahead, after a first step. */
            uint16_t start_out = (uint16_t)(b->out + 5), start_in = (uint16_t)(b->top + (s->flat_layout ? 7 : 5));
            out = start_out;
            in = start_in;
            left = (uint16_t)(left - 2);
            do {
                uint16_t flag = vu1_ilw(vu, in, VW);
                out = (uint16_t)(out + 2);
                left--;
                in = (uint16_t)(in + s->in_stride);
                if (flag == 0x8000)
                    clip_strip_triangle_flat(vu, in, out, s->in_stride, s->flat_layout);
            } while (left != 0);
        }
        if (swap)
            for (int i = 0; i < 4; i++)
                M_CLIP[i] = vu1_ld(vu, (uint32_t)(MEM_CLIPTEST_LOCAL + i));
    }
    vu1_xgkick(vu, vu1_ilw(vu, MEM_SCRATCH, VY));
}

/* ---- the second texture pass ---- */

void vu1_mc_second_uv(struct vu1 *vu, uint16_t ret, const struct vu1_mc_strip *strip, int via_vf25)
{
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    b.clips = vu1_ilw(vu, MEM_SCRATCH, VZ);
    uint16_t in = (uint16_t)(b.top + 1 + strip->uv_slot), out = (uint16_t)(b.out + 1);
    uint16_t left = b.count;
    vu1_vec st;
    do {
        vu1_vec uv = vu1_ld(vu, in);
        vu1_vec uv2 = uv;
        uv2.u[VX] = uv.u[VZ];
        uv2.u[VY] = uv.u[VW];
        vu1_st(vu, in, uv2, MXY);
        st = vu1_ld(vu, out);
        st.f[VX] = uv2.f[VX] * st.f[VZ];
        st.f[VY] = uv2.f[VY] * st.f[VZ];
        vu1_st(vu, out, st, MXYZW);
        in = (uint16_t)(in + strip->in_stride);
        out = (uint16_t)(out + 3);
        left--;
        if (via_vf25) {
            vu->vf[25].f[VX] = uv2.f[VX] * 1.0f; /* MULw.xy VF25, VF21, VF00 */
            vu->vf[25].f[VY] = uv2.f[VY] * 1.0f;
            vu1_ld_mask(vu, out, &vu->vf[25], MZW); /* the next output qword's z and w */
        }
    } while (left != 0);
    vu->vf[26] = st;
    vu1_mc_batch_end(vu, &b, ret, strip);
}

/* ---- reflection passes ---- */

/* ACC = m[0]*v.x + m[1]*v.y + m[2]*v.z, then + add (MADDw by VF00). */
static float row_dot(const vu1_vec *m, vu1_vec v, int i, float add)
{
    float acc = m[0].f[i] * v.f[VX];
    acc = acc + m[1].f[i] * v.f[VY];
    acc = acc + m[2].f[i] * v.f[VZ];
    return acc + add * 1.0f;
}

void vu1_mc_reflection(struct vu1 *vu, uint16_t ret, const struct vu1_mc_reflection_pass *p)
{
    struct vu1_mc_batch b = vu1_mc_batch_begin(vu);
    b.clips = vu1_ilw(vu, MEM_SCRATCH, VZ);
    uint16_t in = (uint16_t)(b.top + 1), out = (uint16_t)(b.out + 1);
    vu1_vec col = vu1_ld(vu, MEM_FLAT);
    vu1_vec rgba = vu1_vftoi(col, 0);
    const vu1_vec *lm = p->view;
    float alpha_scale = K.f[p->alpha_field];
    vu1_vec eye_offset = vu->vf[24];
    vu->i = p->uv_scale; /* LOI */
    uint16_t left = b.count;
    int first = 1;
    do {
        vu1_vec n = vu1_ld(vu, (uint32_t)(in + 1));
        vu1_vec stq = vu1_ld(vu, out);
        float u, v;
        if (p->kind == VU1_MC_REFLECT_LOCAL) {
            u = n.f[VX] + 1.0f;
            v = n.f[VY] + 1.0f;
        } else if (p->kind == VU1_MC_REFLECT_VIEW) {
            u = row_dot(lm, n, VX, 0.0f) + 1.0f;
            v = row_dot(lm, n, VY, 0.0f) + 1.0f;
        } else {
            float r[3], e[3] = { 0.0f, 0.0f, 1.0f };
            for (int i = 0; i < 3; i++)
                r[i] = row_dot(lm, n, i, 0.0f);
            if (p->kind == VU1_MC_REFLECT_SPHERE) {
                vu1_vec pos = first && p->stale_first_position ? vu->vf[18] : vu1_ld(vu, in);
                for (int i = 0; i < 3; i++)
                    e[i] = row_dot(lm, pos, i, eye_offset.f[i]);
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
        u = u * p->uv_scale;
        v = v * p->uv_scale;
        vu1_vec uv = { { u, v, 1.0f, 0.0f } };
        col.f[VW] = vu1_ld(vu, (uint32_t)(in + 3)).f[VW] * alpha_scale;
        rgba.u[VW] = (uint32_t)vu1_ftoi(col.f[VW], 0);
        vu1_vec st = { { u * stq.f[VZ], v * stq.f[VZ], stq.f[VZ], stq.f[VW] } };
        vu1_st(vu, (uint32_t)(in + 3), col, MXYZW);
        vu1_st(vu, (uint32_t)(in + 2), uv, MXYZW);
        vu1_st(vu, (uint32_t)(out + 1), rgba, p->rgba_mask);
        vu1_st(vu, out, st, MXYZW);
        in = (uint16_t)(in + p->strip.in_stride);
        out = (uint16_t)(out + 3);
        left--;
        first = 0;
    } while (left != 0);
    vu->vf[26] = col;
    if (p->kind == VU1_MC_REFLECT_SPHERE) /* the last prefetch (LQ.xyz) */
        vu1_ld_mask(vu, in, &vu->vf[18], MXYZ);
    vu1_mc_batch_end(vu, &b, ret, &p->strip);
}

/* ---- entry points ---- */

void vu1_mc_load_matrices(struct vu1 *vu)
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

void vu1_mc_camera_matrices(struct vu1 *vu)
{
    for (int i = 0; i < 4; i++) {
        M_SCREEN[i] = vu1_ld(vu, (uint32_t)(MEM_SCREEN + i));
        M_CLIP[i] = vu1_ld(vu, (uint32_t)(MEM_CLIPTEST + i));
        M_COLOR[i] = vu1_ld(vu, (uint32_t)(MEM_COLOR + i));
        M_LIGHT[i] = vu1_ld(vu, (uint32_t)(MEM_LIGHT + i));
    }
}
