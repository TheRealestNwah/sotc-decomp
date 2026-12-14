/*
 * MC_SOLID_DISSOLVE's C translation (vu1_mc_solid_dissolve.c).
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
#include "vu1_mc_solid_dissolve.h"
#include "vu1_mc_util.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum layout { PRELIT = 3, LIT = 4 };

/*
 * A batch at `top`: a strip of n vertices around the view volume, so some
 * triangles are inside, some cross a plane and some are wholly outside.
 * With `big_st`, texture coordinates up to about 2^19, where the clipper's
 * 1/3 shows.
 */
static void put_batch(struct vu1 *vu, uint32_t top, uint32_t out, int n, enum layout l, float spread, int big_st)
{
    put_tag(vu, top, (uint32_t)n, 0x5C, 3, 0x412, out);
    for (int i = 0; i <= n; i++) { /* one more: the loops prefetch the vertex after the last */
        uint32_t v = top + 1 + (uint32_t)((int)l * i);
        float z = rngf(1.0f, 12.0f);
        put_vec(vu, v, rngf(-spread, spread) * z, rngf(-spread, spread) * z, z, rngf(-2, 2));
        int k = 1;
        if (l == LIT) {
            float nx = rngf(-1, 1), ny = rngf(-1, 1), nz = rngf(-1, 1);
            float len = sqrtf(nx * nx + ny * ny + nz * nz) + 1e-3f;
            put_vec(vu, v + 1, nx / len, ny / len, nz / len, 0);
            k = 2;
        }
        uint32_t range = big_st ? 0x7FFFFFFFu : 65536u;
        put_ints(vu, v + (uint32_t)k, rng() % range - range / 2, rng() % range - range / 2, rng() % 8192,
                 rng() % 8192);
        put_ints(vu, v + (uint32_t)k + 1, rng() % 256, rng() % 256, rng() % 256, rng() % 256);
    }
}

/* ---- local: against the interpreter on the original microcode ---- */

static struct vu1_pair pair;

static const struct vu1_translation dissolve = { vu1_mc_solid_dissolve_call, vu1_mc_solid_dissolve_continue };

static void new_batch(int buf, int n, enum layout l, float spread, int big_st)
{
    uint32_t top = buf ? 0x0C0 : 0x000, out = buf ? 0x1C0 : 0x260;
    put_batch(pair.ref, top, out, n, l, spread, big_st);
    vu1_pair_sync_memory(&pair);
    vu1_pair_set_top(&pair, top);
}

static void run_mode(uint32_t entry, enum layout l, int calls_per_batch, int batches, const char *name)
{
    char what[64];
    snprintf(what, sizeof(what), "%s entry", name);
    vu1_pair_call(&pair, &dissolve, entry, what);
    for (int b = 0; b < batches; b++) {
        int n = 3 + (int)(rng() % 22);
        float spread = b % 3 == 0 ? 0.5f : 1.4f;
        new_batch(b & 1, n, l, spread, b % 4 == 3);
        for (int k = 0; k < calls_per_batch; k++) {
            snprintf(what, sizeof(what), "%s batch %d (n %d) call %d", name, b, n, k);
            vu1_pair_continue(&pair, &dissolve, what);
        }
    }
}

