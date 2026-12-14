/*
 * MC_SOLID_POINTLIGHT's C translation (vu1_mc_solid_pointlight.c).
 *
 * In CI: synthetic batches whose expected output is worked out here.
 * Locally, with the owner's MANAGER.XFF as argv[1]: every entry point and
 * resume point run on generated scenes next to the reference interpreter
 * running the original microcode, compared bit for bit (vu1_compare.h).
 */
#include "check.h"
#include "vu1.h"
#include "vu1_compare.h"
#include "vu1_scene.h"
#include "vu1_mc_solid_pointlight.h"
#include "vu1_mc_util.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/*
 * A batch at `top`: a strip of n vertices (position, normal, ST, colour)
 * around the view volume, so some triangles are inside, some cross a plane
 * and some are wholly outside. With `big_st`, texture coordinates up to
 * about 2^19, where the clipper's 1/3 shows.
 */
static void put_batch(struct vu1 *vu, uint32_t top, uint32_t out, int n, float spread, int big_st)
{
    put_tag(vu, top, (uint32_t)n, 0x5C, 3, 0x412, out);
    for (int i = 0; i <= n; i++) { /* one more: the loop transforms the vertex after the last */
        uint32_t v = top + 1 + (uint32_t)(4 * i);
        float z = rngf(1.0f, 12.0f);
        put_vec(vu, v, rngf(-spread, spread) * z, rngf(-spread, spread) * z, z, rngf(-2, 2));
        float nx = rngf(-1, 1), ny = rngf(-1, 1), nz = rngf(-1, 1);
        float len = sqrtf(nx * nx + ny * ny + nz * nz) + 1e-3f;
        put_vec(vu, v + 1, nx / len, ny / len, nz / len, rngf(-1, 1));
        uint32_t range = big_st ? 0x7FFFFFFFu : 65536u;
        put_ints(vu, v + 2, rng() % range - range / 2, rng() % range - range / 2, rng(), rng());
        put_ints(vu, v + 3, rng() % 256, rng() % 256, rng() % 256, rng() % 300);
    }
}

/* ---- local: against the interpreter on the original microcode ---- */

static struct vu1_pair pair;

static const struct vu1_translation pointlight = { vu1_mc_solid_pointlight_call, vu1_mc_solid_pointlight_continue };

static void run_mode(uint32_t entry, int calls_per_batch, int batches, const char *name)
{
    char what[64];
    /* a new light colour, which the batches load (the matrix entry loaded the last one into VF09) */
    put_vec(pair.ref, 0x3DC, rngf(0, 1), rngf(0, 1), rngf(0, 1), rngf(0, 1));
    vu1_pair_sync_memory(&pair);
    snprintf(what, sizeof(what), "%s entry", name);
    vu1_pair_call(&pair, &pointlight, entry, what);
    for (int b = 0; b < batches; b++) {
        int n = 3 + (int)(rng() % 22);
        uint32_t top = b & 1 ? 0x0C0 : 0x000, out = b & 1 ? 0x1C0 : 0x260;
        put_batch(pair.ref, top, out, n, b % 3 == 0 ? 0.5f : 1.4f, b % 4 == 3);
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, top);
        for (int k = 0; k < calls_per_batch; k++) {
            snprintf(what, sizeof(what), "%s batch %d (n %d) call %d", name, b, n, k);
            vu1_pair_continue(&pair, &pointlight, what);
        }
    }
}

