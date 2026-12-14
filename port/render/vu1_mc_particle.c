/*
 * MC_PARTICLE, the VU1 microprogram set for particles (MicroCode[7]),
 * translated by hand from the microcode (docs/vu1-microprograms.md).
 *
 * Unlike the rigid and skinned sets it has no entry table and a data
 * memory map of its own. MSCAL 0 loads the camera; every MSCNT after that
 * draws the packet at TOP:
 *
 *   TOP       GIF tag for the quads (x, y, z), particle count in w
 *   TOP + 1   GIF tag for clipped polygons (x, y, z; copied to 0x3A0)
 *   TOP + 2   the particles, 3 qwords each
 *
 * in the mode that qword 22 x names (1, 2, 3, 4, 5 or 7). Each particle
 * becomes a strip of four vertices (a quad) or a fan of six around its
 * centre, written into one of two output buffers after the packet (TOP +
 * 0x5D and TOP + 0x70, in turn) and sent. A particle with a corner outside
 * the clip-test volume goes, a triangle at a time, through the clipper the
 * rigid sets have (vu1_mc_common.c), with the fog constants in VF12 and
 * the EOP bit in VI06, and is not sent itself.
 *
 * Data memory (qword addresses):
 *   0-2      camera rotation rows (times qword 23 into VF09-VF11 by MSCAL 0)
 *   8-11     screen matrix (VF01-VF04)   12-15  clip-test matrix (VF05-VF08)
 *   16       the eye, for the beams      18-21  the world matrix of modes 2, 4 and 7
 *   22       x: the mode
 *   23       x, y: size scale (and the rotation's scale at MSCAL 0)
 *   24       x, y: the quads' texture size
 *   25       fog: x scale, w base (VF12)
 *   26, 27   the fans' light weights and falloff
 *   0x360-0x3BF  the clipper's polygons and output
 *   0x3F9    x: the other output buffer, w: return address (while a particle is drawn)
 *
 * The microcode keeps nothing but VF01-VF12 and VI02-VI06 between calls:
 * every other register is written before it is read, so the translation
 * works in locals.
 */
#include "vu1_mc_particle.h"

#include "vu1_mc_common.h"

enum {
    P_ROTATION = 0,
    P_SCREEN = 8,
    P_CLIP = 12,
    P_EYE = 16,
    P_WORLD = 18,
    P_MODE = 22,
    P_SCALE = 23,
    P_ST = 24,
    P_FOG = 25,
    P_WEIGHTS = 26,
    P_FALLOFF = 27,
    P_OUT1 = 0x5D, /* output buffers, from TOP */
    P_OUT2 = 0x70,
};

#define VI_NEXT (vu->vi[2]) /* the other output buffer */
#define VI_OUT (vu->vi[3])  /* the output buffer */
#define VI_IN (vu->vi[4])   /* the next particle */
#define VI_LEFT (vu->vi[5]) /* particles left */
#define VI_ADC (vu->vi[6])  /* 0x8000 */
#define FOG (vu->vf[12])

static const vu1_vec vf00 = { { 0.0f, 0.0f, 0.0f, 1.0f } };

static vu1_vec vec(float x, float y, float z, float w)
{
    vu1_vec v = { { x, y, z, w } };
    return v;
}

/* ---- MSCAL 0 and the dispatch ---- */

