/*
 * MC_SOLID's C translation (vu1_mc_solid.c).
 *
 * In CI: synthetic batches whose expected output is worked out here.
 * Locally, with the owner's MANAGER.XFF as argv[1]: every entry point and
 * resume point run on generated scenes next to the reference interpreter
 * running the original microcode, compared bit for bit (vu1_compare.h).
 */
#include "check.h"
#include "vu1.h"
#include "vu1_compare.h"
#include "vu1_mc_solid.h"
#include "vu1_mc_util.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* ---- scene generation, shared by both kinds of test ---- */

static void put_vec(struct vu1 *vu, uint32_t qw, float x, float y, float z, float w)
{
    vu1_vec v = { { x, y, z, w } };
    vu1_st(vu, qw, v, MXYZW);
}

static void put_ints(struct vu1 *vu, uint32_t qw, uint32_t x, uint32_t y, uint32_t z, uint32_t w)
{
    vu1_vec v;
    v.u[0] = x;
    v.u[1] = y;
    v.u[2] = z;
    v.u[3] = w;
    vu1_st(vu, qw, v, MXYZW);
}

/* GIF tag: NLOOP n with EOP, PRE + PRIM, PACKED with NREG registers; w = an output address. */
static void put_tag(struct vu1 *vu, uint32_t qw, uint32_t nloop, uint32_t prim, uint32_t nreg, uint32_t regs,
                    uint32_t out)
{
    uint64_t lo = nloop | 1u << 15 | (uint64_t)1 << 46 | (uint64_t)prim << 47 | (uint64_t)nreg << 60;
    put_ints(vu, qw, (uint32_t)lo, (uint32_t)(lo >> 32), regs, out);
}

/*
 * The constant area: a pinhole camera looking down +z. Screen: 2048 +
 * 400 x / z; clip test: |x|, |y| <= z with z in 1..(far); clipping matrix
 * the same with a guard band. `jitter` perturbs every matrix entry a little
 * so the arithmetic is not too regular.
 */
static void setup_constants(struct vu1 *vu, float jitter)
{
    float j[4][4];
    for (int c = 0; c < 4; c++)
        for (int r = 0; r < 4; r++)
            j[c][r] = jitter ? rngf(-jitter, jitter) : 0.0f;
    /* screen, columns for x, y, z, w */
    put_vec(vu, 0x3C0, 400 + j[0][0], j[0][1], j[0][2], j[0][3]);
    put_vec(vu, 0x3C1, j[1][0], 400 + j[1][1], j[1][2], j[1][3]);
    put_vec(vu, 0x3C2, 2048 + j[2][0], 2048 + j[2][1], 100 + j[2][2], 1);
    put_vec(vu, 0x3C3, j[3][0], j[3][1], 65536 + j[3][2], j[3][3]);
    /* clip test: x, y, z - 6 against w = z (inside when |z - 6| <= z, z >= 3) */
    put_vec(vu, 0x3C4, 1, 0, 0, 0);
    put_vec(vu, 0x3C5, 0, 1, 0, 0);
    put_vec(vu, 0x3C6, j[2][0] * 0.01f, 0, 1, 1);
    put_vec(vu, 0x3C7, 0, 0, -6, 0);
    /* clipping: a guard band 1.25 times wider */
    put_vec(vu, 0x3C8, 0.8f, 0, 0, 0);
    put_vec(vu, 0x3C9, 0, 0.8f, 0, 0);
    put_vec(vu, 0x3CA, 0, 0, 1, 1);
    put_vec(vu, 0x3CB, 0, 0, -6, 0);
    /* constants: fog scale, alpha scale, -, fog base */
    put_vec(vu, 0x3D0, -900.0f + j[0][0], 0.5f, 7.0f, 300.0f);
    /* light directions (rows of three lights plus ambient) and colours */
    put_vec(vu, 0x3D8, 0.6f, -0.3f, 0.2f, 0);
    put_vec(vu, 0x3D9, 0.5f, 0.8f, -0.4f, 0);
    put_vec(vu, 0x3DA, -0.6f, 0.5f, 0.9f, 0);
    put_vec(vu, 0x3DB, 0.1f, 0.2f, 0.3f, 1);
    put_vec(vu, 0x3DC, 0.9f, 0.8f, 0.7f, 0);
    put_vec(vu, 0x3DD, 0.2f, 0.3f, 0.6f, 0);
    put_vec(vu, 0x3DE, 0.4f, 0.1f, 0.2f, 0);
    put_vec(vu, 0x3DF, 0.3f, 0.3f, 0.35f, 1);
    put_vec(vu, 0x3E4, 0, 0.75f, 3.0f, 0);
    /* tags for clipped polygons: triangle fans */
    put_tag(vu, 0x3F0, 0, 0x5D, 3, 0x412, 0);
    put_tag(vu, 0x3F1, 0, 0x15D, 3, 0x412, 0);
    put_ints(vu, 0x3F2, 0x41000000u, 0x42000000u, 0x43000000u, 0);
    put_ints(vu, 0x3F3, 0, 1, 0, 0);
    /* register packets: A+D, one register each */
    put_tag(vu, 0x3F4, 1, 0, 1, 0xE, 0);
    put_ints(vu, 0x3F5, 0x12345678u, 0x9ABCDEF0u, 0x06, 0);
    put_tag(vu, 0x3F6, 1, 0, 1, 0xE, 0);
    put_ints(vu, 0x3F7, 0x0FEDCBA9u, 0x87654321u, 0x07, 0);
}

