/*
 * MC_MESH's C translation (vu1_mc_mesh.c).
 *
 * In CI: synthetic batches whose expected output is worked out here.
 * Locally, with the owner's MANAGER.XFF as argv[1]: every entry point and
 * resume point run on generated scenes next to the reference interpreter
 * running the original microcode, compared bit for bit (vu1_compare.h).
 */
#include "check.h"
#include "vu1.h"
#include "vu1_compare.h"
#include "vu1_mc_mesh.h"
#include "vu1_mc_util.h"
#include "vu1_scene.h"

#include <stdlib.h>
#include <string.h>

/* A batch vertex: position, normal, texture coordinates, colour (4 qwords, all floats). */
static void put_mesh_vertex(struct vu1 *vu, uint32_t qw, float x, float y, float z, float r, float g, float b, float a)
{
    put_vec(vu, qw, x, y, z, 1);
    put_vec(vu, qw + 1, 0, 0, 1, 0);
    put_vec(vu, qw + 2, x * 0.5f, y * 0.25f, 1, 9);
    put_vec(vu, qw + 3, r, g, b, a);
}

/* ---- local: against the interpreter on the original microcode ---- */

static struct vu1_pair pair;
static const struct vu1_translation mesh = { vu1_mc_mesh_call, vu1_mc_mesh_continue };

/*
 * A batch (or the kept vertices) at `top`: n vertices of a strip around
 * the view volume, some past its far side. Some colours have alpha 32768,
 * which the untextured modes' clipper takes for a mark. One batch in four
 * has texture coordinates near 2^20, where the clipper's recentring shows
 * which 1/3 it multiplies by.
 */
static void put_batch(struct vu1 *vu, uint32_t top, int n, float spread)
{
    int big_uv = rng() % 4 == 0;
    put_tag(vu, top, (uint32_t)n, 0x5C, 3, 0x412, 0);
    for (int i = 0; i < n; i++) {
        uint32_t v = top + 1 + 4u * (uint32_t)i;
        float z = rngf(1.0f, 20.0f);
        put_vec(vu, v, rngf(-spread, spread) * z, rngf(-spread, spread) * z, z, rngf(-2, 2));
        put_vec(vu, v + 1, rngf(-1, 1), rngf(-1, 1), rngf(-1, 1), rngf(-1, 1));
        if (big_uv)
            put_vec(vu, v + 2, (float)(1048576 + rng() % 4), (float)(2097152 + rng() % 8), 1, 0);
        else
            put_vec(vu, v + 2, rngf(-40, 40), rngf(-40, 40), rngf(0.5f, 2), rngf(-3, 3));
        put_vec(vu, v + 3, rngf(0, 300), rngf(0, 300), rngf(0, 300), rng() % 6 == 0 ? 32768.0f : rngf(0, 200));
    }
}

/* Runs a mode: its entry with the kept vertices at 0x000, then batches at 0x1A6 and 0x000 in turn. */
static void run_mode(uint32_t entry, int batches, const char *name)
{
    char what[64];
    int n = 2 * (2 + (int)(rng() % 27)); /* even, 4 to 56 */
    put_batch(pair.ref, 0x000, n, 0.8f);
    vu1_pair_sync_memory(&pair);
    vu1_pair_set_top(&pair, 0x000);
    snprintf(what, sizeof(what), "%s entry (n %d)", name, n);
    vu1_pair_call(&pair, &mesh, entry, what);
    for (int b = 0; b < batches; b++) {
        uint32_t top = b & 1 ? 0x000 : 0x1A6;
        float spread = b % 3 == 0 ? 0.5f : 1.4f;
        put_batch(pair.ref, top, n, spread);
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, top);
        snprintf(what, sizeof(what), "%s batch %d (n %d)", name, b, n);
        vu1_pair_continue(&pair, &mesh, what);
    }
}

