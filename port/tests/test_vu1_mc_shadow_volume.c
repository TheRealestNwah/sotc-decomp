/*
 * MC_SOLID_SHADOW_VOLUME's and MC_SKIN_SHADOW_VOLUME's C translation
 * (vu1_mc_shadow_volume.c).
 *
 * In CI: synthetic strips whose expected output is worked out here.
 * Locally, with the owner's MANAGER.XFF as argv[1]: every entry point and
 * the resume point run on generated scenes next to the reference
 * interpreter running the original microcode, compared bit for bit
 * (vu1_compare.h).
 */
#include "check.h"
#include "vu1.h"
#include "vu1_compare.h"
#include "vu1_scene.h"
#include "vu1_mc_shadow_volume.h"
#include "vu1_mc_util.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { BONES = 0x200 }; /* bone matrices: index 0x80 + k at 0x200 + 4 k */

/* An integer bit pattern as a float field (MC_SKIN_SHADOW_VOLUME's bone count). */
static float bits_float(uint32_t u)
{
    return vu1_float(u);
}

/*
 * A batch at `top`: a strip of n vertices in front of, around and behind the
 * near plane, some off the screen. Skinned vertices have 2 to 4 bones; with
 * `many_bones` the first one has a count of 0, 65536 bones (one such vertex
 * per call: it runs most of a million instruction pairs).
 */
static void put_batch(struct vu1 *vu, uint32_t top, int n, float spread, int skin, int many_bones)
{
    put_tag(vu, top, (uint32_t)n, 0x5E, 2, 0x41, rng());
    uint32_t stride = skin ? 2 : 1;
    for (int i = 0; i < n; i++) {
        uint32_t v = top + 1 + stride * (uint32_t)i;
        float z = rngf(-3.0f, 12.0f);
        float s = spread * (fabsf(z) + 0.5f);
        put_vec(vu, v, rngf(-s, s), rngf(-s, s), z, rngf(-2, 2));
        if (skin) {
            float w0 = rngf(0, 1), w1 = rngf(0, 1 - w0), w2 = rngf(0, 1 - w0 - w1);
            uint32_t count = many_bones && i == 0 ? 0 : 1 + rng() % 3;
            put_vec(vu, v + 1, (float)(0x80 + rng() % 16) + w0, (float)(0x80 + rng() % 16) + w1,
                    (float)(0x80 + rng() % 16) + w2, bits_float(count));
        }
    }
}

/* The extrusion vector (0x3D8-0x3DA w), long enough to leave the screen or cross the near plane. */
static void put_extrusion(struct vu1 *vu, float x, float y, float z)
{
    vu1_vec v = { { 0, 0, 0, x } };
    vu1_st(vu, 0x3D8, v, MW);
    v.f[VW] = y;
    vu1_st(vu, 0x3D9, v, MW);
    v.f[VW] = z;
    vu1_st(vu, 0x3DA, v, MW);
}

/* ---- local: against the interpreter on the original microcode ---- */

static struct vu1_pair pair;

static const struct vu1_translation solid = { vu1_mc_solid_shadow_volume_call, vu1_mc_solid_shadow_volume_continue };
static const struct vu1_translation skin = { vu1_mc_skin_shadow_volume_call, vu1_mc_skin_shadow_volume_continue };

/* One MSCAL `entry` and then `batches - 1` MSCNTs, each with a new batch at TOP. */
static void run_batches(const struct vu1_translation *t, int is_skin, uint32_t entry, int batches, const char *name)
{
    char what[64];
    for (int b = 0; b < batches; b++) {
        int n = b % 7 == 6 ? 1 + (int)(rng() % 2) : 3 + (int)(rng() % 22);
        uint32_t top = b & 1 ? 0x0C0 : 0x000;
        put_batch(pair.ref, top, n, b % 3 == 0 ? 0.5f : 2.5f, is_skin, b % 7 == 6);
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, top);
        snprintf(what, sizeof(what), "%s batch %d (n %d)", name, b, n);
        if (b == 0)
            vu1_pair_call(&pair, t, entry, what);
        else
            vu1_pair_continue(&pair, t, what);
    }
}

