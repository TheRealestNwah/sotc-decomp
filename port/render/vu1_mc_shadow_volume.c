/*
 * MC_SOLID_SHADOW_VOLUME and MC_SKIN_SHADOW_VOLUME, the VU1 microprogram
 * sets for the shadow volumes of rigid and skinned models (MicroCode[8] and
 * [9]), translated by hand from the microcode (docs/vu1-microprograms.md).
 * The two differ only in how a vertex is moved into view space, so they
 * share this file.
 *
 * Neither uses the other sets' entry table: MSCAL 0 sets up and draws the
 * batch at TOP, and every MSCNT draws the next one. A batch is a GIF tag
 * (x: the vertex count; y, z, w: copied into both output tags) and a strip
 * of vertices: one qword (a position) for MC_SOLID_SHADOW_VOLUME, two
 * (a position, then bone indices and weights) for MC_SKIN_SHADOW_VOLUME.
 *
 * Each vertex is moved into view space (near point) and pushed along the
 * extrusion vector, 0x3D8-0x3DA w (far point). The segment between them is
 * clipped to z > 0.1, projected with the screen matrix at 0x3C0 and clipped
 * to a +-1024 square around the screen centre (2048, 2048). From the third
 * vertex on, a triangle of the strip whose near points face the right way
 * (by the dot product of its normal with the extrusion vector, the sign
 * flipping with the strip's winding) is drawn as 10 vertices of a
 * triangle strip, its sides and caps, coloured by the winding of each
 * screen triangle: (1, 1, 1) or (255, 255, 255), alpha 128. A vertex that
 * fails a clip hides the three triangles it belongs to.
 *
 * Registers that live across calls: VF05 (the extrusion vector), VF06 and
 * VF07 (the two colours), VF10-VF21 (the last three vertices' near, far,
 * screen near and screen far points) and VI03/VI04 (the two output buffers,
 * swapped for every triangle).
 */
#include "vu1_mc_shadow_volume.h"

#include "vu1_mc_util.h"

#define EXTRUDE (vu->vf[5]) /* xyz: 0x3D8-0x3DA w */
#define DIM (vu->vf[6])     /* (1, 1, 1, 128) as integers */
#define BRIGHT (vu->vf[7])  /* (255, 255, 255, 128) as integers */
#define NEAR(k) (vu->vf[10 + (k)]) /* k = 0, 1, 2: two vertices ago, the last one, this one */
#define FAR(k) (vu->vf[13 + (k)])
#define SNEAR(k) (vu->vf[16 + (k)]) /* screen positions, 2048 in the centre */
#define SFAR(k) (vu->vf[19 + (k)])
#define BUF_NEXT (vu->vi[3]) /* the output buffer the next triangle goes into */
#define BUF_LAST (vu->vi[4]) /* the other one */

enum {
    MEM_BUF_A = 0x360,
    MEM_BUF_B = 0x380,
    MEM_LIGHT_COPY = 0x3BF,
    MEM_SCREEN = 0x3C0,
    MEM_LOCAL = 0x3CC,
    MEM_EXTRUDE = 0x3D8, /* w of 0x3D8, 0x3D9, 0x3DA */
};

static const vu1_vec vf00 = { { 0.0f, 0.0f, 0.0f, 1.0f } };

/* CLIPw.xyz against a register whose w is `w`. */
static void clipw(struct vu1 *vu, vu1_vec v, float w)
{
    v.f[VW] = w;
    vu1_clip(vu, v);
}

static int negative(float f)
{
    return (vu1_bits(f) & 0x80000000u) != 0;
}

static vu1_vec mr32(vu1_vec v)
{
    vu1_vec r = { .u = { v.u[1], v.u[2], v.u[3], v.u[0] } };
    return r;
}

/* The constants, set up once by MSCAL 0. */
static void init(struct vu1 *vu)
{
    for (int i = 0; i < 3; i++) {
        DIM.u[i] = 1;
        BRIGHT.u[i] = 255;
    }
    DIM.u[VW] = BRIGHT.u[VW] = 128;
    BUF_NEXT = MEM_BUF_A;
    BUF_LAST = MEM_BUF_B;
    for (int i = 0; i < 3; i++)
        EXTRUDE.f[i] = 0.0f + vu1_ld(vu, (uint32_t)(MEM_EXTRUDE + i)).f[VW];
    vu1_st(vu, MEM_LIGHT_COPY, vu1_ld(vu, MEM_EXTRUDE), MXYZW); /* stored and never read */
    vu1_isw(vu, MEM_BUF_A, VX, 0x800A); /* EOP, NLOOP 10 */
    vu1_isw(vu, MEM_BUF_B, VX, 0x800A);
}

