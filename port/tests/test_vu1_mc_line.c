/*
 * MC_LINE's and MC_COLLISION's C translation (vu1_mc_line.c).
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
#include "vu1_mc_line.h"
#include "vu1_mc_util.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { XYZ2 = 0x5 };

/*
 * setup_constants' camera with a far plane: the clip test becomes (x, y,
 * 1.5 z - 12, z), inside for |x|, |y| <= z and 4.8 <= z <= 24.
 */
static void setup_scene(struct vu1 *vu, float jitter)
{
    setup_constants(vu, jitter);
    put_vec(vu, 0x3C6, rngf(-jitter, jitter) * 0.01f, 0, 1.5f, 1);
    put_vec(vu, 0x3C7, 0, 0, -12, 0);
}

/* Positions around the clip-test volume, some far outside. */
static void put_position(struct vu1 *vu, uint32_t qw, float spread, int odd_w)
{
    float z = rngf(-2.0f, 32.0f), s = spread * (fabsf(z) + 1.0f);
    vu1_vec v = { { rngf(-s, s), rngf(-s, s), z, 1.0f } };
    if (odd_w)
        v.u[VW] = rng(); /* MC_LINE's line mode reads bit 0 of it */
    vu1_st(vu, qw, v, MXYZW);
}

/* ---- local: against the interpreter on the original microcode ---- */

static struct vu1_pair pair;

static const struct vu1_translation line = { vu1_mc_line_call, vu1_mc_line_continue };
static const struct vu1_translation collision = { vu1_mc_collision_call, vu1_mc_collision_continue };

/* A batch of n vertices at `top`; lines put their output at top + 0x60, triangles at 0x180 or 0x240. */
static void put_line_batch(struct vu1 *vu, uint32_t top, int n, int triangles, float spread, int odd_w)
{
    uint32_t out = triangles ? (top ? 0x240u : 0x180u) : 0x60u;
    put_tag(vu, top, (uint32_t)n, triangles ? 0x3 : 0x2, 1, XYZ2, out);
    for (int i = 0; i <= n; i++) /* one more: the line mode reads the vertex after the last */
        put_position(vu, top + 1 + (uint32_t)i, spread, odd_w);
}

static void run_line_mode(uint32_t entry, int triangles, int batches, const char *name)
{
    char what[64];
    for (int b = 0; b < batches; b++) {
        int n = b % 5 == 4 ? 1 + (int)(rng() % 3) : 3 + (int)(rng() % 30);
        uint32_t top = b & 1 ? 0x0C0 : 0x000;
        put_line_batch(pair.ref, top, n, triangles, b % 3 == 0 ? 0.3f : 1.6f, b % 4 >= 2);
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, top);
        snprintf(what, sizeof(what), "%s batch %d (n %d)", name, b, n);
        if (b == 0)
            vu1_pair_call(&pair, &line, entry, what);
        else
            vu1_pair_continue(&pair, &line, what);
    }
}

