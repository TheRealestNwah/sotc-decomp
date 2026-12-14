/*
 * MC_PARTICLE's C translation (vu1_mc_particle.c).
 *
 * In CI: synthetic particles whose expected output is worked out here.
 * Locally, with the owner's MANAGER.XFF as argv[1]: the entry and every
 * mode and resume point run on generated scenes next to the reference
 * interpreter running the original microcode, compared bit for bit
 * (vu1_compare.h).
 */
#include "check.h"
#include "vu1.h"
#include "vu1_compare.h"
#include "vu1_mc_particle.h"
#include "vu1_mc_util.h"
#include "vu1_scene.h"

#include <stdlib.h>
#include <string.h>

/* ---- local: against the interpreter on the original microcode ---- */

static struct vu1_pair pair;
static const struct vu1_translation particle = { vu1_mc_particle_call, vu1_mc_particle_continue };

/*
 * The camera: a pinhole looking down +z (screen 2048 + 400 x / z), a
 * clip-test volume |x|, |y| <= z, z in 3..12 so some particles cross a
 * side or the far plane, a slightly turned and scaled rotation, a world
 * matrix with a translation.
 */
static void put_camera(struct vu1 *vu, float jitter)
{
    float a = rngf(-0.4f, 0.4f), c = cosf(a), s = sinf(a);
    put_vec(vu, 0, c, 0, -s, 0);
    put_vec(vu, 1, 0, 1, 0, 0);
    put_vec(vu, 2, s, 0, c, 0);
    put_vec(vu, 8, 400 + rngf(-jitter, jitter), rngf(-jitter, jitter), 0, 0);
    put_vec(vu, 9, rngf(-jitter, jitter), 400, 0, 0);
    put_vec(vu, 10, 2048, 2048, 100 + rngf(-jitter, jitter), 1);
    put_vec(vu, 11, 0, 0, 65536, 0);
    put_vec(vu, 12, 1, 0, 0, 0);
    put_vec(vu, 13, 0, 1, 0, 0);
    put_vec(vu, 14, 0, 0, 2, 1);
    put_vec(vu, 15, 0, 0, -15, 0);
    put_vec(vu, 16, rngf(-1, 1), rngf(-1, 1), rngf(-2, 0), 0);
    put_vec(vu, 18, c, 0, s, 0);
    put_vec(vu, 19, 0, 1, 0, 0);
    put_vec(vu, 20, -s, 0, c, 0);
    put_vec(vu, 21, rngf(-1, 1), rngf(-1, 1), rngf(-1, 1), 1);
    put_vec(vu, 23, rngf(0.5f, 1.5f), rngf(0.5f, 1.5f), rngf(0.8f, 1.2f), 7);
    put_vec(vu, 24, rngf(8, 256), rngf(8, 256), 9, 9);
    put_vec(vu, 25, -900 + rngf(-jitter, jitter), 3, 5, 300);
    put_vec(vu, 26, rngf(-1, 1), rngf(-1, 1), rngf(-1, 1), 2);
    put_vec(vu, 27, rngf(0, 0.5f), rngf(0.2f, 1), 4, rngf(0, 1.5f));
}

/*
 * A packet at `top`: n particles, a quad's tag and the clip tag. Positions
 * in front of the camera; sizes small, or now and then big enough to
 * reach a side.
 */
static void put_packet(struct vu1 *vu, uint32_t top, int n)
{
    put_tag(vu, top, 4, 0x5C, 3, 0x412, (uint32_t)n | (rng() % 2 ? 0x8000u : 0));
    put_tag(vu, top + 1, 0, 0x5D, 3, 0x412, rng()); /* w: not copied */
    for (int i = 0; i < n; i++) {
        uint32_t p = top + 2 + 3u * (uint32_t)i;
        float z = rngf(3.5f, 14.0f), size = rng() % 4 == 0 ? rngf(1, 6) : rngf(0.05f, 0.8f);
        put_vec(vu, p, rngf(-0.9f, 0.9f) * z, rngf(-0.9f, 0.9f) * z, z, size);
        put_vec(vu, p + 1, rngf(0, 1.3f), rngf(-0.1f, 1), rngf(0, 1), rngf(0, 1.2f));
        if (rng() % 2) /* a beam's far end, or a sprite's size and coordinates */
            put_vec(vu, p + 2, rngf(-0.9f, 0.9f) * z, rngf(-0.9f, 0.9f) * z, rngf(3.5f, 14.0f), rngf(0, 64));
        else
            put_vec(vu, p + 2, rngf(0.2f, 2), rngf(0.2f, 2), rngf(0, 64), rngf(0, 64));
    }
}