/* A rigid vertex: the local matrix at 0x3CC. */
static void solid_position(struct vu1 *vu, vu1_vec pos)
{
    vu1_vec m[4];
    for (int i = 0; i < 4; i++)
        m[i] = vu1_ld(vu, (uint32_t)(MEM_LOCAL + i));
    NEAR(2) = vu1_xform1(m, pos);
}

/* The four rows of bone matrix `index` (in qwords times 4). */
static void load_bone(const struct vu1 *vu, uint32_t index, vu1_vec *m)
{
    uint16_t base = (uint16_t)((uint16_t)index * 4u);
    for (int i = 0; i < 4; i++)
        m[i] = vu1_ld(vu, (uint32_t)(base + i));
}

/*
 * A skinned vertex: `bones` holds the bone indices in its integer parts and
 * the weights in its fractions; w's bit pattern, as an integer, is one less
 * than the number of bones (0 meaning 65536).
 */
static void skin_position(struct vu1 *vu, vu1_vec pos, vu1_vec bones)
{
    vu1_vec index = vu1_vftoi(bones, 0), whole = vu1_vitof(index, 0), m[4], p;
    uint16_t count = (uint16_t)bones.u[VW];
    for (int i = 0; i < 4; i++)
        bones.f[i] = bones.f[i] - whole.f[i];
    load_bone(vu, index.u[VX], m);
    index = mr32(index);
    do {
        p = vu1_xform1(m, pos);
        load_bone(vu, index.u[VX], m);
        index = mr32(index);
        for (int i = 0; i < 3; i++)
            p.f[i] = p.f[i] * bones.f[VX];
        for (int i = 0; i < 3; i++)
            NEAR(2).f[i] = NEAR(2).f[i] + p.f[i];
        bones = mr32(bones);
    } while (--count != 0);
    /* (the microcode also works out EXTRUDE * -0.003 here, and never uses it) */
    p = vu1_xform1(m, pos);
    for (int i = 0; i < 3; i++)
        p.f[i] = p.f[i] * bones.f[VX];
    for (int i = 0; i < 3; i++)
        NEAR(2).f[i] = NEAR(2).f[i] + p.f[i];
}

/*
 * The interpolation step of both clippers: a = a * q + b * (1 - q), where
 * q = num / den. The microcode checks the signs of -q and 1 - q (by the MAC
 * flag) and gives up on the vertex unless 0 < q <= 1; `check_first` says
 * whether it checks before moving a or after.
 */
static int lerp(vu1_vec *a, vu1_vec b, float num, float den, int check_first)
{
    float q = vu1_div(num, den), nq = 0.0f - q, rq = 1.0f - q;
    int ok = negative(nq) && !negative(rq);
    if (check_first && !ok)
        return 0;
    vu1_vec r;
    for (int i = 0; i < 3; i++)
        r.f[i] = a->f[i] * q;
    for (int i = 0; i < 3; i++)
        a->f[i] = r.f[i] + b.f[i] * rq;
    return ok;
}

/* Marks this vertex as clipped away (and with it the triangles it is part of). */
static void fail(uint16_t *flags)
{
    *flags = (uint16_t)(*flags << 1 | 1u);
}

/* The segment from the near point to the far point, clipped to z > 0.1. */
static int clip_near(struct vu1 *vu, uint16_t *flags)
{
    const float lim = 0.100000001f; /* LOI 0.1 */
    clipw(vu, NEAR(2), 1.0f * lim);
    clipw(vu, FAR(2), 1.0f * lim);
    uint32_t c = vu->clip & 0x410u; /* +z of the near point, then of the far point */
    if (c == 0x410u)
        return 1;
    if (c == 0) {
        fail(flags);
        return 0;
    }
    int ok;
    if (c == 0x10u) /* only the far point in front: move the near point */
        ok = lerp(&NEAR(2), FAR(2), FAR(2).f[VZ] - lim, FAR(2).f[VZ] - NEAR(2).f[VZ], 0);
    else
        ok = lerp(&FAR(2), NEAR(2), NEAR(2).f[VZ] - lim, NEAR(2).f[VZ] - FAR(2).f[VZ], 0);
    if (!ok)
        fail(flags);
    return ok;
}

/* One side of the screen square: `bit` of the first point's judgement (bits 6-11; the second's is bit >> 6). */
struct side {
    uint32_t bit;
    int axis;
    int minus; /* the -x or -y side */
    int second;
};

static const struct side sides[8] = {
    { 0x040, VX, 0, 0 }, { 0x001, VX, 0, 1 }, { 0x080, VX, 1, 0 }, { 0x002, VX, 1, 1 },
    { 0x100, VY, 0, 0 }, { 0x004, VY, 0, 1 }, { 0x200, VY, 1, 0 }, { 0x008, VY, 1, 1 },
};