static void compare_line(const char *manager_xff)
{
    if (!vu1_pair_init(&pair, manager_xff, 11, 0x3FFFEu)) {
        printf("test_vu1_mc_line: %s not found, skipping the comparison with the microcode\n", manager_xff);
        return;
    }
    pair.scramble = 1;
    for (int scene = 0; scene < 6; scene++) {
        setup_scene(pair.ref, scene ? 0.05f * (float)scene : 0.0f);
        put_tag(pair.ref, 0x3F0, 0, 0x2, 1, XYZ2, 0); /* the clipped pieces' tag */
        put_local_matrix(pair.ref, 0x300, rngf(-0.3f, 0.3f), rngf(-0.5f, 0.5f), rngf(-0.5f, 0.5f), rngf(-1, 1));
        put_ints(pair.ref, 0x303, vu1_bits(rngf(-1, 1)), vu1_bits(rngf(-1, 1)), vu1_bits(rngf(-1, 1)),
                 vu1_bits(rngf(0.5f, 1.5f))); /* translation, and a w the 0x10 entry overrides */
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, &line, 0x02, "load constants");
        vu1_pair_call(&pair, &line, 0x04, "copy tag");
        vu1_pair_call(&pair, &line, 0x06, "matrices");
        vu1_pair_call(&pair, &line, 0x08, "constants y z");
        vu1_pair_set_top(&pair, 0x3F4);
        vu1_pair_call(&pair, &line, 0x00, "kick TOP");
        run_line_mode(scene & 1 ? 0x11 : 0x12, 0, 12, "lines");
        run_line_mode(scene & 1 ? 0x13 : 0x14, 1, 12, "triangles");

        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, &line, 0x06, "matrices again");
        vu1_pair_continue(&pair, &line, "camera matrices");
        run_line_mode(0x12, 0, 3, "lines, camera matrices");

        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, &line, scene & 1 ? 0x09 : 0x10, "matrices, w forced");
        run_line_mode(0x12, 0, 1, "lines after 0x10");
        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, &line, 0x10, "matrices, w forced");
        put_line_batch(pair.ref, 0x000, 9, 0, 1.6f, 1);
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, 0x000);
        vu1_pair_continue(&pair, &line, "lines straight after 0x10");
    }
    for (uint32_t addr = 0; addr < 0x16; addr++) {
        char what[32];
        snprintf(what, sizeof(what), "entry %02X", addr);
        put_line_batch(pair.ref, 0x000, 6, addr >= 0x13 && addr <= 0x14, 1.6f, 0);
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, addr == 0 || addr == 0x15 ? 0x3F4 : addr >= 0x11 ? 0x000 : 0x300);
        vu1_pair_call(&pair, &line, addr, what);
    }
    printf("test_vu1_mc_line: MC_LINE: %d calls against the microcode, %d differed; %llu old-VI branches\n", pair.steps,
           pair.mismatches, (unsigned long long)pair.ref->vi_branch_old);
    vu1_pair_free(&pair);
}

/* MC_COLLISION's entry 0 block: two tags, two clipped tags, the screen and clip-test matrices. */
static void put_collision_setup(struct vu1 *vu, uint32_t top)
{
    put_tag(vu, top, 1, 0x3, 4, 0x5551, 0);       /* fill: RGBAQ, XYZ2 x 3 */
    put_tag(vu, top + 1, 1, 0x2, 5, 0x55551, 0);  /* outline: RGBAQ, XYZ2 x 4 */
    put_tag(vu, top + 2, 0, 0x5, 2, 0x51, 0);     /* clipped fill: a fan */
    put_tag(vu, top + 3, 0, 0x1, 2, 0x51, 0);     /* clipped edges */
    for (uint32_t i = 0; i < 8; i++)
        vu1_st(vu, top + 4 + i, vu1_ld(vu, 0x3C0 + i), MXYZW);
}

