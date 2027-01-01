#include "gs_gpu.h"

#include <SDL3/SDL.h>

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gs_gpu_map.h"
#include "gs_gpu_shaders.h"
#include "gs_regs.h"
#include "gs_vram.h"

/* Same target size and TEXA as the reference backend (gs_ref.c). */
#define TARGET_HEIGHT 1024
#define RAW_TEXA (0x80ull << 32)
#define MAX_TARGETS 32
#define MAX_TEXTURES 512
#define FLUSH_VERTICES (1u << 20)
#define FLUSH_STAGING (64u << 20)
#define STAGING_ALIGN 512 /* D3D12's texture placement alignment */

static const SDL_GPUTextureFormat COLOUR_FORMAT = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
static const SDL_GPUTextureFormat WRAP_FORMAT = SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT;

struct target {
    int used;
    uint32_t base, fbw;
    unsigned psm;
    int width, height;
    SDL_GPUTexture *tex;
    SDL_GPUTexture *snapshot; /* colour targets: a copy for DATE and for sampling the target being drawn */
    SDL_GPUTexture *wrap;     /* colour targets: where COLCLAMP-off draws add up, until resolved */
};

struct texture_entry {
    int used;
    struct gs_tex_regs key;
    int stale; /* a transfer wrote over what it was decoded from */
    struct gs_gpu_blocks data, clut; /* where that is; clut empty for direct colour */
    uint64_t hash; /* of those blocks when it was decoded */
    int width, height;
    SDL_GPUTexture *tex;
};

/* A texture the cache no longer uses, for the next one of its size: creating
 * one costs far more than uploading into one. */
struct spare {
    SDL_GPUTexture *tex;
    int width, height;
};

#define MAX_SPARES 512

struct pipeline_entry {
    struct gs_gpu_state key;
    SDL_GPUGraphicsPipeline *pipeline;
};

enum { OP_DRAW, OP_DEPTH_LOAD, OP_FRAME };

/* One recorded GPU operation, replayed in order by gs_gpu_flush. */
struct op {
    int kind;
    int colour, depth; /* target indices; depth -1 for none */
    SDL_GPUGraphicsPipeline *pipeline;
    SDL_GPUTexture *texture; /* a texture decoded from GS memory, or NULL */
    int tex_target;          /* or a colour target sampled as a texture, or -1 */
    int snapshot;            /* copy the colour target to its snapshot first */
    int wrap;                /* draws into the colour target's wrap texture */
    struct gs_gpu_frag frag;
    SDL_Rect scissor;
    float blend_constant;
    uint32_t first, count;
    SDL_GPUTexture *source;  /* OP_DEPTH_LOAD: R32_FLOAT depth values */
    int fx, fy, fw, fh;      /* OP_FRAME: region of the colour target shown */
};

struct upload {
    uint32_t offset; /* into the staging bytes */
    SDL_GPUTexture *texture;
    int x, y, w, h;
};

struct gs_gpu {
    SDL_GPUDevice *device;
    const uint8_t *vram;

    SDL_GPUShader *draw_vs, *draw_ps, *fullscreen_vs, *depth_ps, *wrap_ps;
    SDL_GPUGraphicsPipeline *depth_load, *wrap_resolve;
    SDL_GPUSampler *sampler;
    SDL_GPUTexture *dummy;
    SDL_GPUTextureFormat depth_format;

    struct pipeline_entry *pipelines;
    int pipeline_count, pipeline_cap;

    struct target colour[MAX_TARGETS], depth[MAX_TARGETS];
    struct texture_entry textures[MAX_TEXTURES];
    /* spares can be uploaded into at once; retired ones may be in recorded
     * draws, which run after the uploads, so they wait for the next flush. */
    struct spare spares[MAX_SPARES], retired[MAX_SPARES];
    int spare_count, retired_count;
    int next_texture;

    /* Recorded since the last flush. */
    struct gs_gpu_vertex *vertices;
    uint32_t vertex_count, vertex_cap;
    struct op *ops;
    int op_count, op_cap;
    struct upload *uploads;
    int upload_count, upload_cap;
    uint8_t *staging; /* pixels to upload at the next flush, one transfer buffer for all */
    int staging_size, staging_cap;
    SDL_GPUTexture **release; /* textures to release once the flush is submitted */
    int release_count, release_cap;

    /* Kept from flush to flush and cycled: creating a buffer costs far more
     * than filling one. */
    SDL_GPUBuffer *vertex_buffer;
    SDL_GPUTransferBuffer *upload_buffer;
    uint32_t vertex_buffer_size, upload_buffer_size;

    SDL_GPUFence *fence; /* the last submission */
    SDL_GPUTexture *frame;
    int frame_width, frame_height;

    struct gs_gpu_stats stats;
    char error[256];
};

static void fail(struct gs_gpu *gpu, const char *what)
{
    gpu->stats.errors++;
    if (!gpu->error[0])
        snprintf(gpu->error, sizeof(gpu->error), "%s: %s", what, SDL_GetError());
}

const char *gs_gpu_error(const struct gs_gpu *gpu)
{
    return gpu->error[0] ? gpu->error : NULL;
}

const struct gs_gpu_stats *gs_gpu_get_stats(const struct gs_gpu *gpu)
{
    return &gpu->stats;
}

static int grow(void **array, int *cap, int need, size_t size)
{
    if (need <= *cap)
        return 0;
    int n = *cap ? *cap : 64;
    while (n < need)
        n *= 2;
    void *p = realloc(*array, (size_t)n * size);
    if (!p)
        return -1;
    *array = p;
    *cap = n;
    return 0;
}

static void release_later(struct gs_gpu *gpu, SDL_GPUTexture *tex)
{
    if (!tex)
        return;
    if (grow((void **)&gpu->release, &gpu->release_cap, gpu->release_count + 1, sizeof(*gpu->release)) != 0) {
        /* Out of memory: waiting for the GPU makes releasing now safe. */
        SDL_WaitForGPUIdle(gpu->device);
        SDL_ReleaseGPUTexture(gpu->device, tex);
        return;
    }
    gpu->release[gpu->release_count++] = tex;
}

/* ---- device and shaders ---- */

SDL_GPUShaderFormat gs_gpu_shader_formats(void)
{
    return SDL_GPU_SHADERFORMAT_DXIL;
}

SDL_GPUDevice *gs_gpu_create_device(int debug)
{
    return SDL_CreateGPUDevice(gs_gpu_shader_formats(), debug != 0, NULL);
}

static SDL_GPUShader *make_shader(struct gs_gpu *gpu, const unsigned char *code, size_t size, const char *entry,
    SDL_GPUShaderStage stage, uint32_t samplers, uint32_t uniforms)
{
    SDL_GPUShaderCreateInfo info;
    memset(&info, 0, sizeof(info));
    info.code_size = size;
    info.code = code;
    info.entrypoint = entry;
    info.format = SDL_GPU_SHADERFORMAT_DXIL;
    info.stage = stage;
    info.num_samplers = samplers;
    info.num_uniform_buffers = uniforms;
    SDL_GPUShader *s = SDL_CreateGPUShader(gpu->device, &info);
    if (!s)
        fail(gpu, entry);
    return s;
}

static SDL_GPUTexture *make_texture(struct gs_gpu *gpu, SDL_GPUTextureFormat format, SDL_GPUTextureUsageFlags usage,
    int width, int height)
{
    SDL_GPUTextureCreateInfo info;
    memset(&info, 0, sizeof(info));
    info.type = SDL_GPU_TEXTURETYPE_2D;
    info.format = format;
    info.usage = usage;
    info.width = (Uint32)width;
    info.height = (Uint32)height;
    info.layer_count_or_depth = 1;
    info.num_levels = 1;
    info.sample_count = SDL_GPU_SAMPLECOUNT_1;
    SDL_GPUTexture *t = SDL_CreateGPUTexture(gpu->device, &info);
    if (!t)
        fail(gpu, "SDL_CreateGPUTexture");
    return t;
}

