/*
 * The SDL_GPU backend against its oracle: each scene goes through the
 * translator into both the reference backend and the GPU backend, and every
 * render target and the displayed frame must agree within a tolerance.
 * Synthetic data only. Without a usable GPU device (CI) it skips (exit 77).
 */
#include "check.h"
#include "gif.h"
#include "gs_gpu.h"
#include "gs_ref.h"
#include "gs_regs.h"
#include "gs_translate.h"
#include "gs_vram.h"

#include <SDL3/SDL.h>

#include <stdlib.h>
#include <string.h>

#define SKIP 77

static SDL_GPUDevice *device;
static struct gs_translator t;
static struct gs_ref ref;
static struct gs_gpu *gpu;
static int live;

/* Feeds every translator callback to both backends. */
static void tee_draw(void *user, const struct gs_batch *b)
{
    (void)user;
    gs_ref_draw(&ref, b);
    gs_gpu_draw(gpu, b);
}

static void tee_transfer(void *user, const struct gs_transfer *x, const uint8_t *vram)
{
    (void)user;
    (void)vram;
    gs_ref_transfer(&ref, x);
    gs_gpu_transfer(gpu, x);
}

static void tee_vsync(void *user, const struct gs_display *d, const uint8_t *vram)
{
    (void)user;
    (void)vram;
    gs_ref_display(&ref, d->privregs);
    gs_gpu_display(gpu, d->privregs);
}

static void stop(void)
{
    if (!live)
        return;
    gs_gpu_destroy(gpu);
    gs_ref_free(&ref);
    gs_translator_free(&t);
    live = 0;
}

/* Frame at FBP 0, 64 pixels wide, CT32; scissor 64x64; no tests. */
static void start(void)
{
    stop();
    struct gs_sink sink = { NULL, tee_draw, tee_transfer, tee_vsync };
    if (gs_translator_init(&t, &sink) != 0)
        exit(1);
    gs_ref_init(&ref, t.vram);
    gpu = gs_gpu_create(device, t.vram);
    if (!gpu) {
        fprintf(stderr, "gs_gpu_create: %s\n", SDL_GetError());
        exit(1);
    }
    live = 1;
    gs_translator_write(&t, GS_FRAME_1, gs_frame(0, 1, GS_PSMCT32, 0));
    gs_translator_write(&t, GS_SCISSOR_1, gs_scissor(0, 63, 0, 63));
    gs_translator_write(&t, GS_TEST_1, 0);
    gs_translator_write(&t, GS_COLCLAMP, 1);
}

static void colour(unsigned r, unsigned g, unsigned b, unsigned a)
{
    gs_translator_write(&t, GS_RGBAQ, (uint64_t)r | (uint64_t)g << 8 | (uint64_t)b << 16 | (uint64_t)a << 24 | 0x3F800000ull << 32);
}

static void vertex(unsigned x, unsigned y, uint32_t z)
{
    gs_translator_write(&t, GS_XYZ2, (uint64_t)(x * 16) | (uint64_t)(y * 16) << 16 | (uint64_t)z << 32);
}

static void vertex_sub(unsigned x16, unsigned y16, uint32_t z)
{
    gs_translator_write(&t, GS_XYZ2, (uint64_t)x16 | (uint64_t)y16 << 16 | (uint64_t)z << 32);
}

static void uv(unsigned u, unsigned v)
{
    gs_translator_write(&t, GS_UV, (uint64_t)(u * 16) | (uint64_t)(v * 16) << 16);
}

static void rect(uint64_t prim, unsigned x0, unsigned y0, unsigned x1, unsigned y1, uint32_t z, unsigned r, unsigned g,
    unsigned b, unsigned a)
{
    gs_translator_write(&t, GS_PRIM, prim);
    colour(r, g, b, a);
    vertex(x0, y0, z);
    vertex(x1, y1, z);
}