static void compare_collision(const char *manager_xff)
{
    /* VF01-VF10, VF17, VF18, VF23 and VF24 live across calls. */
    if (!vu1_pair_init(&pair, manager_xff, 12, 0x7FEu | 3u << 17 | 3u << 23)) {
        printf("test_vu1_mc_line: %s not found, skipping the comparison with the microcode\n", manager_xff);
        return;
    }
    pair.scramble = 1;
    char what[64];
    for (int scene = 0; scene < 6; scene++) {
        setup_scene(pair.ref, scene ? 0.05f * (float)scene : 0.0f);
        put_collision_setup(pair.ref, 0x100);
        put_ints(pair.ref, 0x110, rng() % 256, rng() % 256, rng() % 256, rng() % 256);
        put_ints(pair.ref, 0x111, rng() % 256, rng() % 256, rng() % 256, rng() % 256);
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, 0x100);
        vu1_pair_call(&pair, &collision, scene & 1 ? 0x05 : 0x00, "tags and matrices");
        vu1_pair_set_top(&pair, 0x110);
        vu1_pair_call(&pair, &collision, scene & 1 ? 0x01 : 0x02, "colours");
        for (int t = 0; t < 40; t++) {
            uint32_t top = (uint32_t)(t & 3) * 0x10;
            float spread = t % 3 == 0 ? 0.3f : t % 3 == 1 ? 0.8f : 2.0f;
            for (uint32_t i = 0; i < 3; i++)
                put_position(pair.ref, top + i, spread, 1);
            vu1_pair_sync_memory(&pair);
            vu1_pair_set_top(&pair, top);
            snprintf(what, sizeof(what), "triangle %d", t);
            if (t == 0)
                vu1_pair_call(&pair, &collision, scene & 1 ? 0x03 : 0x04, what);
            else
                vu1_pair_continue(&pair, &collision, what);
        }
    }
    printf("test_vu1_mc_line: MC_COLLISION: %d calls against the microcode, %d differed; %llu old-VI branches\n",
           pair.steps, pair.mismatches, (unsigned long long)pair.ref->vi_branch_old);
    vu1_pair_free(&pair);
}

/* ---- CI: synthetic batches with hand-computed results ---- */

/*
 * A camera with exact arithmetic: screen = (100 x / z + 2048, 100 y / z +
 * 2048, 1000 / z, 1); clip test (x / 2, y / 2, z - 6, z), so at z 4 a point
 * is inside for |x|, |y| <= 8.
 */
static void simple_camera(struct vu1 *vu)
{
    put_vec(vu, 0x3C0, 100, 0, 0, 0);
    put_vec(vu, 0x3C1, 0, 100, 0, 0);
    put_vec(vu, 0x3C2, 2048, 2048, 0, 1);
    put_vec(vu, 0x3C3, 0, 0, 1000, 0);
    put_vec(vu, 0x3C4, 0.5f, 0, 0, 0);
    put_vec(vu, 0x3C5, 0, 0.5f, 0, 0);
    put_vec(vu, 0x3C6, 0, 0, 1, 1);
    put_vec(vu, 0x3C7, 0, 0, -6, 0);
}

static void line_camera(struct vu1 *vu)
{
    simple_camera(vu);
    put_tag(vu, 0x3F0, 0, 0x2, 1, XYZ2, 0);
    vu1_mc_line_call(vu, 0x04);
    put_local_matrix(vu, 0x300, 0, 0, 0, 0);
    vu->top = 0x300;
    vu1_mc_line_call(vu, 0x06);
    vu1_mc_line_continue(vu); /* the camera matrices themselves */
}

static void put_line_strip(struct vu1 *vu, int n, uint32_t prim, uint32_t out, const float (*v)[4])
{
    put_tag(vu, 0x000, (uint32_t)n, prim, 1, XYZ2, out);
    for (int i = 0; i < n; i++)
        put_vec(vu, 0x001 + (uint32_t)i, v[i][0], v[i][1], v[i][2], v[i][3]);
    vu->top = 0x000;
}

/*
 * Lines: v1 is outside (x / 2 = 20 > 4), so v1 and v2 get ADC and both lines
 * are marked and drawn clipped, to x 8. v3's w is the integer 1, a mark left
 * over: the line v2-v3, wholly inside, is drawn a second time.
 */