static void test_against_microcode(const char *manager_xff)
{
    /* VF01-VF17 live across calls; every other register is written before it is read. */
    if (!vu1_pair_init(&pair, manager_xff, 3, 0x3FFFEu)) {
        printf("test_vu1_mc_solid_dissolve: %s not found, skipping the comparison with the microcode\n", manager_xff);
        return;
    }
    pair.scramble = 1;
    for (int scene = 0; scene < 6; scene++) {
        setup_constants(pair.ref, scene ? 0.05f * (float)scene : 0.0f);
        /* the fade (0x3E4 w), above 1 in some scenes so the lit mode's clamp before it shows */
        put_vec(pair.ref, 0x3E4, 0, 0.75f, 3.0f, scene & 1 ? 1.75f : 0.4f + 0.1f * (float)scene);
        if (scene == 3)
            put_ints(pair.ref, 0x3F3, 0, 0, 1, 0); /* MC_SOLID's "no culling" flag: ignored here */
        put_local_matrix(pair.ref, 0x300, rngf(-0.3f, 0.3f), rngf(-0.5f, 0.5f), rngf(-0.5f, 0.5f), rngf(-1, 1));
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, &dissolve, 0x02, "load constants");
        vu1_pair_call(&pair, &dissolve, 0x04, "copy tag");
        vu1_pair_call(&pair, &dissolve, 0x06, "matrices");
        vu1_pair_call(&pair, &dissolve, 0x08, "constants y z");
        vu1_pair_set_top(&pair, 0x3F4);
        vu1_pair_call(&pair, &dissolve, 0x00, "kick TOP");

        run_mode(0x10, PRELIT, 1, 12, "prelit");
        run_mode(0x12, PRELIT, 3, 8, "prelit two textures");
        run_mode(0x14, LIT, 1, 12, "lit");
        run_mode(0x20, LIT, 3, 6, "lit + local reflection");
        run_mode(0x22, LIT, 3, 6, "lit + facing reflection");
        run_mode(0x26, LIT, 3, 6, "lit + sphere reflection");
        run_mode(0x28, LIT, 3, 6, "lit + view reflection");

        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, &dissolve, 0x06, "matrices again");
        vu1_pair_continue(&pair, &dissolve, "camera matrices");
        run_mode(0x14, LIT, 1, 4, "lit, camera matrices");
    }
    /* Every address of the entry table, odd ones (which fall through) included. */
    for (uint32_t addr = 0; addr < 0x2A; addr++) {
        char what[32];
        snprintf(what, sizeof(what), "entry %02X", addr);
        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, &dissolve, addr, what);
    }
    printf("test_vu1_mc_solid_dissolve: %d steps against the microcode, %d differed; %llu old-VI branches\n",
           pair.steps, pair.mismatches, (unsigned long long)pair.ref->vi_branch_old);
    vu1_pair_free(&pair);
}

/* ---- CI: synthetic batches with hand-computed results ---- */

/*
 * A camera with exact arithmetic: screen = (100 x + 2048 z, 100 y + 2048 z,
 * 1000 z, z), so 1/w = 1/z; clip space (0.1 x, 0.1 y, 0.5 z, z). Fog = 100
 * + 20 / z. Fade 0.5. An identity local matrix, then draw mode `mode`.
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
    put_vec(vu, 0x3D8, 0, 0, 0, 0); /* lights: none, ambient (1, 1, 1) */
    put_vec(vu, 0x3D9, 0, 0, 0, 0);
    put_vec(vu, 0x3DA, 0, 0, 0, 0);
    put_vec(vu, 0x3DB, 0, 0, 0, 1);
    put_vec(vu, 0x3DC, 0, 0, 0, 0);
    put_vec(vu, 0x3DD, 0, 0, 0, 0);
    put_vec(vu, 0x3DE, 0, 0, 0, 0);
    put_vec(vu, 0x3DF, 2, 2, 2, 2);
    put_vec(vu, 0x3E4, 0, 0.5f, 0, 0.5f);
    put_tag(vu, 0x3F0, 0, 0x5D, 3, 0x412, 0);
    put_ints(vu, 0x3F3, 0, 0, 0, 0);
    put_tag(vu, 0x3F4, 1, 0, 1, 0xE, 0);
    put_ints(vu, 0x3F5, 0x11, 0x22, 0x06, 0);
    put_local_matrix(vu, 0x100, 0, 0, 0, 0);
    vu->top = 0x100;
    vu1_mc_solid_dissolve_call(vu, 0x02);
    vu1_mc_solid_dissolve_call(vu, 0x06);
    vu1_mc_solid_dissolve_call(vu, mode);
}

static void put_prelit_vertex(struct vu1 *vu, uint32_t qw, float x, float y, float z)
{
    put_vec(vu, qw, x, y, z, 0);
    put_ints(vu, qw + 1, 0x2000, 0x1000, 0, 0); /* ST (2, 1) in 4.12 */
    put_ints(vu, qw + 2, 10, 20, 30, 40);
}