static void load_camera(struct vu1 *vu)
{
    vu1_vec s = vu1_ld(vu, P_SCALE), r0 = vu1_ld(vu, P_ROTATION), r1 = vu1_ld(vu, P_ROTATION + 1),
            r2 = vu1_ld(vu, P_ROTATION + 2);
    for (int r = 9; r <= 11; r++)
        for (int i = 0; i < 4; i++)
            vu->vf[r].f[i] = vu->vf[r].f[i] - vu->vf[r].f[i]; /* SUB VFn, VFn, VFn (w stays the difference) */
    /* the rows' x, y and z columns, each times the scale's x, y, z */
    vu->vf[9].f[VX] = s.f[VX] * r0.f[VX];
    vu->vf[10].f[VX] = s.f[VX] * r0.f[VY];
    vu->vf[11].f[VX] = s.f[VX] * r0.f[VZ];
    vu->vf[9].f[VY] = s.f[VY] * r1.f[VX];
    vu->vf[10].f[VY] = s.f[VY] * r1.f[VY];
    vu->vf[11].f[VY] = s.f[VY] * r1.f[VZ];
    vu->vf[9].f[VZ] = s.f[VZ] * r2.f[VX];
    vu->vf[10].f[VZ] = s.f[VZ] * r2.f[VY];
    vu->vf[11].f[VZ] = s.f[VZ] * r2.f[VZ];
    VI_ADC = 0x8000;
    for (int i = 0; i < 4; i++) {
        vu->vf[1 + i] = vu1_ld(vu, (uint32_t)(P_SCREEN + i));
        vu->vf[5 + i] = vu1_ld(vu, (uint32_t)(P_CLIP + i));
    }
    FOG = vu1_ld(vu, P_FOG);
}

/* The packet at TOP: the two output buffers' tags, the clip tag; returns the mode. */
static uint16_t begin_packet(struct vu1 *vu)
{
    uint16_t top = (uint16_t)(vu->top & 0x3FFu);
    VI_LEFT = vu1_ilw(vu, top, VW) & 0x7FFFu;
    vu1_vec tag = vu1_ld(vu, top), clip_tag = vu1_ld(vu, (uint32_t)(top + 1));
    VI_OUT = (uint16_t)(top + 1 + 0x5C);
    VI_NEXT = (uint16_t)(VI_OUT + 0x13);
    VI_IN = (uint16_t)(top + 2);
    vu1_st(vu, VI_OUT, tag, MXYZ);
    vu1_st(vu, VI_NEXT, tag, MXYZ);
    vu1_st(vu, MEM_CLIP_TAG, clip_tag, MXYZ);
    uint16_t mode = vu1_ilw(vu, P_MODE, VX);
    vu1_isw(vu, VI_OUT, VW, 0);
    vu1_isw(vu, VI_NEXT, VW, 0);
    return mode;
}

/* ---- drawing one particle ---- */

/* The fog for 1/w = q: base + scale q, clamped to 0..255. */
static float fog(const struct vu1 *vu, float q)
{
    float f = FOG.f[VW] * 1.0f; /* MULA.w ACC, VF12, VF00 */
    f = f + FOG.f[VX] * q;      /* MADDq.w with VF12 x moved into w by MR32 */
    return vu1_max(vu1_min(f, 255.0f), 0.0f);
}

struct projected {
    vu1_vec xyzf; /* fixed point */
    float q;
};

static struct projected project(const struct vu1 *vu, vu1_vec p)
{
    struct projected r;
    vu1_vec s = vu1_xform1(&vu->vf[1], p);
    r.q = vu1_div(1.0f, s.f[VW]);
    vu1_vec x = vec(s.f[VX] * r.q, s.f[VY] * r.q, s.f[VZ] * r.q, fog(vu, r.q));
    r.xyzf = vu1_vftoi(x, 4);
    return r;
}

/* Clip-tests `n` corners; nonzero if any is outside (FCAND 0xFFFFFF after the last). */
static int clip_test(struct vu1 *vu, const vu1_vec *p, int n)
{
    for (int k = 0; k < n; k++)
        vu1_clip(vu, vu1_xform1(&vu->vf[5], p[k]));
    return (vu->clip & 0xFFFFFFu) != 0;
}

/*
 * Every particle's start: the other buffer and the return address saved
 * at 0x3F9, and VI06 (EOP, which here stands for ADC) in every output
 * vertex's XYZF2 w, most of which the vertices overwrite.
 */
static void begin_particle(struct vu1 *vu, uint16_t ret, int vertices)
{
    vu1_isw(vu, MEM_SCRATCH, VX, VI_NEXT);
    vu1_isw(vu, MEM_SCRATCH, VW, ret);
    for (int k = 1; k <= vertices; k++)
        vu1_isw(vu, (uint32_t)(VI_OUT + 3 * k), VW, VI_ADC);
}