static void test_against_microcode(const char *manager_xff)
{
    /* VF01-VF17 live across calls, and VF25, whose w the textured strips send without loading it. */
    if (!vu1_pair_init(&pair, manager_xff, 10, 0x3FFFEu | 1u << 25)) {
        printf("test_vu1_mc_mesh: %s not found, skipping the comparison with the microcode\n", manager_xff);
        return;
    }
    for (int scene = 0; scene < 6; scene++) {
        setup_constants(pair.ref, scene ? 0.05f * (float)scene : 0.0f);
        /* clip test z: 2 z - 12 against w = z, so a far side at z = 12 */
        put_vec(pair.ref, 0x3C6, 0, 0, 2, 1);
        put_vec(pair.ref, 0x3C7, 0, 0, -12, 0);
        put_local_matrix(pair.ref, 0x300, rngf(-0.3f, 0.3f), rngf(-0.5f, 0.5f), rngf(-0.5f, 0.5f), rngf(-1, 1));
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, &mesh, 0x02, "load constants");
        vu1_pair_call(&pair, &mesh, 0x04, "copy tag");
        vu1_pair_continue(&pair, &mesh, "local matrix");
        if (scene & 2)
            vu1_pair_continue(&pair, &mesh, "camera matrices");
        vu1_pair_call(&pair, &mesh, 0x08, "constants y z");
        vu1_pair_set_top(&pair, 0x3F4);
        vu1_pair_call(&pair, &mesh, 0x00, "kick TOP");

        run_mode(0x10, 8, "not lit");
        run_mode(0x0A, 2, "not lit (0x0A)");
        run_mode(0x12, 8, "textured");
        run_mode(0x14, 8, "lit");
        run_mode(0x16, 8, "lit, textured");
    }
    /* Every address of the entry table, odd ones (which fall through) included. */
    for (uint32_t addr = 0; addr < 0x18; addr++) {
        char what[32];
        snprintf(what, sizeof(what), "entry %02X", addr);
        put_batch(pair.ref, 0x000, 4, 0.5f);
        put_local_matrix(pair.ref, 0x300, 0.1f, 0, 0, 0);
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, addr == 0x00 || addr == 0x17 ? 0x3F4 : addr == 0x05 || addr == 0x06 ? 0x300 : 0x000);
        vu1_pair_call(&pair, &mesh, addr, what);
    }
    printf("test_vu1_mc_mesh: %d steps against the microcode, %d differed; %llu old-VI branches\n", pair.steps,
           pair.mismatches, (unsigned long long)pair.ref->vi_branch_old);
    vu1_pair_free(&pair);
}

/* ---- CI: synthetic batches with hand-computed results ---- */

/*
 * A camera with exact arithmetic: screen = (100 x + 2048 z, 100 y + 2048 z,
 * 1000 z, z), so 1/w = 1/z; clip space (0.1 x, 0.1 y, 0.5 z, z). Fog =
 * 100 + 20 / z. Light: ambient only, (0.5, 0.25, 2) after the colour
 * matrix. The kept vertices at 0x000: 1 at (1, 0, 2) and 3 at (0, 1, 2).
 */
static void mesh_camera(struct vu1 *vu, uint32_t mode, const float *kept1, const float *kept3)
{
    put_vec(vu, 0x3C0, 100, 0, 0, 0);
    put_vec(vu, 0x3C1, 0, 100, 0, 0);
    put_vec(vu, 0x3C2, 2048, 2048, 1000, 1);
    put_vec(vu, 0x3C3, 0, 0, 0, 0);
    put_vec(vu, 0x3C4, 0.1f, 0, 0, 0);
    put_vec(vu, 0x3C5, 0, 0.1f, 0, 0);
    put_vec(vu, 0x3C6, 0, 0, 0.5f, 1);
    put_vec(vu, 0x3C7, 0, 0, 0, 0);
    put_vec(vu, 0x3D0, 20, 0.5f, 0, 100);
    put_vec(vu, 0x3DB, 0.5f, 0.5f, 0.5f, 0);
    put_vec(vu, 0x3DF, 0.5f, 0.25f, 2.0f, 0);
    put_tag(vu, 0x3F0, 0, 0x5D, 3, 0x412, 0);
    put_tag(vu, 0x3F4, 1, 0, 1, 0xE, 0);
    put_ints(vu, 0x3F5, 0x11, 0x22, 0x06, 0);
    put_vec(vu, 0x300, 1, 0, 0, 0);
    put_vec(vu, 0x301, 0, 1, 0, 0);
    put_vec(vu, 0x302, 0, 0, 1, 0);
    put_vec(vu, 0x303, 0, 0, 0, 1);
    vu1_mc_mesh_call(vu, 0x02);
    vu1_mc_mesh_call(vu, 0x04);
    vu->top = 0x300;
    vu1_mc_mesh_continue(vu); /* the local matrix */
    vu1_mc_mesh_continue(vu); /* the camera matrices themselves */

    put_tag(vu, 0x000, 4, 0x5C, 2, 0x51, 0);
    put_mesh_vertex(vu, 0x001, 9, 9, 9, 0, 0, 0, 0);
    put_mesh_vertex(vu, 0x005, kept1[0], kept1[1], kept1[2], 10, 20, 30, 40);
    put_mesh_vertex(vu, 0x009, 9, 9, 9, 0, 0, 0, 0);
    put_mesh_vertex(vu, 0x00D, kept3[0], kept3[1], kept3[2], 50, 60, 70, 80);
    vu->top = 0x000;
    vu1_mc_mesh_call(vu, mode);
}