static void test_lines(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    line_camera(vu);
    static const float v[5][4] = { { 0, 0, 4, 1 }, { 40, 0, 4, 1 }, { 0, 5, 4, 1 }, { 4, 5, 4, 0 }, { 0, 0, 4, 1 } };
    put_line_strip(vu, 4, 0x2, 0x40, v);
    put_ints(vu, 0x004, vu1_bits(4), vu1_bits(5), vu1_bits(4), 1);
    vu1_mc_line_call(vu, 0x12);
    CHECK_EQ(vu->tpc, 0x0CFu);
    CHECK_EQ(kicks.count, 7); /* three clipped lines (the tag alone, then with two vertices), then the batch */
    uint32_t size;
    const uint32_t *p = kicked(&kicks, 1, 1, &size);
    CHECK_EQ(size, 3u * 16);
    CHECK_EQ(p[0], 2048u * 16);
    CHECK_EQ(p[4], 2248u * 16); /* v0 to v1, cut at x 8 */
    CHECK_EQ(kicked(&kicks, 0, 0, &size)[0], 0x8000u);
    CHECK_EQ(size, 16u);
    p = kicked(&kicks, 3, 1, &size);
    CHECK_EQ(p[0], 2248u * 16); /* v1 to v2, cut at (8, 4) */
    CHECK_EQ(p[1], 2148u * 16);
    CHECK_EQ(p[4], 2048u * 16);
    p = kicked(&kicks, 5, 1, &size);
    CHECK_EQ(p[0], 2048u * 16); /* v2 to v3 again */
    CHECK_EQ(p[4], 2148u * 16);
    p = kicked(&kicks, 6, 0, &size);
    CHECK_EQ(size, 5u * 16);
    CHECK_EQ(p[4 + 3], 16u);           /* v0: w 1 */
    CHECK_EQ(p[8 + 3], 0x8000u | 16u); /* v1, v2: ADC */
    CHECK_EQ(p[12 + 3], 0x8000u | 16u);
    CHECK_EQ(p[16 + 3], 16u);
    CHECK_EQ(vu1_ld(vu, 0x002).u[VW], 1u); /* the marks stay in the batch */
    CHECK_EQ(vu1_ld(vu, 0x003).u[VW], 1u);
    CHECK_EQ(vu1_ld(vu, 0x3F9).u[VY], 0x40u); /* output, marked lines, return address */
    CHECK_EQ(vu1_ld(vu, 0x3F9).u[VZ], 2u);
    CHECK_EQ(vu1_ld(vu, 0x3F9).u[VW], 0x0CDu);
    free(vu);
    free(kicks.data);
}

/* Triangles: v2 outside marks the triangles ending at v2 and v3 (w 0x8000); w is cleared everywhere else. */
static void test_triangles(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    line_camera(vu);
    static const float v[4][4] = { { 0, 0, 4, 7 }, { 4, 0, 4, 7 }, { 40, 4, 4, 7 }, { 0, 4, 4, 7 } };
    put_line_strip(vu, 4, 0x4, 0x200, v);
    vu1_mc_line_call(vu, 0x14);
    CHECK_EQ(vu->tpc, 0x0D5u);
    CHECK_EQ(kicks.count, 5);
    CHECK_EQ(vu1_ld(vu, 0x001).u[VW], 0u);
    CHECK_EQ(vu1_ld(vu, 0x002).u[VW], 0u);
    CHECK_EQ(vu1_ld(vu, 0x003).u[VW], 0x8000u);
    CHECK_EQ(vu1_ld(vu, 0x004).u[VW], 0x8000u);
    uint32_t size;
    const uint32_t *p = kicked(&kicks, 1, 0, &size);
    CHECK_EQ(p[0], 0x8004u); /* (0, 0), (4, 0), cut at x 8 twice: four vertices */
    CHECK_EQ(size, 5u * 16);
    p = kicked(&kicks, 4, 0, &size);
    CHECK_EQ(size, 5u * 16);
    CHECK_EQ(p[12 + 3], 0x8000u | 16u); /* v2 */
    CHECK_EQ(p[16 + 3], 0x8000u | 16u); /* v3 */
    CHECK_EQ(p[8 + 3], 16u);
    free(vu);
    free(kicks.data);
}

static void collision_setup(struct vu1 *vu)
{
    simple_camera(vu);
    put_collision_setup(vu, 0x300);
    vu->top = 0x300;
    vu1_mc_collision_call(vu, 0x00);
    CHECK_EQ(vu->tpc, 0x016u);
    put_ints(vu, 0x310, 10, 20, 30, 40);
    put_ints(vu, 0x311, 50, 60, 70, 80);
    vu->top = 0x310;
    vu1_mc_collision_call(vu, 0x02);
}