static void textured_rect(int abe, unsigned x0, unsigned y0, unsigned x1, unsigned y1, unsigned u1, unsigned v1)
{
    gs_translator_write(&t, GS_PRIM, gs_prim(GS_PRIM_SPRITE, 0, 1, 0, abe, 1, 0));
    uv(0, 0);
    vertex(x0, y0, 0);
    uv(u1, v1);
    vertex(x1, y1, 0);
}

/* Uploads a CT32 image through the GIF, as the game would. */
static void upload(unsigned dbp, unsigned dbw, unsigned w, unsigned h, const uint32_t *px)
{
    static struct gif g;
    g.size = 0;
    gif_tag(&g, 4, 0, 0, 0, 0, 1, 0xE);
    gif_ad(&g, GS_BITBLTBUF, gs_bitbltbuf(dbp, dbw, GS_PSMCT32));
    gif_ad(&g, GS_TRXPOS, gs_trxpos(0, 0, 0, 0));
    gif_ad(&g, GS_TRXREG, gs_trxreg(w, h));
    gif_ad(&g, GS_TRXDIR, 0);
    gif_tag(&g, w * h / 4, 1, 0, 0, 2, 0, 0);
    for (unsigned i = 0; i < w * h; i += 2)
        gif_u64(&g, (uint64_t)px[i] | (uint64_t)px[i + 1] << 32);
    gs_translator_gif(&t, 3, g.data, g.size);
}

static void set_display(uint32_t fbp, unsigned w, unsigned h)
{
    uint64_t pmode = 1, dispfb = (uint64_t)fbp | (uint64_t)((w + 63) / 64) << 9, display = (uint64_t)(w - 1) << 32 | (uint64_t)(h - 1) << 44;
    memcpy(t.privregs + GS_PRIV_PMODE, &pmode, 8);
    memcpy(t.privregs + GS_PRIV_DISPFB1, &dispfb, 8);
    memcpy(t.privregs + GS_PRIV_DISPLAY1, &display, 8);
}

/*
 * Compares every target the reference drew with the GPU's. Alpha above 0x80
 * saturates on the GPU (gs_gpu_map.h). Returns the pixels differing by more
 * than tol in any channel; prints the first one.
 */
static int compare_targets(const char *scene, int tol)
{
    gs_translator_flush(&t);
    int bad = 0, targets = 0, exact = 0;
    long pixels = 0;
    for (int i = 0; i < GS_REF_TARGETS; i++) {
        const struct gs_ref_target *rt = &ref.colour[i];
        if (!rt->used)
            continue;
        uint8_t *g = NULL;
        int w = 0, h = 0;
        if (gs_gpu_read_target(gpu, rt->base, &g, &w, &h, NULL, NULL) != 0 || w != rt->width || h != rt->height) {
            fprintf(stderr, "%s: target %X missing on the GPU (%s)\n", scene, rt->base,
                gs_gpu_error(gpu) ? gs_gpu_error(gpu) : "no error");
            free(g);
            bad++;
            continue;
        }
        for (int p = 0; p < w * h; p++) {
            const uint8_t *a = rt->rgba + (size_t)p * 4, *b = g + (size_t)p * 4;
            int diff = 0;
            for (int c = 0; c < 4; c++) {
                int av = c == 3 && a[c] > 0x80 ? 0x80 : a[c];
                int d = av > b[c] ? av - b[c] : b[c] - av;
                diff = d > diff ? d : diff;
            }
            exact += diff == 0;
            pixels++;
            if (diff > tol) {
                if (!bad)
                    fprintf(stderr, "%s: target %X pixel (%d,%d): reference %02X%02X%02X%02X, GPU %02X%02X%02X%02X\n",
                        scene, rt->base, p % w, p / w, a[3], a[2], a[1], a[0], b[3], b[2], b[1], b[0]);
                bad++;
            }
        }
        free(g);
        targets++;
    }
    printf("%s: %d target(s), %ld pixels, %ld exact, %d beyond tolerance %d\n", scene, targets, pixels, (long)exact, bad,
        tol);
    CHECK_EQ(gs_gpu_get_stats(gpu)->errors, 0u);
    return bad;
}

