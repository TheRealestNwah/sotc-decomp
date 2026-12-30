#include "gs_gpu_map.h"

#include <string.h>

#include "gs_regs.h"

uint8_t gs_gpu_alpha_encode(uint32_t a)
{
    if (a > 0x80)
        a = 0x80;
    return (uint8_t)((a * 255 + 64) / 128);
}

uint8_t gs_gpu_alpha_decode(uint8_t stored)
{
    return (uint8_t)(((uint32_t)stored * 128 + 127) / 255);
}

unsigned gs_gpu_depth_bits(unsigned zpsm)
{
    switch (zpsm) {
    case GS_PSMZ32:
        return 32;
    case GS_PSMZ24:
        return 24;
    default:
        return 16;
    }
}

static uint8_t factor(unsigned f, unsigned c_source)
{
    static const uint8_t c[3][2] = {
        { GS_GPU_SRC_ALPHA, GS_GPU_ONE_MINUS_SRC_ALPHA },
        { GS_GPU_DST_ALPHA, GS_GPU_ONE_MINUS_DST_ALPHA },
        { GS_GPU_CONSTANT, GS_GPU_ONE_MINUS_CONSTANT },
    };
    switch (f) {
    case GS_BF_ZERO:
        return GS_GPU_ZERO;
    case GS_BF_ONE:
        return GS_GPU_ONE;
    case GS_BF_C:
        return c[c_source < 3 ? c_source : 2][0];
    default:
        return c[c_source < 3 ? c_source : 2][1];
    }
}

/* Colour channels the frame mask leaves writable. Bytes only partly masked are written (and flagged). */
static uint8_t write_mask(const struct gs_pipe *p, unsigned *approx)
{
    uint8_t mask = 0;
    for (int i = 0; i < 4; i++) {
        uint32_t byte = (p->fbmsk >> (8 * i)) & 0xFF;
        if (byte != 0xFF)
            mask |= (uint8_t)(1u << i);
        if (byte != 0 && byte != 0xFF)
            *approx |= GS_GPU_APPROX_FBMSK;
    }
    if (p->fpsm == GS_PSMCT24)
        mask &= (uint8_t)~GS_GPU_WRITE_A;
    return mask;
}

static int keeps_output(const struct gs_gpu_state *s)
{
    return s->write_mask != 0 || (s->depth && s->depth_write);
}

static void add_pass(struct gs_gpu_plan *out, const struct gs_gpu_state *s, const struct gs_gpu_frag *f)
{
    if (!keeps_output(s) || out->passes >= GS_GPU_MAX_PASSES)
        return;
    out->pass[out->passes].state = *s;
    out->pass[out->passes].frag = *f;
    out->passes++;
}

/* Adds a pass, split in two when PABE decides per pixel whether to blend. */
static void add_blend_passes(struct gs_gpu_plan *out, const struct gs_pipe *p, struct gs_gpu_state s,
    struct gs_gpu_frag f)
{
    if (!s.blend || !p->pabe) {
        add_pass(out, &s, &f);
        return;
    }
    f.select |= GS_GPU_SEL_PABE_HIGH;
    add_pass(out, &s, &f);
    f.select = (f.select & ~(uint32_t)(3 << 2)) | GS_GPU_SEL_PABE_LOW;
    s.blend = 0;
    s.src = s.dst = s.op = 0;
    add_pass(out, &s, &f);
}

static uint32_t bias_code(uint8_t factor)
{
    switch (factor) {
    case GS_GPU_ONE:
        return GS_GPU_BIAS_ONE;
    case GS_GPU_SRC_ALPHA:
        return GS_GPU_BIAS_SRC_ALPHA;
    case GS_GPU_ONE_MINUS_SRC_ALPHA:
        return GS_GPU_BIAS_ONE_MINUS_SRC_ALPHA;
    case GS_GPU_CONSTANT:
        return GS_GPU_BIAS_CONSTANT;
    case GS_GPU_ONE_MINUS_CONSTANT:
        return GS_GPU_BIAS_ONE_MINUS_CONSTANT;
    default:
        return GS_GPU_BIAS_NONE;
    }
}