/* A local matrix: a small rotation about y and a translation. */
static void put_local_matrix(struct vu1 *vu, uint32_t qw, float angle, float tx, float ty, float tz)
{
    float c = cosf(angle), s = sinf(angle);
    put_vec(vu, qw, c, 0, -s, 0);
    put_vec(vu, qw + 1, 0, 1, 0, 0);
    put_vec(vu, qw + 2, s, 0, c, 0);
    put_vec(vu, qw + 3, tx, ty, tz, 1);
}

enum layout { PRELIT = 3, LIT = 4, LIT_FLAT = 5, FLAT = 2 };

static int layout_stride(enum layout l)
{
    return l == LIT_FLAT ? 3 : (int)l;
}

/*
 * A batch at `top`: a strip of n vertices around the view volume, so some
 * triangles are inside, some cross a plane and some are wholly outside.
 */
static void put_batch(struct vu1 *vu, uint32_t top, uint32_t out, int n, enum layout l, float spread)
{
    int textured = l == PRELIT || l == LIT;
    put_tag(vu, top, (uint32_t)n, 0x5C, textured ? 3 : 2, textured ? 0x412 : 0x41, out);
    int stride = layout_stride(l);
    for (int i = 0; i < n; i++) {
        uint32_t v = top + 1 + (uint32_t)(stride * i);
        float z = rngf(1.0f, 12.0f);
        put_vec(vu, v, rngf(-spread, spread) * z, rngf(-spread, spread) * z, z, rngf(-2, 2));
        int k = 1;
        if (l == LIT || l == LIT_FLAT) {
            float nx = rngf(-1, 1), ny = rngf(-1, 1), nz = rngf(-1, 1);
            float len = sqrtf(nx * nx + ny * ny + nz * nz) + 1e-3f;
            put_vec(vu, v + 1, nx / len, ny / len, nz / len, 0);
            k = 2;
        }
        if (textured) {
            put_ints(vu, v + (uint32_t)k, (uint32_t)(int32_t)(rng() % 65536) - 32768u,
                     (uint32_t)(int32_t)(rng() % 65536) - 32768u, rng() % 8192, rng() % 8192);
            k++;
        }
        put_ints(vu, v + (uint32_t)k, rng() % 256, rng() % 256, rng() % 256, rng() % 129);
    }
}

/* ---- local: against the interpreter on the original microcode ---- */

static struct vu1_pair pair;

static void step_call(uint32_t addr, const char *what)
{
    vu1_run(pair.ref, addr, 2000000);
    vu1_mc_solid_call(pair.c, addr);
    vu1_pair_compare(&pair, what);
}

static void step_continue(const char *what)
{
    vu1_continue(pair.ref, 2000000);
    vu1_mc_solid_continue(pair.c);
    vu1_pair_compare(&pair, what);
}

/* Writes the same scene into both VUs: the generator runs once, into the reference, then is copied. */
static void sync_memory(void)
{
    memcpy(pair.c->mem, pair.ref->mem, VU1_MEM_SIZE);
}

static void new_batch(int buf, int n, enum layout l, float spread)
{
    uint32_t top = buf ? 0x0C0 : 0x000, out = buf ? 0x1C0 : 0x260;
    put_batch(pair.ref, top, out, n, l, spread);
    sync_memory();
    vu1_pair_set_top(&pair, top);
}

static void run_mode(uint32_t entry, enum layout l, int calls_per_batch, int batches, const char *name)
{
    char what[64];
    snprintf(what, sizeof(what), "%s entry", name);
    step_call(entry, what);
    for (int b = 0; b < batches; b++) {
        int n = 3 + (int)(rng() % 22);
        float spread = b % 3 == 0 ? 0.5f : 1.4f;
        new_batch(b & 1, n, l, spread);
        for (int k = 0; k < calls_per_batch; k++) {
            snprintf(what, sizeof(what), "%s batch %d (n %d) call %d", name, b, n, k);
            step_continue(what);
        }
    }
}