static void scene_clear(void)
{
    start();
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 64, 64, 0, 10, 20, 30, 0x80);
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 5, 7, 20, 30, 0, 200, 100, 50, 0x30);
    CHECK_EQ(compare_targets("clear", 0), 0);
}

static void scene_triangles(void)
{
    start();
    /* Gouraud strip, then a flat triangle with sub-pixel vertices and a line. */
    gs_translator_write(&t, GS_PRIM, gs_prim(GS_PRIM_TRISTRIP, 1, 0, 0, 0, 0, 0));
    colour(0, 0, 0, 0x80);
    vertex(0, 0, 0);
    vertex(0, 64, 0);
    colour(255, 40, 0, 0x80);
    vertex(64, 0, 0);
    colour(10, 255, 90, 0x40);
    vertex(64, 64, 0);
    gs_translator_write(&t, GS_PRIM, gs_prim(GS_PRIM_TRIANGLE, 0, 0, 0, 0, 0, 0));
    colour(250, 250, 0, 0x80);
    vertex_sub(10 * 16 + 3, 5 * 16 + 9, 0);
    vertex_sub(40 * 16 + 11, 12 * 16 + 1, 0);
    vertex_sub(22 * 16 + 7, 50 * 16 + 13, 0);
    /* Gouraud and edge rules may round differently on a GPU: allow 2 levels, and a few edge pixels. */
    int bad = compare_targets("triangles", 2);
    CHECK(bad <= 8);
}

static void scene_textures(void)
{
    uint32_t tex[64], flat[16];
    for (unsigned i = 0; i < 64; i++)
        tex[i] = (i * 3) << 24 | (i * 10) << 16 | (255 - i * 4) << 8 | (i * 7);
    for (unsigned i = 0; i < 16; i++)
        flat[i] = 0x40C8C8C8u;

    start();
    upload(0x1000, 1, 8, 8, tex);
    /* DECAL, one texel per pixel, then scaled up 4x with REPEAT and with CLAMP. */
    gs_translator_write(&t, GS_TEX0_1, gs_tex0(0x1000, 1, GS_PSMCT32, 3, 3, 1, GS_TFX_DECAL, 0, 0));
    textured_rect(0, 0, 0, 8, 8, 8, 8);
    textured_rect(0, 8, 0, 40, 32, 8, 8);
    gs_translator_write(&t, GS_CLAMP_1, 1ull | 1ull << 2);
    textured_rect(0, 40, 0, 64, 24, 16, 16);
    /* REGION_REPEAT with a mask. */
    gs_translator_write(&t, GS_CLAMP_1, 3ull | 3ull << 2 | 3ull << 4 | 4ull << 14 | 3ull << 24 | 0ull << 34);
    textured_rect(0, 0, 40, 24, 64, 24, 24);

    /* MODULATE with tcc off, and HIGHLIGHT, over a flat texture. */
    gs_translator_write(&t, GS_CLAMP_1, 0);
    upload(0x1100, 1, 4, 4, flat);
    gs_translator_write(&t, GS_TEX0_1, gs_tex0(0x1100, 1, GS_PSMCT32, 2, 2, 0, GS_TFX_MODULATE, 0, 0));
    colour(0x40, 0x80, 0xFF, 0x60);
    textured_rect(0, 30, 40, 40, 50, 4, 4);
    gs_translator_write(&t, GS_TEX0_1, gs_tex0(0x1100, 1, GS_PSMCT32, 2, 2, 1, GS_TFX_HIGHLIGHT, 0, 0));
    colour(0x40, 0x20, 0x10, 0x30);
    textured_rect(0, 40, 40, 50, 50, 4, 4);
    CHECK_EQ(compare_targets("textures", 0), 0);
    CHECK_EQ(gs_gpu_get_stats(gpu)->bad_textures, 0u);
}