/* Queues a copy of w*h pixels (bpp bytes each, tightly packed) into tex, done at the start of the next flush. */
static int queue_upload(struct gs_gpu *gpu, SDL_GPUTexture *tex, int x, int y, int w, int h, int bpp,
    const void *pixels)
{
    size_t size = (size_t)w * h * bpp;
    int offset = (gpu->staging_size + STAGING_ALIGN - 1) & ~(STAGING_ALIGN - 1);
    if (grow((void **)&gpu->uploads, &gpu->upload_cap, gpu->upload_count + 1, sizeof(*gpu->uploads)) != 0
        || grow((void **)&gpu->staging, &gpu->staging_cap, offset + (int)size, 1) != 0) {
        fail(gpu, "out of memory");
        return -1;
    }
    memcpy(gpu->staging + offset, pixels, size);
    gpu->staging_size = offset + (int)size;
    struct upload *u = &gpu->uploads[gpu->upload_count++];
    u->offset = (uint32_t)offset;
    u->texture = tex;
    u->x = x;
    u->y = y;
    u->w = w;
    u->h = h;
    return 0;
}

static struct op *new_op(struct gs_gpu *gpu, int kind)
{
    if (grow((void **)&gpu->ops, &gpu->op_cap, gpu->op_count + 1, sizeof(*gpu->ops)) != 0)
        return NULL;
    struct op *op = &gpu->ops[gpu->op_count++];
    memset(op, 0, sizeof(*op));
    op->kind = kind;
    op->depth = -1;
    op->tex_target = -1;
    return op;
}

static SDL_GPUBlendFactor blend_factor(uint8_t f)
{
    static const SDL_GPUBlendFactor map[] = {
        [GS_GPU_ZERO] = SDL_GPU_BLENDFACTOR_ZERO,
        [GS_GPU_ONE] = SDL_GPU_BLENDFACTOR_ONE,
        [GS_GPU_SRC_ALPHA] = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
        [GS_GPU_ONE_MINUS_SRC_ALPHA] = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
        [GS_GPU_DST_ALPHA] = SDL_GPU_BLENDFACTOR_DST_ALPHA,
        [GS_GPU_ONE_MINUS_DST_ALPHA] = SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA,
        [GS_GPU_CONSTANT] = SDL_GPU_BLENDFACTOR_CONSTANT_COLOR,
        [GS_GPU_ONE_MINUS_CONSTANT] = SDL_GPU_BLENDFACTOR_ONE_MINUS_CONSTANT_COLOR,
    };
    return f < sizeof(map) / sizeof(map[0]) ? map[f] : SDL_GPU_BLENDFACTOR_ZERO;
}

static SDL_GPUBlendOp blend_op(uint8_t op)
{
    return op == GS_BO_SUBTRACT ? SDL_GPU_BLENDOP_SUBTRACT
        : op == GS_BO_REVERSE_SUBTRACT ? SDL_GPU_BLENDOP_REVERSE_SUBTRACT
                                       : SDL_GPU_BLENDOP_ADD;
}

static SDL_GPUCompareOp compare_op(uint8_t fn)
{
    static const SDL_GPUCompareOp map[] = {
        [GS_CMP_NEVER] = SDL_GPU_COMPAREOP_NEVER,
        [GS_CMP_ALWAYS] = SDL_GPU_COMPAREOP_ALWAYS,
        [GS_CMP_LESS] = SDL_GPU_COMPAREOP_LESS,
        [GS_CMP_LEQUAL] = SDL_GPU_COMPAREOP_LESS_OR_EQUAL,
        [GS_CMP_EQUAL] = SDL_GPU_COMPAREOP_EQUAL,
        [GS_CMP_GEQUAL] = SDL_GPU_COMPAREOP_GREATER_OR_EQUAL,
        [GS_CMP_GREATER] = SDL_GPU_COMPAREOP_GREATER,
        [GS_CMP_NOTEQUAL] = SDL_GPU_COMPAREOP_NOT_EQUAL,
    };
    return fn < sizeof(map) / sizeof(map[0]) ? map[fn] : SDL_GPU_COMPAREOP_ALWAYS;
}

static SDL_GPUGraphicsPipeline *pipeline(struct gs_gpu *gpu, const struct gs_gpu_state *s)
{
    for (int i = 0; i < gpu->pipeline_count; i++)
        if (memcmp(&gpu->pipelines[i].key, s, sizeof(*s)) == 0)
            return gpu->pipelines[i].pipeline;

    SDL_GPUVertexBufferDescription vb;
    memset(&vb, 0, sizeof(vb));
    vb.slot = 0;
    vb.pitch = sizeof(struct gs_gpu_vertex);
    vb.input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
    SDL_GPUVertexAttribute attrs[4] = {
        { 0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(struct gs_gpu_vertex, x) },
        { 1, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(struct gs_gpu_vertex, s) },
        { 2, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4, offsetof(struct gs_gpu_vertex, r) },
        { 3, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4, offsetof(struct gs_gpu_vertex, fog) },
    };

    SDL_GPUColorTargetDescription ct;
    memset(&ct, 0, sizeof(ct));
    ct.format = s->wrap ? WRAP_FORMAT : COLOUR_FORMAT;
    ct.blend_state.enable_color_write_mask = true;
    ct.blend_state.color_write_mask = (SDL_GPUColorComponentFlags)((s->write_mask & GS_GPU_WRITE_R ? SDL_GPU_COLORCOMPONENT_R : 0)
        | (s->write_mask & GS_GPU_WRITE_G ? SDL_GPU_COLORCOMPONENT_G : 0)
        | (s->write_mask & GS_GPU_WRITE_B ? SDL_GPU_COLORCOMPONENT_B : 0)
        | (s->write_mask & GS_GPU_WRITE_A ? SDL_GPU_COLORCOMPONENT_A : 0));
    if (s->blend) {
        ct.blend_state.enable_blend = true;
        ct.blend_state.src_color_blendfactor = blend_factor(s->src);
        ct.blend_state.dst_color_blendfactor = blend_factor(s->dst);
        ct.blend_state.color_blend_op = blend_op(s->op);
        /* The GS never blends alpha: it writes the source's. */
        ct.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        ct.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        ct.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    }

    SDL_GPUGraphicsPipelineCreateInfo info;
    memset(&info, 0, sizeof(info));
    info.vertex_shader = gpu->draw_vs;
    info.fragment_shader = gpu->draw_ps;
    info.vertex_input_state.vertex_buffer_descriptions = &vb;
    info.vertex_input_state.num_vertex_buffers = 1;
    info.vertex_input_state.vertex_attributes = attrs;
    info.vertex_input_state.num_vertex_attributes = 4;
    info.primitive_type = s->topology == GS_TOPOLOGY_LINES ? SDL_GPU_PRIMITIVETYPE_LINELIST
                                                           : SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    info.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
    info.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
    if (s->depth) {
        info.depth_stencil_state.enable_depth_test = true;
        info.depth_stencil_state.enable_depth_write = s->depth_write != 0;
        info.depth_stencil_state.compare_op = compare_op(s->depth_cmp);
    }
    info.target_info.color_target_descriptions = &ct;
    info.target_info.num_color_targets = 1;
    info.target_info.has_depth_stencil_target = s->depth != 0;
    info.target_info.depth_stencil_format = gpu->depth_format;

    SDL_GPUGraphicsPipeline *p = SDL_CreateGPUGraphicsPipeline(gpu->device, &info);
    if (!p) {
        fail(gpu, "SDL_CreateGPUGraphicsPipeline");
        return NULL;
    }
    if (grow((void **)&gpu->pipelines, &gpu->pipeline_cap, gpu->pipeline_count + 1, sizeof(*gpu->pipelines)) != 0) {
        SDL_ReleaseGPUGraphicsPipeline(gpu->device, p);
        return NULL;
    }
    gpu->pipelines[gpu->pipeline_count].key = *s;
    gpu->pipelines[gpu->pipeline_count].pipeline = p;
    gpu->pipeline_count++;
    return p;
}

static SDL_GPUGraphicsPipeline *depth_load_pipeline(struct gs_gpu *gpu)
{
    SDL_GPUGraphicsPipelineCreateInfo info;
    memset(&info, 0, sizeof(info));
    info.vertex_shader = gpu->fullscreen_vs;
    info.fragment_shader = gpu->depth_ps;
    info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    info.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
    info.depth_stencil_state.enable_depth_test = true;
    info.depth_stencil_state.enable_depth_write = true;
    info.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_ALWAYS;
    info.target_info.has_depth_stencil_target = true;
    info.target_info.depth_stencil_format = gpu->depth_format;
    SDL_GPUGraphicsPipeline *p = SDL_CreateGPUGraphicsPipeline(gpu->device, &info);
    if (!p)
        fail(gpu, "depth load pipeline");
    return p;
}

