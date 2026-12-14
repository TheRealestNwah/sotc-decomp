/*
 * MC_SKIN's and MC_SKIN_DISSOLVE's C translation (vu1_mc_skin.c).
 *
 * In CI: synthetic batches whose expected output is worked out here.
 * Locally, with the owner's MANAGER.XFF as argv[1]: every entry point and
 * resume point run on generated scenes next to the reference interpreter
 * running the original microcode, compared bit for bit (vu1_compare.h).
 */
#include "check.h"
#include "vu1.h"
#include "vu1_compare.h"
#include "vu1_mc_skin.h"
#include "vu1_mc_util.h"
#include "vu1_scene.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Bone matrices live at qword 4 * index; the scenes use indices 0xB0-0xBF (0x2C0-0x2FF). */
#define BONE0 0xB0u
#define BONES 16u

static uint32_t bone_qw(uint32_t index)
{
    return 4u * index;
}

/* A bone: a small rotation about z and a translation. */
static void put_bone(struct vu1 *vu, uint32_t index, float angle, float tx, float ty, float tz)
{
    float c = cosf(angle), s = sinf(angle);
    uint32_t qw = bone_qw(index);
    put_vec(vu, qw, c, s, 0, 0);
    put_vec(vu, qw + 1, -s, c, 0, 0);
    put_vec(vu, qw + 2, 0, 0, 1, 0);
    put_vec(vu, qw + 3, tx, ty, tz, 1);
}

/*
 * The bones qword: up to three bones (index + weight) and the number of
 * extra bones, at least one (0 would make the microcode loop 65536 times).
 */
static void put_bones(struct vu1 *vu, uint32_t qw, const uint32_t *index, const float *weight, int n)
{
    vu1_vec v;
    for (int i = 0; i < 3; i++)
        v.f[i] = i < n ? (float)index[i] + weight[i] : (float)BONE0 + 0.0f;
    v.u[3] = (uint32_t)(n - 1);
    vu1_st(vu, qw, v, MXYZW);
}

/* ---- local: against the interpreter on the original microcode ---- */

static struct vu1_pair pair;
static const struct vu1_translation *skin;

/*
 * A batch at `top`: a strip of n skinned vertices around the view volume
 * (stride 5, or 6 with a morph offset), each with two or three bones,
 * sometimes four (the fourth bone comes from the count field).
 */
static void put_batch(struct vu1 *vu, uint32_t top, uint32_t out, int n, int stride, float spread)
{
    put_tag(vu, top, (uint32_t)n, 0x5C, 3, 0x412, out);
    for (int i = 0; i < n; i++) {
        uint32_t v = top + 1 + (uint32_t)(stride * i);
        float z = rngf(1.0f, 12.0f);
        put_vec(vu, v, rngf(-spread, spread) * z, rngf(-spread, spread) * z, z, rngf(-2, 2));
        put_ints(vu, v + 1, (uint32_t)(int32_t)(rng() % 8192) - 4096u, (uint32_t)(int32_t)(rng() % 8192) - 4096u,
                 (uint32_t)(int32_t)(rng() % 8192) - 4096u, rng() % 4096);
        put_ints(vu, v + 2, (uint32_t)(int32_t)(rng() % 65536) - 32768u, (uint32_t)(int32_t)(rng() % 65536) - 32768u,
                 rng() % 8192, rng() % 8192);
        put_ints(vu, v + 3, rng() % 256, rng() % 256, rng() % 256, rng() % 129);
        uint32_t index[3];
        float weight[3];
        int bones = 2 + (int)(rng() % 2);
        if (rng() % 8 == 0)
            bones = 4;
        for (int b = 0; b < 3; b++) {
            index[b] = BONE0 + rng() % BONES;
            weight[b] = rngf(0.0f, 0.99f);
        }
        put_bones(vu, v + 4, index, weight, bones);
        if (stride == 6)
            put_vec(vu, v + 5, rngf(-0.3f, 0.3f), rngf(-0.3f, 0.3f), rngf(-0.3f, 0.3f), rngf(-1, 1));
    }
}

static void new_batch(int buf, int n, int stride, float spread)
{
    uint32_t top = buf ? 0x0C0 : 0x000, out = buf ? 0x1C0 : 0x260;
    put_batch(pair.ref, top, out, n, stride, spread);
    vu1_pair_sync_memory(&pair);
    vu1_pair_set_top(&pair, top);
}