static void scene_clut_bilinear(void)
{
    start();
    /* T8 at 0x100 (16x16) with a CSM1 CT32 CLUT at 0x200; both backends decode it from GS memory. */
    for (int y = 0; y < 16; y++)
        for (int x = 0; x < 16; x++) {
            gs_vram_write(t.vram, 0x100, 2, GS_PSMT8, x, y, (uint32_t)((y * 16 + x) * 7 & 0xFF));
            gs_vram_write(t.vram, 0x200, 1, GS_PSMCT32, x, y,
                0x80000000u | (uint32_t)(x * 16) << 16 | (uint32_t)(y * 16) << 8 | (uint32_t)(x * y));
        }
    gs_translator_write(&t, GS_TEX0_1, gs_tex0(0x100, 2, GS_PSMT8, 4, 4, 1, GS_TFX_DECAL, 0x200, GS_PSMCT32));
    textured_rect(0, 0, 0, 32, 32, 16, 16);
    /* Bilinear, magnified: weights may round differently by a level. */
    gs_translator_write(&t, GS_TEX1_1, 1ull << 5);
    textured_rect(0, 32, 0, 64, 64, 8, 8);
    CHECK_EQ(compare_targets("clut+bilinear", 2), 0);
}

static void scene_palette_change(void)
{
    uint32_t pal[16];
    for (unsigned i = 0; i < 16; i++)
        pal[i] = 0x80000000u | i * 16;

    start();
    /* T4 at 0x100 with a CSM1 CT32 palette at 0x200, drawn again after its last entries change. */
    for (int y = 0; y < 16; y++)
        for (int x = 0; x < 16; x++)
            gs_vram_write(t.vram, 0x100, 2, GS_PSMT4, x, y, (uint32_t)x);
    upload(0x200, 1, 8, 2, pal);
    gs_translator_write(&t, GS_TEX0_1, gs_tex0(0x100, 2, GS_PSMT4, 4, 4, 1, GS_TFX_DECAL, 0x200, GS_PSMCT32));
    textured_rect(0, 0, 0, 16, 16, 16, 16);
    for (unsigned i = 8; i < 16; i++)
        pal[i] ^= 0x00FFFF00u;
    upload(0x200, 1, 8, 2, pal);
    textured_rect(0, 16, 0, 32, 16, 16, 16);
    CHECK_EQ(compare_targets("palette change", 0), 0);
}

/* The game streams a texture to a new address: no second decode, and an upload
 * over where it moved to still shows. */
static void scene_moved_texture(void)
{
    uint32_t tex[64];
    for (unsigned i = 0; i < 64; i++)
        tex[i] = 0x80000000u | i * 0x040201u;

    start();
    uint64_t before = gs_gpu_get_stats(gpu)->textures;
    for (unsigned i = 0; i < 2; i++) {
        uint32_t tbp = 0x1000 + i * 0x100;
        upload(tbp, 1, 8, 8, tex);
        gs_translator_write(&t, GS_TEX0_1, gs_tex0(tbp, 1, GS_PSMCT32, 3, 3, 1, GS_TFX_DECAL, 0, 0));
        textured_rect(0, (int)i * 16, 0, (int)i * 16 + 8, 8, 8, 8);
    }
    CHECK_EQ(compare_targets("moved texture", 0), 0);
    CHECK_EQ(gs_gpu_get_stats(gpu)->textures - before, 1u);
    for (unsigned i = 0; i < 64; i++)
        tex[i] ^= 0x00FFFFFFu;
    upload(0x1100, 1, 8, 8, tex);
    textured_rect(0, 32, 0, 40, 8, 8, 8);
    CHECK_EQ(compare_targets("moved texture changed", 0), 0);
}