/* A vertex's XYZF2 with VI06 ORed into w's low 16 bits (MTIR, IOR, ISW: the upper 16 cleared). */
static void put_xyzf_adc(struct vu1 *vu, uint32_t qw, vu1_vec xyzf)
{
    vu1_st(vu, qw, xyzf, MXYZ);
    vu1_isw(vu, qw, VW, (uint16_t)((uint16_t)xyzf.u[VW] | VI_ADC));
}

/* Sends the output buffer and swaps the two (the restored VI02 becomes the next VI03). */
static void send(struct vu1 *vu)
{
    uint16_t out = VI_OUT;
    VI_NEXT = out;
    VI_OUT = vu1_ilw(vu, MEM_SCRATCH, VX);
    vu1_xgkick(vu, out);
}

/* After the clipper: nothing sent, VI02 restored. */
static void end_clipped(struct vu1 *vu)
{
    VI_NEXT = vu1_ilw(vu, MEM_SCRATCH, VX);
}

/* One triangle through the shared clipper: positions (w 1), ST, colours as floats, at 0x360. */
static void clip_triangle(struct vu1 *vu, const vu1_vec *const pos[3], const vu1_vec st[3], const vu1_vec col[3])
{
    for (int k = 0; k < 3; k++) {
        vu1_vec p = *pos[k];
        p.f[VW] = 1.0f;
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 3 * k), p, MXYZW);
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 3 * k + 1), st[k], MXYZW);
        vu1_st(vu, (uint32_t)(MEM_POLY_A + 3 * k + 2), col[k], MXYZW);
    }
    vu1_vec last[3];
    int n = vu1_mc_clip_polygon(vu, 3, 3, 0, last);
    if (n)
        vu1_mc_emit_polygon_with(vu, n, 1, last[1].f[VW], 12, VI_ADC);
}

/*
 * A quad (L0CE): corners c[0..3] (VF16-VF19) as the strip 0 1 2 3, one
 * colour, ST from the texture size: corner 0 at (0, 0), 1 at (s, 0), 2 at
 * (0, t), 3 at (s, t). Clipped, it is the triangles 0 1 2 and 1 2 3.
 */
static void quad(struct vu1 *vu, const vu1_vec c[4], vu1_vec col, vu1_vec st, uint16_t ret)
{
    int outside = clip_test(vu, c, 4);
    begin_particle(vu, ret, 4);
    if (outside) {
        vu1_vec s0 = vec(0.0f, 0.0f, st.f[VZ], 1.0f), s1 = vec(st.f[VX], 0.0f, st.f[VZ], 1.0f),
                s2 = vec(0.0f, st.f[VY], st.f[VZ], 1.0f), s3 = vec(st.f[VX], st.f[VY], st.f[VZ], 1.0f);
        vu1_vec cols[3] = { col, col, col };
        const vu1_vec *a[3] = { &c[0], &c[1], &c[2] }, *b[3] = { &c[1], &c[2], &c[3] };
        vu1_vec sa[3] = { s0, s1, s2 }, sb[3] = { s1, s2, s3 };
        clip_triangle(vu, a, sa, cols);
        clip_triangle(vu, b, sb, cols);
        end_clipped(vu);
        return;
    }
    uint16_t out = VI_OUT;
    vu1_vec rgba = vu1_vftoi(col, 0);
    struct projected v[4];
    for (int k = 0; k < 4; k++) {
        v[k] = project(vu, c[k]);
        vu1_st(vu, (uint32_t)(out + 2 + 3 * k), rgba, MXYZW);
    }
    /* ST = the texture size times Q, with the fields corner k leaves 0 zero */
    static const float sx[4] = { 0, 1, 0, 1 }, sy[4] = { 0, 0, 1, 1 };
    for (int k = 0; k < 4; k++) {
        vu1_vec t = vec(st.f[VX] * v[k].q, st.f[VY] * v[k].q, st.f[VZ] * v[k].q, 0.0f);
        if (!sx[k])
            t.f[VX] = 0.0f;
        if (!sy[k])
            t.f[VY] = 0.0f;
        vu1_st(vu, (uint32_t)(out + 1 + 3 * k), t, MXYZ);
    }
    put_xyzf_adc(vu, (uint32_t)(out + 3), v[0].xyzf);
    put_xyzf_adc(vu, (uint32_t)(out + 6), v[1].xyzf);
    vu1_st(vu, (uint32_t)(out + 9), v[2].xyzf, MXYZW);
    vu1_st(vu, (uint32_t)(out + 12), v[3].xyzf, MXYZW);
    send(vu);
}