static void test_against_microcode(const char *manager_xff)
{
    /* VF01-VF17 and VF25 (its w is every vertex's ST w) live across calls. */
    if (!vu1_pair_init(&pair, manager_xff, 4, 0x3FFFEu | 1u << 25)) {
        printf("test_vu1_mc_solid_pointlight: %s not found, skipping the comparison with the microcode\n",
               manager_xff);
        return;
    }
    pair.scramble = 1;
    pair.ref->vf[25].f[VW] = 0.25f;
    pair.c->vf[25].f[VW] = 0.25f;
    for (int scene = 0; scene < 6; scene++) {
        setup_constants(pair.ref, scene ? 0.05f * (float)scene : 0.0f);
        /* the light: position, range (short in some scenes, so its falloff ends inside the view), colour */
        put_vec(pair.ref, 0x3D8, rngf(-3, 3), rngf(-3, 3), rngf(2, 8), scene & 1 ? 4.0f : 30.0f);
        put_vec(pair.ref, 0x3DC, rngf(0, 1), rngf(0, 1), rngf(0, 1), rngf(0, 1));
        put_local_matrix(pair.ref, 0x300, rngf(-0.3f, 0.3f), rngf(-0.5f, 0.5f), rngf(-0.5f, 0.5f), rngf(-1, 1));
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, &pointlight, 0x02, "load constants");
        vu1_pair_call(&pair, &pointlight, 0x04, "copy tag");
        vu1_pair_call(&pair, &pointlight, 0x06, "matrices");
        vu1_pair_call(&pair, &pointlight, 0x08, "constants y z");
        vu1_pair_set_top(&pair, 0x3F4);
        vu1_pair_call(&pair, &pointlight, 0x00, "kick TOP");

        run_mode(0x10, 1, 12, "point light");
        run_mode(0x16, 3, 10, "point light, two textures");

        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, &pointlight, 0x06, "matrices again");
        vu1_pair_continue(&pair, &pointlight, "camera matrices");
        run_mode(0x10, 1, 4, "point light, camera matrices");
    }
    /* Every address of the entry table, odd ones (which fall through) included. */
    for (uint32_t addr = 0; addr < 0x20; addr++) {
        char what[32];
        snprintf(what, sizeof(what), "entry %02X", addr);
        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, &pointlight, addr, what);
    }
    printf("test_vu1_mc_solid_pointlight: %d steps against the microcode, %d differed; %llu old-VI branches\n",
           pair.steps, pair.mismatches, (unsigned long long)pair.ref->vi_branch_old);
    vu1_pair_free(&pair);
}

/* ---- CI: synthetic batches with hand-computed results ---- */

/*
 * A camera with exact arithmetic: screen = (100 x + 2048 z, 100 y + 2048 z,
 * 1000 z, z), so 1/w = 1/z; clip space (0.1 x, 0.1 y, 0.5 z, z). Fog = 100
 * + 20 / z. The light at the origin with range 4 and colour (1, 0.5, 0).
 */
static void simple_camera(struct vu1 *vu, uint32_t mode)
{
    put_vec(vu, 0x3C0, 100, 0, 0, 0);
    put_vec(vu, 0x3C1, 0, 100, 0, 0);
    put_vec(vu, 0x3C2, 2048, 2048, 1000, 1);
    put_vec(vu, 0x3C3, 0, 0, 0, 0);
    for (uint32_t m = 0x3C4; m <= 0x3C8; m += 4) {
        put_vec(vu, m, 0.1f, 0, 0, 0);
        put_vec(vu, m + 1, 0, 0.1f, 0, 0);
        put_vec(vu, m + 2, 0, 0, 0.5f, 1);
        put_vec(vu, m + 3, 0, 0, 0, 0);
    }
    put_vec(vu, 0x3D0, 20, 0.5f, 0, 100);
    put_vec(vu, 0x3D8, 0, 0, 0, 4);
    put_vec(vu, 0x3DC, 1, 0.5f, 0, 0);
    put_tag(vu, 0x3F0, 0, 0x5D, 3, 0x412, 0);
    put_tag(vu, 0x3F1, 0, 0x15D, 3, 0x412, 0);
    put_tag(vu, 0x3F4, 1, 0, 1, 0xE, 0);
    put_ints(vu, 0x3F5, 0x11, 0x22, 0x06, 0);
    put_tag(vu, 0x3F6, 1, 0, 1, 0xE, 0);
    put_ints(vu, 0x3F7, 0x33, 0x44, 0x07, 0);
    put_local_matrix(vu, 0x100, 0, 0, 0, 0);
    vu->top = 0x100;
    vu1_mc_solid_pointlight_call(vu, 0x02);
    vu1_mc_solid_pointlight_call(vu, 0x06);
    vu1_mc_solid_pointlight_call(vu, mode);
}