static SDL_GPUGraphicsPipeline *wrap_resolve_pipeline(struct gs_gpu *gpu)
{
    SDL_GPUColorTargetDescription ct;
    memset(&ct, 0, sizeof(ct));
    ct.format = COLOUR_FORMAT;
    SDL_GPUGraphicsPipelineCreateInfo info;
    memset(&info, 0, sizeof(info));
    info.vertex_shader = gpu->fullscreen_vs;
    info.fragment_shader = gpu->wrap_ps;
    info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    info.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
    info.target_info.color_target_descriptions = &ct;
    info.target_info.num_color_targets = 1;
    SDL_GPUGraphicsPipeline *p = SDL_CreateGPUGraphicsPipeline(gpu->device, &info);
    if (!p)
        fail(gpu, "wrap resolve pipeline");
    return p;
}

struct gs_gpu *gs_gpu_create(SDL_GPUDevice *device, const uint8_t *vram)
{
    if (!(SDL_GetGPUShaderFormats(device) & gs_gpu_shader_formats())) {
        SDL_SetError("the GPU device takes none of this build's shader formats (DXIL)");
        return NULL;
    }
    struct gs_gpu *gpu = calloc(1, sizeof(*gpu));
    if (!gpu) {
        SDL_OutOfMemory();
        return NULL;
    }
    gpu->device = device;
    gpu->vram = vram;

    SDL_GPUTextureUsageFlags depth_usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    gpu->depth_format = SDL_GPUTextureSupportsFormat(device, SDL_GPU_TEXTUREFORMAT_D32_FLOAT, SDL_GPU_TEXTURETYPE_2D,
                            depth_usage)
        ? SDL_GPU_TEXTUREFORMAT_D32_FLOAT
        : SDL_GPU_TEXTUREFORMAT_D24_UNORM;

    gpu->draw_vs = make_shader(gpu, gs_gpu_draw_vs_dxil, sizeof(gs_gpu_draw_vs_dxil), "vs_main",
        SDL_GPU_SHADERSTAGE_VERTEX, 0, 1);
    gpu->draw_ps = make_shader(gpu, gs_gpu_draw_ps_dxil, sizeof(gs_gpu_draw_ps_dxil), "ps_main",
        SDL_GPU_SHADERSTAGE_FRAGMENT, 2, 1);
    gpu->fullscreen_vs = make_shader(gpu, gs_gpu_fullscreen_vs_dxil, sizeof(gs_gpu_fullscreen_vs_dxil),
        "fullscreen_vs", SDL_GPU_SHADERSTAGE_VERTEX, 0, 0);
    gpu->depth_ps = make_shader(gpu, gs_gpu_depth_load_ps_dxil, sizeof(gs_gpu_depth_load_ps_dxil), "depth_load_ps",
        SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 0);
    gpu->wrap_ps = make_shader(gpu, gs_gpu_wrap_resolve_ps_dxil, sizeof(gs_gpu_wrap_resolve_ps_dxil),
        "wrap_resolve_ps", SDL_GPU_SHADERSTAGE_FRAGMENT, 2, 0);
    if (gpu->draw_vs && gpu->draw_ps && gpu->fullscreen_vs && gpu->depth_ps && gpu->wrap_ps) {
        gpu->depth_load = depth_load_pipeline(gpu);
        gpu->wrap_resolve = wrap_resolve_pipeline(gpu);
    }

    SDL_GPUSamplerCreateInfo si;
    memset(&si, 0, sizeof(si));
    si.min_filter = SDL_GPU_FILTER_NEAREST;
    si.mag_filter = SDL_GPU_FILTER_NEAREST;
    si.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
    si.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    gpu->sampler = SDL_CreateGPUSampler(device, &si);
    if (!gpu->sampler)
        fail(gpu, "SDL_CreateGPUSampler");

    gpu->dummy = make_texture(gpu, COLOUR_FORMAT, SDL_GPU_TEXTUREUSAGE_SAMPLER, 1, 1);
    if (gpu->dummy) {
        uint32_t zero = 0;
        queue_upload(gpu, gpu->dummy, 0, 0, 1, 1, 4, &zero);
    }
    if (gpu->stats.errors || !gpu->depth_load || !gpu->wrap_resolve || !gpu->dummy) {
        SDL_SetError("%s", gpu->error);
        gs_gpu_destroy(gpu);
        return NULL;
    }
    return gpu;
}

void gs_gpu_destroy(struct gs_gpu *gpu)
{
    if (!gpu)
        return;
    SDL_GPUDevice *d = gpu->device;
    SDL_WaitForGPUIdle(d);
    if (gpu->fence)
        SDL_ReleaseGPUFence(d, gpu->fence);
    for (int i = 0; i < gpu->op_count; i++)
        if (gpu->ops[i].source)
            SDL_ReleaseGPUTexture(d, gpu->ops[i].source);
    for (int i = 0; i < gpu->release_count; i++)
        SDL_ReleaseGPUTexture(d, gpu->release[i]);
    for (int i = 0; i < MAX_TARGETS; i++) {
        SDL_ReleaseGPUTexture(d, gpu->colour[i].tex);
        SDL_ReleaseGPUTexture(d, gpu->colour[i].snapshot);
        SDL_ReleaseGPUTexture(d, gpu->colour[i].wrap);
        SDL_ReleaseGPUTexture(d, gpu->depth[i].tex);
    }
    for (int i = 0; i < gpu->spare_count; i++)
        SDL_ReleaseGPUTexture(d, gpu->spares[i].tex);
    for (int i = 0; i < gpu->retired_count; i++)
        SDL_ReleaseGPUTexture(d, gpu->retired[i].tex);
    for (int i = 0; i < MAX_TEXTURES; i++) {
        SDL_ReleaseGPUTexture(d, gpu->textures[i].tex);
    }
    for (int i = 0; i < gpu->pipeline_count; i++)
        SDL_ReleaseGPUGraphicsPipeline(d, gpu->pipelines[i].pipeline);
    if (gpu->depth_load)
        SDL_ReleaseGPUGraphicsPipeline(d, gpu->depth_load);
    if (gpu->wrap_resolve)
        SDL_ReleaseGPUGraphicsPipeline(d, gpu->wrap_resolve);
    if (gpu->vertex_buffer)
        SDL_ReleaseGPUBuffer(d, gpu->vertex_buffer);
    if (gpu->upload_buffer)
        SDL_ReleaseGPUTransferBuffer(d, gpu->upload_buffer);
    SDL_ReleaseGPUTexture(d, gpu->frame);
    SDL_ReleaseGPUTexture(d, gpu->dummy);
    if (gpu->sampler)
        SDL_ReleaseGPUSampler(d, gpu->sampler);
    SDL_GPUShader *shaders[] = { gpu->draw_vs, gpu->draw_ps, gpu->fullscreen_vs, gpu->depth_ps, gpu->wrap_ps };
    for (size_t i = 0; i < sizeof(shaders) / sizeof(shaders[0]); i++)
        if (shaders[i])
            SDL_ReleaseGPUShader(d, shaders[i]);
    free(gpu->pipelines);
    free(gpu->vertices);
    free(gpu->ops);
    free(gpu->uploads);
    free(gpu->staging);
    free(gpu->release);
    free(gpu);
}

/* ---- targets ---- */

static int is_colour_psm(unsigned psm)
{
    return psm == GS_PSMCT32 || psm == GS_PSMCT24 || psm == GS_PSMCT16 || psm == GS_PSMCT16S;
}

/* GS memory -> a colour target's encoding (RGB / 255, alpha min(A, 0x80) / 0x80). */
static void load_colour_rect(const struct gs_gpu *gpu, const struct target *rt, int x0, int y0, int w, int h,
    uint8_t *out)
{
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            uint32_t v = gs_vram_read(gpu->vram, rt->base * 32, rt->fbw, rt->psm, x0 + x, y0 + y);
            uint32_t c = gs_color_to_rgba(rt->psm, v, RAW_TEXA);
            uint8_t *o = out + ((size_t)y * w + x) * 4;
            o[0] = (uint8_t)c;
            o[1] = (uint8_t)(c >> 8);
            o[2] = (uint8_t)(c >> 16);
            o[3] = gs_gpu_alpha_encode(c >> 24);
        }
}