static void scene_blend(void)
{
    static const uint64_t modes[] = {
        0 | 1 << 2 | 0 << 4 | 1 << 6,                 /* (Cs - Cd) * As + Cd */
        0 | 2 << 2 | 2 << 4 | 1 << 6 | 0x40ull << 32, /* Cs * FIX + Cd */
        1 | 0 << 2 | 1 << 4 | 0 << 6,                 /* (Cd - Cs) * Ad + Cs */
        2 | 0 << 2 | 0 << 4 | 1 << 6,                 /* Cd - Cs * As */
        0 | 1 << 2 | 2 << 4 | 2 << 6 | 0x60ull << 32, /* (Cs - Cd) * FIX */
        1 | 2 << 2 | 1 << 4 | 0 << 6,                 /* Cd * Ad + Cs */
    };
    start();
    /* A background with varied alpha for the Ad modes. */
    gs_translator_write(&t, GS_PRIM, gs_prim(GS_PRIM_TRISTRIP, 1, 0, 0, 0, 0, 0));
    colour(60, 120, 180, 0x00);
    vertex(0, 0, 0);
    vertex(0, 64, 0);
    colour(200, 30, 90, 0x80);
    vertex(64, 0, 0);
    vertex(64, 64, 0);
    for (unsigned i = 0; i < sizeof(modes) / sizeof(modes[0]); i++) {
        gs_translator_write(&t, GS_ALPHA_1, modes[i]);
        rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 1, 0, 0), i * 10, 0, i * 10 + 8, 64, 0, 100, 150, 40, 0x50);
    }
    /* Factors above 0x80 (up to 255/128) in additive and subtractive blends. */
    gs_translator_write(&t, GS_ALPHA_1, 0 | 2 << 2 | 0 << 4 | 1 << 6); /* Cs * As + Cd */
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 1, 0, 0), 0, 24, 64, 32, 0, 60, 50, 40, 0xFF);
    gs_translator_write(&t, GS_ALPHA_1, 2 | 0 << 2 | 2 << 4 | 1 << 6 | 0xC0ull << 32); /* Cd - Cs * FIX */
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 1, 0, 0), 0, 40, 64, 48, 0, 33, 21, 11, 0x80);
    /* PABE: blended where alpha >= 0x80, written plain below. */
    gs_translator_write(&t, GS_ALPHA_1, modes[0]);
    gs_translator_write(&t, GS_PABE, 1);
    gs_translator_write(&t, GS_PRIM, gs_prim(GS_PRIM_TRISTRIP, 1, 0, 0, 1, 0, 0));
    colour(255, 255, 255, 0x40);
    vertex(0, 56, 0);
    vertex(0, 64, 0);
    colour(255, 255, 255, 0xC0);
    vertex(64, 56, 0);
    vertex(64, 64, 0);
    /* Blending rounds (GPU) instead of flooring (reference); Gouraud alpha adds a level. */
    int bad = compare_targets("blend", 2);
    CHECK(bad <= 8);
}

/* COLCLAMP off: adding 255 takes one away, in either order, as the shadow volumes count faces. */
static void scene_wrap(void)
{
    start();
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 64, 64, 0, 0, 0, 0, 0x80);
    gs_translator_write(&t, GS_ALPHA_1, 0 | 2 << 2 | 2 << 4 | 1 << 6 | 0x80ull << 32); /* Cs + Cd */
    gs_translator_write(&t, GS_COLCLAMP, 0);
    uint64_t prim = gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 1, 0, 0);
    rect(prim, 0, 0, 32, 64, 0, 255, 255, 255, 0x80);
    rect(prim, 16, 0, 48, 64, 0, 1, 1, 1, 0x80);
    rect(prim, 24, 0, 32, 64, 0, 1, 1, 1, 0x80);
    CHECK_EQ(compare_targets("wrap", 0), 0);
}

/*
 * A feedback blend, as the game's temporal glow does: 200 small-weight blends
 * of one colour into a target. The GS floors each blend, which stops the
 * converge well short of the colour; a GPU's rounding blend unit would get
 * much closer, so this needs the shader's floor bias.
 */
