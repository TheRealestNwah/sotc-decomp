/*
 * The API-independent half of the SDL_GPU backend (gs_gpu.c): turns a draw
 * batch's pipeline key into GPU state and shader uniforms, and its vertices
 * into the vertex buffer layout. It needs no SDL and no GPU, so it is unit
 * tested in every build (tests/test_gs_gpu_map.c).
 *
 * Conventions the GPU backend keeps, chosen so fixed-function blending
 * matches the reference backend (gs_ref.c):
 *
 * - Colour targets are RGBA8 UNORM. RGB is the GS value / 255; alpha is
 *   min(A, 0x80) / 0x80, so a stored alpha is directly the GS blend factor
 *   Ad / 128 and a shader's output alpha the factor As / 128. Alpha above
 *   0x80 saturates in the target (docs/render-translator.md lists this).
 * - Depth is GS Z / 2^bits for the ZBUF format (32, 24 or 16 bits), so
 *   Z24 and Z16 values are exact in a 32-bit float depth buffer.
 * - The GS samples pixels at integer coordinates and a GPU at pixel centres,
 *   so vertices move by half a pixel.
 *
 * GS features with no fixed-function form are split into passes: a failing
 * alpha test that still writes something (TEST.AFAIL other than KEEP) and
 * per-pixel blend enable (PABE) each draw the batch twice, with the fragment
 * shader keeping only the fragments that belong to each pass.
 */
#ifndef SOTC_PORT_RENDER_GS_GPU_MAP_H
#define SOTC_PORT_RENDER_GS_GPU_MAP_H

#include <stdint.h>

#include "gs_translate.h"

/* Blend factors as a GPU names them. */
enum gs_gpu_factor {
    GS_GPU_ZERO,
    GS_GPU_ONE,
    GS_GPU_SRC_ALPHA,
    GS_GPU_ONE_MINUS_SRC_ALPHA,
    GS_GPU_DST_ALPHA,
    GS_GPU_ONE_MINUS_DST_ALPHA,
    GS_GPU_CONSTANT,
    GS_GPU_ONE_MINUS_CONSTANT
};

enum { GS_GPU_WRITE_R = 1, GS_GPU_WRITE_G = 2, GS_GPU_WRITE_B = 4, GS_GPU_WRITE_A = 8 };

/*
 * Fixed-function state of one pass; the pipeline cache key (byte-comparable,
 * no padding holes). Colour blending is `src * src_factor op dst * dst_factor`;
 * alpha is never blended (the GS writes the source alpha).
 */
struct gs_gpu_state {
    uint8_t topology;   /* enum gs_topology */
    uint8_t blend;      /* 0: write the source colour */
    uint8_t src, dst;   /* enum gs_gpu_factor */
    uint8_t op;         /* enum gs_blend_op */
    uint8_t write_mask; /* GS_GPU_WRITE_* */
    uint8_t depth;      /* 1: a depth target is bound and tested */
    uint8_t depth_cmp;  /* enum gs_compare, GS Z and GPU depth both grow away from the viewer */
    uint8_t depth_write;
    uint8_t wrap;       /* 1: add into a float target, resolved modulo 256 (COLCLAMP off) */
    uint8_t pad[2];
};

/* Fragment shader flags (struct gs_gpu_frag.flags). */
enum {
    GS_GPU_F_TME = 1u << 0,
    GS_GPU_F_TCC = 1u << 1,
    GS_GPU_F_FGE = 1u << 2,
    GS_GPU_F_BILINEAR = 1u << 3,
    GS_GPU_F_FROM_TARGET = 1u << 4, /* the texture is a colour target (alpha stored / 128) */
    GS_GPU_F_FBA = 1u << 5,
    GS_GPU_F_QUANT_RGB = 1u << 6,   /* CT16 target: keep 5 bits per channel */
    GS_GPU_F_QUANT_A = 1u << 7,     /* CT16 target: alpha to 0 or 0x80 */
    GS_GPU_F_DATE = 1u << 8,
    GS_GPU_F_DATM = 1u << 9,
    /* The shader multiplies the colour by the blend factor itself (see plan_bias). */
    GS_GPU_F_SCALE_ALPHA = 1u << 10, /* by the output alpha, which may pass 0x80 */
    GS_GPU_F_SCALE_FIX = 1u << 11    /* by blend_fix, which may pass 0x80 */
};

/* Which fragments a pass keeps (struct gs_gpu_frag.select). */
enum {
    GS_GPU_SEL_ATEST_PASS = 1, /* bits 0-1: 1 keep alpha-test passes, 2 keep failures */
    GS_GPU_SEL_ATEST_FAIL = 2,
    GS_GPU_SEL_PABE_HIGH = 1 << 2, /* bits 2-3: 1 keep alpha >= 0x80, 2 keep alpha < 0x80 */
    GS_GPU_SEL_PABE_LOW = 2 << 2
};