static int colour_target(struct gs_gpu *gpu, uint32_t fbp, uint32_t fbw, unsigned psm)
{
    int free_slot = -1;
    for (int i = 0; i < MAX_TARGETS; i++) {
        struct target *rt = &gpu->colour[i];
        if (rt->used && rt->base == fbp && rt->fbw == fbw) {
            rt->psm = psm;
            return i;
        }
        if (!rt->used && free_slot < 0)
            free_slot = i;
    }
    if (free_slot < 0 || fbw == 0)
        return -1;
    struct target *rt = &gpu->colour[free_slot];
    rt->width = (int)fbw * 64;
    rt->height = TARGET_HEIGHT;
    rt->base = fbp;
    rt->fbw = fbw;
    rt->psm = psm;
    rt->tex = make_texture(gpu, COLOUR_FORMAT, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
        rt->width, rt->height);
    uint8_t *pixels = malloc((size_t)rt->width * rt->height * 4);
    if (!rt->tex || !pixels) {
        free(pixels);
        SDL_ReleaseGPUTexture(gpu->device, rt->tex);
        memset(rt, 0, sizeof(*rt));
        return -1;
    }
    load_colour_rect(gpu, rt, 0, 0, rt->width, rt->height, pixels);
    int r = queue_upload(gpu, rt->tex, 0, 0, rt->width, rt->height, 4, pixels);
    free(pixels);
    if (r != 0) {
        SDL_ReleaseGPUTexture(gpu->device, rt->tex);
        memset(rt, 0, sizeof(*rt));
        return -1;
    }
    rt->used = 1;
    return free_slot;
}

static int depth_target(struct gs_gpu *gpu, uint32_t zbp, unsigned zpsm, uint32_t fbw)
{
    int free_slot = -1;
    for (int i = 0; i < MAX_TARGETS; i++) {
        struct target *d = &gpu->depth[i];
        if (d->used && d->base == zbp && d->fbw == fbw)
            return i;
        if (!d->used && free_slot < 0)
            free_slot = i;
    }
    if (free_slot < 0 || fbw == 0)
        return -1;
    struct target *d = &gpu->depth[free_slot];
    d->width = (int)fbw * 64;
    d->height = TARGET_HEIGHT;
    d->base = zbp;
    d->fbw = fbw;
    d->psm = zpsm;
    d->tex = make_texture(gpu, gpu->depth_format, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, d->width, d->height);
    SDL_GPUTexture *source = make_texture(gpu, SDL_GPU_TEXTUREFORMAT_R32_FLOAT, SDL_GPU_TEXTUREUSAGE_SAMPLER,
        d->width, d->height);
    float *values = malloc((size_t)d->width * d->height * sizeof(float));
    struct op *op = NULL;
    int ok = d->tex && source && values;
    if (ok) {
        /* Same scale as gs_gpu_vertices. */
        unsigned bits = gs_gpu_depth_bits(zpsm);
        double scale = 1.0 / (bits == 32 ? 4294967296.0 : (double)(1u << bits));
        for (int y = 0; y < d->height; y++)
            for (int x = 0; x < d->width; x++)
                values[(size_t)y * d->width + x]
                    = (float)(gs_vram_read(gpu->vram, zbp * 32, fbw, zpsm, x, y) * scale);
        ok = queue_upload(gpu, source, 0, 0, d->width, d->height, 4, values) == 0;
    }
    free(values);
    if (ok)
        op = new_op(gpu, OP_DEPTH_LOAD);
    if (!op) {
        SDL_ReleaseGPUTexture(gpu->device, source);
        SDL_ReleaseGPUTexture(gpu->device, d->tex);
        memset(d, 0, sizeof(*d));
        return -1;
    }
    op->depth = free_slot;
    op->source = source;
    d->used = 1;
    return free_slot;
}

/* ---- textures ---- */

/* Finds the texture a pipe samples; fills the plan's texture uniforms. Returns 0, or -1 to skip the draw. */
/* Where an indexed texture's palette is: CSM1's fits a page at CBP, CSM2's is
 * a row of 256 colours at TEXCLUT's offset in a buffer at CBP. */
static struct gs_gpu_blocks clut_blocks(const struct gs_pipe *p, unsigned psm)
{
    struct gs_gpu_blocks none = { 0, 0 };
    uint32_t cbp = GS_FIELD(p->tex0, 37, 14);
    unsigned cpsm = GS_FIELD(p->tex0, 51, 4);

    if (gs_psm_bpp(psm) > 8 && psm != GS_PSMT8H && psm != GS_PSMT4HL && psm != GS_PSMT4HH)
        return none;
    if (!GS_FIELD(p->tex0, 55, 1))
        return gs_gpu_block_range(cbp, 1, cpsm, 0, 64, 1);
    uint32_t cbw = GS_FIELD(p->texclut, 0, 6), cou = GS_FIELD(p->texclut, 6, 6), cov = GS_FIELD(p->texclut, 12, 10);
    return gs_gpu_block_range(cbp, cbw, cpsm, (int)cov, (int)cou * 16 + 256, 1);
}

/* A hash of the 256-byte blocks a rectangle of a buffer lies in, continuing
 * from `h`. Only its own blocks, so a neighbour in the same page doesn't
 * count. */
static uint64_t hash_rect(const uint8_t *vram, uint32_t bp, uint32_t bw, unsigned psm, int x0, int y0, int width,
    int height, uint64_t h)
{
    /* A block's size in pixels. */
    int block_w = 8, block_h = 8;
    if (psm == GS_PSMCT16 || psm == GS_PSMCT16S || psm == GS_PSMZ16 || psm == GS_PSMZ16S) {
        block_w = 16;
    } else if (psm == GS_PSMT8) {
        block_w = 16;
        block_h = 16;
    } else if (psm == GS_PSMT4) {
        block_w = 32;
        block_h = 16;
    }
    /* Four 32-bit lanes side by side: a 64-bit multiply is slow on a 32-bit
     * host, and textures are hashed all the time. */
    uint32_t lane[4] = { (uint32_t)h, (uint32_t)(h >> 32), 0x9E3779B9u, 0x85EBCA6Bu };

    for (int y = y0 - y0 % block_h; y < y0 + height; y += block_h)
        for (int x = x0 - x0 % block_w; x < x0 + width; x += block_w) {
            const uint8_t *p = vram + (gs_vram_offset(bp, bw, psm, x, y, NULL) & ~255u);
            for (int i = 0; i < 256; i += 16) {
                uint32_t w[4];
                memcpy(w, p + i, sizeof(w));
                for (int k = 0; k < 4; k++) {
                    lane[k] = (lane[k] ^ w[k]) * 0x01000193u;
                    lane[k] ^= lane[k] >> 15;
                }
            }
        }
    for (int k = 0; k < 4; k++) {
        h = (h ^ lane[k]) * 0x100000001B3ull; /* FNV-1a */
        h ^= h >> 29;
    }
    return h;
}

/* A hash of what a texture is decoded from: its texels in GS memory and the
 * palette entries they index (not their blocks: neighbouring palettes change
 * often). */
static uint64_t texture_hash(const struct gs_gpu *gpu, const struct gs_pipe *p, unsigned psm, int width, int height)
{
    uint64_t h = hash_rect(gpu->vram, GS_FIELD(p->tex0, 0, 14), GS_FIELD(p->tex0, 14, 6), psm, 0, 0, width, height,
        0xCBF29CE484222325ull);

    struct gs_tex_regs regs = { p->tex0, p->texa, p->texclut };
    uint32_t clut[256];
    unsigned n = gs_read_clut(gpu->vram, &regs, clut);
    for (unsigned i = 0; i < n; i++)
        h = (h ^ clut[i]) * 0x100000001B3ull; /* FNV-1a */
    return h;
}

/* Whether two keys decode the same from the same bytes: everything but where
 * the texels and palette are (TBP0, CBP) and what only affects drawing or
 * loading (TCC, TFX, CLD). */
static int same_pixels(const struct gs_tex_regs *a, const struct gs_tex_regs *b)
{
    const uint64_t ignore = 0x3FFFull | 7ull << 34 | 0x3FFFull << 37 | 7ull << 61;
    return (a->tex0 & ~ignore) == (b->tex0 & ~ignore) && a->texa == b->texa && a->texclut == b->texclut;
}

/* A texture for the cache: a spare of this size, or a new one. */
static SDL_GPUTexture *cache_texture(struct gs_gpu *gpu, int width, int height)
{
    for (int i = gpu->spare_count - 1; i >= 0; i--)
        if (gpu->spares[i].width == width && gpu->spares[i].height == height) {
            SDL_GPUTexture *t = gpu->spares[i].tex;
            gpu->spares[i] = gpu->spares[--gpu->spare_count];
            return t;
        }
    return make_texture(gpu, COLOUR_FORMAT, SDL_GPU_TEXTUREUSAGE_SAMPLER, width, height);
}