static void run_mode(uint32_t entry, int stride, int calls_per_batch, int batches, const char *name)
{
    char what[64];
    snprintf(what, sizeof(what), "%s entry", name);
    vu1_pair_call(&pair, skin, entry, what);
    for (int b = 0; b < batches; b++) {
        int n = 3 + (int)(rng() % 22);
        float spread = b % 3 == 0 ? 0.5f : 1.4f;
        new_batch(b & 1, n, stride, spread);
        for (int k = 0; k < calls_per_batch; k++) {
            snprintf(what, sizeof(what), "%s batch %d (n %d) call %d", name, b, n, k);
            vu1_pair_continue(&pair, skin, what);
        }
    }
}

static void put_scene_bones(struct vu1 *vu)
{
    for (uint32_t i = 0; i < BONES; i++)
        put_bone(vu, BONE0 + i, rngf(-0.4f, 0.4f), rngf(-0.5f, 0.5f), rngf(-0.5f, 0.5f), rngf(-0.5f, 0.5f));
}

/* A mode to run: its entry, batch stride, calls per batch (one per E bit) and batches per scene. */
struct mode {
    uint32_t entry;
    int stride, calls, batches;
    const char *name;
};

/* One microprogram set: where it is in MicroCode[] and the modes it has. */
struct skin_set {
    const char *name;
    int index;
    struct vu1_translation translation;
    const struct mode *modes;
    size_t count;
};

static const struct mode skin_modes[] = {
    { 0x10, 5, 1, 12, "lit" },
    { 0x1A, 5, 1, 4, "lit (no regs)" },
    { 0x18, 5, 1, 2, "lit (no regs, 0x18)" },
    { 0x12, 5, 3, 8, "lit two textures" },
    { 0x14, 5, 1, 8, "alpha" },
    { 0x16, 5, 3, 8, "alpha two textures" },
    { 0x1C, 5, 1, 8, "unlit" },
    { 0x1E, 6, 1, 10, "morph" },
    { 0x20, 5, 3, 6, "lit + local reflection" },
    { 0x22, 5, 3, 6, "lit + facing reflection" },
    { 0x24, 5, 3, 3, "lit + sphere reflection (0x24)" },
    { 0x26, 5, 3, 6, "lit + sphere reflection" },
    { 0x28, 5, 3, 6, "lit + view reflection" },
    { 0x2A, 5, 3, 8, "lit, late tag copy" },
};

static const struct mode dissolve_modes[] = {
    { 0x10, 5, 1, 12, "lit" },
    { 0x0A, 5, 1, 2, "lit (0x0A)" },
    { 0x12, 5, 3, 8, "lit two textures" },
    { 0x14, 6, 1, 10, "morph" },
    { 0x1E, 6, 1, 2, "morph (0x1E)" },
    { 0x20, 5, 3, 6, "lit + local reflection" },
    { 0x22, 5, 3, 6, "lit + facing reflection" },
    { 0x24, 5, 3, 3, "lit + sphere reflection (0x24)" },
    { 0x26, 5, 3, 6, "lit + sphere reflection" },
    { 0x28, 5, 3, 6, "lit + view reflection" },
    { 0x2A, 5, 3, 8, "lit, late tag copy" },
};

static const struct skin_set sets[] = {
    { "MC_SKIN", 5, { vu1_mc_skin_call, vu1_mc_skin_continue }, skin_modes,
      sizeof(skin_modes) / sizeof(skin_modes[0]) },
    { "MC_SKIN_DISSOLVE", 6, { vu1_mc_skin_dissolve_call, vu1_mc_skin_dissolve_continue }, dissolve_modes,
      sizeof(dissolve_modes) / sizeof(dissolve_modes[0]) },
};

