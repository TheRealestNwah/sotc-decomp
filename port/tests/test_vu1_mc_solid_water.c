/*
 * MC_SOLID_WATER's and MC_SOLID_WATER_REFRACT's C translation
 * (vu1_mc_solid_water.c).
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
#include "vu1_mc_solid_water.h"
#include "vu1_mc_util.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/*
 * A batch at `top`: a strip of n vertices (position, an unused qword,
 * colour) around the view volume. With `big`, colours far above 255, whose
 * red, green and blue only an integer path keeps exactly, and whose alpha
 * shows the fade's rounding.
 */
static void put_batch(struct vu1 *vu, uint32_t top, uint32_t out, int n, float spread, int big)
{
    put_tag(vu, top, (uint32_t)n, 0x5C, 3, 0x412, out);
    for (int i = 0; i < n; i++) {
        uint32_t v = top + 1 + (uint32_t)(3 * i);
        float z = rngf(1.0f, 12.0f);
        put_vec(vu, v, rngf(-spread, spread) * z, rngf(-spread, spread) * z, z, rngf(-2, 2));
        put_ints(vu, v + 1, rng(), rng(), rng(), rng());
        uint32_t range = big ? 0x7FFFFFFFu : 256u;
        put_ints(vu, v + 2, rng() % range, rng() % range, rng() % range, rng() % (big ? 1u << 26 : 256u));
    }
}

/* ---- local: against the interpreter on the original microcode ---- */

static struct vu1_pair pair;
static const struct vu1_translation *water;

static void run_mode(uint32_t entry, int calls_per_batch, int batches, const char *name)
{
    char what[64];
    snprintf(what, sizeof(what), "%s entry", name);
    vu1_pair_call(&pair, water, entry, what);
    for (int b = 0; b < batches; b++) {
        int n = 3 + (int)(rng() % 22);
        uint32_t top = b & 1 ? 0x0C0 : 0x000, out = b & 1 ? 0x1C0 : 0x260;
        put_batch(pair.ref, top, out, n, b % 3 == 0 ? 0.5f : 1.4f, b % 4 == 3);
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, top);
        for (int k = 0; k < calls_per_batch; k++) {
            snprintf(what, sizeof(what), "%s batch %d (n %d) call %d", name, b, n, k);
            vu1_pair_continue(&pair, water, what);
        }
    }
}

struct set {
    const char *name;
    int index;
    struct vu1_translation translation;
};

static void test_against_microcode(const char *manager_xff, const struct set *set)
{
    /* VF01-VF17 live across calls; every other register is written before it is read. */
    if (!vu1_pair_init(&pair, manager_xff, set->index, 0x3FFFEu)) {
        printf("test_vu1_mc_solid_water: %s not found, skipping the comparison with the microcode\n", manager_xff);
        return;
    }
    water = &set->translation;
    pair.scramble = 1;
    for (int scene = 0; scene < 6; scene++) {
        setup_constants(pair.ref, scene ? 0.05f * (float)scene : 0.0f);
        /* screen to texture coordinates, and the fade (0x3F3 w) */
        put_vec(pair.ref, 0x3D2, rngf(1500, 2500), rngf(1500, 2500), rngf(0.5f, 2.0f), rngf(-2.0f, -0.5f));
        put_ints(pair.ref, 0x3F3, 0, 1, 0, 64 + 32 * (uint32_t)scene);
        put_local_matrix(pair.ref, 0x300, rngf(-0.6f, 0.6f), rngf(-0.5f, 0.5f), rngf(-0.5f, 0.5f), rngf(-1, 1));
        put_vec(pair.ref, 0x301, rngf(-0.3f, 0.3f), 1, rngf(-0.3f, 0.3f), 0); /* tilt the up axis */
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, water, 0x02, "load constants");
        vu1_pair_call(&pair, water, 0x04, "copy tag");
        vu1_pair_call(&pair, water, 0x06, "matrices");
        vu1_pair_call(&pair, water, 0x08, "constants y z");
        vu1_pair_set_top(&pair, 0x3F4);
        vu1_pair_call(&pair, water, 0x00, "kick TOP");

        run_mode(0x10, 1, 12, "one call a batch");
        run_mode(0x12, 3, 8, "three calls a batch");
        run_mode(0xBA, 3, 4, "three calls a batch (no entry)");

        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, water, 0x06, "matrices again");
        vu1_pair_continue(&pair, water, "camera matrices");
        run_mode(0x10, 1, 4, "camera matrices");
    }
    /* Every address of the entry table, odd ones (which fall through) included. */
    for (uint32_t addr = 0; addr < 0x2A; addr++) {
        char what[32];
        snprintf(what, sizeof(what), "entry %02X", addr);
        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, water, addr, what);
    }
    printf("test_vu1_mc_solid_water: %s: %d steps against the microcode, %d differed; %llu old-VI branches\n",
           set->name, pair.steps, pair.mismatches, (unsigned long long)pair.ref->vi_branch_old);
    vu1_pair_free(&pair);
}