static void scene_feedback(void)
{
    start();
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 64, 64, 0, 200, 30, 120, 0x80);
    gs_translator_write(&t, GS_ALPHA_1, gs_alpha(0, 1, 0, 1, 0)); /* (Cs - Cd) * As + Cd */
    for (int i = 0; i < 200; i++)
        rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 1, 0, 0), 0, 0, 32, 64, 0, 50, 220, 120, 0x03);
    /*
     * (Cd - Cs) * FIX + Cs. The source term Cs * (1 - FIX) must stay above
     * half a level for the bias to fit in the shader's clamped output, so
     * no channel here is below 22 (see GS_GPU_BIAS_NONE).
     */
    gs_translator_write(&t, GS_ALPHA_1, gs_alpha(1, 0, 2, 0, 0x7D));
    for (int i = 0; i < 200; i++)
        rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 1, 0, 0), 32, 0, 64, 64, 0, 50, 220, 60, 0x80);
    CHECK_EQ(compare_targets("feedback", 1), 0);
}

static void scene_depth(void)
{
    start();
    gs_translator_write(&t, GS_ZBUF_1, 4 | (uint64_t)(GS_PSMZ24 & 0xF) << 24); /* ZBP 4, Z24 */
    gs_translator_write(&t, GS_TEST_1, 1ull << 16 | 2ull << 17);              /* ZTE, GEQUAL */
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 32, 32, 100, 255, 0, 0, 0x80);
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 32, 32, 50, 0, 255, 0, 0x80);
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 16, 16, 48, 48, 200, 0, 0, 255, 0x80);
    /* GREATER against a sloped triangle. */
    gs_translator_write(&t, GS_TEST_1, 1ull << 16 | 3ull << 17);
    gs_translator_write(&t, GS_PRIM, gs_prim(GS_PRIM_TRIANGLE, 0, 0, 0, 0, 0, 0));
    colour(255, 255, 0, 0x80);
    vertex(0, 40, 0);
    vertex(64, 40, 400);
    vertex(0, 64, 400);
    /* Writes off: the test still applies. */
    gs_translator_write(&t, GS_ZBUF_1, 4 | (uint64_t)(GS_PSMZ24 & 0xF) << 24 | 1ull << 32);
    gs_translator_write(&t, GS_TEST_1, 1ull << 16 | 2ull << 17);
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 64, 64, 150, 255, 0, 255, 0x80);
    /* The slope's interpolated depth may land a step differently at the crossing. */
    int bad = compare_targets("depth", 0);
    CHECK(bad <= 8);
}

static void scene_alpha_tests(void)
{
    start();
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 64, 64, 0, 20, 20, 20, 0x80);
    gs_translator_write(&t, GS_ZBUF_1, 4 | (uint64_t)(GS_PSMZ24 & 0xF) << 24);
    /* Alpha test GEQUAL 0x40 with each AFAIL, on a gradient of alpha. */
    for (unsigned afail = 0; afail < 4; afail++) {
        uint64_t test = 1 | 5ull << 1 | 0x40ull << 4 | (uint64_t)afail << 12 | 1ull << 16 | 2ull << 17;
        gs_translator_write(&t, GS_TEST_1, test);
        gs_translator_write(&t, GS_PRIM, gs_prim(GS_PRIM_TRISTRIP, 1, 0, 0, 0, 0, 0));
        colour(200, 100, 50, 0x00);
        vertex(afail * 16, 0, 10);
        vertex(afail * 16 + 15, 0, 10);
        colour(200, 100, 50, 0x80);
        vertex(afail * 16, 32, 10);
        vertex(afail * 16 + 15, 32, 10);
    }
    /* A second layer whose depth test sees which failures wrote depth. */
    gs_translator_write(&t, GS_TEST_1, 1ull << 16 | 3ull << 17); /* GREATER */
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 64, 64, 5, 0, 0, 255, 0x80);
    int bad = compare_targets("alpha tests", 0);
    CHECK(bad <= 16); /* Gouraud alpha at the threshold rows */
}

