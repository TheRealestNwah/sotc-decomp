/* GPU backend state mapping and vertex conversion (no GPU or SDL needed). */
#include "check.h"
#include "gs_gpu_map.h"
#include "gs_regs.h"
#include "gs_translate.h"

#include <string.h>

/* A pipe drawing into a 64x64 CT32 target with no tests and no blending. */
static struct gs_pipe plain(void)
{
    struct gs_pipe p;
    memset(&p, 0, sizeof(p));
    p.scissor[1] = 63;
    p.scissor[3] = 63;
    p.fbw = 1;
    p.fpsm = GS_PSMCT32;
    p.ztest = GS_CMP_ALWAYS;
    p.atest = GS_CMP_ALWAYS;
    p.colclamp = 1;
    return p;
}

static void test_alpha_encoding(void)
{
    int ok = 1;
    for (uint32_t a = 0; a <= 0x80; a++)
        if (gs_gpu_alpha_decode(gs_gpu_alpha_encode(a)) != a)
            ok = 0;
    CHECK(ok);
    CHECK_EQ(gs_gpu_alpha_encode(0x80), 255);
    CHECK_EQ(gs_gpu_alpha_encode(0xFF), 255); /* saturates */
    CHECK_EQ(gs_gpu_alpha_encode(0), 0);
}

static void test_plain(void)
{
    struct gs_pipe p = plain();
    struct gs_gpu_plan plan;
    gs_gpu_plan(&p, 64, 1024, &plan);
    CHECK_EQ(plan.passes, 1);
    CHECK_EQ(plan.pass[0].state.write_mask, 0xF);
    CHECK_EQ(plan.pass[0].state.blend, 0);
    CHECK_EQ(plan.pass[0].state.depth, 0);
    CHECK_EQ(plan.depth, 0);
    CHECK_EQ(plan.pass[0].frag.select, 0u);
    CHECK_EQ(plan.scissor[0], 0);
    CHECK_EQ(plan.scissor[2], 64);
    CHECK_EQ(plan.scissor[3], 64);
    CHECK_EQ(plan.approximations, 0u);

    /* Scissor past the target is clamped; one entirely outside draws nothing. */
    p.scissor[0] = 10;
    p.scissor[1] = 200;
    p.scissor[2] = 4;
    p.scissor[3] = 2000;
    gs_gpu_plan(&p, 64, 1024, &plan);
    CHECK_EQ(plan.scissor[0], 10);
    CHECK_EQ(plan.scissor[1], 4);
    CHECK_EQ(plan.scissor[2], 54);
    CHECK_EQ(plan.scissor[3], 1020);
    p.scissor[0] = 100;
    gs_gpu_plan(&p, 64, 1024, &plan);
    CHECK_EQ(plan.passes, 0);
}