/*
 * Mode 7's quad (L315): the same strip, ST from the particle's own
 * coordinates (u, v) plus the texture size, and ST w 0 for the clipper.
 */
static void quad_uv(struct vu1 *vu, const vu1_vec c[4], vu1_vec col, vu1_vec uv, vu1_vec st, uint16_t ret)
{
    int outside = clip_test(vu, c, 4);
    begin_particle(vu, ret, 4);
    if (outside) {
        float u2 = uv.f[VX] + st.f[VX], v2 = uv.f[VY] + st.f[VY];
        vu1_vec s0 = uv, s1 = vec(u2, uv.f[VY], uv.f[VZ], uv.f[VW]), s2 = vec(uv.f[VX], v2, uv.f[VZ], uv.f[VW]),
                s3 = vec(u2, v2, uv.f[VZ], uv.f[VW]);
        vu1_vec cols[3] = { col, col, col };
        const vu1_vec *a[3] = { &c[0], &c[1], &c[2] }, *b[3] = { &c[1], &c[2], &c[3] };
        vu1_vec sa[3] = { s0, s1, s2 }, sb[3] = { s1, s2, s3 };
        clip_triangle(vu, a, sa, cols);
        clip_triangle(vu, b, sb, cols);
        end_clipped(vu);
        return;
    }
    uint16_t out = VI_OUT;
    vu1_vec far = vec(st.f[VX] + uv.f[VX], st.f[VY] + uv.f[VY], 1.0f, 0.0f);
    vu1_vec rgba = vu1_vftoi(col, 0);
    for (int k = 0; k < 4; k++) {
        struct projected v = project(vu, c[k]);
        vu1_vec near = vec(uv.f[VX] * v.q, uv.f[VY] * v.q, uv.f[VZ] * v.q, 0.0f);
        vu1_vec fr = vec(far.f[VX] * v.q, far.f[VY] * v.q, far.f[VZ] * v.q, 0.0f);
        vu1_vec t = vec(k & 1 ? fr.f[VX] : near.f[VX], k & 2 ? fr.f[VY] : near.f[VY], k ? fr.f[VZ] : near.f[VZ], 0);
        vu1_st(vu, (uint32_t)(out + 1 + 3 * k), t, MXYZ);
        vu1_st(vu, (uint32_t)(out + 2 + 3 * k), rgba, MXYZW);
        if (k < 2)
            put_xyzf_adc(vu, (uint32_t)(out + 3 + 3 * k), v.xyzf);
        else
            vu1_st(vu, (uint32_t)(out + 3 + 3 * k), v.xyzf, MXYZW);
    }
    send(vu);
}

/*
 * The fans' light (L1C9): a direction times the weights at qword 26, then
 * ((x + y + k.w z + k.w) / 2, at most 1) squared, times k.y plus k.x, with
 * k at qword 27.
 */
static float falloff(vu1_vec d, vu1_vec k)
{
    float w = 1.0f * d.f[VX];
    w = w + 1.0f * d.f[VY];
    w = w + k.f[VW] * d.f[VZ];
    w = w + k.f[VW];
    w = w * 0.5f;
    w = vu1_min(w, 1.0f);
    w = w * w;
    float a = w * k.f[VY];
    return a + 1.0f * k.f[VX];
}