static void draw(uint32_t mode, uint32_t top, const char *name)
{
    char what[64];
    int n = 1 + (int)(rng() % 30);
    put_packet(pair.ref, top, n);
    put_ints(pair.ref, 22, mode, 0, 0, 0);
    vu1_pair_sync_memory(&pair);
    vu1_pair_set_top(&pair, top);
    snprintf(what, sizeof(what), "%s at %03X (n %d)", name, top, n);
    vu1_pair_continue(&pair, &particle, what);
}

static void test_against_microcode(const char *manager_xff)
{
    /* Only VF01-VF12 live across calls. */
    if (!vu1_pair_init(&pair, manager_xff, 7, 0x1FFEu)) {
        printf("test_vu1_mc_particle: %s not found, skipping the comparison with the microcode\n", manager_xff);
        return;
    }
    static const uint32_t modes[] = { 1, 2, 3, 4, 5, 7 };
    static const char *const names[] = { "sprites", "world sprites", "beams", "fans", "beam fans", "uv sprites" };
    for (int scene = 0; scene < 8; scene++) {
        put_camera(pair.ref, scene ? 0.5f * (float)scene : 0.0f);
        if (scene == 1) /* MSCAL 0 clears VF09-VF11 by subtracting each from itself: infinity stays NaN in w */
            for (int r = 9; r <= 11; r++)
                pair.ref->vf[r].f[VW] = pair.c->vf[r].f[VW] = INFINITY;
        vu1_pair_sync_memory(&pair);
        vu1_pair_call(&pair, &particle, 0x00, "camera");
        for (int b = 0; b < 24; b++) {
            int m = (int)(rng() % 6);
            draw(modes[m], b & 1 ? 0x000 : 0x1A0, names[m]);
        }
        /* a mode it does not have: it stops, and MSCNT draws the packet as sprites */
        draw(scene % 2 ? 0 : 6 + 2u * (uint32_t)scene, 0x100, "no mode");
        vu1_pair_continue(&pair, &particle, "after no mode");
    }
    printf("test_vu1_mc_particle: %d steps against the microcode, %d differed; %llu old-VI branches\n", pair.steps,
           pair.mismatches, (unsigned long long)pair.ref->vi_branch_old);
    vu1_pair_free(&pair);
}

/* ---- CI: synthetic particles with hand-computed results ---- */

/*
 * A camera with exact arithmetic: no rotation, screen = (100 x + 2048 z,
 * 100 y + 2048 z, 1000 z, z), so 1/w = 1/z; clip test (x / 8, y / 8,
 * z / 2, z). Fog = 100 + 20 / z. Texture size 64 x 32. The world matrix
 * is the identity, the eye at the origin.
 */
static struct vu1 *ci_camera(struct kick_log *kicks)
{
    struct vu1 *vu = fresh_vu(kicks);
    put_vec(vu, 0, 1, 0, 0, 0);
    put_vec(vu, 1, 0, 1, 0, 0);
    put_vec(vu, 2, 0, 0, 1, 0);
    put_vec(vu, 8, 100, 0, 0, 0);
    put_vec(vu, 9, 0, 100, 0, 0);
    put_vec(vu, 10, 2048, 2048, 1000, 1);
    put_vec(vu, 11, 0, 0, 0, 0);
    put_vec(vu, 12, 0.125f, 0, 0, 0);
    put_vec(vu, 13, 0, 0.125f, 0, 0);
    put_vec(vu, 14, 0, 0, 0.5f, 1);
    put_vec(vu, 15, 0, 0, 0, 0);
    put_vec(vu, 18, 1, 0, 0, 0);
    put_vec(vu, 19, 0, 1, 0, 0);
    put_vec(vu, 20, 0, 0, 1, 0);
    put_vec(vu, 21, 0, 0, 0, 1);
    put_vec(vu, 23, 1, 1, 1, 0);
    put_vec(vu, 24, 64, 32, 0, 0);
    put_vec(vu, 25, 20, 0, 0, 100);
    vu1_mc_particle_call(vu, 0);
    CHECK_EQ(vu->tpc, 0x011u);
    CHECK_EQ(vu->vi[6], 0x8000u);
    CHECK_EQ(vu->vf[11].f[VZ], 1.0f);
    return vu;
}