static void retire(struct gs_gpu *gpu, SDL_GPUTexture *tex, int width, int height)
{
    if (!tex)
        return;
    if (gpu->retired_count < MAX_SPARES)
        gpu->retired[gpu->retired_count++] = (struct spare){ tex, width, height };
    else
        release_later(gpu, tex);
}

/* After a flush: what it may have drawn with is free to upload into. When the
 * spares are full, the oldest go first. */
static void recycle(struct gs_gpu *gpu)
{
    for (int i = 0; i < gpu->retired_count; i++) {
        if (gpu->spare_count == MAX_SPARES) {
            SDL_ReleaseGPUTexture(gpu->device, gpu->spares[0].tex);
            memmove(gpu->spares, gpu->spares + 1, (--gpu->spare_count) * sizeof(gpu->spares[0]));
        }
        gpu->spares[gpu->spare_count++] = gpu->retired[i];
    }
    gpu->retired_count = 0;
}

static int texture_for(struct gs_gpu *gpu, const struct gs_pipe *p, struct gs_gpu_plan *plan, SDL_GPUTexture **tex,
    int *tex_target)
{
    uint32_t tbp = GS_FIELD(p->tex0, 0, 14), tbw = GS_FIELD(p->tex0, 14, 6);
    unsigned psm = GS_FIELD(p->tex0, 20, 6);
    int width, height;
    gs_tex_size(p->tex0, &width, &height);
    *tex = NULL;
    *tex_target = -1;

    /* Sampling what an earlier draw rendered: read the target, not stale GS memory. */
    for (int i = 0; i < MAX_TARGETS; i++) {
        const struct target *rt = &gpu->colour[i];
        if (!rt->used)
            continue;
        uint32_t rt_start = rt->base * 32, rt_end = rt_start + rt->fbw * (TARGET_HEIGHT / 32) * 32;
        if (tbp == rt_start && tbw == rt->fbw && is_colour_psm(psm)) {
            gpu->stats.rt_textures++;
            gs_gpu_plan_texture(plan, width < rt->width ? width : rt->width, height < rt->height ? height : rt->height,
                1, psm);
            *tex_target = i;
            return 0;
        }
        if (tbp >= rt_start && tbp < rt_end)
            gpu->stats.rt_overlaps++;
    }

    struct gs_tex_regs key = { p->tex0, p->texa, p->texclut };
    for (int i = 0; i < MAX_TEXTURES; i++) {
        struct texture_entry *t = &gpu->textures[i];
        if (t->used && !t->stale && t->key.tex0 == key.tex0 && memcmp(&t->key, &key, sizeof(key)) == 0) {
            gs_gpu_plan_texture(plan, t->width, t->height, 0, psm);
            *tex = t->tex;
            return 0;
        }
    }
    /* The game streams textures through the same GS memory: one that was there
     * before, and is again, needs no decoding. */
    struct gs_gpu_blocks data = gs_gpu_block_range(GS_FIELD(p->tex0, 0, 14), tbw, psm, 0, width, height);
    struct gs_gpu_blocks clut = clut_blocks(p, psm);
    uint64_t hash = texture_hash(gpu, p, psm, width, height);
    for (int i = 0; i < MAX_TEXTURES; i++) {
        struct texture_entry *t = &gpu->textures[i];
        if (t->used && t->hash == hash && same_pixels(&t->key, &key)) {
            /* The entry follows the texture to where it is now, for uploads to mark. */
            t->key = key;
            t->data = data;
            t->clut = clut;
            t->stale = 0;
            gs_gpu_plan_texture(plan, t->width, t->height, 0, psm);
            *tex = t->tex;
            return 0;
        }
    }
    uint8_t *rgba = malloc((size_t)width * height * 4);
    if (!rgba || gs_decode_texture(gpu->vram, &key, rgba) != 0) {
        free(rgba);
        gpu->stats.bad_textures++;
        return -1;
    }
    SDL_GPUTexture *t = cache_texture(gpu, width, height);
    int failed = !t || queue_upload(gpu, t, 0, 0, width, height, 4, rgba) != 0;
    free(rgba);
    if (failed) {
        SDL_ReleaseGPUTexture(gpu->device, t);
        return -1;
    }
    gpu->stats.textures++;
    struct texture_entry *e = &gpu->textures[gpu->next_texture];
    gpu->next_texture = (gpu->next_texture + 1) % MAX_TEXTURES;
    retire(gpu, e->tex, e->width, e->height);
    e->used = 1;
    e->key = key;
    e->stale = 0;
    e->data = data;
    e->clut = clut;
    e->hash = hash;
    e->width = width;
    e->height = height;
    e->tex = t;
    gs_gpu_plan_texture(plan, width, height, 0, psm);
    *tex = t;
    return 0;
}

/* ---- recording ---- */

void gs_gpu_draw(struct gs_gpu *gpu, const struct gs_batch *batch)
{
    const struct gs_pipe *p = batch->pipe;
    gpu->stats.batches++;
    if (!is_colour_psm(p->fpsm)) {
        gpu->stats.unsupported_targets++;
        return;
    }
    int ci = colour_target(gpu, p->fbp, p->fbw, p->fpsm);
    if (ci < 0)
        return;
    struct target *rt = &gpu->colour[ci];

    struct gs_gpu_plan plan;
    gs_gpu_plan(p, rt->width, rt->height, &plan);
    if (plan.approximations & GS_GPU_APPROX_FBMSK)
        gpu->stats.approx_fbmsk++;
    if (plan.approximations & GS_GPU_APPROX_FBA_BLEND)
        gpu->stats.approx_fba_blend++;
    if (plan.approximations & GS_GPU_APPROX_CT16_BLEND)
        gpu->stats.approx_ct16_blend++;
    if (plan.passes == 0 || batch->count == 0) {
        gpu->stats.skipped++;
        return;
    }
    int di = -1;
    if (plan.depth) {
        di = depth_target(gpu, p->zbp, p->zpsm, p->fbw);
        if (di < 0)
            return;
    }
    SDL_GPUTexture *tex = NULL;
    int tex_target = -1;
    if (p->tme) {
        if (GS_FIELD(p->tex1, 2, 3))
            gpu->stats.mip_ignored += batch->primitives;
        if (texture_for(gpu, p, &plan, &tex, &tex_target) != 0)
            return;
    }
    int snapshot = plan.snapshot || tex_target == ci;
    if (snapshot && !rt->snapshot) {
        rt->snapshot = make_texture(gpu, COLOUR_FORMAT, SDL_GPU_TEXTUREUSAGE_SAMPLER, rt->width, rt->height);
        if (!rt->snapshot)
            return;
    }

    for (int i = 0; i < plan.passes; i++) {
        if (!plan.pass[i].state.wrap)
            continue;
        if (!rt->wrap)
            rt->wrap = make_texture(gpu, WRAP_FORMAT,
                SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, rt->width, rt->height);
        /* the resolve reads the target through a copy */
        if (!rt->snapshot)
            rt->snapshot = make_texture(gpu, COLOUR_FORMAT, SDL_GPU_TEXTUREUSAGE_SAMPLER, rt->width, rt->height);
        if (!rt->wrap || !rt->snapshot)
            return;
    }

    if (grow((void **)&gpu->vertices, (int *)&gpu->vertex_cap, (int)(gpu->vertex_count + batch->count),
            sizeof(*gpu->vertices))
        != 0)
        return;
    uint32_t first = gpu->vertex_count;
    gs_gpu_vertices(p, batch->vertices, batch->count, gpu->vertices + first);
    gpu->vertex_count += batch->count;

    for (int i = 0; i < plan.passes; i++) {
        SDL_GPUGraphicsPipeline *pl = pipeline(gpu, &plan.pass[i].state);
        struct op *op = pl ? new_op(gpu, OP_DRAW) : NULL;
        if (!op)
            continue;
        op->colour = ci;
        op->depth = di;
        op->pipeline = pl;
        op->texture = tex;
        op->tex_target = tex_target;
        op->snapshot = snapshot && i == 0;
        op->wrap = plan.pass[i].state.wrap;
        op->frag = plan.pass[i].frag;
        op->scissor.x = plan.scissor[0];
        op->scissor.y = plan.scissor[1];
        op->scissor.w = plan.scissor[2];
        op->scissor.h = plan.scissor[3];
        op->blend_constant = plan.blend_constant;
        op->first = first;
        op->count = batch->count;
        gpu->stats.passes++;
    }
    if (snapshot)
        gpu->stats.snapshots++;
    if (gpu->vertex_count >= FLUSH_VERTICES || (uint32_t)gpu->staging_size >= FLUSH_STAGING)
        gs_gpu_flush(gpu);
}