static vu1_vec times(vu1_vec a, vu1_vec b)
{
    return vec(a.f[VX] * b.f[VX], a.f[VY] * b.f[VY], a.f[VZ] * b.f[VZ], a.f[VW]);
}

/* (centre - p) normalised: x, y, z each times 1/sqrt of their squares' sum. */
static vu1_vec toward(vu1_vec centre, vu1_vec p)
{
    vu1_vec d = vec(centre.f[VX] - p.f[VX], centre.f[VY] - p.f[VY], centre.f[VZ] - p.f[VZ], 0.0f);
    float l = 1.0f * (d.f[VX] * d.f[VX]);
    l = l + 1.0f * (d.f[VY] * d.f[VY]);
    l = l + 1.0f * (d.f[VZ] * d.f[VZ]);
    float q = vu1_rsqrt(1.0f, l);
    return vec(d.f[VX] * q, d.f[VY] * q, d.f[VZ] * q, 0.0f);
}

static vu1_vec lit(vu1_vec col, float w)
{
    return vec(col.f[VX] * w, col.f[VY] * w, col.f[VZ] * w, col.f[VW]);
}

/*
 * A fan (L1C9): the centre, then corners 0 1 3 2 0 (VF16 VF17 VF19 VF18
 * VF16), each lit by its direction from the centre (the far corners by the
 * opposite of the near ones'), the centre by the camera's z axis. ST: the
 * centre at half the texture size, the corners at its corners. Clipped,
 * it is four triangles from the centre, whose colours the clipper takes
 * back from the output buffer.
 */