/* ---- CI: synthetic batches with hand-computed results ---- */

/*
 * A camera with exact arithmetic: screen = (100 x + 2048 z, 100 y + 2048 z,
 * 1000 z, z), so 1/w = 1/z; clip space (0.1 x, 0.1 y, 0.5 z, z). Fog = 100
 * + 20 / z. Texture coordinates (x - 2048) / 16 and (y - 2048) / -16.
 * Fade 0x3F3 w = 128. An identity local matrix.
 */
static void simple_camera(struct vu1 *vu, const struct vu1_translation *set)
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
    put_vec(vu, 0x3D2, 2048, 2048, 0.0625f, -0.0625f);
    put_tag(vu, 0x3F0, 0, 0x5D, 3, 0x412, 0);
    put_ints(vu, 0x3F3, 0, 0, 0, 128);
    put_local_matrix(vu, 0x100, 0, 0, 0, 0);
    vu->top = 0x100;
    set->call(vu, 0x02);
    set->call(vu, 0x06);
    set->call(vu, 0x10);
}

/*
 * Three vertices inside the view. The first and third have no y, so n . up
 * = 0 and alpha stays 100; the second, at (0, 2, 2), has n . up = 0.7071,
 * so alpha 100 * (0.2 + 0.8 * 0.2929).
 */
static void put_strip(struct vu1 *vu)
{
    static const float xyz[3][3] = { { 0, 0, 2 }, { 0, 2, 2 }, { 4, 0, 4 } };
    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    for (int i = 0; i < 3; i++) {
        uint32_t v = 0x001 + 3 * (uint32_t)i;
        put_vec(vu, v, xyz[i][0], xyz[i][1], xyz[i][2], 0);
        put_ints(vu, v + 2, 10, 20, 30, 100);
    }
    vu->top = 0x000;
}

static void test_water(void)
{
    static const struct vu1_translation set = { vu1_mc_solid_water_call, vu1_mc_solid_water_continue };
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_camera(vu, &set);
    CHECK_EQ(vu->tpc, 0x0A7u);
    CHECK_EQ(kicks.count, 0); /* no register packet */
    put_strip(vu);
    set.cont(vu);
    CHECK_EQ(vu->tpc, 0x0A7u);
    CHECK_EQ(kicks.count, 1);
    uint32_t size;
    const uint32_t *st = kicked(&kicks, 0, 1, &size), *rgba = st + 4, *xyzf = st + 8;
    CHECK_EQ(size, 160u);
    CHECK_EQ(vu1_float(st[0]), 0.0f); /* screen (2048, 2048) */
    CHECK_EQ(vu1_float(st[2]), 1.0f);
    CHECK_EQ(st[3], 0u);
    CHECK_EQ(rgba[0], 10u);
    CHECK_EQ(rgba[3], 100u);
    CHECK_EQ(xyzf[0], 2048u * 16);
    CHECK_EQ(xyzf[3], 110u * 16);
    st = kicked(&kicks, 0, 4, &size);
    CHECK_EQ(vu1_float(st[1]), -6.25f); /* screen y 2148: (2148 - 2048) * -0.0625 */
    CHECK_EQ(st[4 + 3], 43u);           /* 100 * (0.2 + 0.8 * (1 - 0.70710677)) = 43.4 */
    st = kicked(&kicks, 0, 7, &size);
    CHECK_EQ(vu1_float(st[0]), 6.25f); /* screen x 2148 */
    CHECK_EQ(st[4 + 3], 100u);
    CHECK_EQ(vu1_ld(vu, 0x003).f[VW], 100.0f); /* the colour back in the batch as floats */
    free(vu);
    free(kicks.data);
}