static void compare_set(const char *manager_xff, int set, const struct vu1_translation *t, int is_skin,
                        const char *name)
{
    /* VF05-VF07 and VF10-VF21, VI03 and VI04 live across calls. */
    if (!vu1_pair_init(&pair, manager_xff, set, 0xE0u | 0xFFFu << 10)) {
        printf("test_vu1_mc_shadow_volume: %s not found, skipping the comparison with the microcode\n", manager_xff);
        return;
    }
    pair.live_vi = 1u << 3 | 1u << 4;
    pair.scramble = 1;
    for (int k = 0; k < 16; k++) {
        float a = rngf(-1.5f, 1.5f);
        put_local_matrix(pair.ref, BONES + 4 * (uint32_t)k, a, rngf(-1, 1), rngf(-1, 1), rngf(-1, 1));
    }
    for (int scene = 0; scene < 8; scene++) {
        setup_constants(pair.ref, scene ? 0.05f * (float)scene : 0.0f);
        put_local_matrix(pair.ref, 0x3CC, rngf(-0.5f, 0.5f), rngf(-0.5f, 0.5f), rngf(-0.5f, 0.5f), rngf(-1, 1));
        for (uint32_t r = 0; r < 4; r++) { /* a w column, which the projection ignores */
            vu1_vec w = { { 0, 0, 0, r == 3 ? rngf(0.5f, 2) : rngf(-0.2f, 0.2f) } };
            vu1_st(pair.ref, 0x3CC + r, w, MW);
        }
        if (scene & 1)
            put_extrusion(pair.ref, rngf(-3, 3), rngf(-3, 3), rngf(-8, 8));
        else
            put_extrusion(pair.ref, rngf(-20, 20), rngf(-20, 20), rngf(-15, 25));
        static const uint32_t entries[4] = { 0x000, 0x001, 0x002, 0x010 };
        run_batches(t, is_skin, entries[scene & 3], 14, name);
    }
    printf("test_vu1_mc_shadow_volume: %s: %d calls against the microcode, %d differed; %llu old-VI branches\n", name,
           pair.steps, pair.mismatches, (unsigned long long)pair.ref->vi_branch_old);
    vu1_pair_free(&pair);
}

/* ---- CI: synthetic strips with hand-computed results ---- */

/*
 * A camera with exact arithmetic: screen = (100 x / z + 2048, 100 y / z +
 * 2048, 1000 / z, 1); identity local matrix; extrusion (1, 0.5, 3).
 */
static void simple_scene(struct vu1 *vu, float ex, float ey, float ez)
{
    put_vec(vu, 0x3C0, 100, 0, 0, 0);
    put_vec(vu, 0x3C1, 0, 100, 0, 0);
    put_vec(vu, 0x3C2, 2048, 2048, 0, 1);
    put_vec(vu, 0x3C3, 0, 0, 1000, 0);
    put_local_matrix(vu, 0x3CC, 0, 0, 0, 0);
    put_extrusion(vu, ex, ey, ez);
}

static void put_strip(struct vu1 *vu, const float (*v)[3], int n)
{
    put_tag(vu, 0x000, (uint32_t)n, 0x5E, 2, 0x41, 0x1234);
    for (int i = 0; i < n; i++)
        put_vec(vu, 0x001 + (uint32_t)i, v[i][0], v[i][1], v[i][2], 7);
    vu->top = 0x000;
}

static void check_vertex(const uint32_t *q, uint32_t rgb, float x, float y, float z)
{
    CHECK_EQ(q[0], rgb);
    CHECK_EQ(q[1], rgb);
    CHECK_EQ(q[2], rgb);
    CHECK_EQ(q[3], 128u);
    CHECK_EQ(q[4], (uint32_t)(int32_t)(x * 16));
    CHECK_EQ(q[5], (uint32_t)(int32_t)(y * 16));
    CHECK_EQ(q[6], (uint32_t)(int32_t)(z * 16));
    CHECK_EQ(q[7], 16u);
}

/*
 * One triangle: near points at z 1, far points at z 4. Screen: near (1948,
 * 1948), (2148, 1948), (1948, 2148); far (2048, 2035.5), (2098, 2035.5),
 * (2048, 2085.5). Normal (0, 0, -4) . extrusion < 0: drawn on an odd
 * triangle. Of the five screen triangles only the third and fourth pick the
 * bright colour.
 */