static void fan(struct vu1 *vu, vu1_vec centre, const vu1_vec c[4], vu1_vec col, vu1_vec st, uint16_t ret)
{
    vu1_vec wgt = vu1_ld(vu, P_WEIGHTS), k = vu1_ld(vu, P_FALLOFF);
    const vu1_vec rot[4] = { vu->vf[9], vu->vf[10], vu->vf[11], vf00 };
    vu1_vec axis = vu1_xform(rot, vec(0.0f, 0.0f, 1.0f, 1.0f));
    vu1_vec d0 = toward(centre, c[0]), d1 = toward(centre, c[1]);
    vu1_vec n0 = vec(0.0f - d0.f[VX], 0.0f - d0.f[VY], 0.0f - d0.f[VZ], 0.0f);
    vu1_vec n1 = vec(0.0f - d1.f[VX], 0.0f - d1.f[VY], 0.0f - d1.f[VZ], 0.0f);
    vu1_vec cc = vu1_vftoi(lit(col, falloff(times(axis, wgt), k)), 0);
    vu1_vec c0 = vu1_vftoi(lit(col, falloff(times(d0, wgt), k)), 0);
    vu1_vec c1 = vu1_vftoi(lit(col, falloff(times(d1, wgt), k)), 0);
    vu1_vec c3 = vu1_vftoi(lit(col, falloff(times(n0, wgt), k)), 0);
    vu1_vec c2 = vu1_vftoi(lit(col, falloff(times(n1, wgt), k)), 0);
    uint16_t out = VI_OUT;
    vu1_st(vu, (uint32_t)(out + 2), cc, MXYZW);
    vu1_st(vu, (uint32_t)(out + 5), c0, MXYZW);
    vu1_st(vu, (uint32_t)(out + 17), c0, MXYZW);
    vu1_st(vu, (uint32_t)(out + 8), c1, MXYZW);
    vu1_st(vu, (uint32_t)(out + 11), c3, MXYZW);
    vu1_st(vu, (uint32_t)(out + 14), c2, MXYZW);
    int outside = clip_test(vu, c, 4);
    begin_particle(vu, ret, 6);
    if (outside) {
        vu1_vec half = vec(st.f[VX] * 0.5f, st.f[VY] * 0.5f, 1.0f, 1.0f);
        vu1_vec s[4] = {
            vec(0.0f, 0.0f, st.f[VZ], 1.0f),
            vec(st.f[VX], 0.0f, st.f[VZ], 1.0f),
            vec(0.0f, st.f[VY], st.f[VZ], 1.0f),
            vec(st.f[VX], st.f[VY], st.f[VZ], 1.0f),
        };
        /* the triangles centre, a, b for the corner pairs 0 1, 1 3, 3 2, 2 0 */
        static const int pairs[4][2] = { { 0, 1 }, { 1, 3 }, { 3, 2 }, { 2, 0 } };
        static const int slot[4] = { 5, 8, 14, 11 }; /* each corner's colour in the output */
        for (int t = 0; t < 4; t++) {
            int a = pairs[t][0], b = pairs[t][1];
            const vu1_vec *pos[3] = { &centre, &c[a], &c[b] };
            vu1_vec sts[3] = { half, s[a], s[b] };
            vu1_vec cols[3] = {
                vu1_vitof(vu1_ld(vu, (uint32_t)(VI_OUT + 2)), 0),
                vu1_vitof(vu1_ld(vu, (uint32_t)(VI_OUT + slot[a])), 0),
                vu1_vitof(vu1_ld(vu, (uint32_t)(VI_OUT + slot[b])), 0),
            };
            clip_triangle(vu, pos, sts, cols);
        }
        end_clipped(vu);
        return;
    }
    struct projected pc = project(vu, centre), p[4];
    for (int i = 0; i < 4; i++)
        p[i] = project(vu, c[i]);
    vu1_st(vu, (uint32_t)(out + 1), vec(st.f[VX] * 0.5f * pc.q, st.f[VY] * 0.5f * pc.q, 1.0f * pc.q, 0), MXYZ);
    put_xyzf_adc(vu, (uint32_t)(out + 3), pc.xyzf);
    vu1_vec st0 = vec(0.0f, 0.0f, st.f[VZ] * p[0].q, 0);
    vu1_st(vu, (uint32_t)(out + 4), st0, MXYZ);
    put_xyzf_adc(vu, (uint32_t)(out + 6), p[0].xyzf);
    vu1_st(vu, (uint32_t)(out + 7), vec(st.f[VX] * p[1].q, 0.0f, st.f[VZ] * p[1].q, 0), MXYZ);
    vu1_st(vu, (uint32_t)(out + 9), p[1].xyzf, MXYZW);
    vu1_st(vu, (uint32_t)(out + 10), vec(st.f[VX] * p[3].q, st.f[VY] * p[3].q, st.f[VZ] * p[3].q, 0), MXYZ);
    vu1_st(vu, (uint32_t)(out + 12), p[3].xyzf, MXYZW);
    vu1_st(vu, (uint32_t)(out + 13), vec(0.0f, st.f[VY] * p[2].q, st.f[VZ] * p[2].q, 0), MXYZ);
    vu1_st(vu, (uint32_t)(out + 15), p[2].xyzf, MXYZW);
    vu1_st(vu, (uint32_t)(out + 16), st0, MXYZ);
    vu1_st(vu, (uint32_t)(out + 18), p[0].xyzf, MXYZW);
    send(vu);
}

/* ---- the particles ---- */

/* The colour: qword 1 times (255, 255, 255, 128). */
static vu1_vec particle_colour(const struct vu1 *vu, uint16_t in)
{
    vu1_vec c = vu1_ld(vu, (uint32_t)(in + 1));
    return vec(c.f[VX] * 255.0f, c.f[VY] * 255.0f, c.f[VZ] * 255.0f, c.f[VW] * 128.0f);
}

/* The quads' ST: the texture size, z 1. */
static vu1_vec texture_size(const struct vu1 *vu)
{
    vu1_vec s = vu1_ld(vu, P_ST);
    s.f[VZ] = 1.0f;
    s.f[VW] = 0.0f;
    return s;
}

/*
 * A sprite's corners around `pos`: the size (qword 2 x, y) times the
 * scale (qword 23) and pos w times 1/sqrt(2), turned by `m` into the
 * offsets a = (sx, sy) and b = (-sy, sx); corners pos + b, pos + a,
 * pos - a, pos - b (VF16-VF19).
 */