static void test_blend(void)
{
    struct gs_pipe p = plain();
    struct gs_gpu_plan plan;

    /* (Cs - Cd) * As + Cd: the usual alpha blend. */
    gs_blend_map(0ull | 1ull << 2 | 0ull << 4 | 1ull << 6, &p.blend);
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].state.blend, 1);
    CHECK_EQ(plan.pass[0].state.src, GS_GPU_SRC_ALPHA);
    CHECK_EQ(plan.pass[0].state.dst, GS_GPU_ONE_MINUS_SRC_ALPHA);
    CHECK_EQ(plan.pass[0].state.op, GS_BO_ADD);

    /* (Cs - 0) * FIX + Cd: additive with a constant. */
    gs_blend_map(0ull | 2ull << 2 | 2ull << 4 | 1ull << 6 | 0x40ull << 32, &p.blend);
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].state.src, GS_GPU_CONSTANT);
    CHECK_EQ(plan.pass[0].state.dst, GS_GPU_ONE);
    CHECK(plan.blend_constant == 0.5f);

    /* COLCLAMP off, Cs + Cd: the sum wraps, so it goes through the accumulation target. */
    gs_blend_map(0ull | 2ull << 2 | 2ull << 4 | 1ull << 6 | 0x80ull << 32, &p.blend);
    p.colclamp = 0;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].state.wrap, 1);
    CHECK_EQ(plan.pass[0].state.src, GS_GPU_ONE);
    p.colclamp = 1;

    /* (Cd - Cs) * Ad + Cs, constant above 0x80 saturating. */
    gs_blend_map(1ull | 0ull << 2 | 1ull << 4 | 0ull << 6 | 0xC0ull << 32, &p.blend);
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].state.src, GS_GPU_ONE_MINUS_DST_ALPHA);
    CHECK_EQ(plan.pass[0].state.dst, GS_GPU_DST_ALPHA);
    CHECK(plan.blend_constant == 1.0f);

    /* (0 - Cd) * As + Cd... reverse subtract shapes map to the op. */
    gs_blend_map(2ull | 1ull << 2 | 0ull << 4 | 1ull << 6, &p.blend);
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].state.blend, 1);
    CHECK_EQ(plan.pass[0].state.op, p.blend.op);

    /* Floor bias: by the source factor, reversed for a reverse subtract, none without blending. */
    gs_blend_map(0ull | 1ull << 2 | 0ull << 4 | 1ull << 6, &p.blend);
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].frag.blend_bias, (uint32_t)GS_GPU_BIAS_SRC_ALPHA);
    gs_blend_map(1ull | 0ull << 2 | 2ull << 4 | 0ull << 6 | 0xC0ull << 32, &p.blend); /* Cs*(1-FIX) + Cd*FIX */
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].frag.blend_bias, (uint32_t)GS_GPU_BIAS_ONE_MINUS_CONSTANT);
    CHECK_EQ(plan.pass[0].frag.blend_fix, 0x80u);
    gs_blend_map(1ull | 0ull << 2 | 0ull << 4 | 2ull << 6, &p.blend); /* (Cd - Cs) * As */
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].frag.blend_bias, (uint32_t)(GS_GPU_BIAS_SRC_ALPHA | GS_GPU_BIAS_REVERSE));
    gs_blend_map(2ull | 1ull << 2 | 1ull << 4 | 1ull << 6, &p.blend); /* Cd * (1 - Ad): source factor zero */
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].frag.blend_bias, (uint32_t)GS_GPU_BIAS_NONE);

    /* Added to Cd with a factor that may pass 1.0: the shader multiplies. */
    gs_blend_map(0ull | 2ull << 2 | 0ull << 4 | 1ull << 6, &p.blend); /* Cs * As + Cd */
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].state.src, GS_GPU_ONE);
    CHECK_EQ(plan.pass[0].frag.flags & (GS_GPU_F_SCALE_ALPHA | GS_GPU_F_SCALE_FIX), (uint32_t)GS_GPU_F_SCALE_ALPHA);
    CHECK_EQ(plan.pass[0].frag.blend_bias, (uint32_t)GS_GPU_BIAS_NONE);
    gs_blend_map(2ull | 0ull << 2 | 2ull << 4 | 1ull << 6 | 0xC0ull << 32, &p.blend); /* Cd - Cs * FIX */
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].state.src, GS_GPU_ONE);
    CHECK_EQ(plan.pass[0].frag.flags & (GS_GPU_F_SCALE_ALPHA | GS_GPU_F_SCALE_FIX), (uint32_t)GS_GPU_F_SCALE_FIX);
    CHECK_EQ(plan.pass[0].frag.blend_fix, 0xC0u);
    CHECK_EQ(plan.pass[0].frag.blend_bias, (uint32_t)GS_GPU_BIAS_REVERSE);

    /* PABE: blended above 0x80, written plain below. */
    gs_blend_map(0ull | 1ull << 2 | 0ull << 4 | 1ull << 6, &p.blend);
    p.pabe = 1;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.passes, 2);
    CHECK_EQ(plan.pass[0].frag.select, (uint32_t)GS_GPU_SEL_PABE_HIGH);
    CHECK_EQ(plan.pass[0].state.blend, 1);
    CHECK_EQ(plan.pass[1].frag.select, (uint32_t)GS_GPU_SEL_PABE_LOW);
    CHECK_EQ(plan.pass[1].state.blend, 0);
    CHECK_EQ(plan.pass[1].state.src, 0);
    CHECK_EQ(plan.pass[0].frag.blend_bias, (uint32_t)GS_GPU_BIAS_SRC_ALPHA);
    CHECK_EQ(plan.pass[1].frag.blend_bias, 0u);
}

static void test_masks(void)
{
    struct gs_pipe p = plain();
    struct gs_gpu_plan plan;
    p.fbmsk = 0xFF000000u;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].state.write_mask, GS_GPU_WRITE_R | GS_GPU_WRITE_G | GS_GPU_WRITE_B);
    CHECK_EQ(plan.approximations, 0u);

    p.fbmsk = 0x0000FF0Fu; /* green masked, red partly */
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].state.write_mask, GS_GPU_WRITE_R | GS_GPU_WRITE_B | GS_GPU_WRITE_A);
    CHECK(plan.approximations & GS_GPU_APPROX_FBMSK);

    p.fbmsk = 0;
    p.fpsm = GS_PSMCT24;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[0].state.write_mask, 0x7);

    /* Everything masked and no depth: nothing to draw. */
    p.fbmsk = 0xFFFFFFFFu;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.passes, 0);

    /* CT16 rounds colours in the shader. */
    p = plain();
    p.fpsm = GS_PSMCT16;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK(plan.pass[0].frag.flags & GS_GPU_F_QUANT_RGB);
    CHECK(plan.pass[0].frag.flags & GS_GPU_F_QUANT_A);
}