static void test_against_microcode(const char *manager_xff, const struct skin_set *set)
{
    /*
     * VF01-VF17 live across calls, and VF18, VF24 and VF26, which entries
     * read without loading them.
     */
    if (!vu1_pair_init(&pair, manager_xff, set->index, 0x3FFFEu | 1u << 18 | 1u << 24 | 1u << 26)) {
        printf("test_vu1_mc_skin: %s not found, skipping the comparison with the microcode\n", manager_xff);
        return;
    }
    skin = &set->translation;
    for (int scene = 0; scene < 6; scene++) {
        setup_constants(pair.ref, scene ? 0.05f * (float)scene : 0.0f);
        /* x: morph weight; w: MC_SKIN_DISSOLVE's alpha scale */
        put_vec(pair.ref, 0x3E4, rngf(-1, 1), 0.75f, 3.0f, scene == 5 ? 1.0f : rngf(0.1f, 1.0f));
        put_vec(pair.ref, 0x3F8, 0, 0, 0, rngf(0.3f, 1.2f)); /* w: MC_SKIN's alpha scale */
        if (scene & 1)
            put_ints(pair.ref, 0x3F3, 0, 0, scene == 3, 0); /* culling off in scene 3 */
        put_scene_bones(pair.ref);
        put_local_matrix(pair.ref, 0x300, rngf(-0.3f, 0.3f), rngf(-0.5f, 0.5f), rngf(-0.5f, 0.5f), rngf(-1, 1));
        vu1_pair_sync_memory(&pair);
        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, skin, 0x02, "load constants");
        vu1_pair_call(&pair, skin, 0x04, "copy tag");
        vu1_pair_continue(&pair, skin, "local matrix");
        vu1_pair_continue(&pair, skin, "camera matrices");
        vu1_pair_call(&pair, skin, 0x08, "constants y z");
        if (scene & 2)
            vu1_pair_call(&pair, skin, 0x06, "camera matrices only");
        vu1_pair_set_top(&pair, 0x3F4);
        vu1_pair_call(&pair, skin, 0x00, "kick TOP");
        for (size_t m = 0; m < set->count; m++) {
            const struct mode *mode = &set->modes[m];
            run_mode(mode->entry, mode->stride, mode->calls, mode->batches, mode->name);
        }
    }
    /* Every address of the entry table, odd ones (which fall through) included. */
    for (uint32_t addr = 0; addr < 0x2C; addr++) {
        char what[32];
        snprintf(what, sizeof(what), "entry %02X", addr);
        vu1_pair_set_top(&pair, 0x300);
        vu1_pair_call(&pair, skin, addr, what);
    }
    printf("test_vu1_mc_skin: %s: %d steps against the microcode, %d differed; %llu old-VI branches\n", set->name,
           pair.steps, pair.mismatches, (unsigned long long)pair.ref->vi_branch_old);
    vu1_pair_free(&pair);
}

/* ---- CI: synthetic batches with hand-computed results ---- */

/*
 * A camera with exact arithmetic: screen = (100 x + 2048 z, 100 y + 2048 z,
 * 1000 z, z), so 1/w = 1/z; clip space (0.1 x, 0.1 y, 0.5 z, z). Fog =
 * 100 + 20 / z. Light: ambient only, (0.5, 0.25, 2) after the colour
 * matrix. Bone 0xB0 moves by (1, 0, 0), 0xB1 by (0, 2, 0), 0xB2 and 0xB3
 * are the identity.
 */
static void set_camera(struct vu1 *vu, const struct vu1_translation *set, uint32_t mode)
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
    put_vec(vu, 0x3E4, 0.5f, 0.5f, 0, 0.5f);
    put_vec(vu, 0x3F8, 0, 0, 0, 0.5f);
    put_tag(vu, 0x3F0, 0, 0x5D, 3, 0x412, 0);
    put_ints(vu, 0x3F3, 0, 0, 0, 0);
    put_tag(vu, 0x3F4, 1, 0, 1, 0xE, 0);
    put_ints(vu, 0x3F5, 0x11, 0x22, 0x06, 0);
    put_bone(vu, 0xB0, 0, 1, 0, 0);
    put_bone(vu, 0xB1, 0, 0, 2, 0);
    put_bone(vu, 0xB2, 0, 0, 0, 0);
    put_bone(vu, 0xB3, 0, 0, 0, 0);
    set->call(vu, 0x02);
    set->call(vu, 0x06);
    set->call(vu, mode);
}

static const struct vu1_translation skin_c = { vu1_mc_skin_call, vu1_mc_skin_continue };
static const struct vu1_translation dissolve_c = { vu1_mc_skin_dissolve_call, vu1_mc_skin_dissolve_continue };

static void skin_camera(struct vu1 *vu, uint32_t mode)
{
    set_camera(vu, &skin_c, mode);
}

/* A vertex at (x, y, z) with ST (2, 1), colour (10, 20, 200, 40), on bones a and b with weights wa and wb. */
static void put_vertex(struct vu1 *vu, uint32_t qw, float x, float y, float z, uint32_t a, float wa, uint32_t b, float wb)
{
    put_vec(vu, qw, x, y, z, 0);
    put_ints(vu, qw + 1, 0, 0, 0x1000, 0);
    put_ints(vu, qw + 2, 0x2000, 0x1000, 0, 0);
    put_ints(vu, qw + 3, 10, 20, 200, 40);
    uint32_t index[2] = { a, b };
    float weight[2] = { wa, wb };
    put_bones(vu, qw + 4, index, weight, 2);
}