static void sprite_corners(const struct vu1 *vu, const vu1_vec m[4], vu1_vec *pos, vu1_vec size, vu1_vec c[4])
{
    vu1_vec k = vu1_ld(vu, P_SCALE);
    pos->f[VW] = pos->f[VW] * 0.707106769f; /* LOI 0.707106769 */
    float ax = k.f[VX] * size.f[VX], ay = k.f[VY] * size.f[VY];
    float bx = 0.0f - size.f[VY], by = k.f[VY] * size.f[VX];
    ax = ax * pos->f[VW];
    ay = ay * pos->f[VW];
    bx = bx * pos->f[VW];
    by = by * pos->f[VW];
    vu1_vec a = vu1_xform(m, vec(ax, ay, 0.0f, 1.0f)), b = vu1_xform(m, vec(bx, by, 0.0f, 1.0f));
    for (int i = 0; i < 3; i++) {
        c[1].f[i] = pos->f[i] + a.f[i];
        c[2].f[i] = pos->f[i] - a.f[i];
        c[0].f[i] = pos->f[i] + b.f[i];
        c[3].f[i] = pos->f[i] - b.f[i];
    }
    for (int i = 0; i < 4; i++)
        c[i].f[VW] = 0.0f;
}

enum shape { QUAD, FAN, QUAD_UV };

/*
 * Modes 1, 2, 4 and 7: a sprite of qwords position (w: size), colour
 * (0..1), size (x, y; mode 7: z, w its texture coordinates). Mode 1
 * turns the corners by the camera's rotation, the others by the world
 * matrix; mode 7 clamps the colour to 0..255.
 */
static void sprite(struct vu1 *vu, int world, enum shape shape, uint16_t ret)
{
    uint16_t in = VI_IN;
    vu1_vec col = particle_colour(vu, in), pos = vu1_ld(vu, in), size = vu1_ld(vu, (uint32_t)(in + 2));
    VI_IN = (uint16_t)(in + 3);
    vu1_vec m[4];
    if (world) {
        for (int i = 0; i < 4; i++)
            m[i] = vu1_ld(vu, (uint32_t)(P_WORLD + i));
    } else {
        m[0] = vu->vf[9];
        m[1] = vu->vf[10];
        m[2] = vu->vf[11];
        m[3] = vf00;
    }
    vu1_vec st = texture_size(vu);
    vu1_vec c[4];
    sprite_corners(vu, m, &pos, size, c);
    VI_LEFT--;
    if (shape == QUAD) {
        quad(vu, c, col, st, ret);
    } else if (shape == FAN) {
        fan(vu, pos, c, col, st, ret);
    } else {
        for (int i = 0; i < 3; i++)
            col.f[i] = vu1_max(vu1_min(col.f[i], 255.0f), 0.0f);
        quad_uv(vu, c, col, vec(size.f[VZ], size.f[VW], 1.0f, 0.0f), st, ret);
    }
}

/*
 * Modes 3 and 5: a beam from qword 0 to qword 2 (qword 0 w: its width),
 * its sides at either end across the line and the direction to the eye.
 * Mode 3 draws it as a quad, mode 5 as a fan around the mean of its
 * corners. (A check whose branch is always taken skips code that would
 * have moved the near end when the beam is exactly as long as wide.)
 */