static void test_triangle(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_scene(vu, 1, 0.5f, 3);
    static const float v[3][3] = { { -1, -1, 1 }, { 1, -1, 1 }, { -1, 1, 1 } };
    put_strip(vu, v, 3);
    vu1_mc_solid_shadow_volume_call(vu, 0);
    CHECK_EQ(vu->tpc, 0x03Bu);
    CHECK_EQ(kicks.count, 1);
    CHECK_EQ(vu1_ld(vu, 0x000).u[VX], 0x8000u); /* the count is overwritten */
    uint32_t size;
    const uint32_t *tag = kicked(&kicks, 0, 0, &size);
    CHECK_EQ(size, 21u * 16);
    CHECK_EQ(tag[0], 0x800Au);
    CHECK_EQ(tag[3], 0x1234u);
    static const struct {
        uint32_t rgb;
        float x, y, z;
    } want[10] = {
        { 255, 1948, 1948, 1000 }, { 255, 2148, 1948, 1000 },  { 1, 2048, 2035.5f, 250 },
        { 1, 2098, 2035.5f, 250 }, { 1, 2048, 2085.5f, 250 },  { 255, 2148, 1948, 1000 },
        { 255, 1948, 2148, 1000 }, { 255, 1948, 1948, 1000 }, { 1, 2048, 2085.5f, 250 },
        { 1, 2048, 2035.5f, 250 },
    };
    for (int i = 0; i < 10; i++)
        check_vertex(kicked(&kicks, 0, 1 + 2 * i, &size), want[i].rgb, want[i].x, want[i].y, want[i].z);
    CHECK_EQ(vu->vi[3], 0x380u); /* the buffers swapped */
    CHECK_EQ(vu->vi[4], 0x360u);
    free(vu);
    free(kicks.data);
}

/*
 * The same strip with a fourth vertex: the next (even) triangle faces the
 * other way, so it is drawn too, from the other buffer and with the
 * colours swapped. Then a vertex wholly behind the near plane hides the
 * triangles it belongs to.
 */
static void test_strip(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_scene(vu, 1, 0.5f, 3);
    static const float v[6][3] = {
        { -1, -1, 1 }, { 1, -1, 1 }, { -1, 1, 1 }, { 1, 1, 1 }, { 0, 0, -9 }, { 1, 0, 1 },
    };
    put_strip(vu, v, 4);
    vu1_mc_solid_shadow_volume_call(vu, 0);
    CHECK_EQ(kicks.count, 2);
    uint32_t size;
    /* near (1, -1), (-1, 1), (1, 1): n = (0, 0, 4), drawn on an even triangle */
    CHECK_EQ(kicked(&kicks, 1, 1, &size)[0], 255u); /* the first two pairs are always bright */
    CHECK_EQ(kicked(&kicks, 1, 5, &size)[0], 1u);   /* the first screen triangle is negative: dim when even */
    CHECK_EQ(vu->vi[3], 0x360u);
    put_strip(vu, v, 6);
    vu1_mc_solid_shadow_volume_continue(vu);
    CHECK_EQ(vu->tpc, 0x03Bu);
    CHECK_EQ(kicks.count, 4); /* the triangles ending at vertices 4 and 5 are hidden */
    free(vu);
    free(kicks.data);
}

/* A near point behind the near plane is moved along the segment to z 0.1. */
static void test_near_clip(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_scene(vu, 0, 0, 3);
    static const float v[3][3] = { { -1, -1, 1 }, { 1, -1, 1 }, { -0.25f, 0.25f, -1 } };
    put_strip(vu, v, 3);
    vu1_mc_solid_shadow_volume_call(vu, 0);
    CHECK(fabsf(vu->vf[12].f[VZ] - 0.1f) < 1e-6f);
    CHECK_EQ(vu->vf[15].f[VZ], 2.0f); /* the far point stays */
    CHECK_EQ(kicks.count, 1);
    free(vu);
    free(kicks.data);
}

/* Two bones with weights 0.25 and 0.75: one moves x by 4, the other leaves it. */
static void test_skin(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_scene(vu, 1, 0.5f, 3);
    put_local_matrix(vu, BONES, 0, 4, 0, 0);
    put_local_matrix(vu, BONES + 4, 0, 0, 0, 0);
    put_tag(vu, 0x000, 1, 0x5E, 2, 0x41, 0);
    put_vec(vu, 0x001, 1, 2, 3, 1);
    put_vec(vu, 0x002, 128.25f, 129.75f, 0, bits_float(1));
    vu->top = 0x000;
    vu1_mc_skin_shadow_volume_call(vu, 0);
    CHECK_EQ(vu->tpc, 0x03Cu);
    CHECK_EQ(vu->vf[12].f[VX], 2.0f); /* 0.25 (1 + 4) + 0.75 * 1 */
    CHECK_EQ(vu->vf[12].f[VY], 2.0f);
    CHECK_EQ(vu->vf[12].f[VZ], 3.0f);
    CHECK_EQ(vu->vf[15].f[VX], 3.0f);
    CHECK_EQ(kicks.count, 0);
    free(vu);
    free(kicks.data);
}

int main(int argc, char **argv)
{
    test_triangle();
    test_strip();
    test_near_clip();
    test_skin();
    if (argc > 1) {
        compare_set(argv[1], 8, &solid, 0, "MC_SOLID_SHADOW_VOLUME");
        compare_set(argv[1], 9, &skin, 1, "MC_SKIN_SHADOW_VOLUME");
    }
    return check_finish("test_vu1_mc_shadow_volume");
}