/* The batch at 0x1A6: vertices 1 and 3 its own, 0 and 2 to be copied over. */
static void put_mesh_batch(struct vu1 *vu, int textured, const float *v1, const float *c1, const float *v3,
                           const float *c3)
{
    if (textured)
        put_tag(vu, 0x1A6, 4, 0x5C, 3, 0x412, 0);
    else
        put_tag(vu, 0x1A6, 4, 0x5C, 2, 0x51, 0);
    put_mesh_vertex(vu, 0x1A7, 7, 7, 7, 1, 1, 1, 1);
    put_mesh_vertex(vu, 0x1AB, v1[0], v1[1], v1[2], c1[0], c1[1], c1[2], c1[3]);
    put_mesh_vertex(vu, 0x1AF, 7, 7, 7, 1, 1, 1, 1);
    put_mesh_vertex(vu, 0x1B3, v3[0], v3[1], v3[2], c3[0], c3[1], c3[2], c3[3]);
    vu->top = 0x1A6;
    vu1_mc_mesh_continue(vu);
}

static const float k1[3] = { 1, 0, 2 }, k3[3] = { 0, 1, 2 };

/*
 * Not lit (0x10): the batch's vertices 0 and 2 are the kept vertices 1 and
 * 3, drawn into TOP + 0xF1 with two qwords a vertex, colours as they are.
 * The next batch copies from the other buffer.
 */
static void test_unlit(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    mesh_camera(vu, 0x10, k1, k3);
    static const float v1[3] = { 0, 0, 4 }, v3[3] = { 2, 2, 4 }, c1[4] = { 1, 2, 3, 4 }, c3[4] = { 5, 6, 7, 8 };
    put_mesh_batch(vu, 0, v1, c1, v3, c3);
    CHECK_EQ(kicks.count, 1);
    CHECK_EQ(vu1_ilw(vu, 0x3F0, VX), 0x1ABu);
    uint32_t size;
    const uint32_t *tag = kicked(&kicks, 0, 0, &size);
    CHECK_EQ(size, 144u); /* tag + 4 x 2 qwords, from 0x297 */
    CHECK_EQ(tag[0] & 0x7FFFu, 4u);
    static const uint32_t x[4] = { 2098, 2048, 2048, 2098 }, y[4] = { 2048, 2048, 2098, 2098 },
                          f[4] = { 110, 105, 110, 105 };
    static const uint32_t r[4] = { 10, 1, 50, 5 }, a[4] = { 40, 4, 80, 8 };
    for (int k = 0; k < 4; k++) {
        const uint32_t *rgba = kicked(&kicks, 0, 1 + 2 * k, &size), *xyzf = rgba + 4;
        CHECK_EQ(rgba[0], r[k]);
        CHECK_EQ(rgba[3], a[k]);
        CHECK_EQ(xyzf[0], x[k] * 16);
        CHECK_EQ(xyzf[1], y[k] * 16);
        CHECK_EQ(xyzf[2], 1000u * 16);
        CHECK_EQ(xyzf[3], f[k] * 16);
    }
    free(vu);
    free(kicks.data);
}

/*
 * Lit (0x14): the entry lights the kept odd vertices (times (0.5, 0.25,
 * 2), clamped to 255, alpha too), the batch its own odd vertices; the
 * copied ones are not lit again.
 */
static void test_lit(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    mesh_camera(vu, 0x14, k1, k3);
    vu1_vec lit = vu1_ld(vu, 0x008);
    CHECK_EQ(lit.f[VX], 5.0f);
    CHECK_EQ(lit.f[VY], 5.0f);
    CHECK_EQ(lit.f[VZ], 60.0f);
    CHECK_EQ(lit.f[VW], 40.0f);
    CHECK_EQ(vu1_ld(vu, 0x004).f[VX], 0.0f); /* even vertices stay */
    static const float v1[3] = { 0, 0, 4 }, v3[3] = { 2, 2, 4 }, c1[4] = { 100, 200, 100, 255 },
                       c3[4] = { 200, 40, 200, 300 };
    put_mesh_batch(vu, 0, v1, c1, v3, c3);
    CHECK_EQ(kicks.count, 1);
    uint32_t size;
    static const uint32_t r[4] = { 5, 50, 25, 100 }, g[4] = { 5, 50, 15, 10 }, b[4] = { 60, 200, 140, 255 },
                          a[4] = { 40, 255, 80, 255 };
    for (int k = 0; k < 4; k++) {
        const uint32_t *rgba = kicked(&kicks, 0, 1 + 2 * k, &size);
        CHECK_EQ(rgba[0], r[k]);
        CHECK_EQ(rgba[1], g[k]);
        CHECK_EQ(rgba[2], b[k]);
        CHECK_EQ(rgba[3], a[k]);
    }
    CHECK_EQ(vu1_ld(vu, 0x1B6).f[VZ], 255.0f); /* written back, clamped */
    free(vu);
    free(kicks.data);
}