static void put_triangle(struct vu1 *vu, const float (*v)[3])
{
    for (uint32_t i = 0; i < 3; i++)
        put_vec(vu, i, v[i][0], v[i][1], v[i][2], 9);
    vu->top = 0;
}

/* Inside: filled (five qwords), the outline's tag alone, then the outline closed back to v0. */
static void test_collision(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    collision_setup(vu);
    static const float v[3][3] = { { 0, 0, 4 }, { 4, 0, 4 }, { 0, 4, 4 } };
    put_triangle(vu, v);
    vu1_mc_collision_continue(vu);
    CHECK_EQ(vu->tpc, 0x032u);
    CHECK_EQ(kicks.count, 3);
    uint32_t size;
    const uint32_t *p = kicked(&kicks, 0, 1, &size);
    CHECK_EQ(size, 5u * 16);
    CHECK_EQ(p[0], 10u);
    CHECK_EQ(p[3], 40u);
    CHECK_EQ(p[4], 2048u * 16);
    CHECK_EQ(p[6], 270u * 16); /* z 250 times 1.08 */
    CHECK_EQ(p[7], 16u);
    CHECK_EQ(p[8], 2148u * 16);
    kicked(&kicks, 1, 0, &size);
    CHECK_EQ(size, 16u);
    p = kicked(&kicks, 2, 1, &size);
    CHECK_EQ(size, 6u * 16);
    CHECK_EQ(p[0], 50u);
    CHECK_EQ(p[16], 2048u * 16); /* the fourth vertex is v0 */
    free(vu);
    free(kicks.data);
}

/*
 * A triangle with v2 outside is clipped: three edges (the tag alone, then
 * two vertices each) and the polygon. One wholly off the +x side is dropped.
 * The next one, wholly inside, is clipped too: its first vertex is tested
 * together with the two judgements before it, the dropped triangle's v1
 * and v2.
 */
static void test_collision_clipped(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    collision_setup(vu);
    static const float out[3][3] = { { 0, 0, 4 }, { 4, 0, 4 }, { 40, 4, 4 } };
    static const float off[3][3] = { { 40, 0, 4 }, { 44, 0, 4 }, { 40, 4, 4 } };
    static const float in[3][3] = { { 0, 0, 4 }, { 4, 0, 4 }, { 0, 4, 4 } };
    put_triangle(vu, out);
    vu1_mc_collision_continue(vu);
    CHECK_EQ(kicks.count, 8);
    uint32_t size;
    const uint32_t *p = kicked(&kicks, 7, 0, &size);
    CHECK_EQ(p[0], 0x8004u); /* the polygon: four vertices */
    CHECK_EQ(size, 9u * 16);
    CHECK_EQ(p[4 + 3 + 4], 16u); /* the first vertex's w: 1, clamped to 0..255 */
    CHECK_EQ(p[16 + 3], 0u);     /* the others': ftoi4's bits from the one before, as a float */
    p = kicked(&kicks, 1, 0, &size);
    CHECK_EQ(p[0], 0x8002u); /* an edge */
    CHECK_EQ(p[4], 50u);
    put_triangle(vu, off);
    vu1_mc_collision_continue(vu);
    CHECK_EQ(kicks.count, 8);
    put_triangle(vu, in);
    vu1_mc_collision_continue(vu);
    CHECK_EQ(kicks.count, 16);
    free(vu);
    free(kicks.data);
}

int main(int argc, char **argv)
{
    test_lines();
    test_triangles();
    test_collision();
    test_collision_clipped();
    if (argc > 1) {
        compare_line(argv[1]);
        compare_collision(argv[1]);
    }
    return check_finish("test_vu1_mc_line");
}