static void scene_masks_scissor_fog(void)
{
    start();
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 64, 64, 0, 10, 20, 30, 0x10);
    gs_translator_write(&t, GS_FRAME_1, gs_frame(0, 1, GS_PSMCT32, 0xFF00FF00u));
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 32, 32, 0, 200, 210, 220, 0x70);
    gs_translator_write(&t, GS_FRAME_1, gs_frame(0, 1, GS_PSMCT32, 0));
    gs_translator_write(&t, GS_SCISSOR_1, gs_scissor(36, 50, 4, 20));
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 32, 0, 64, 32, 0, 90, 90, 255, 0x80);
    gs_translator_write(&t, GS_SCISSOR_1, gs_scissor(0, 63, 0, 63));
    /* Fog from vertex FOG values, and FBA. */
    gs_translator_write(&t, GS_FOGCOL, 0x2080F0);
    gs_translator_write(&t, GS_FBA_1, 1);
    gs_translator_write(&t, GS_PRIM, gs_prim(GS_PRIM_SPRITE, 0, 0, 1, 0, 0, 0));
    colour(255, 0, 0, 0x20);
    gs_translator_write(&t, GS_XYZF2, (uint64_t)(0 * 16) | (uint64_t)(40 * 16) << 16 | 0x40ull << 56);
    gs_translator_write(&t, GS_XYZF2, (uint64_t)(64 * 16) | (uint64_t)(64 * 16) << 16 | 0x40ull << 56);
    CHECK_EQ(compare_targets("masks+scissor+fog", 0), 0);
}

static void scene_render_targets(void)
{
    start();
    gs_translator_write(&t, GS_PRIM, gs_prim(GS_PRIM_TRISTRIP, 1, 0, 0, 0, 0, 0));
    colour(0, 0, 0, 0x80);
    vertex(0, 0, 0);
    vertex(0, 64, 0);
    colour(255, 128, 64, 0x20);
    vertex(64, 0, 0);
    vertex(64, 64, 0);
    /* Sample the target just drawn into a second one at FBP 16, half size. */
    gs_translator_write(&t, GS_FRAME_1, gs_frame(16, 1, GS_PSMCT32, 0));
    gs_translator_write(&t, GS_TEX0_1, gs_tex0(0, 1, GS_PSMCT32, 6, 6, 1, GS_TFX_DECAL, 0, 0));
    textured_rect(0, 0, 0, 32, 32, 64, 64);
    /* And read a target while drawing into it (a copy is sampled), blended. */
    gs_translator_write(&t, GS_FRAME_1, gs_frame(0, 1, GS_PSMCT32, 0));
    gs_translator_write(&t, GS_ALPHA_1, gs_alpha(0, 2, 2, 1, 0x40));
    textured_rect(1, 32, 32, 64, 64, 32, 32);
    /* CT24 target alpha comes back through TEXA. */
    gs_translator_write(&t, GS_FRAME_1, gs_frame(32, 1, GS_PSMCT24, 0));
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 64, 64, 0, 40, 50, 60, 0x80);
    gs_translator_write(&t, GS_FRAME_1, gs_frame(16, 1, GS_PSMCT32, 0));
    gs_translator_write(&t, GS_TEXA, 0x30ull | 0x70ull << 32);
    gs_translator_write(&t, GS_TEX0_1, gs_tex0(32 * 32, 1, GS_PSMCT24, 6, 6, 1, GS_TFX_DECAL, 0, 0));
    textured_rect(0, 32, 0, 64, 32, 32, 32);

    /* An upload over a target replaces what it shows there. */
    uint32_t px[4] = { 0x80010203u, 0x80010203u, 0x80010203u, 0x80010203u };
    upload(0, 1, 2, 2, px);
    int bad = compare_targets("render targets", 2);
    CHECK(bad <= 8);
    CHECK(gs_gpu_get_stats(gpu)->rt_textures >= 3);
    CHECK(gs_gpu_get_stats(gpu)->rt_refreshes >= 1);
}

