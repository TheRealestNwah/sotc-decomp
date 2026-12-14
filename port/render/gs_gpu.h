/*
 * SDL_GPU backend for the Render translator (ADR 0007, ADR 0009): draws the
 * translator's batches on the GPU with the semantics of the CPU reference
 * backend (gs_ref.c), which is its test oracle.
 *
 * Like the reference it keeps each render target and depth buffer as its own
 * texture keyed by GS base page and width, loaded from GS memory the first
 * time it is drawn to; decodes textures (CLUT included) from the translator's
 * GS memory with gs_vram.c and caches them until the next transfer; samples a
 * render target directly when a texture's base matches it; and composes the
 * displayed frame from PMODE, DISPFB and DISPLAY at a vsync. State mapping is
 * in gs_gpu_map.h; shaders in shaders/gs_draw.hlsl; what differs from the
 * reference in docs/render-translator.md.
 *
 * Work is recorded per batch and submitted at a vsync, before a transfer that
 * refreshes a render target, or on gs_gpu_flush. A transfer makes cached
 * textures stale; a stale one is decoded again and reused if its pixels
 * didn't change, so only real changes create GPU textures.
 */
#ifndef SOTC_PORT_RENDER_GS_GPU_H
#define SOTC_PORT_RENDER_GS_GPU_H

#include <stdint.h>

#include <SDL3/SDL_gpu.h>

#include "gs_translate.h"

struct gs_gpu;

struct gs_gpu_stats {
    uint64_t batches, passes, skipped, flushes, textures; /* textures: created from GS memory */
    uint64_t rt_textures, rt_overlaps, snapshots, mip_ignored, bad_textures, unsupported_targets, rt_refreshes;
    uint64_t approx_fbmsk, approx_fba_blend, approx_ct16_blend; /* batches; see gs_gpu_map.h */
    uint64_t errors; /* SDL calls that failed (see gs_gpu_error) */
};

/* The shader formats this build carries (DXIL; see shaders/compile_shaders.py). */
SDL_GPUShaderFormat gs_gpu_shader_formats(void);

/* Creates a GPU device that takes those formats, or returns NULL (SDL_GetError says why). */
SDL_GPUDevice *gs_gpu_create_device(int debug);

/*
 * Creates the backend on a device the caller owns. vram is the translator's
 * GS memory. Returns NULL on failure (SDL_GetError says why).
 */
struct gs_gpu *gs_gpu_create(SDL_GPUDevice *device, const uint8_t *vram);
void gs_gpu_destroy(struct gs_gpu *gpu);

/* The sink to pass to gs_translator_init. */
struct gs_sink gs_gpu_sink(struct gs_gpu *gpu);

void gs_gpu_draw(struct gs_gpu *gpu, const struct gs_batch *batch);
void gs_gpu_transfer(struct gs_gpu *gpu, const struct gs_transfer *transfer);

/* Composes the displayed frame from the privileged registers and submits the recorded work. */
void gs_gpu_display(struct gs_gpu *gpu, const uint8_t *privregs);

/* Submits recorded work. Returns 0, or -1 if SDL failed. */
int gs_gpu_flush(struct gs_gpu *gpu);

/* The last displayed frame (RGBA8 UNORM, sampler usage), or NULL before the first vsync. */
SDL_GPUTexture *gs_gpu_frame(struct gs_gpu *gpu, int *width, int *height);

/* Reads the last displayed frame back (alpha 255). *rgba is malloc'd. Returns 0 or -1. */
int gs_gpu_read_frame(struct gs_gpu *gpu, uint8_t **rgba, int *width, int *height);

/*
 * Reads the colour target at FBP back as RGBA8 with alpha in GS units (at
 * most 0x80, see gs_gpu_map.h). *rgba is malloc'd. Returns 0, or -1 if nothing
 * has drawn there or SDL failed. fbw and psm may be NULL.
 */
int gs_gpu_read_target(struct gs_gpu *gpu, uint32_t fbp, uint8_t **rgba, int *width, int *height, uint32_t *fbw,
    unsigned *psm);

/* Base pages (FBP) of the colour targets drawn so far; returns how many, up to max. */
int gs_gpu_targets(const struct gs_gpu *gpu, uint32_t *fbp, int max);

const struct gs_gpu_stats *gs_gpu_get_stats(const struct gs_gpu *gpu);

/* The first SDL error the backend hit, or NULL. */
const char *gs_gpu_error(const struct gs_gpu *gpu);

#endif