static void test_against_microcode(const char *manager_xff)
{
    /* VF01-VF17 live across calls. */
    if (!vu1_pair_init(&pair, manager_xff, 0, 0x3FFFEu)) {
        printf("test_vu1_mc_solid: %s not found, skipping the comparison with the microcode\n", manager_xff);
        return;
    }
    for (int scene = 0; scene < 6; scene++) {
        setup_constants(pair.ref, scene ? 0.05f * (float)scene : 0.0f);
        /* texture wrap modes for the two passes, and culling off in scene 3 */
        if (scene & 1)
            put_ints(pair.ref, 0x3F3, scene == 5 ? 3 : 2, 0, scene == 3, 0);
        put_local_matrix(pair.ref, 0x300, rngf(-0.3f, 0.3f), rngf(-0.5f, 0.5f), rngf(-0.5f, 0.5f), rngf(-1, 1));
        sync_memory();
        vu1_pair_set_top(&pair, 0x300);
        step_call(0x02, "load constants");
        step_call(0x04, "copy tag");
        step_call(0x06, "matrices");
        step_call(0x08, "constants y z");
        vu1_pair_set_top(&pair, 0x3F4);
        step_call(0x00, "kick TOP");

        run_mode(0x10, PRELIT, 1, 12, "prelit");
        run_mode(0x1C, PRELIT, 1, 4, "prelit (no regs)");
        run_mode(0x12, PRELIT, 3, 8, "prelit two textures");
        run_mode(0x14, LIT, 1, 12, "lit");
        run_mode(0x16, LIT, 3, 8, "lit two textures");
        run_mode(0x20, LIT, 3, 6, "lit + local reflection");
        run_mode(0x22, LIT, 3, 6, "lit + facing reflection");
        run_mode(0x26, LIT, 3, 6, "lit + sphere reflection");
        run_mode(0x28, LIT, 3, 6, "lit + view reflection");
        run_mode(0x18, FLAT, 1, 10, "flat prelit");
        run_mode(0x1A, LIT_FLAT, 1, 10, "flat lit");

        vu1_pair_set_top(&pair, 0x300);
        step_call(0x06, "matrices again");
        step_continue("camera matrices");
        run_mode(0x10, PRELIT, 1, 4, "prelit, camera matrices");
    }
    /* Every address of the entry table, odd ones (which fall through) included. */
    for (uint32_t addr = 0; addr < 0x2A; addr++) {
        char what[32];
        snprintf(what, sizeof(what), "entry %02X", addr);
        vu1_pair_set_top(&pair, 0x300);
        step_call(addr, what);
    }
    printf("test_vu1_mc_solid: %d steps against the microcode, %d differed; %llu old-VI branches\n", pair.steps,
           pair.mismatches, (unsigned long long)pair.ref->vi_branch_old);
    vu1_pair_free(&pair);
}

/* ---- CI: synthetic batches with hand-computed results ---- */

static struct vu1 *fresh_vu(struct kick_log *kicks)
{
    struct vu1 *vu = calloc(1, sizeof(*vu));
    if (!vu)
        abort();
    vu1_reset(vu);
    memset(kicks, 0, sizeof(*kicks));
    vu->kick = kick_log_add;
    vu->kick_ctx = kicks;
    return vu;
}

/* The k-th kicked packet's qword q, as four words. */
static const uint32_t *kicked(const struct kick_log *kicks, int k, int q, uint32_t *size)
{
    size_t pos = 0;
    uint32_t n = 0;
    for (int i = 0; i <= k; i++) {
        memcpy(&n, kicks->data + pos, 4);
        if (i < k)
            pos += 4 + n;
    }
    *size = n;
    return (const uint32_t *)(kicks->data + pos + 4 + 16 * q);
}

/*
 * A camera with exact arithmetic: screen = (100 x + 2048 z, 100 y + 2048 z,
 * 1000 z, z), so 1/w = 1/z; clip space (0.1 x, 0.1 y, 0.5 z, z), the same
 * for testing and clipping. Fog = 100 + 20 / z. An identity local matrix.
 */
static void simple_camera(struct vu1 *vu)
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
    put_vec(vu, 0x3E4, 0, 0.5f, 0, 0);
    put_tag(vu, 0x3F0, 0, 0x5D, 3, 0x412, 0);
    put_ints(vu, 0x3F3, 0, 0, 0, 0);
    put_tag(vu, 0x3F4, 1, 0, 1, 0xE, 0);
    put_ints(vu, 0x3F5, 0x11, 0x22, 0x06, 0);
    put_local_matrix(vu, 0x100, 0, 0, 0, 0);
    vu->top = 0x100;
    vu1_mc_solid_call(vu, 0x02);
    vu1_mc_solid_call(vu, 0x06);
    vu1_mc_solid_call(vu, 0x10);
}