static void scene_date(void)
{
    start();
    /* Left half alpha 0x80 (bit 7 set), right half 0x10. */
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 32, 64, 0, 10, 10, 10, 0x80);
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 32, 0, 64, 64, 0, 10, 10, 10, 0x10);
    gs_translator_write(&t, GS_TEST_1, 1ull << 14); /* DATE, DATM 0: only where bit 7 is clear */
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 64, 32, 0, 255, 0, 0, 0x80);
    gs_translator_write(&t, GS_TEST_1, 1ull << 14 | 1ull << 15); /* DATM 1 */
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 32, 64, 64, 0, 0, 255, 0, 0x00);
    CHECK_EQ(compare_targets("date", 0), 0);
}

static void scene_display(void)
{
    start();
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 64, 64, 0, 10, 20, 30, 0x00);
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 8, 8, 16, 16, 0, 250, 20, 30, 0x40);
    set_display(0, 64, 48);
    gs_translator_vsync(&t, 0);
    uint8_t *frame = NULL;
    int w = 0, h = 0;
    CHECK_EQ(gs_gpu_read_frame(gpu, &frame, &w, &h), 0);
    CHECK_EQ(w, ref.frame_width);
    CHECK_EQ(h, ref.frame_height);
    if (frame && w == ref.frame_width && h == ref.frame_height)
        CHECK(memcmp(frame, ref.frame, (size_t)w * h * 4) == 0);
    free(frame);

    /* Nothing drawn at FBP 2: the frame comes from GS memory. */
    gs_vram_write(t.vram, 2 * 32, 1, GS_PSMCT32, 1, 1, 0x00112233u);
    set_display(2, 16, 8);
    gs_translator_vsync(&t, 0);
    CHECK_EQ(gs_gpu_read_frame(gpu, &frame, &w, &h), 0);
    CHECK_EQ(w, 16);
    CHECK_EQ(h, 8);
    if (frame && w == ref.frame_width && h == ref.frame_height)
        CHECK(memcmp(frame, ref.frame, (size_t)w * h * 4) == 0);
    free(frame);

    /* A wider screen mode at the same FBP shows its own target (#6413). */
    gs_translator_write(&t, GS_FRAME_1, gs_frame(0, 2, GS_PSMCT32, 0));
    rect(gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), 0, 0, 64, 64, 0, 40, 50, 60, 0x80);
    set_display(0, 128, 64);
    gs_translator_vsync(&t, 0);
    CHECK_EQ(gs_gpu_read_frame(gpu, &frame, &w, &h), 0);
    CHECK_EQ(w, ref.frame_width);
    CHECK_EQ(h, ref.frame_height);
    if (frame && w == ref.frame_width && h == ref.frame_height)
        CHECK(memcmp(frame, ref.frame, (size_t)w * h * 4) == 0);
    free(frame);
}

int main(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
        SDL_ClearError(); /* headless: the GPU device may still work */
    device = gs_gpu_create_device(0);
    if (!device) {
        printf("test_gs_gpu: skipped, no GPU device: %s\n", SDL_GetError());
        SDL_Quit();
        return SKIP;
    }
    printf("test_gs_gpu: driver %s\n", SDL_GetGPUDeviceDriver(device));

    scene_clear();
    scene_triangles();
    scene_textures();
    scene_clut_bilinear();
    scene_palette_change();
    scene_moved_texture();
    scene_blend();
    scene_wrap();
    scene_feedback();
    scene_depth();
    scene_alpha_tests();
    scene_masks_scissor_fog();
    scene_render_targets();
    scene_date();
    scene_display();
    stop();
    SDL_DestroyGPUDevice(device);
    SDL_Quit();
    return check_finish("test_gs_gpu");
}