void gs_gpu_transfer(struct gs_gpu *gpu, const struct gs_transfer *tr)
{
    struct gs_gpu_blocks written = gs_gpu_block_range(tr->dbp, tr->dbw, tr->dpsm, tr->y, tr->x + tr->w, tr->h);

    for (int i = 0; i < MAX_TEXTURES; i++) {
        struct texture_entry *t = &gpu->textures[i];
        if (t->used && (gs_gpu_blocks_overlap(written, t->data) || gs_gpu_blocks_overlap(written, t->clut)))
            t->stale = 1;
    }
    /* An upload over a target replaces what the target shows there. */
    for (int i = 0; i < MAX_TARGETS; i++) {
        struct target *rt = &gpu->colour[i];
        if (!rt->used || rt->base * 32 != tr->dbp || rt->fbw != tr->dbw || !is_colour_psm(tr->dpsm))
            continue;
        int x = tr->x < 0 ? 0 : tr->x, y = tr->y < 0 ? 0 : tr->y;
        int w = tr->x + tr->w > rt->width ? rt->width - x : tr->x + tr->w - x;
        int h = tr->y + tr->h > rt->height ? rt->height - y : tr->y + tr->h - y;
        gpu->stats.rt_refreshes++;
        if (w <= 0 || h <= 0)
            continue;
        gs_gpu_flush(gpu); /* draws recorded so far come before the refresh */
        uint8_t *pixels = malloc((size_t)w * h * 4);
        if (!pixels)
            continue;
        load_colour_rect(gpu, rt, x, y, w, h, pixels);
        queue_upload(gpu, rt->tex, x, y, w, h, 4, pixels);
        free(pixels);
    }
}

void gs_gpu_display(struct gs_gpu *gpu, const uint8_t *privregs)
{
    uint64_t pmode, dispfb, display, smode2;
    memcpy(&pmode, privregs + GS_PRIV_PMODE, 8);
    memcpy(&smode2, privregs + GS_PRIV_SMODE2, 8);
    /* As gs_ref_display: read circuit 1 if it is on, else circuit 2. */
    int circuit = (pmode & 1) ? 1 : (pmode & 2) ? 2 : 1;
    memcpy(&dispfb, privregs + (circuit == 1 ? GS_PRIV_DISPFB1 : GS_PRIV_DISPFB2), 8);
    memcpy(&display, privregs + (circuit == 1 ? GS_PRIV_DISPLAY1 : GS_PRIV_DISPLAY2), 8);

    uint32_t fbp = GS_FIELD(dispfb, 0, 9), fbw = GS_FIELD(dispfb, 9, 6);
    unsigned psm = GS_FIELD(dispfb, 15, 5);
    int dbx = (int)GS_FIELD(dispfb, 32, 11), dby = (int)GS_FIELD(dispfb, 43, 11);
    int w = (int)(GS_FIELD(display, 32, 12) + 1) / (int)(GS_FIELD(display, 23, 4) + 1);
    int h = (int)(GS_FIELD(display, 44, 11) + 1) / (int)(GS_FIELD(display, 27, 2) + 1);
    if ((smode2 & 1) && (smode2 & 2))
        h /= 2;
    w = w < 1 ? 1 : w > 2048 ? 2048 : w;
    h = h < 1 ? 1 : h > 2048 ? 2048 : h;

    if (!gpu->frame || gpu->frame_width != w || gpu->frame_height != h) {
        release_later(gpu, gpu->frame);
        gpu->frame = make_texture(gpu, COLOUR_FORMAT, SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
            w, h);
        gpu->frame_width = gpu->frame ? w : 0;
        gpu->frame_height = gpu->frame ? h : 0;
        if (!gpu->frame)
            return;
    }

    /* A screen mode change leaves targets of both widths at one address. */
    int ti = -1;
    for (int i = 0; i < MAX_TARGETS; i++)
        if (gpu->colour[i].used && gpu->colour[i].base == fbp && gpu->colour[i].fbw == fbw)
            ti = i;
    if (ti >= 0) {
        const struct target *rt = &gpu->colour[ti];
        struct op *op = new_op(gpu, OP_FRAME);
        if (op) {
            op->colour = ti;
            op->fx = dbx;
            op->fy = dby;
            op->fw = dbx < rt->width ? (dbx + w > rt->width ? rt->width - dbx : w) : 0;
            op->fh = dby < rt->height ? (dby + h > rt->height ? rt->height - dby : h) : 0;
        }
    } else {
        uint8_t *pixels = malloc((size_t)w * h * 4);
        if (pixels) {
            for (int y = 0; y < h; y++)
                for (int x = 0; x < w; x++) {
                    uint32_t c = gs_color_to_rgba(psm, gs_vram_read(gpu->vram, fbp * 32, fbw, psm, dbx + x, dby + y),
                        RAW_TEXA);
                    c |= 0xFF000000u;
                    memcpy(pixels + ((size_t)y * w + x) * 4, &c, 4);
                }
            queue_upload(gpu, gpu->frame, 0, 0, w, h, 4, pixels);
            free(pixels);
        }
    }
    gs_gpu_flush(gpu);
}

/* ---- submission ---- */

/* `wrap` draws into the target's wrap texture, cleared when `clear`. */
static SDL_GPURenderPass *begin_pass(struct gs_gpu *gpu, SDL_GPUCommandBuffer *cmd, int colour, int depth, int wrap,
    int clear)
{
    SDL_GPUColorTargetInfo ct;
    memset(&ct, 0, sizeof(ct));
    ct.texture = wrap ? gpu->colour[colour].wrap : gpu->colour[colour].tex;
    ct.load_op = clear ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
    ct.clear_color.a = -1.0f; /* nothing drawn here */
    ct.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPUDepthStencilTargetInfo ds;
    memset(&ds, 0, sizeof(ds));
    if (depth >= 0) {
        ds.texture = gpu->depth[depth].tex;
        ds.load_op = SDL_GPU_LOADOP_LOAD;
        ds.store_op = SDL_GPU_STOREOP_STORE;
        ds.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
        ds.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
    }
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(cmd, &ct, 1, depth >= 0 ? &ds : NULL);
    if (!pass) {
        fail(gpu, "SDL_BeginGPURenderPass");
        return NULL;
    }
    SDL_GPUViewport vp = { 0, 0, (float)gpu->colour[colour].width, (float)gpu->colour[colour].height, 0.0f, 1.0f };
    SDL_SetGPUViewport(pass, &vp);
    return pass;
}

static void copy_texture(SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *src, int sx, int sy, SDL_GPUTexture *dst, int w,
    int h)
{
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(cmd);
    SDL_GPUTextureLocation from, to;
    memset(&from, 0, sizeof(from));
    memset(&to, 0, sizeof(to));
    from.texture = src;
    from.x = (Uint32)sx;
    from.y = (Uint32)sy;
    to.texture = dst;
    SDL_CopyGPUTextureToTexture(copy, &from, &to, (Uint32)w, (Uint32)h, 1, false);
    SDL_EndGPUCopyPass(copy);
}

/* Adds what the wrap draws summed up into their target, modulo 256. */
static void resolve_wrap(struct gs_gpu *gpu, SDL_GPUCommandBuffer *cmd, int colour)
{
    struct target *rt = &gpu->colour[colour];
    copy_texture(cmd, rt->tex, 0, 0, rt->snapshot, rt->width, rt->height);
    SDL_GPURenderPass *p = begin_pass(gpu, cmd, colour, -1, 0, 0);
    if (!p)
        return;
    SDL_BindGPUGraphicsPipeline(p, gpu->wrap_resolve);
    SDL_GPUTextureSamplerBinding b[2] = { { rt->wrap, gpu->sampler }, { rt->snapshot, gpu->sampler } };
    SDL_BindGPUFragmentSamplers(p, 0, b, 2);
    SDL_DrawGPUPrimitives(p, 3, 1, 0, 0);
    SDL_EndGPURenderPass(p);
}

/* Whether `b` only draws more of what `a` draws: the next vertices, in the same
 * state. */