/* Projects both points and clips the segment to the screen square. */
static int project(struct vu1 *vu, uint16_t *flags)
{
    const float lim = 1024.0f, centre = 2048.0f;
    vu1_vec m[4];
    for (int i = 0; i < 4; i++)
        m[i] = vu1_ld(vu, (uint32_t)(MEM_SCREEN + i));
    vu1_vec a = vu1_xform1(m, NEAR(2)), b = vu1_xform1(m, FAR(2));
    float q = vu1_div(1.0f, a.f[VW]);
    for (int i = 0; i < 4; i++)
        a.f[i] = a.f[i] * q;
    SNEAR(2) = a;
    q = vu1_div(1.0f, b.f[VW]);
    vu1_vec p1 = a;
    p1.f[VX] = a.f[VX] - centre;
    p1.f[VY] = a.f[VY] - centre;
    for (int i = 0; i < 4; i++)
        b.f[i] = b.f[i] * q;
    SFAR(2) = b;
    clipw(vu, p1, lim);
    vu1_vec p2 = b;
    p2.f[VX] = b.f[VX] - centre;
    p2.f[VY] = b.f[VY] - centre;
    clipw(vu, p2, lim);
    if ((vu->clip & 0xFFFu) == 0) {
        *flags = (uint16_t)(*flags << 1 & 6u);
        return 1;
    }
    /*
     * Both points outside one side: FCOR with a 12-bit mask, which also asks
     * for every bit of the two judgements before (the z > 0.1 test), so it
     * never fires.
     */
    static const uint32_t outside[4] = { 0x000DF7, 0x000EFB, 0x000F7D, 0x000FBE };
    for (int i = 0; i < 4; i++) {
        if (vu1_clip_all(vu, ~outside[i] & 0xFFFFFFu)) {
            fail(flags);
            return 0;
        }
    }
    for (int s = 0; s < 8; s++) {
        const struct side *d = &sides[s];
        clipw(vu, p1, lim);
        clipw(vu, p2, lim);
        if (!(vu->clip & d->bit))
            continue;
        vu1_vec *move = d->second ? &p2 : &p1, other = d->second ? p1 : p2;
        float den = other.f[d->axis] - move->f[d->axis];
        float num = d->minus ? other.f[d->axis] + lim : other.f[d->axis] - lim;
        if (!lerp(move, other, num, den, 1)) {
            fail(flags);
            return 0;
        }
    }
    p1.f[VX] = p1.f[VX] + centre;
    p1.f[VY] = p1.f[VY] + centre;
    p2.f[VX] = p2.f[VX] + centre;
    p2.f[VY] = p2.f[VY] + centre;
    SNEAR(2) = p1;
    SFAR(2) = p2;
    *flags = (uint16_t)(*flags << 1 & 6u);
    return 1;
}

/* Whether the strip triangle's near points face the way its winding (`odd`) wants. */
static int facing(struct vu1 *vu, int odd)
{
    vu1_vec e1, e2, acc, n, t;
    for (int i = 0; i < 4; i++) {
        e1.f[i] = NEAR(0).f[i] - NEAR(1).f[i];
        e2.f[i] = NEAR(2).f[i] - NEAR(1).f[i];
    }
    /* OPMULA, OPMSUB: n = e1 x e2 */
    acc.f[VX] = e1.f[VY] * e2.f[VZ];
    acc.f[VY] = e1.f[VZ] * e2.f[VX];
    acc.f[VZ] = e1.f[VX] * e2.f[VY];
    n.f[VX] = acc.f[VX] - e2.f[VY] * e1.f[VZ];
    n.f[VY] = acc.f[VY] - e2.f[VZ] * e1.f[VX];
    n.f[VZ] = acc.f[VZ] - e2.f[VX] * e1.f[VY];
    for (int i = 0; i < 3; i++)
        t.f[i] = EXTRUDE.f[i] * n.f[i];
    float dot = 0.0f + t.f[VX];
    dot = dot + 1.0f * t.f[VY];
    dot = dot + 1.0f * t.f[VZ];
    return negative(dot) == odd;
}

/* The sign of the screen triangle (a, b, c): (b - a) x (c - b), z only, by the status flag. */
static int winding(vu1_vec a, vu1_vec b, vu1_vec c)
{
    float ux = b.f[VX] - a.f[VX], uy = b.f[VY] - a.f[VY];
    float vx = c.f[VX] - b.f[VX], vy = c.f[VY] - b.f[VY];
    float acc = ux * vy;
    return negative(acc - vx * uy);
}