/*
 * Textured (0x12): ST is the coordinates times Q, with w whatever VF25 w
 * held (7 here), for every vertex. The entry sends the register packet.
 */
static void test_textured(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    mesh_camera(vu, 0x12, k1, k3);
    CHECK_EQ(kicks.count, 1);
    vu->vf[25].f[VW] = 7.0f;
    static const float v1[3] = { 0, 0, 4 }, v3[3] = { 2, 2, 4 }, c[4] = { 1, 2, 3, 4 };
    put_mesh_batch(vu, 1, v1, c, v3, c);
    CHECK_EQ(kicks.count, 2);
    uint32_t size;
    const uint32_t *st = kicked(&kicks, 1, 1, &size); /* vertex 0: (1, 0, 2), ST (0.5, 0, 1) */
    CHECK_EQ(size, 208u);                             /* tag + 4 x 3 qwords */
    CHECK_EQ(vu1_float(st[0]), 0.25f);
    CHECK_EQ(vu1_float(st[1]), 0.0f);
    CHECK_EQ(vu1_float(st[2]), 0.5f);
    CHECK_EQ(vu1_float(st[3]), 7.0f);
    st = kicked(&kicks, 1, 10, &size); /* vertex 3: (2, 2, 4), ST (1, 0.5, 1) */
    CHECK_EQ(vu1_float(st[0]), 0.25f);
    CHECK_EQ(vu1_float(st[1]), 0.125f);
    CHECK_EQ(vu1_float(st[3]), 7.0f);
    free(vu);
    free(kicks.data);
}

/*
 * Vertex 1 past the +x plane: both triangles have it and are marked. With
 * texture they are clipped (two packets each, before the strip); without,
 * the mark lands in the previous vertex's XYZF2 w (0x8000: ADC, fog 0),
 * the clipper looks for it in RGBAQ w, and nothing is clipped.
 */
static void test_clip(uint32_t mode)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    static const float kept1[3] = { 0, 0, 2 }, kept3[3] = { 0, 10, 2 };
    mesh_camera(vu, mode, kept1, kept3);
    static const float v1[3] = { 40, 0, 2 }, v3[3] = { 0, 5, 2 }, c[4] = { 1, 2, 3, 4 };
    put_mesh_batch(vu, mode == 0x12, v1, c, v3, c);
    uint32_t size;
    if (mode == 0x12) {
        CHECK_EQ(kicks.count, 6);
        const uint32_t *poly = kicked(&kicks, 2, 0, &size);
        CHECK_EQ(poly[0], 0x8004u);
        static const uint32_t xs[4] = { 2048, 3048, 3048, 2048 }, ys[4] = { 2048, 2048, 2298, 2548 };
        for (int k = 0; k < 4; k++) {
            const uint32_t *v = kicked(&kicks, 2, 3 + 3 * k, &size);
            CHECK_EQ(v[0], xs[k] * 16);
            CHECK_EQ(v[1], ys[k] * 16);
            CHECK_EQ(vu1_float(kicked(&kicks, 2, 1 + 3 * k, &size)[3]), 0.0f); /* ST w: the clipper's, recentred */
        }
        const uint32_t *xyzf = kicked(&kicks, 5, 6, &size);
        CHECK_EQ(xyzf[3], 0x8000u | 110u * 16); /* vertex 1: ADC */
    } else {
        CHECK_EQ(kicks.count, 1);
        const uint32_t *xyzf = kicked(&kicks, 0, 4, &size);
        CHECK_EQ(xyzf[3], 0x8000u); /* vertex 1, marked by vertex 2 */
        xyzf = kicked(&kicks, 0, 6, &size);
        CHECK_EQ(xyzf[3], 0x8000u); /* vertex 2, marked by vertex 3 */
        xyzf = kicked(&kicks, 0, 8, &size);
        CHECK_EQ(xyzf[3], 0x8000u | 110u * 16); /* vertex 3 itself: ADC */
    }
    free(vu);
    free(kicks.data);
}

int main(int argc, char **argv)
{
    test_unlit();
    test_lit();
    test_textured();
    test_clip(0x12);
    test_clip(0x10);
    if (argc > 1)
        test_against_microcode(argv[1]);
    return check_finish("test_vu1_mc_mesh");
}