static int same_draw(const struct op *a, const struct op *b, uint32_t count)
{
    return b->kind == OP_DRAW && !b->snapshot && b->first == a->first + count && b->colour == a->colour &&
        b->depth == a->depth && b->pipeline == a->pipeline && b->texture == a->texture &&
        b->tex_target == a->tex_target && b->blend_constant == a->blend_constant &&
        !memcmp(&b->scissor, &a->scissor, sizeof(a->scissor)) && !memcmp(&b->frag, &a->frag, sizeof(a->frag));
}

static void replay(struct gs_gpu *gpu, SDL_GPUCommandBuffer *cmd, SDL_GPUBuffer *vertex_buffer)
{
    SDL_GPURenderPass *pass = NULL;
    int cur_colour = -1, cur_depth = -1, cur_wrap = 0;
    SDL_GPUGraphicsPipeline *cur_pipeline = NULL;
    /* The last draw of this pass. Setting state again costs the driver as much
     * as changing it, so only what differs from this is set. */
    const struct op *set = NULL;
    SDL_GPUTexture *cur_tex = NULL, *cur_date = NULL;
    int wrapping = -1; /* the colour target with unresolved wrap draws */

    for (int i = 0; i < gpu->op_count; i++) {
        struct op *op = &gpu->ops[i];
        if (wrapping >= 0 && !(op->kind == OP_DRAW && op->wrap && op->colour == wrapping && !op->snapshot)) {
            if (pass)
                SDL_EndGPURenderPass(pass);
            pass = NULL;
            resolve_wrap(gpu, cmd, wrapping);
            wrapping = -1;
        }
        if (op->kind == OP_DEPTH_LOAD) {
            if (pass)
                SDL_EndGPURenderPass(pass);
            pass = NULL;
            const struct target *d = &gpu->depth[op->depth];
            SDL_GPUDepthStencilTargetInfo ds;
            memset(&ds, 0, sizeof(ds));
            ds.texture = d->tex;
            ds.load_op = SDL_GPU_LOADOP_CLEAR;
            ds.store_op = SDL_GPU_STOREOP_STORE;
            ds.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
            ds.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
            SDL_GPURenderPass *p = SDL_BeginGPURenderPass(cmd, NULL, 0, &ds);
            if (!p) {
                fail(gpu, "depth load pass");
                continue;
            }
            SDL_GPUViewport vp = { 0, 0, (float)d->width, (float)d->height, 0.0f, 1.0f };
            SDL_SetGPUViewport(p, &vp);
            SDL_BindGPUGraphicsPipeline(p, gpu->depth_load);
            SDL_GPUTextureSamplerBinding b = { op->source, gpu->sampler };
            SDL_BindGPUFragmentSamplers(p, 0, &b, 1);
            SDL_DrawGPUPrimitives(p, 3, 1, 0, 0);
            SDL_EndGPURenderPass(p);
            continue;
        }
        if (op->kind == OP_FRAME) {
            if (pass)
                SDL_EndGPURenderPass(pass);
            pass = NULL;
            SDL_GPUColorTargetInfo ct;
            memset(&ct, 0, sizeof(ct));
            ct.texture = gpu->frame;
            ct.load_op = SDL_GPU_LOADOP_CLEAR;
            ct.store_op = SDL_GPU_STOREOP_STORE;
            ct.clear_color.a = 1.0f;
            SDL_GPURenderPass *p = SDL_BeginGPURenderPass(cmd, &ct, 1, NULL);
            if (p)
                SDL_EndGPURenderPass(p);
            if (op->fw > 0 && op->fh > 0)
                copy_texture(cmd, gpu->colour[op->colour].tex, op->fx, op->fy, gpu->frame, op->fw, op->fh);
            continue;
        }

        struct target *rt = &gpu->colour[op->colour];
        if (op->snapshot) {
            if (pass)
                SDL_EndGPURenderPass(pass);
            pass = NULL;
            copy_texture(cmd, rt->tex, 0, 0, rt->snapshot, rt->width, rt->height);
        }
        if (!pass || cur_colour != op->colour || cur_depth != op->depth || cur_wrap != op->wrap) {
            if (pass)
                SDL_EndGPURenderPass(pass);
            pass = begin_pass(gpu, cmd, op->colour, op->depth, op->wrap, op->wrap && wrapping < 0);
            if (!pass)
                continue;
            if (op->wrap)
                wrapping = op->colour;
            cur_wrap = op->wrap;
            cur_colour = op->colour;
            cur_depth = op->depth;
            cur_pipeline = NULL;
            set = NULL;
            SDL_GPUBufferBinding vb = { vertex_buffer, 0 };
            SDL_BindGPUVertexBuffers(pass, 0, &vb, 1);
        }
        if (op->pipeline != cur_pipeline) {
            SDL_BindGPUGraphicsPipeline(pass, op->pipeline);
            cur_pipeline = op->pipeline;
            cur_tex = NULL; /* bind the textures again */
        }
        if (!set || memcmp(&op->scissor, &set->scissor, sizeof(op->scissor)))
            SDL_SetGPUScissor(pass, &op->scissor);
        if (!set || op->blend_constant != set->blend_constant) {
            SDL_FColor bc = { op->blend_constant, op->blend_constant, op->blend_constant, op->blend_constant };
            SDL_SetGPUBlendConstants(pass, bc);
        }

        SDL_GPUTexture *tex = op->texture;
        if (op->tex_target >= 0)
            tex = op->tex_target == op->colour ? rt->snapshot : gpu->colour[op->tex_target].tex;
        tex = tex ? tex : gpu->dummy;
        SDL_GPUTexture *date = (op->frag.flags & GS_GPU_F_DATE) && rt->snapshot ? rt->snapshot : gpu->dummy;
        if (tex != cur_tex || date != cur_date) {
            SDL_GPUTextureSamplerBinding b[2] = { { tex, gpu->sampler }, { date, gpu->sampler } };
            SDL_BindGPUFragmentSamplers(pass, 0, b, 2);
            cur_tex = tex;
            cur_date = date;
        }
        if (!set) {
            float size[4] = { (float)rt->width, (float)rt->height, 0.0f, 0.0f };
            SDL_PushGPUVertexUniformData(cmd, 0, size, sizeof(size));
        }
        if (!set || memcmp(&op->frag, &set->frag, sizeof(op->frag)))
            SDL_PushGPUFragmentUniformData(cmd, 0, &op->frag, sizeof(op->frag));
        set = op;
        uint32_t count = op->count;
        while (i + 1 < gpu->op_count && same_draw(op, &gpu->ops[i + 1], count))
            count += gpu->ops[++i].count;
        SDL_DrawGPUPrimitives(pass, count, 1, op->first, 0);
    }
    if (pass)
        SDL_EndGPURenderPass(pass);
    if (wrapping >= 0)
        resolve_wrap(gpu, cmd, wrapping);
}

/* A buffer's size for `need` bytes: the next power of two, so it is rarely
 * created again. */
static uint32_t buffer_size(uint32_t need)
{
    uint32_t size = 1u << 20;
    while (size < need)
        size *= 2;
    return size;
}