/* Sets each blending pass's floor bias (see GS_GPU_BIAS_NONE). */
static void plan_bias(const struct gs_pipe *p, struct gs_gpu_plan *out)
{
    for (int i = 0; i < out->passes; i++) {
        struct gs_gpu_pass *ps = &out->pass[i];
        if (!ps->state.blend)
            continue;
        /*
         * A factor above 0x80 means more than the source colour, which a blend
         * unit can't do. When the destination's factor is one, the shader does
         * the multiply (and floors as the GS does, so no bias).
         */
        int by_alpha = ps->state.src == GS_GPU_SRC_ALPHA;
        if (ps->state.dst == GS_GPU_ONE && ps->state.op != GS_BO_SUBTRACT
            && (by_alpha || (ps->state.src == GS_GPU_CONSTANT && p->blend.fix > 0x80))) {
            ps->frag.flags |= by_alpha ? GS_GPU_F_SCALE_ALPHA : GS_GPU_F_SCALE_FIX;
            ps->frag.blend_bias = ps->state.op == GS_BO_REVERSE_SUBTRACT ? GS_GPU_BIAS_REVERSE : GS_GPU_BIAS_NONE;
            ps->frag.blend_fix = p->blend.fix;
            ps->state.src = GS_GPU_ONE;
            continue;
        }
        uint32_t code = bias_code(ps->state.src);
        if (code && ps->state.op == GS_BO_REVERSE_SUBTRACT)
            code |= GS_GPU_BIAS_REVERSE;
        ps->frag.blend_bias = code;
        ps->frag.blend_fix = p->blend.fix > 0x80 ? 0x80 : p->blend.fix;
        /*
         * COLCLAMP off wraps the sum modulo 256, so adding 255 takes one away
         * (how the shadow volumes count their faces). A UNORM target clamps.
         * shortcut: only Cs + Cd wraps; other blends clamp, until one needs it.
         */
        if (!p->colclamp && ps->state.op == GS_BO_ADD && ps->state.dst == GS_GPU_ONE
            && (ps->state.src == GS_GPU_ONE || (ps->state.src == GS_GPU_CONSTANT && p->blend.fix == 0x80))) {
            ps->state.wrap = 1;
            ps->state.src = GS_GPU_ONE;
            ps->frag.blend_bias = GS_GPU_BIAS_NONE;
        }
    }
}

void gs_gpu_plan(const struct gs_pipe *p, int target_width, int target_height, struct gs_gpu_plan *out)
{
    memset(out, 0, sizeof(*out));

    int x0 = p->scissor[0], x1 = p->scissor[1], y0 = p->scissor[2], y1 = p->scissor[3];
    if (x1 > target_width - 1)
        x1 = target_width - 1;
    if (y1 > target_height - 1)
        y1 = target_height - 1;
    out->scissor[0] = x0;
    out->scissor[1] = y0;
    out->scissor[2] = x1 >= x0 ? x1 - x0 + 1 : 0;
    out->scissor[3] = y1 >= y0 ? y1 - y0 + 1 : 0;
    if (!out->scissor[2] || !out->scissor[3])
        return;

    struct gs_gpu_state s;
    memset(&s, 0, sizeof(s));
    s.topology = p->topology;
    s.write_mask = write_mask(p, &out->approximations);
    if (p->ztest != GS_CMP_ALWAYS || p->zwrite) {
        out->depth = 1;
        s.depth = 1;
        s.depth_cmp = p->ztest;
        s.depth_write = p->zwrite ? 1 : 0;
    }
    int src_alpha_blend = 0;
    if (p->blend.enable) {
        s.blend = 1;
        s.src = factor(p->blend.src, p->blend.c_source);
        s.dst = factor(p->blend.dst, p->blend.c_source);
        s.op = p->blend.op;
        out->blend_constant = p->blend.fix >= 0x80 ? 1.0f : (float)p->blend.fix / 128.0f;
        src_alpha_blend = p->blend.c_source == GS_BC_SRC_ALPHA && (p->blend.src >= GS_BF_C || p->blend.dst >= GS_BF_C);
    }

    struct gs_gpu_frag f;
    memset(&f, 0, sizeof(f));
    if (p->tme) {
        f.flags |= GS_GPU_F_TME;
        if (p->tcc)
            f.flags |= GS_GPU_F_TCC;
        if (GS_FIELD(p->tex1, 5, 1))
            f.flags |= GS_GPU_F_BILINEAR;
        f.tfx = p->tfx;
        f.wms = GS_FIELD(p->clamp, 0, 2);
        f.wmt = GS_FIELD(p->clamp, 2, 2);
        f.minu = GS_FIELD(p->clamp, 4, 10);
        f.maxu = GS_FIELD(p->clamp, 14, 10);
        f.minv = GS_FIELD(p->clamp, 24, 10);
        f.maxv = GS_FIELD(p->clamp, 34, 10);
        f.texa = GS_FIELD(p->texa, 0, 8) | GS_FIELD(p->texa, 32, 8) << 8 | GS_FIELD(p->texa, 15, 1) << 16;
    }
    if (p->fge) {
        f.flags |= GS_GPU_F_FGE;
        f.fogcol = p->fogcol & 0xFFFFFF;
    }
    /* The output alpha is also the source-alpha blend factor, so FBA and CT16's alpha rounding can't change it. */
    if (p->fba) {
        if (src_alpha_blend)
            out->approximations |= GS_GPU_APPROX_FBA_BLEND;
        else
            f.flags |= GS_GPU_F_FBA;
    }
    if (p->fpsm == GS_PSMCT16 || p->fpsm == GS_PSMCT16S) {
        f.flags |= GS_GPU_F_QUANT_RGB;
        if (!src_alpha_blend)
            f.flags |= GS_GPU_F_QUANT_A;
        if (p->blend.enable)
            out->approximations |= GS_GPU_APPROX_CT16_BLEND;
    }
    if (p->date) {
        f.flags |= GS_GPU_F_DATE;
        if (p->datm)
            f.flags |= GS_GPU_F_DATM;
        out->snapshot = 1;
    }
    f.atest = p->atest;
    f.aref = p->aref;

    if (p->atest == GS_CMP_ALWAYS) {
        add_blend_passes(out, p, s, f);
        plan_bias(p, out);
        return;
    }
    /* Fragments that pass the alpha test draw with the full state. */
    if (p->atest != GS_CMP_NEVER) {
        struct gs_gpu_frag pass = f;
        pass.select = GS_GPU_SEL_ATEST_PASS;
        add_blend_passes(out, p, s, pass);
    }
    /* Failures still write what TEST.AFAIL keeps. */
    struct gs_gpu_state fail = s;
    switch (p->afail) {
    case 0: /* KEEP */
        plan_bias(p, out);
        return;
    case 1: /* FB_ONLY */
        fail.depth_write = 0;
        break;
    case 2: /* ZB_ONLY */
        fail.write_mask = 0;
        break;
    default: /* RGB_ONLY */
        fail.write_mask &= (uint8_t)~GS_GPU_WRITE_A;
        fail.depth_write = 0;
        break;
    }
    if (!fail.write_mask) {
        fail.blend = 0;
        fail.src = fail.dst = fail.op = 0;
    }
    f.select = GS_GPU_SEL_ATEST_FAIL;
    add_blend_passes(out, p, fail, f);
    plan_bias(p, out);
}