static void test_depth(void)
{
    struct gs_pipe p = plain();
    struct gs_gpu_plan plan;
    p.ztest = GS_CMP_GEQUAL;
    p.zwrite = 1;
    p.zpsm = GS_PSMZ24;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.depth, 1);
    CHECK_EQ(plan.pass[0].state.depth, 1);
    CHECK_EQ(plan.pass[0].state.depth_cmp, GS_CMP_GEQUAL);
    CHECK_EQ(plan.pass[0].state.depth_write, 1);

    /* Writing depth with the test off still binds the depth target. */
    p.ztest = GS_CMP_ALWAYS;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.depth, 1);
    CHECK_EQ(plan.pass[0].state.depth_cmp, GS_CMP_ALWAYS);

    /* Depth only (all colour masked) still draws. */
    p.fbmsk = 0xFFFFFFFFu;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.passes, 1);
    CHECK_EQ(plan.pass[0].state.write_mask, 0);
}

static void test_alpha_test(void)
{
    struct gs_pipe p = plain();
    struct gs_gpu_plan plan;
    p.ztest = GS_CMP_GEQUAL;
    p.zwrite = 1;
    p.atest = GS_CMP_GEQUAL;
    p.aref = 0x40;

    p.afail = 0; /* KEEP: failures discarded */
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.passes, 1);
    CHECK_EQ(plan.pass[0].frag.select, (uint32_t)GS_GPU_SEL_ATEST_PASS);
    CHECK_EQ(plan.pass[0].frag.atest, (uint32_t)GS_CMP_GEQUAL);
    CHECK_EQ(plan.pass[0].frag.aref, 0x40u);

    p.afail = 1; /* FB_ONLY */
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.passes, 2);
    CHECK_EQ(plan.pass[1].frag.select, (uint32_t)GS_GPU_SEL_ATEST_FAIL);
    CHECK_EQ(plan.pass[1].state.depth_write, 0);
    CHECK_EQ(plan.pass[1].state.write_mask, 0xF);

    p.afail = 2; /* ZB_ONLY */
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.passes, 2);
    CHECK_EQ(plan.pass[1].state.depth_write, 1);
    CHECK_EQ(plan.pass[1].state.write_mask, 0);

    p.afail = 3; /* RGB_ONLY */
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.pass[1].state.depth_write, 0);
    CHECK_EQ(plan.pass[1].state.write_mask, 0x7);

    /* NEVER with KEEP draws nothing; with FB_ONLY only the failure pass. */
    p.atest = GS_CMP_NEVER;
    p.afail = 0;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.passes, 0);
    p.afail = 1;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK_EQ(plan.passes, 1);
    CHECK_EQ(plan.pass[0].frag.select, (uint32_t)GS_GPU_SEL_ATEST_FAIL);
}

static void test_fragment_flags(void)
{
    struct gs_pipe p = plain();
    struct gs_gpu_plan plan;
    p.tme = 1;
    p.tcc = 1;
    p.tfx = GS_TFX_HIGHLIGHT;
    p.tex1 = 1ull << 5;
    p.clamp = 2ull | 1ull << 2 | 3ull << 4 | 7ull << 14 | 5ull << 24 | 9ull << 34;
    p.texa = 0x20ull | 1ull << 15 | 0x70ull << 32;
    p.fge = 1;
    p.fogcol = 0x123456;
    p.date = 1;
    p.datm = 1;
    gs_gpu_plan(&p, 64, 64, &plan);
    const struct gs_gpu_frag *f = &plan.pass[0].frag;
    CHECK_EQ(f->flags, (uint32_t)(GS_GPU_F_TME | GS_GPU_F_TCC | GS_GPU_F_BILINEAR | GS_GPU_F_FGE | GS_GPU_F_DATE
                                   | GS_GPU_F_DATM));
    CHECK_EQ(f->tfx, (uint32_t)GS_TFX_HIGHLIGHT);
    CHECK_EQ(f->wms, 2u);
    CHECK_EQ(f->wmt, 1u);
    CHECK_EQ(f->minu, 3u);
    CHECK_EQ(f->maxu, 7u);
    CHECK_EQ(f->minv, 5u);
    CHECK_EQ(f->maxv, 9u);
    CHECK_EQ(f->texa, 0x20u | 0x70u << 8 | 1u << 16);
    CHECK_EQ(f->fogcol, 0x123456u);
    CHECK_EQ(plan.snapshot, 1);

    gs_gpu_plan_texture(&plan, 256, 128, 1, GS_PSMCT24);
    CHECK_EQ(plan.pass[0].frag.tex_width, 256u);
    CHECK_EQ(plan.pass[0].frag.tex_height, 128u);
    CHECK(plan.pass[0].frag.flags & GS_GPU_F_FROM_TARGET);
    CHECK_EQ(plan.pass[0].frag.target_kind, (uint32_t)GS_GPU_KIND_CT24);
    gs_gpu_plan_texture(&plan, 8, 8, 0, GS_PSMT8);
    CHECK(!(plan.pass[0].frag.flags & GS_GPU_F_FROM_TARGET));

    /* FBA would change the source-alpha blend factor, so it is dropped and flagged. */
    p = plain();
    p.fba = 1;
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK(plan.pass[0].frag.flags & GS_GPU_F_FBA);
    gs_blend_map(0ull | 1ull << 2 | 0ull << 4 | 1ull << 6, &p.blend);
    gs_gpu_plan(&p, 64, 64, &plan);
    CHECK(!(plan.pass[0].frag.flags & GS_GPU_F_FBA));
    CHECK(plan.approximations & GS_GPU_APPROX_FBA_BLEND);
}