static void beam(struct vu1 *vu, int as_fan, uint16_t ret)
{
    uint16_t in = VI_IN;
    vu1_vec a = vu1_ld(vu, in), b = vu1_ld(vu, (uint32_t)(in + 2)), eye = vu1_ld(vu, P_EYE);
    vu1_vec col = particle_colour(vu, in);
    vu1_vec st = texture_size(vu);
    float d[3], half = a.f[VW] * 0.5f;
    for (int i = 0; i < 3; i++)
        d[i] = a.f[i] - b.f[i];
    VI_IN = (uint16_t)(in + 3);
    VI_LEFT--;
    vu1_vec side[2];
    const vu1_vec *end[2] = { &a, &b };
    for (int e = 0; e < 2; e++) {
        float u[3], n[3];
        for (int i = 0; i < 3; i++)
            u[i] = end[e]->f[i] - eye.f[i];
        /* OPMULA, OPMSUB: u x d */
        n[0] = u[1] * d[2] - d[1] * u[2];
        n[1] = u[2] * d[0] - d[2] * u[0];
        n[2] = u[0] * d[1] - d[0] * u[1];
        float l = 1.0f * (n[0] * n[0]);
        l = l + 1.0f * (n[1] * n[1]);
        l = l + 1.0f * (n[2] * n[2]);
        float q = vu1_rsqrt(half, l);
        side[e] = vec(n[0] * q, n[1] * q, n[2] * q, 0.0f);
    }
    vu1_vec c[4];
    for (int i = 0; i < 3; i++) {
        c[0].f[i] = a.f[i] + side[0].f[i];
        c[1].f[i] = a.f[i] - side[0].f[i];
        c[2].f[i] = b.f[i] + side[1].f[i];
        c[3].f[i] = b.f[i] - side[1].f[i];
    }
    for (int i = 0; i < 4; i++)
        c[i].f[VW] = 0.0f;
    if (!as_fan) {
        quad(vu, c, col, st, ret);
        return;
    }
    vu1_vec centre;
    for (int i = 0; i < 3; i++) {
        float s = c[0].f[i] * 1.0f;
        s = s + c[1].f[i] * 1.0f;
        s = s + c[2].f[i] * 1.0f;
        s = s + c[3].f[i] * 1.0f;
        centre.f[i] = s * 0.25f;
    }
    centre.f[VW] = 0.0f;
    fan(vu, centre, c, col, st, ret);
}

/* Runs from program address `pc` to the next E bit; leaves `tpc` where MSCNT resumes. */
static void run(struct vu1 *vu, uint16_t pc)
{
    for (;;) {
        switch (pc) {
        case 0x000:
            load_camera(vu);
            vu->tpc = 0x011;
            return;

        case 0x011: /* the packet at TOP */
        case 0x05C: /* and after each mode, by way of its B back here */
        case 0x080:
        case 0x0CC:
        case 0x173:
        case 0x1C7:
        case 0x313:
            switch (begin_packet(vu)) {
            case 1:
                pc = 0x03A;
                break;
            case 2:
                pc = 0x05E;
                break;
            case 4:
                pc = 0x151;
                break;
            case 7:
                pc = 0x2F0;
                break;
            case 3:
                pc = 0x082;
                break;
            case 5:
                pc = 0x175;
                break;
            default: /* stops; MSCNT then draws the packet as mode 1 */
                vu->tpc = 0x03A;
                return;
            }
            break;

        case 0x03A: /* (the particle counts run on through the 16 bits from 0) */
            do
                sprite(vu, 0, QUAD, 0x058);
            while (VI_LEFT != 0);
            vu->tpc = 0x05C;
            return;
        case 0x05E:
            do
                sprite(vu, 1, QUAD, 0x07C);
            while (VI_LEFT != 0);
            vu->tpc = 0x080;
            return;
        case 0x082:
            do
                beam(vu, 0, 0x0C8);
            while (VI_LEFT != 0);
            vu->tpc = 0x0CC;
            return;
        case 0x151:
            do
                sprite(vu, 1, FAN, 0x16F);
            while (VI_LEFT != 0);
            vu->tpc = 0x173;
            return;
        case 0x175:
            do
                beam(vu, 1, 0x1C3);
            while (VI_LEFT != 0);
            vu->tpc = 0x1C7;
            return;
        case 0x2F0:
            do
                sprite(vu, 1, QUAD_UV, 0x30F);
            while (VI_LEFT != 0);
            vu->tpc = 0x313;
            return;

        default:
            vu->tpc = pc; /* not a place the game starts or resumes this program */
            return;
        }
    }
}

void vu1_mc_particle_call(struct vu1 *vu, uint32_t addr)
{
    run(vu, (uint16_t)(addr & 0x7FFu));
}

void vu1_mc_particle_continue(struct vu1 *vu)
{
    run(vu, (uint16_t)vu->tpc);
}