void gs_gpu_plan_texture(struct gs_gpu_plan *plan, int width, int height, int from_target, unsigned psm)
{
    for (int i = 0; i < plan->passes; i++) {
        struct gs_gpu_frag *f = &plan->pass[i].frag;
        f->tex_width = (uint32_t)width;
        f->tex_height = (uint32_t)height;
        f->flags &= ~(uint32_t)GS_GPU_F_FROM_TARGET;
        f->target_kind = GS_GPU_KIND_CT32;
        if (from_target) {
            f->flags |= GS_GPU_F_FROM_TARGET;
            f->target_kind = psm == GS_PSMCT32 ? GS_GPU_KIND_CT32 : psm == GS_PSMCT24 ? GS_GPU_KIND_CT24 : GS_GPU_KIND_CT16;
        }
    }
}

void gs_gpu_vertices(const struct gs_pipe *p, const struct gs_vertex *in, uint32_t count, struct gs_gpu_vertex *out)
{
    unsigned bits = gs_gpu_depth_bits(p->zpsm);
    double zmax = bits == 32 ? 4294967295.0 : (double)((1u << bits) - 1);
    double scale = 1.0 / (bits == 32 ? 4294967296.0 : (double)(1u << bits));
    for (uint32_t i = 0; i < count; i++) {
        const struct gs_vertex *v = &in[i];
        struct gs_gpu_vertex *o = &out[i];
        double z = (double)v->z;
        o->x = v->x + 0.5f;
        o->y = v->y + 0.5f;
        o->z = (float)((z > zmax ? zmax : z) * scale);
        o->s = v->s;
        o->t = v->t;
        o->q = v->q;
        o->r = v->r;
        o->g = v->g;
        o->b = v->b;
        o->a = v->a;
        o->fog = v->fog;
        o->pad[0] = o->pad[1] = o->pad[2] = 0;
    }
}

struct gs_gpu_blocks gs_gpu_block_range(uint32_t bp, uint32_t bw, unsigned psm, int y, int width, int height)
{
    struct gs_gpu_blocks b = { 0, 0 };
    int page_w = 64, page_h = 32;

    if (width <= 0 || height <= 0)
        return b;
    if (psm == GS_PSMT8) {
        page_w = 128;
        page_h = 64;
    } else if (psm == GS_PSMT4) {
        page_w = 128;
        page_h = 128;
    } else if (psm == GS_PSMCT16 || psm == GS_PSMCT16S || psm == GS_PSMZ16 || psm == GS_PSMZ16S) {
        page_h = 64;
    }
    if (width < (int)bw * 64)
        width = (int)bw * 64;
    uint32_t per_row = (uint32_t)(width + page_w - 1) / (uint32_t)page_w;
    b.first = bp + (uint32_t)(y / page_h) * per_row * 32;
    b.end = bp + (uint32_t)((y + height - 1) / page_h + 1) * per_row * 32;
    if (bp % 32)
        b.end += 32; /* a buffer that starts inside a page spills into the next */
    if (b.end > 0x4000) {
        b.first = 0;
        b.end = 0x4000;
    }
    return b;
}

int gs_gpu_blocks_overlap(struct gs_gpu_blocks a, struct gs_gpu_blocks b)
{
    return a.first < b.end && b.first < a.end;
}