static void test_vertices(void)
{
    struct gs_pipe p = plain();
    struct gs_vertex v[3];
    struct gs_gpu_vertex o[3];
    memset(v, 0, sizeof(v));
    v[0].x = 10.0f;
    v[0].y = 20.25f;
    v[0].z = 0x800000;
    v[0].s = 0.5f;
    v[0].t = 0.25f;
    v[0].q = 2.0f;
    v[0].r = 1;
    v[0].g = 2;
    v[0].b = 3;
    v[0].a = 0x80;
    v[0].fog = 0x7F;
    v[1].z = 0xFFFFFFFFu;
    v[2].z = 0x12345;

    p.zpsm = GS_PSMZ24;
    gs_gpu_vertices(&p, v, 3, o);
    CHECK(o[0].x == 10.5f);
    CHECK(o[0].y == 20.75f);
    CHECK(o[0].z == 0.5f);
    CHECK(o[1].z == (float)(0xFFFFFF / 16777216.0)); /* clamped to the format's maximum */
    CHECK(o[0].s == 0.5f && o[0].t == 0.25f && o[0].q == 2.0f);
    CHECK(o[0].r == 1 && o[0].g == 2 && o[0].b == 3 && o[0].a == 0x80 && o[0].fog == 0x7F);
    CHECK(o[2].z * 16777216.0f == (float)0x12345); /* Z24 values are exact */

    p.zpsm = GS_PSMZ16;
    gs_gpu_vertices(&p, v, 3, o);
    CHECK(o[0].z == (float)(0xFFFF / 65536.0));
    p.zpsm = GS_PSMZ32;
    gs_gpu_vertices(&p, v, 3, o);
    CHECK(o[0].z == (float)(0x800000 / 4294967296.0));
    CHECK(o[1].z <= 1.0f);
    CHECK_EQ(gs_gpu_depth_bits(GS_PSMZ16S), 16u);
}

static void test_block_ranges(void)
{
    /* A 640-wide CT32 buffer: 10 pages a row of 32 lines. */
    struct gs_gpu_blocks a = gs_gpu_block_range(0, 10, GS_PSMCT32, 0, 640, 32);
    CHECK_EQ(a.first, 0u);
    CHECK_EQ(a.end, 320u);
    /* Rows 32..63 are the next row of pages. */
    struct gs_gpu_blocks b = gs_gpu_block_range(0, 10, GS_PSMCT32, 32, 64, 1);
    CHECK_EQ(b.first, 320u);
    CHECK(!gs_gpu_blocks_overlap(a, b));
    /* A 128x128 T4 texture fits one page; one starting mid-page may spill. */
    struct gs_gpu_blocks c = gs_gpu_block_range(0x2000, 2, GS_PSMT4, 0, 128, 128);
    CHECK_EQ(c.end - c.first, 32u);
    CHECK_EQ(gs_gpu_block_range(0x2001, 2, GS_PSMT4, 0, 128, 128).end, 0x2041u);
    /* Past the end of memory: everything. */
    struct gs_gpu_blocks d = gs_gpu_block_range(0x3FE0, 10, GS_PSMCT32, 0, 640, 64);
    CHECK(d.first == 0 && d.end == 0x4000);
    struct gs_gpu_blocks none = gs_gpu_block_range(0, 1, GS_PSMCT32, 0, 64, 0);
    CHECK(!gs_gpu_blocks_overlap(none, d));
}

int main(void)
{
    test_block_ranges();
    test_alpha_encoding();
    test_plain();
    test_blend();
    test_masks();
    test_depth();
    test_alpha_test();
    test_fragment_flags();
    test_vertices();
    return check_finish("test_gs_gpu_map");
}