static void test_refract(void)
{
    static const struct vu1_translation set = { vu1_mc_solid_water_refract_call,
                                                vu1_mc_solid_water_refract_continue };
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_camera(vu, &set);
    put_strip(vu);
    set.cont(vu);
    CHECK_EQ(kicks.count, 1);
    uint32_t size;
    const uint32_t *rgba = kicked(&kicks, 0, 2, &size);
    CHECK_EQ(rgba[0], 128u);
    CHECK_EQ(rgba[1], 128u);
    CHECK_EQ(rgba[2], 128u);
    CHECK_EQ(rgba[3], 100u);
    CHECK_EQ(vu1_ld(vu, 0x006).f[VX], 128.0f);
    free(vu);
    free(kicks.data);
}

/*
 * A triangle with its second vertex past the +x plane: ADC, and clipped to
 * a quadrilateral sent as a fan whose tags are written into x only.
 */
static void test_clip(void)
{
    static const struct vu1_translation set = { vu1_mc_solid_water_refract_call,
                                                vu1_mc_solid_water_refract_continue };
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_camera(vu, &set);
    put_vec(vu, 0x3A0, 0, 0, 0, 0);
    put_ints(vu, 0x3A0, 0, 0xDEAD, 0xBEEF, 0x1234);
    put_strip(vu);
    put_vec(vu, 0x004, 40, 0, 2, 0);
    put_vec(vu, 0x007, 0, 10, 2, 0);
    set.cont(vu);
    CHECK_EQ(kicks.count, 3);
    uint32_t size;
    CHECK_EQ(kicked(&kicks, 0, 0, &size)[0], 0x8000u);
    const uint32_t *poly = kicked(&kicks, 1, 0, &size);
    CHECK_EQ(poly[0], 0x8004u);
    CHECK_EQ(poly[1], 0xDEADu);
    CHECK_EQ(kicked(&kicks, 2, 9, &size)[3] & 0x8000u, 0x8000u); /* ADC on the strip's third vertex */
    CHECK_EQ(vu1_ilw(vu, 0x007, VW), 0u); /* the near flag, in the position's w */
    static const uint32_t xs[4] = { 2048, 3048, 3048, 2048 };
    for (int k = 0; k < 4; k++) {
        const uint32_t *v = kicked(&kicks, 1, 1 + 3 * k, &size);
        CHECK_EQ(vu1_float(v[0]), (float)(xs[k] - 2048) * 0.0625f);
        CHECK_EQ(v[4 + 3], 100u);
        CHECK_EQ(v[8], xs[k] * 16);
    }
    free(vu);
    free(kicks.data);
}

int main(int argc, char **argv)
{
    test_water();
    test_refract();
    test_clip();
    if (argc > 1) {
        static const struct set sets[2] = {
            { "MC_SOLID_WATER", 1, { vu1_mc_solid_water_call, vu1_mc_solid_water_continue } },
            { "MC_SOLID_WATER_REFRACT", 2, { vu1_mc_solid_water_refract_call, vu1_mc_solid_water_refract_continue } },
        };
        for (int i = 0; i < 2; i++)
            test_against_microcode(argv[1], &sets[i]);
    }
    return check_finish("test_vu1_mc_solid_water");
}