int gs_gpu_flush(struct gs_gpu *gpu)
{
    if (gpu->op_count == 0 && gpu->upload_count == 0)
        return 0;
    int status = 0;
    SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu->device);
    if (!cmd) {
        fail(gpu, "SDL_AcquireGPUCommandBuffer");
        status = -1;
    }

    uint32_t vertex_bytes = gpu->vertex_count * (uint32_t)sizeof(struct gs_gpu_vertex);
    uint32_t vertex_offset = ((uint32_t)gpu->staging_size + STAGING_ALIGN - 1) & ~(uint32_t)(STAGING_ALIGN - 1);
    uint32_t upload_bytes = vertex_bytes ? vertex_offset + vertex_bytes : (uint32_t)gpu->staging_size;
    if (cmd && vertex_bytes && vertex_bytes > gpu->vertex_buffer_size) {
        SDL_GPUBufferCreateInfo bi;
        memset(&bi, 0, sizeof(bi));
        bi.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
        bi.size = buffer_size(vertex_bytes);
        if (gpu->vertex_buffer)
            SDL_ReleaseGPUBuffer(gpu->device, gpu->vertex_buffer);
        gpu->vertex_buffer = SDL_CreateGPUBuffer(gpu->device, &bi);
        gpu->vertex_buffer_size = gpu->vertex_buffer ? bi.size : 0;
        if (!gpu->vertex_buffer) {
            fail(gpu, "vertex buffer");
            status = -1;
        }
    }
    if (cmd && status == 0 && upload_bytes) {
        if (upload_bytes > gpu->upload_buffer_size) {
            SDL_GPUTransferBufferCreateInfo ti;
            memset(&ti, 0, sizeof(ti));
            ti.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
            ti.size = buffer_size(upload_bytes);
            if (gpu->upload_buffer)
                SDL_ReleaseGPUTransferBuffer(gpu->device, gpu->upload_buffer);
            gpu->upload_buffer = SDL_CreateGPUTransferBuffer(gpu->device, &ti);
            gpu->upload_buffer_size = gpu->upload_buffer ? ti.size : 0;
        }
        uint8_t *dst = gpu->upload_buffer ? SDL_MapGPUTransferBuffer(gpu->device, gpu->upload_buffer, true) : NULL;
        if (dst) {
            memcpy(dst, gpu->staging, (size_t)gpu->staging_size);
            if (vertex_bytes)
                memcpy(dst + vertex_offset, gpu->vertices, vertex_bytes);
            SDL_UnmapGPUTransferBuffer(gpu->device, gpu->upload_buffer);
        } else {
            fail(gpu, "upload buffer");
            status = -1;
        }
    }

    if (cmd && status == 0) {
        SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(cmd);
        if (vertex_bytes) {
            SDL_GPUTransferBufferLocation from = { gpu->upload_buffer, vertex_offset };
            SDL_GPUBufferRegion to = { gpu->vertex_buffer, 0, vertex_bytes };
            SDL_UploadToGPUBuffer(copy, &from, &to, true);
        }
        for (int i = 0; i < gpu->upload_count; i++) {
            const struct upload *u = &gpu->uploads[i];
            SDL_GPUTextureTransferInfo from;
            memset(&from, 0, sizeof(from));
            from.transfer_buffer = gpu->upload_buffer;
            from.offset = u->offset;
            from.pixels_per_row = (Uint32)u->w;
            from.rows_per_layer = (Uint32)u->h;
            SDL_GPUTextureRegion to;
            memset(&to, 0, sizeof(to));
            to.texture = u->texture;
            to.x = (Uint32)u->x;
            to.y = (Uint32)u->y;
            to.w = (Uint32)u->w;
            to.h = (Uint32)u->h;
            to.d = 1;
            SDL_UploadToGPUTexture(copy, &from, &to, false);
        }
        SDL_EndGPUCopyPass(copy);
        replay(gpu, cmd, gpu->vertex_buffer);
    }

    if (cmd) {
        SDL_GPUFence *fence = status == 0 ? SDL_SubmitGPUCommandBufferAndAcquireFence(cmd) : NULL;
        if (status != 0)
            SDL_CancelGPUCommandBuffer(cmd);
        else if (!fence) {
            fail(gpu, "SDL_SubmitGPUCommandBuffer");
            status = -1;
        }
        /* At most two submissions in flight. */
        if (gpu->fence) {
            SDL_WaitForGPUFences(gpu->device, true, &gpu->fence, 1);
            SDL_ReleaseGPUFence(gpu->device, gpu->fence);
        }
        gpu->fence = fence;
    }

    /* Releases wait for the GPU inside SDL. */
    for (int i = 0; i < gpu->op_count; i++)
        if (gpu->ops[i].source)
            SDL_ReleaseGPUTexture(gpu->device, gpu->ops[i].source);
    for (int i = 0; i < gpu->release_count; i++)
        SDL_ReleaseGPUTexture(gpu->device, gpu->release[i]);
    gpu->vertex_count = 0;
    gpu->op_count = 0;
    gpu->upload_count = 0;
    gpu->staging_size = 0;
    gpu->release_count = 0;
    recycle(gpu);
    gpu->stats.flushes++;
    return status;
}

/* ---- readback ---- */

static int download(struct gs_gpu *gpu, SDL_GPUTexture *tex, int w, int h, uint8_t **out)
{
    *out = NULL;
    if (gs_gpu_flush(gpu) != 0)
        return -1;
    size_t size = (size_t)w * h * 4;
    SDL_GPUTransferBufferCreateInfo ti;
    memset(&ti, 0, sizeof(ti));
    ti.usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD;
    ti.size = (Uint32)size;
    SDL_GPUTransferBuffer *tb = SDL_CreateGPUTransferBuffer(gpu->device, &ti);
    SDL_GPUCommandBuffer *cmd = tb ? SDL_AcquireGPUCommandBuffer(gpu->device) : NULL;
    if (!cmd) {
        fail(gpu, "download");
        if (tb)
            SDL_ReleaseGPUTransferBuffer(gpu->device, tb);
        return -1;
    }
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(cmd);
    SDL_GPUTextureRegion from;
    memset(&from, 0, sizeof(from));
    from.texture = tex;
    from.w = (Uint32)w;
    from.h = (Uint32)h;
    from.d = 1;
    SDL_GPUTextureTransferInfo to;
    memset(&to, 0, sizeof(to));
    to.transfer_buffer = tb;
    to.pixels_per_row = (Uint32)w;
    to.rows_per_layer = (Uint32)h;
    SDL_DownloadFromGPUTexture(copy, &from, &to);
    SDL_EndGPUCopyPass(copy);
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
    int status = -1;
    if (fence && SDL_WaitForGPUFences(gpu->device, true, &fence, 1)) {
        const void *src = SDL_MapGPUTransferBuffer(gpu->device, tb, false);
        *out = src ? malloc(size) : NULL;
        if (*out) {
            memcpy(*out, src, size);
            status = 0;
        }
        if (src)
            SDL_UnmapGPUTransferBuffer(gpu->device, tb);
    }
    if (status != 0)
        fail(gpu, "download");
    if (fence)
        SDL_ReleaseGPUFence(gpu->device, fence);
    SDL_ReleaseGPUTransferBuffer(gpu->device, tb);
    return status;
}

SDL_GPUTexture *gs_gpu_frame(struct gs_gpu *gpu, int *width, int *height)
{
    if (width)
        *width = gpu->frame_width;
    if (height)
        *height = gpu->frame_height;
    return gpu->frame;
}

int gs_gpu_read_frame(struct gs_gpu *gpu, uint8_t **rgba, int *width, int *height)
{
    *rgba = NULL;
    if (!gpu->frame)
        return -1;
    if (download(gpu, gpu->frame, gpu->frame_width, gpu->frame_height, rgba) != 0)
        return -1;
    size_t n = (size_t)gpu->frame_width * gpu->frame_height * 4;
    for (size_t i = 3; i < n; i += 4)
        (*rgba)[i] = 255;
    *width = gpu->frame_width;
    *height = gpu->frame_height;
    return 0;
}

int gs_gpu_read_target(struct gs_gpu *gpu, uint32_t fbp, uint8_t **rgba, int *width, int *height, uint32_t *fbw,
    unsigned *psm)
{
    *rgba = NULL;
    for (int i = 0; i < MAX_TARGETS; i++) {
        const struct target *rt = &gpu->colour[i];
        if (!rt->used || rt->base != fbp)
            continue;
        if (download(gpu, rt->tex, rt->width, rt->height, rgba) != 0)
            return -1;
        size_t n = (size_t)rt->width * rt->height * 4;
        for (size_t j = 3; j < n; j += 4)
            (*rgba)[j] = gs_gpu_alpha_decode((*rgba)[j]);
        *width = rt->width;
        *height = rt->height;
        if (fbw)
            *fbw = rt->fbw;
        if (psm)
            *psm = rt->psm;
        return 0;
    }
    return -1;
}

int gs_gpu_targets(const struct gs_gpu *gpu, uint32_t *fbp, int max)
{
    int n = 0;
    for (int i = 0; i < MAX_TARGETS && n < max; i++)
        if (gpu->colour[i].used)
            fbp[n++] = gpu->colour[i].base;
    return n;
}

/* ---- sink ---- */

static void sink_draw(void *user, const struct gs_batch *batch)
{
    gs_gpu_draw(user, batch);
}

static void sink_transfer(void *user, const struct gs_transfer *transfer, const uint8_t *vram)
{
    (void)vram;
    gs_gpu_transfer(user, transfer);
}

static void sink_vsync(void *user, const struct gs_display *display, const uint8_t *vram)
{
    (void)vram;
    gs_gpu_display(user, display->privregs);
}

struct gs_sink gs_gpu_sink(struct gs_gpu *gpu)
{
    struct gs_sink s = { gpu, sink_draw, sink_transfer, sink_vsync };
    return s;
}