/* The size w for which w / sqrt(2) (times the microcode's 0.707106769) is exactly 1. */
static float unit_size(void)
{
    return vu1_float(0x3FB504F4u);
}

/* A packet at 0x100: n particles, all the same three qwords; its tag NLOOP `nloop`. */
static void ci_packet(struct vu1 *vu, uint32_t mode, int n, uint32_t nloop, const float *p0, const float *p1,
                      const float *p2)
{
    put_ints(vu, 22, mode, 0, 0, 0);
    put_tag(vu, 0x100, nloop, 0x5C, 3, 0x412, (uint32_t)n | 0x8000u); /* the count's bit 15 is ignored */
    put_tag(vu, 0x101, 0, 0x5D, 3, 0x412, 0);
    for (int i = 0; i < n; i++) {
        uint32_t q = 0x102 + 3u * (uint32_t)i;
        put_vec(vu, q, p0[0], p0[1], p0[2], p0[3]);
        put_vec(vu, q + 1, p1[0], p1[1], p1[2], p1[3]);
        put_vec(vu, q + 2, p2[0], p2[1], p2[2], p2[3]);
    }
    vu->top = 0x100;
    vu1_mc_particle_continue(vu);
}

static void check_xyzf(const uint32_t *v, uint32_t x, uint32_t y, uint32_t adc)
{
    CHECK_EQ(v[0], x * 16);
    CHECK_EQ(v[1], y * 16);
    CHECK_EQ(v[2], 1000u * 16);
    CHECK_EQ(v[3], adc | 105u * 16); /* fog 100 + 20 / 4 */
}

static void check_st(const uint32_t *v, float s, float t, float q)
{
    CHECK_EQ(vu1_float(v[0]), s);
    CHECK_EQ(vu1_float(v[1]), t);
    CHECK_EQ(vu1_float(v[2]), q);
}

/*
 * Mode 1: two sprites at (0, 0, 4), size 2: corners (-2, 2), (2, 2),
 * (-2, -2), (2, -2) as a strip, ST from (0, 0) to the texture size times
 * Q, ADC on the first two. Each is sent from the other buffer.
 */
static void test_sprites(void)
{
    struct kick_log kicks;
    struct vu1 *vu = ci_camera(&kicks);
    const float p0[4] = { 0, 0, 4, unit_size() }, p1[4] = { 1, 0.5f, 0, 1 }, p2[4] = { 2, 2, 0, 0 };
    ci_packet(vu, 1, 2, 4, p0, p1, p2);
    CHECK_EQ(vu->tpc, 0x05Cu);
    CHECK_EQ(kicks.count, 2);
    uint32_t size;
    const uint32_t *tag = kicked(&kicks, 0, 0, &size);
    CHECK_EQ(size, 208u); /* tag + 4 x 3 qwords */
    CHECK_EQ(tag[0] & 0xFFFFu, 0x8004u);
    CHECK_EQ(tag[3], 0u); /* the count, cleared */
    const uint32_t *rgba = kicked(&kicks, 0, 2, &size);
    CHECK_EQ(rgba[0], 255u);
    CHECK_EQ(rgba[1], 127u);
    CHECK_EQ(rgba[2], 0u);
    CHECK_EQ(rgba[3], 128u);
    check_st(kicked(&kicks, 0, 1, &size), 0, 0, 0.25f);
    check_st(kicked(&kicks, 0, 4, &size), 16, 0, 0.25f);
    check_st(kicked(&kicks, 0, 7, &size), 0, 8, 0.25f);
    check_st(kicked(&kicks, 0, 10, &size), 16, 8, 0.25f);
    check_xyzf(kicked(&kicks, 0, 3, &size), 1998, 2098, 0x8000);
    check_xyzf(kicked(&kicks, 0, 6, &size), 2098, 2098, 0x8000);
    check_xyzf(kicked(&kicks, 0, 9, &size), 1998, 1998, 0);
    check_xyzf(kicked(&kicks, 0, 12, &size), 2098, 1998, 0);
    /* the second from 0x170; then 0x15D is next again, and 0x3F9 holds it and the return address */
    CHECK_EQ(vu1_ilw(vu, 0x173, VX), 1998u * 16);
    CHECK_EQ(vu->vi[3], 0x15Du);
    CHECK_EQ(vu1_ilw(vu, 0x3F9, VX), 0x15Du);
    CHECK_EQ(vu1_ilw(vu, 0x3F9, VW), 0x058u);
    free(vu);
    free(kicks.data);
}