/*
 * The blend factor the source colour is multiplied by, for the floor bias
 * (struct gs_gpu_frag.blend_bias, bits 0-3; bit 4 set for a reverse
 * subtract). The GS floors ((A - B) * C >> 7) + D where a GPU's blend unit
 * rounds; the shader moves the source term down (up for reverse subtract) by
 * 0.49 levels, divided by this factor, so the GPU's rounding gives the floor.
 * Feedback blends (the game's temporal glow) drift tens of levels without it.
 * A source factor of zero or of destination alpha can't carry the bias, nor
 * can a source term below half a level (the moved colour would be negative,
 * and the target's UNORM output clamps it): those round.
 */
enum {
    GS_GPU_BIAS_NONE,
    GS_GPU_BIAS_ONE,
    GS_GPU_BIAS_SRC_ALPHA,
    GS_GPU_BIAS_ONE_MINUS_SRC_ALPHA,
    GS_GPU_BIAS_CONSTANT,
    GS_GPU_BIAS_ONE_MINUS_CONSTANT,
    GS_GPU_BIAS_REVERSE = 1 << 4
};

/* Target kinds when sampling a colour target (struct gs_gpu_frag.target_kind). */
enum { GS_GPU_KIND_CT32, GS_GPU_KIND_CT24, GS_GPU_KIND_CT16 };

/* Fragment uniforms, laid out as the FragmentUniforms cbuffer in shaders/gs_draw.hlsl. */
struct gs_gpu_frag {
    uint32_t tex_width, tex_height, wms, wmt;
    uint32_t minu, maxu, minv, maxv;
    uint32_t flags, tfx, atest, aref;
    uint32_t select, fogcol, texa, target_kind;
    uint32_t blend_bias, blend_fix, pad[2]; /* GS_GPU_BIAS_*, ALPHA.FIX (at most 0x80 unless F_SCALE_FIX) */
};

/* Vertex buffer layout (four attributes, see gs_gpu.c). */
struct gs_gpu_vertex {
    float x, y, z; /* pixels at the GPU's pixel centres; depth in [0, 1] */
    float s, t, q;
    uint8_t r, g, b, a;
    uint8_t fog, pad[3];
};

#define GS_GPU_MAX_PASSES 4

struct gs_gpu_pass {
    struct gs_gpu_state state;
    struct gs_gpu_frag frag;
};

/* Ways a batch differs from the reference backend on a GPU (counted by gs_gpu). */
enum {
    GS_GPU_APPROX_FBMSK = 1,     /* a frame mask that isn't whole bytes: bytes partly masked are written */
    GS_GPU_APPROX_FBA_BLEND = 2, /* FBA with a source-alpha blend: alpha stored unforced */
    GS_GPU_APPROX_CT16_BLEND = 4 /* CT16 target with blending: quantised before the blend, not after */
};

struct gs_gpu_plan {
    int passes; /* 0 when nothing would be written */
    struct gs_gpu_pass pass[GS_GPU_MAX_PASSES];
    float blend_constant;      /* ALPHA.FIX / 128, at most 1 */
    int scissor[4];            /* x, y, width, height in target pixels; width or height 0 draws nothing */
    int depth;                 /* the batch needs its depth target */
    int snapshot;              /* the shader reads the target as it was before the batch (DATE) */
    unsigned approximations;   /* GS_GPU_APPROX_* */
};

/*
 * Plans a batch drawn into a target of the given size. The texture fields of
 * each pass's uniforms (size, FROM_TARGET, target_kind) are left for
 * gs_gpu_plan_texture once the backend knows where the texture comes from.
 */
void gs_gpu_plan(const struct gs_pipe *p, int target_width, int target_height, struct gs_gpu_plan *out);

/* Fills the texture fields of every pass. from_target: the texture is a colour target of storage mode psm. */
void gs_gpu_plan_texture(struct gs_gpu_plan *plan, int width, int height, int from_target, unsigned psm);

/* Converts a batch's vertices for a pipe (its ZBUF format scales depth). */
void gs_gpu_vertices(const struct gs_pipe *p, const struct gs_vertex *in, uint32_t count, struct gs_gpu_vertex *out);

/* GS alpha <-> a colour target's stored UNORM8 alpha. */
uint8_t gs_gpu_alpha_encode(uint32_t a);
uint8_t gs_gpu_alpha_decode(uint8_t stored);

/* GS memory blocks (256 bytes) [first, end). */
struct gs_gpu_blocks {
    uint32_t first, end;
};

/*
 * The blocks a rectangle of a buffer may touch: the whole pages of rows y to
 * y + height - 1, `width` pixels from the buffer's left edge. Errs on the
 * large side, and gives all of memory when the range would wrap.
 */
struct gs_gpu_blocks gs_gpu_block_range(uint32_t bp, uint32_t bw, unsigned psm, int y, int width, int height);
int gs_gpu_blocks_overlap(struct gs_gpu_blocks a, struct gs_gpu_blocks b);

/* Bits of depth for a ZBUF storage mode (32, 24 or 16). */
unsigned gs_gpu_depth_bits(unsigned zpsm);

#endif