/*
 * Two bones blend a vertex: a quarter of (+1, 0, 0) and three quarters of
 * (0, +2, 0). The lit colour is the vertex colour times (0.5, 0.25, 2),
 * clamped to 255; in the alpha mode alpha is scaled by 0.5 (once: one
 * extra bone).
 */
static void test_blend(uint32_t mode)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    skin_camera(vu, mode);
    CHECK_EQ(kicks.count, 1); /* the GS register packet */

    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    put_vertex(vu, 0x001, 0.75f, 0.5f, 2, 0xB0, 0.25f, 0xB1, 0.75f);
    put_vertex(vu, 0x006, 0, 2, 2, 0xB2, 0.5f, 0xB3, 0.5f);
    put_vertex(vu, 0x00B, -2, 0, 4, 0xB2, 0.5f, 0xB3, 0.5f);
    vu->top = 0x000;
    vu1_mc_skin_continue(vu);
    CHECK_EQ(kicks.count, 2);

    uint32_t size;
    const uint32_t *tag = kicked(&kicks, 1, 0, &size);
    CHECK_EQ(size, 160u); /* tag + 3 x 3 qwords */
    CHECK_EQ(tag[0] & 0x7FFFu, 3u);
    /* vertex 0, blended to (1, 2, 2): Q = 1/2 */
    const uint32_t *st = kicked(&kicks, 1, 1, &size), *rgba = st + 4, *xyzf = st + 8;
    CHECK_EQ(vu1_float(st[0]), 1.0f);
    CHECK_EQ(vu1_float(st[1]), 0.5f);
    CHECK_EQ(vu1_float(st[2]), 0.5f);
    CHECK_EQ(rgba[0], 5u);
    CHECK_EQ(rgba[1], 5u);
    CHECK_EQ(rgba[2], 255u);
    CHECK_EQ(rgba[3], mode == 0x14 ? 20u : 40u);
    CHECK_EQ(xyzf[0], 2098u * 16);
    CHECK_EQ(xyzf[1], 2148u * 16);
    CHECK_EQ(xyzf[2], 1000u * 16);
    CHECK_EQ(xyzf[3], 110u * 16);
    /* vertex 2 stays where it is: Q = 1/4 */
    xyzf = kicked(&kicks, 1, 9, &size);
    CHECK_EQ(xyzf[0], 1998u * 16);
    CHECK_EQ(xyzf[1], 2048u * 16);
    CHECK_EQ(xyzf[3], 105u * 16);
    /* the batch now holds the blended position (w: 1 plus each bone's w), normal and float ST */
    vu1_vec pos = vu1_ld(vu, 0x001), nrm = vu1_ld(vu, 0x002);
    CHECK_EQ(pos.f[VX], 1.0f);
    CHECK_EQ(pos.f[VY], 2.0f);
    CHECK_EQ(pos.f[VZ], 2.0f);
    CHECK_EQ(pos.f[VW], 3.0f);
    CHECK_EQ(nrm.f[VZ], 1.0f);
    CHECK_EQ(nrm.f[VW], 1.0f);
    CHECK_EQ(vu1_ld(vu, 0x003).f[VX], 2.0f);
    CHECK_EQ(vu1_ld(vu, 0x004).f[VZ], 255.0f);
    free(vu);
    free(kicks.data);
}

/* The morph mode adds the sixth qword times 0x3E4 x (0.5) before the blend. */
static void test_morph(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    skin_camera(vu, 0x1E);
    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    for (uint32_t i = 0; i < 3; i++) {
        uint32_t v = 0x001 + 6 * i;
        put_vertex(vu, v, 0, 0, 2, 0xB2, 0.5f, 0xB3, 0.5f);
        put_vec(vu, v + 5, 2.0f * (float)i, 4, 0, 0);
    }
    vu->top = 0x000;
    vu1_mc_skin_continue(vu);
    CHECK_EQ(kicks.count, 2);
    uint32_t size;
    for (int i = 0; i < 3; i++) {
        const uint32_t *xyzf = kicked(&kicks, 1, 3 + 3 * i, &size);
        CHECK_EQ(xyzf[0], (2048u + 50u * (uint32_t)i) * 16); /* x = i: 100 i / 2 */
        CHECK_EQ(xyzf[1], 2148u * 16);                       /* y = 2 */
    }
    free(vu);
    free(kicks.data);
}

/*
 * A triangle with its second vertex past the +x plane: drawn with ADC set
 * and clipped (by the clip-test matrix) to a quadrilateral sent first.
 */