/*
 * Mode 4: a fan around (0, 0, 4) with corners (-2, 0), (0, 2), (0, -2),
 * (2, 0), drawn centre, 0, 1, 3, 2, 0. Light weights (0.5, 0.25, 0),
 * falloff k = (0, 1, -, 0.5): ((d.x / 2 + d.y / 4 + 0.5) / 2)^2 for the
 * direction d from the centre, the centre's from the z axis.
 */
static void test_fan(void)
{
    struct kick_log kicks;
    struct vu1 *vu = ci_camera(&kicks);
    put_vec(vu, 26, 0.5f, 0.25f, 0, 0);
    put_vec(vu, 27, 0, 1, 0, 0.5f);
    const float p0[4] = { 0, 0, 4, unit_size() }, p1[4] = { 1, 1, 1, 1 }, p2[4] = { 0, 2, 0, 0 };
    ci_packet(vu, 4, 1, 6, p0, p1, p2);
    CHECK_EQ(vu->tpc, 0x173u);
    CHECK_EQ(kicks.count, 1);
    uint32_t size;
    kicked(&kicks, 0, 0, &size);
    CHECK_EQ(size, 304u); /* tag + 6 x 3 qwords */
    /* 255 times 1/16, 1/4 (toward +x), 1/64 (+y), 0 (-x), 9/64 (-y) */
    static const uint32_t red[6] = { 15, 63, 3, 0, 35, 63 }, x[6] = { 2048, 1998, 2048, 2098, 2048, 1998 },
                          y[6] = { 2048, 2048, 2098, 2048, 1998, 2048 };
    static const float s[6] = { 8, 0, 16, 16, 0, 0 }, t[6] = { 4, 0, 0, 8, 8, 0 };
    for (int k = 0; k < 6; k++) {
        const uint32_t *v = kicked(&kicks, 0, 1 + 3 * k, &size);
        check_st(v, s[k], t[k], 0.25f);
        CHECK_EQ(v[4], red[k]);
        CHECK_EQ(v[7], 128u);
        check_xyzf(v + 8, x[k], y[k], k < 2 ? 0x8000 : 0);
    }
    free(vu);
    free(kicks.data);
}

/*
 * Mode 3: a beam from (0, 0, 4) (width 2) to (0, 2, 4), seen from the
 * origin: its sides one to either side in x.
 */
static void test_beam(void)
{
    struct kick_log kicks;
    struct vu1 *vu = ci_camera(&kicks);
    const float p0[4] = { 0, 0, 4, 2 }, p1[4] = { 1, 1, 1, 1 }, p2[4] = { 0, 2, 4, 0 };
    ci_packet(vu, 3, 1, 4, p0, p1, p2);
    CHECK_EQ(vu->tpc, 0x0CCu);
    CHECK_EQ(kicks.count, 1);
    uint32_t size;
    check_xyzf(kicked(&kicks, 0, 3, &size), 2073, 2048, 0x8000);
    check_xyzf(kicked(&kicks, 0, 6, &size), 2023, 2048, 0x8000);
    check_xyzf(kicked(&kicks, 0, 9, &size), 2073, 2098, 0);
    check_xyzf(kicked(&kicks, 0, 12, &size), 2023, 2098, 0);
    free(vu);
    free(kicks.data);
}

/*
 * Mode 7: ST from the particle's own (10, 20) to that plus the texture
 * size, colour clamped to 0..255 (alpha not).
 */