/* Three prelit vertices inside the view: alpha halved by the fade, and the vertex after the last converted too. */
static void test_prelit_strip(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_camera(vu, 0x10);
    CHECK_EQ(vu->tpc, 0x0A9u);
    CHECK_EQ(kicks.count, 1); /* the GS register packet */

    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    put_prelit_vertex(vu, 0x001, 4, -2, 2);
    put_prelit_vertex(vu, 0x004, 0, 2, 2);
    put_prelit_vertex(vu, 0x007, -2, 0, 4);
    put_prelit_vertex(vu, 0x00A, 0, 0, 1); /* not drawn */
    vu->top = 0x000;
    vu1_mc_solid_dissolve_continue(vu);
    CHECK_EQ(vu->tpc, 0x0A9u);
    CHECK_EQ(kicks.count, 2);

    uint32_t size;
    const uint32_t *st = kicked(&kicks, 1, 1, &size), *rgba = st + 4, *xyzf = st + 8;
    CHECK_EQ(size, 160u);
    CHECK_EQ(vu1_float(st[0]), 1.0f); /* Q = 1/2 */
    CHECK_EQ(vu1_float(st[2]), 0.5f);
    CHECK_EQ(rgba[0], 10u);
    CHECK_EQ(rgba[3], 20u); /* 40 * 0.5 */
    CHECK_EQ(xyzf[0], 2248u * 16);
    CHECK_EQ(xyzf[3], 110u * 16);
    /* the batch holds the converted ST and faded colour, past the end too */
    CHECK_EQ(vu1_ld(vu, 0x003).f[VW], 20.0f);
    CHECK_EQ(vu1_ld(vu, 0x00B).f[VX], 2.0f);
    CHECK_EQ(vu1_ld(vu, 0x00C).f[VW], 20.0f);
    free(vu);
    free(kicks.data);
}

/*
 * A lit vertex: ambient 2 doubles the colour, colour and alpha are clamped
 * to 255, and only then is alpha halved by the fade (300 -> 255 -> 127.5).
 */
static void test_lit_fade_after_clamp(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_camera(vu, 0x14);
    CHECK_EQ(vu->tpc, 0x0CBu);
    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    for (int i = 0; i < 4; i++) {
        uint32_t v = 0x001 + 4 * (uint32_t)i;
        put_vec(vu, v, (float)i, (float)(i & 1), 2, 0);
        put_vec(vu, v + 1, 0, 0, 1, 0);
        put_ints(vu, v + 2, 0x1000, 0x1000, 0, 0);
        put_ints(vu, v + 3, 50, 100, 200, 300);
    }
    vu->top = 0x000;
    vu1_mc_solid_dissolve_continue(vu);
    CHECK_EQ(kicks.count, 2);
    uint32_t size;
    const uint32_t *rgba = kicked(&kicks, 1, 2, &size);
    CHECK_EQ(rgba[0], 100u);
    CHECK_EQ(rgba[1], 200u);
    CHECK_EQ(rgba[2], 255u);
    CHECK_EQ(rgba[3], 127u);
    CHECK_EQ(vu1_ld(vu, 0x004).f[VW], 127.5f);
    CHECK_EQ(vu1_ld(vu, 0x00F).f[VX], 1.0f); /* the ST past the end, converted */
    free(vu);
    free(kicks.data);
}

/*
 * A triangle with its second vertex past the +x plane, wound so that
 * MC_SOLID would cull it: this set never culls, so it is clipped to a
 * quadrilateral and sent either way.
 */
static void test_prelit_clip(int facing)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_camera(vu, 0x10);
    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    put_prelit_vertex(vu, 0x001, 0, 0, 2);
    put_prelit_vertex(vu, facing ? 0x004 : 0x007, 40, 0, 2);
    put_prelit_vertex(vu, facing ? 0x007 : 0x004, 0, 10, 2);
    vu->top = 0x000;
    vu1_mc_solid_dissolve_continue(vu);

    uint32_t size;
    const uint32_t *xyzf = kicked(&kicks, kicks.count - 1, 9, &size);
    CHECK_EQ(xyzf[3] & 0x8000u, 0x8000u); /* ADC */
    CHECK_EQ(kicks.count, 4);
    CHECK_EQ(kicked(&kicks, 1, 0, &size)[0], 0x8000u);
    const uint32_t *poly = kicked(&kicks, 2, 0, &size);
    CHECK_EQ(poly[0], 0x8004u);
    for (int k = 0; k < 4; k++) {
        const uint32_t *v = kicked(&kicks, 2, 3 + 3 * k, &size);
        CHECK_EQ(v[3], 110u * 16);
        CHECK_EQ(kicked(&kicks, 2, 2 + 3 * k, &size)[3], 20u); /* faded alpha */
    }
    free(vu);
    free(kicks.data);
}

int main(int argc, char **argv)
{
    test_prelit_strip();
    test_lit_fade_after_clamp();
    test_prelit_clip(1);
    test_prelit_clip(0);
    if (argc > 1)
        test_against_microcode(argv[1]);
    return check_finish("test_vu1_mc_solid_dissolve");
}