static void test_clip(void)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    skin_camera(vu, 0x10);
    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    put_vertex(vu, 0x001, 0, 0, 2, 0xB2, 0.5f, 0xB3, 0.5f);
    put_vertex(vu, 0x006, 40, 0, 2, 0xB2, 0.5f, 0xB3, 0.5f);
    put_vertex(vu, 0x00B, 0, 10, 2, 0xB2, 0.5f, 0xB3, 0.5f);
    vu->top = 0x000;
    vu1_mc_skin_continue(vu);

    CHECK_EQ(kicks.count, 4);
    uint32_t size;
    const uint32_t *xyzf = kicked(&kicks, 3, 9, &size);
    CHECK_EQ(xyzf[3] & 0x8000u, 0x8000u); /* ADC: the GS skips this triangle */
    const uint32_t *lone = kicked(&kicks, 1, 0, &size);
    CHECK_EQ(size, 16u);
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

/*
 * MC_SKIN_DISSOLVE's fade. Lit (0x10): every alpha times 0x3E4 w (0.5).
 * Morphed (0x14): the first vertex's too, but each later vertex's alpha is
 * times the w its previous vertex's last bone gave the position: bone 0xB3,
 * whose fourth row has w 1.5. The slot after the batch gets the next
 * colour, faded and still integer.
 */
static void test_dissolve(uint32_t mode)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    set_camera(vu, &dissolve_c, mode);
    put_vec(vu, bone_qw(0xB3) + 3, 0, 0, 0, 1.5f);
    int stride = mode == 0x14 ? 6 : 5;
    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    for (uint32_t i = 0; i < 4; i++) {
        uint32_t v = 0x001 + (uint32_t)stride * i;
        put_vertex(vu, v, (float)i, 0, 2, 0xB2, 0.5f, 0xB3, 0.5f);
        if (stride == 6)
            put_vec(vu, v + 5, 0, 0, 0, 0);
    }
    put_ints(vu, 0x001 + 3u * (uint32_t)stride + 3, 1, 2, 3, 100); /* after the batch */
    vu->top = 0x000;
    vu1_mc_skin_dissolve_continue(vu);
    CHECK_EQ(kicks.count, 2);
    uint32_t size;
    for (int i = 0; i < 3; i++) {
        const uint32_t *rgba = kicked(&kicks, 1, 2 + 3 * i, &size);
        CHECK_EQ(rgba[3], mode == 0x14 && i > 0 ? 60u : 20u);
        CHECK_EQ(rgba[2], 255u);
    }
    vu1_vec after = vu1_ld(vu, 0x001 + 3u * (uint32_t)stride + 3);
    CHECK_EQ(after.u[VX], 1u);
    CHECK_EQ(after.u[VZ], 3u);
    CHECK_EQ(after.u[VW], mode == 0x14 ? 150u : 50u);
    free(vu);
    free(kicks.data);
}

/*
 * A triangle facing away from the camera that crosses the +x plane, with
 * culling off (0x3F3 z): MC_SKIN clips it and sends the clipped polygon,
 * MC_SKIN_DISSOLVE culls it all the same.
 */
static void test_dissolve_culls(const struct vu1_translation *set, int expect_kicks)
{
    struct kick_log kicks;
    struct vu1 *vu = fresh_vu(&kicks);
    set_camera(vu, set, 0x10);
    put_ints(vu, 0x3F3, 0, 0, 1, 0);
    put_tag(vu, 0x000, 3, 0x5C, 3, 0x412, 0x200);
    put_vertex(vu, 0x001, 0, 0, 2, 0xB2, 0.5f, 0xB3, 0.5f);
    put_vertex(vu, 0x006, 0, 10, 2, 0xB2, 0.5f, 0xB3, 0.5f);
    put_vertex(vu, 0x00B, 40, 0, 2, 0xB2, 0.5f, 0xB3, 0.5f);
    vu->top = 0x000;
    set->cont(vu);
    CHECK_EQ(kicks.count, expect_kicks);
    free(vu);
    free(kicks.data);
}

int main(int argc, char **argv)
{
    test_blend(0x10);
    test_blend(0x14);
    test_morph();
    test_clip();
    test_dissolve(0x10);
    test_dissolve(0x14);
    test_dissolve_culls(&skin_c, 4);
    test_dissolve_culls(&dissolve_c, 2);
    if (argc > 1)
        for (size_t i = 0; i < sizeof(sets) / sizeof(sets[0]); i++)
            test_against_microcode(argv[1], &sets[i]);
    return check_finish("test_vu1_mc_skin");
}