static void test_uv_sprite(void)
{
    struct kick_log kicks;
    struct vu1 *vu = ci_camera(&kicks);
    const float p0[4] = { 0, 0, 4, unit_size() }, p1[4] = { 2, -1, 0.5f, 3 }, p2[4] = { 2, 2, 10, 20 };
    ci_packet(vu, 7, 1, 4, p0, p1, p2);
    CHECK_EQ(vu->tpc, 0x313u);
    CHECK_EQ(kicks.count, 1);
    uint32_t size;
    const uint32_t *rgba = kicked(&kicks, 0, 2, &size);
    CHECK_EQ(rgba[0], 255u);
    CHECK_EQ(rgba[1], 0u);
    CHECK_EQ(rgba[2], 127u);
    CHECK_EQ(rgba[3], 384u);
    check_st(kicked(&kicks, 0, 1, &size), 2.5f, 5, 0.25f);
    check_st(kicked(&kicks, 0, 4, &size), 18.5f, 5, 0.25f);
    check_st(kicked(&kicks, 0, 7, &size), 2.5f, 13, 0.25f);
    check_st(kicked(&kicks, 0, 10, &size), 18.5f, 13, 0.25f);
    free(vu);
    free(kicks.data);
}

/*
 * A sprite at (30, 0, 4), size 4, across the clip test's x = 32: its
 * triangles (26, 4) (34, 4) (26, -4) and (34, 4) (26, -4) (34, -4) go
 * through the clipper (two kicks each: the tag alone, then the polygon),
 * the quad itself is not sent and the buffers stay.
 */
static void test_clipped(void)
{
    struct kick_log kicks;
    struct vu1 *vu = ci_camera(&kicks);
    const float p0[4] = { 30, 0, 4, unit_size() }, p1[4] = { 1, 0.5f, 0, 1 }, p2[4] = { 4, 4, 0, 0 };
    ci_packet(vu, 1, 1, 4, p0, p1, p2);
    CHECK_EQ(kicks.count, 4);
    uint32_t size;
    const uint32_t *poly = kicked(&kicks, 1, 0, &size);
    CHECK_EQ(poly[0], 0x8004u); /* (26, 4), (32, 4), (32, 2), (26, -4) */
    CHECK_EQ(size, 208u);
    static const uint32_t x[4] = { 2698, 2848, 2848, 2698 }, y[4] = { 2148, 2148, 2098, 1948 };
    static const float s[4] = { 0, 12, 12, 0 }, t[4] = { 0, 0, 2, 8 };
    for (int k = 0; k < 4; k++) {
        const uint32_t *v = kicked(&kicks, 1, 1 + 3 * k, &size);
        check_st(v, s[k], t[k], 0.25f);
        CHECK_EQ(vu1_float(v[3]), 1.0f); /* ST w: the clipper's, 1 */
        CHECK_EQ(v[4], 255u);
        check_xyzf(v + 8, x[k], y[k], 0);
    }
    CHECK_EQ(kicked(&kicks, 3, 0, &size)[0], 0x8003u); /* (32, 2), (26, -4), (32, -4) */
    CHECK_EQ(vu->vi[3], 0x15Du);
    CHECK_EQ(vu->vi[2], 0x170u);
    CHECK_EQ(vu1_ilw(vu, 0x160, VW), 0x8000u); /* VI06 in the first vertex's XYZF2 w, left there */
    free(vu);
    free(kicks.data);
}

/* A mode the program lacks: it stops with nothing drawn; MSCNT then draws the packet as mode 1. */
static void test_no_mode(void)
{
    struct kick_log kicks;
    struct vu1 *vu = ci_camera(&kicks);
    const float p0[4] = { 0, 0, 4, unit_size() }, p1[4] = { 1, 1, 1, 1 }, p2[4] = { 2, 2, 0, 0 };
    ci_packet(vu, 6, 1, 4, p0, p1, p2);
    CHECK_EQ(vu->tpc, 0x03Au);
    CHECK_EQ(kicks.count, 0);
    vu1_mc_particle_continue(vu);
    CHECK_EQ(vu->tpc, 0x05Cu);
    CHECK_EQ(kicks.count, 1);
    uint32_t size;
    check_xyzf(kicked(&kicks, 0, 3, &size), 1998, 2098, 0x8000);
    free(vu);
    free(kicks.data);
}

int main(int argc, char **argv)
{
    test_sprites();
    test_fan();
    test_beam();
    test_uv_sprite();
    test_clipped();
    test_no_mode();
    if (argc > 1)
        test_against_microcode(argv[1]);
    return check_finish("test_vu1_mc_particle");
}