/* Three vertices 2 from the light, facing it: half its range, so half its colour is added. */
static void put_strip(struct vu1 *vu)
{
    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    for (int i = 0; i < 4; i++) {
        uint32_t v = 0x001 + 4 * (uint32_t)i;
        put_vec(vu, v, 0, 0, 2, 0);
        put_vec(vu, v + 1, 0, 0, -1, 0);
        put_ints(vu, v + 2, 0x2000, 0x1000, 0x5000, 0x6000); /* ST (2, 1); z and w are not read */
        put_ints(vu, v + 3, 10, 20, 30, 300);
    }
    vu->top = 0x000;
}

static void test_point_light(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    vu->vf[25].f[VW] = 0.75f; /* whatever the last set left there */
    simple_camera(vu, 0x10);
    CHECK_EQ(vu->tpc, 0x09Du);
    put_strip(vu);
    vu1_mc_solid_pointlight_continue(vu);
    CHECK_EQ(vu->tpc, 0x09Du);
    CHECK_EQ(kicks.count, 2);
    uint32_t size;
    const uint32_t *st = kicked(&kicks, 1, 1, &size), *rgba = st + 4, *xyzf = st + 8;
    CHECK_EQ(vu1_float(st[0]), 1.0f); /* Q = 1/2 */
    CHECK_EQ(vu1_float(st[1]), 0.5f);
    CHECK_EQ(vu1_float(st[2]), 0.5f);
    CHECK_EQ(vu1_float(st[3]), 0.75f); /* VF25 w */
    CHECK_EQ(rgba[0], 137u);           /* 10 + 255 * 0.5 */
    CHECK_EQ(rgba[1], 83u);            /* 20 + 127.5 * 0.5 */
    CHECK_EQ(rgba[2], 30u);
    CHECK_EQ(rgba[3], 255u); /* alpha clamped too */
    CHECK_EQ(xyzf[0], 2048u * 16);
    CHECK_EQ(xyzf[3], 110u * 16);
    /* the batch: ST as floats with z 1 and w 0, the lit colour */
    CHECK_EQ(vu1_ld(vu, 0x003).f[VX], 2.0f);
    CHECK_EQ(vu1_ld(vu, 0x003).f[VZ], 1.0f);
    CHECK_EQ(vu1_ld(vu, 0x003).f[VW], 0.0f);
    CHECK_EQ(vu1_ld(vu, 0x004).f[VX], 137.5f);
    /* the light's w now holds 1 / range */
    CHECK_EQ(vu->vf[13].f[VW], 0.25f);
    free(vu);
    free(kicks.data);
}

/* The second texture pass takes z and w of the converted ST: always (1, 0). */
static void test_second_texture(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_camera(vu, 0x16);
    CHECK_EQ(vu->tpc, 0x0A8u);
    put_strip(vu);
    vu1_mc_solid_pointlight_continue(vu);
    CHECK_EQ(vu->tpc, 0x0ACu);
    vu1_mc_solid_pointlight_continue(vu);
    CHECK_EQ(vu->tpc, 0x0B2u);
    vu1_mc_solid_pointlight_continue(vu);
    CHECK_EQ(vu->tpc, 0x0A8u);
    CHECK_EQ(kicks.count, 5); /* registers, strip, registers, strip, registers */
    uint32_t size;
    const uint32_t *st = kicked(&kicks, 3, 1, &size);
    CHECK_EQ(vu1_float(st[0]), 0.5f);
    CHECK_EQ(vu1_float(st[1]), 0.0f);
    CHECK_EQ(vu1_ld(vu, 0x003).f[VX], 1.0f);
    free(vu);
    free(kicks.data);
}

int main(int argc, char **argv)
{
    test_point_light();
    test_second_texture();
    if (argc > 1)
        test_against_microcode(argv[1]);
    return check_finish("test_vu1_mc_solid_pointlight");
}