static void put_prelit_vertex(struct vu1 *vu, uint32_t qw, float x, float y, float z)
{
    put_vec(vu, qw, x, y, z, 0);
    put_ints(vu, qw + 1, 0x2000, 0x1000, 0, 0); /* ST (2, 1) in 4.12 */
    put_ints(vu, qw + 2, 10, 20, 30, 40);
}

/* Three vertices inside the view: the strip is transformed and sent unchanged in shape. */
static void test_prelit_strip(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_camera(vu);
    CHECK_EQ(vu->tpc, 0x0B6u);
    CHECK_EQ(kicks.count, 1); /* the GS register packet */

    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    put_prelit_vertex(vu, 0x001, 4, -2, 2);
    put_prelit_vertex(vu, 0x004, 0, 2, 2);
    put_prelit_vertex(vu, 0x007, -2, 0, 4);
    vu->top = 0x000;
    vu1_mc_solid_continue(vu);
    CHECK_EQ(vu->tpc, 0x0B6u);
    CHECK_EQ(kicks.count, 2);

    uint32_t size;
    const uint32_t *tag = kicked(&kicks, 1, 0, &size);
    CHECK_EQ(size, 160u); /* tag + 3 x 3 qwords */
    CHECK_EQ(tag[0] & 0x7FFFu, 3u);
    /* vertex 0: Q = 1/2 */
    const uint32_t *st = kicked(&kicks, 1, 1, &size), *rgba = st + 4, *xyzf = st + 8;
    CHECK_EQ(vu1_float(st[0]), 1.0f);
    CHECK_EQ(vu1_float(st[1]), 0.5f);
    CHECK_EQ(vu1_float(st[2]), 0.5f);
    CHECK_EQ(st[3], 0u);
    CHECK_EQ(rgba[0], 10u);
    CHECK_EQ(rgba[3], 40u);
    CHECK_EQ(xyzf[0], 2248u * 16);
    CHECK_EQ(xyzf[1], 1948u * 16);
    CHECK_EQ(xyzf[2], 1000u * 16);
    CHECK_EQ(xyzf[3], 110u * 16);
    /* vertex 2: Q = 1/4 */
    xyzf = kicked(&kicks, 1, 9, &size);
    CHECK_EQ(xyzf[0], 1998u * 16);
    CHECK_EQ(xyzf[1], 2048u * 16);
    CHECK_EQ(xyzf[3], 105u * 16);
    /* the batch now holds the converted ST and colour for the clipper */
    CHECK_EQ(vu1_ld(vu, 0x002).f[VX], 2.0f);
    CHECK_EQ(vu1_ld(vu, 0x003).f[VW], 40.0f);
    free(vu);
    free(kicks.data);
}

/*
 * A triangle with its second vertex past the +x plane: drawn with ADC set,
 * and clipped to a quadrilateral that is sent first. Wound the other way it
 * faces away, and nothing extra is sent.
 */
static void test_prelit_clip(int facing)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    simple_camera(vu);
    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    put_prelit_vertex(vu, 0x001, 0, 0, 2);
    put_prelit_vertex(vu, facing ? 0x004 : 0x007, 40, 0, 2);
    put_prelit_vertex(vu, facing ? 0x007 : 0x004, 0, 10, 2);
    vu->top = 0x000;
    vu1_mc_solid_continue(vu);

    uint32_t size;
    const uint32_t *xyzf = kicked(&kicks, kicks.count - 1, 9, &size);
    CHECK_EQ(xyzf[3] & 0x8000u, 0x8000u); /* ADC: the GS skips this triangle */
    CHECK_EQ(kicked(&kicks, kicks.count - 1, 7, &size)[3], 0x8000u);
    if (!facing) {
        CHECK_EQ(kicks.count, 2);
        free(vu);
        free(kicks.data);
        return;
    }
    CHECK_EQ(kicks.count, 4);
    const uint32_t *lone = kicked(&kicks, 1, 0, &size);
    CHECK_EQ(size, 16u); /* an empty packet with EOP: starts a new fan */
    CHECK_EQ(lone[0], 0x8000u);
    const uint32_t *poly = kicked(&kicks, 2, 0, &size);
    CHECK_EQ(poly[0], 0x8004u);
    static const uint32_t xs[4] = { 2048, 3048, 3048, 2048 }, ys[4] = { 2048, 2048, 2298, 2548 };
    for (int k = 0; k < 4; k++) {
        const uint32_t *v = kicked(&kicks, 2, 3 + 3 * k, &size);
        CHECK_EQ(v[0], xs[k] * 16);
        CHECK_EQ(v[1], ys[k] * 16);
        CHECK_EQ(v[3], 110u * 16);
    }
    free(vu);
    free(kicks.data);
}

int main(int argc, char **argv)
{
    test_prelit_strip();
    test_prelit_clip(1);
    test_prelit_clip(0);
    if (argc > 1)
        test_against_microcode(argv[1]);
    return check_finish("test_vu1_mc_solid");
}