/* The triangle's 10 strip vertices and their colours, then XGKICK. */
static void emit(struct vu1 *vu, int odd, uint16_t flags)
{
    if (flags & 7u)
        return;
    vu1_vec s[6]; /* SNEAR(0..2), SFAR(0..2) in fixed point */
    for (int i = 0; i < 6; i++)
        s[i] = vu1_vftoi(vu->vf[16 + i], 4);
    uint16_t out = (uint16_t)(BUF_NEXT + 1), t = BUF_NEXT;
    BUF_NEXT = BUF_LAST;
    BUF_LAST = t;
    /*
     * Positions: near 0, 1, far 0, 1, 2, near 1, 2, 0, far 2, 0. The colour
     * of each pair of vertices comes from one screen triangle's winding,
     * flipped for some of them and for even strip triangles.
     */
    static const int pos[10] = { 0, 1, 3, 4, 5, 1, 2, 0, 5, 3 };
    int n1 = winding(SNEAR(0), SNEAR(1), SFAR(0));
    int n2 = winding(SFAR(0), SFAR(1), SFAR(2));
    int n3 = winding(SFAR(1), SFAR(2), SNEAR(1));
    int n4 = winding(SNEAR(1), SNEAR(2), SNEAR(0));
    int n5 = winding(SNEAR(2), SNEAR(0), SFAR(2));
    int even = !odd;
    int bright[10] = {
        1, 1, n1 ^ even, n1 ^ even, n2 ^ even, !n3 ^ even, !n3 ^ even, !n4 ^ even, n5 ^ even, n5 ^ even,
    };
    for (int i = 0; i < 10; i++) {
        vu1_st(vu, (uint32_t)(out + 2 * i), bright[i] ? BRIGHT : DIM, MXYZW);
        vu1_st(vu, (uint32_t)(out + 2 * i + 1), s[pos[i]], MXYZW);
    }
    vu1_xgkick(vu, BUF_LAST);
}

/* One batch at TOP. */
static void batch(struct vu1 *vu, int skin)
{
    uint16_t top = (uint16_t)(vu->top & 0x3FFu), in = (uint16_t)(top + 1);
    uint16_t count = vu1_ilw(vu, top, VX) & 0x7FFFu;
    vu1_vec tag = vu1_ld(vu, top);
    vu1_isw(vu, top, VX, 0x8000);
    vu1_st(vu, BUF_NEXT, tag, MY | MZW);
    vu1_st(vu, BUF_LAST, tag, MY | MZW);
    uint16_t flags = 0, left = 2, parity = 0;
    do {
        for (int k = 0; k < 2; k++) {
            NEAR(k) = NEAR(k + 1);
            FAR(k) = FAR(k + 1);
            SNEAR(k) = SNEAR(k + 1);
            SFAR(k) = SFAR(k + 1);
        }
        NEAR(2) = vf00;
        FAR(2) = vf00;
        vu1_vec pos = vu1_ld(vu, in);
        if (skin)
            skin_position(vu, pos, vu1_ld(vu, (uint32_t)(in + 1)));
        else
            solid_position(vu, pos);
        for (int i = 0; i < 3; i++)
            FAR(2).f[i] = NEAR(2).f[i] + EXTRUDE.f[i];
        in = (uint16_t)(in + (skin ? 2 : 1));
        parity++;
        left--;
        if (!clip_near(vu, &flags) || !project(vu, &flags))
            continue;
        if ((int16_t)left >= 0 || !facing(vu, parity & 1u))
            continue;
        emit(vu, parity & 1u, flags);
    } while (--count != 0);
}

static void run(struct vu1 *vu, uint16_t pc, int skin)
{
    uint16_t resume = skin ? 0x03C : 0x03B; /* after the E bit; branches back to 0x010 */
    switch (pc) {
    case 0x000:
    case 0x001:
    case 0x002:
        init(vu);
        batch(vu, skin);
        break;
    case 0x010:
        batch(vu, skin);
        break;
    default:
        if (pc != resume) {
            vu->tpc = pc; /* not a place the game starts or resumes this program */
            return;
        }
        batch(vu, skin);
        break;
    }
    vu->tpc = resume;
}

void vu1_mc_solid_shadow_volume_call(struct vu1 *vu, uint32_t addr)
{
    run(vu, (uint16_t)addr, 0);
}

void vu1_mc_solid_shadow_volume_continue(struct vu1 *vu)
{
    run(vu, (uint16_t)vu->tpc, 0);
}

void vu1_mc_skin_shadow_volume_call(struct vu1 *vu, uint32_t addr)
{
    run(vu, (uint16_t)addr, 1);
}

void vu1_mc_skin_shadow_volume_continue(struct vu1 *vu)
{
    run(vu, (uint16_t)vu->tpc, 1);
}
