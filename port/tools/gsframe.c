/*
 * gsframe: runs a PCSX2 GS dump through the Render translator and the
 * reference backend, and writes the displayed frame as a PNG.
 *
 *   gsframe <dump.gs> [-o frame.png] [--frame N] [--screenshot shot.png]
 *           [--gpu] [--ref ref.png]
 *
 * --frame picks which vsync to stop at (1, the first, by default).
 * --screenshot also writes the PCSX2 screenshot stored in the dump, to
 * compare against. --gpu (SDL builds only) also draws through the SDL_GPU
 * backend: -o is then the GPU's frame, --ref writes the reference backend's,
 * and the difference between them is printed. Compressed dumps must be
 * decompressed first (zstd -d). Format and capture steps:
 * docs/render-translator.md.
 */
#include "gs_ref.h"
#include "gs_translate.h"
#include "gsdump.h"
#ifdef SOTC_GSFRAME_GPU
#include "gs_gpu.h"

#include <SDL3/SDL.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t *read_file(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;
    uint8_t *data = NULL;
    if (fseek(f, 0, SEEK_END) == 0) {
        long n = ftell(f);
        if (n >= 0 && fseek(f, 0, SEEK_SET) == 0) {
            data = malloc(n ? (size_t)n : 1);
            if (data && fread(data, 1, (size_t)n, f) != (size_t)n) {
                free(data);
                data = NULL;
            }
            *size = (size_t)n;
        }
    }
    fclose(f);
    return data;
}

/* ---- a minimal PNG writer: stored (uncompressed) deflate blocks ---- */

static uint32_t crc_table[256];

static uint32_t crc32_update(uint32_t crc, const uint8_t *p, size_t n)
{
    if (!crc_table[1])
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t c = i;
            for (int k = 0; k < 8; k++)
                c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            crc_table[i] = c;
        }
    crc = ~crc;
    while (n--)
        crc = crc_table[(crc ^ *p++) & 0xFF] ^ (crc >> 8);
    return ~crc;
}

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static void chunk(FILE *f, const char *type, const uint8_t *data, size_t size)
{
    uint8_t head[8];
    put32(head, (uint32_t)size);
    memcpy(head + 4, type, 4);
    fwrite(head, 1, 8, f);
    fwrite(data, 1, size, f);
    uint32_t crc = crc32_update(crc32_update(0, (const uint8_t *)type, 4), data, size);
    put32(head, crc);
    fwrite(head, 1, 4, f);
}

static int write_png(const char *path, const uint8_t *rgba, int width, int height)
{
    size_t row = (size_t)width * 4 + 1, raw_size = row * (size_t)height;
    size_t blocks = (raw_size + 65534) / 65535;
    size_t z_size = 2 + raw_size + blocks * 5 + 4;
    uint8_t *z = malloc(z_size);
    uint8_t *raw = malloc(raw_size);
    if (!z || !raw) {
        free(z);
        free(raw);
        return -1;
    }
    for (int y = 0; y < height; y++) {
        raw[row * (size_t)y] = 0; /* filter: none */
        memcpy(raw + row * (size_t)y + 1, rgba + (size_t)y * width * 4, (size_t)width * 4);
    }
    size_t o = 0;
    z[o++] = 0x78;
    z[o++] = 0x01;
    uint32_t a = 1, b = 0;
    for (size_t i = 0; i < raw_size; i++) {
        a = (a + raw[i]) % 65521;
        b = (b + a) % 65521;
    }
    for (size_t pos = 0; pos < raw_size || pos == 0;) {
        size_t n = raw_size - pos > 65535 ? 65535 : raw_size - pos;
        z[o++] = pos + n == raw_size ? 1 : 0;
        z[o++] = (uint8_t)n;
        z[o++] = (uint8_t)(n >> 8);
        z[o++] = (uint8_t)~n;
        z[o++] = (uint8_t)(~n >> 8);
        memcpy(z + o, raw + pos, n);
        o += n;
        pos += n;
        if (n == 0)
            break;
    }
    put32(z + o, b << 16 | a);
    o += 4;

    FILE *f = fopen(path, "wb");
    if (!f) {
        free(z);
        free(raw);
        return -1;
    }
    static const uint8_t signature[8] = { 0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n' };
    uint8_t ihdr[13];
    put32(ihdr, (uint32_t)width);
    put32(ihdr + 4, (uint32_t)height);
    ihdr[8] = 8;  /* bit depth */
    ihdr[9] = 6;  /* RGBA */
    ihdr[10] = 0; /* deflate */
    ihdr[11] = 0; /* adaptive filtering */
    ihdr[12] = 0; /* no interlace */
    fwrite(signature, 1, 8, f);
    chunk(f, "IHDR", ihdr, sizeof(ihdr));
    chunk(f, "IDAT", z, o);
    chunk(f, "IEND", NULL, 0);
    int ok = ferror(f) == 0;
    ok &= fclose(f) == 0;
    free(z);
    free(raw);
    return ok ? 0 : -1;
}

/* --trace: prints each batch and transfer before the reference backend draws it. */
struct trace {
    struct gs_sink inner;
    uint64_t batches;
};

static void trace_draw(void *user, const struct gs_batch *b)
{
    struct trace *tr = user;
    const struct gs_pipe *p = b->pipe;
    const struct gs_vertex *v = b->vertices;
    printf("draw %llu: fb %03X/%u psm %u msk %08X, %u prims %u verts", (unsigned long long)tr->batches++,
        p->fbp, p->fbw, p->fpsm, p->fbmsk, b->primitives, b->count);
    if (p->tme)
        printf(", tex %05X/%u psm %u %ux%u tfx %u tcc %u", GS_FIELD(p->tex0, 0, 14), GS_FIELD(p->tex0, 14, 6),
            GS_FIELD(p->tex0, 20, 6), 1u << GS_FIELD(p->tex0, 26, 4), 1u << GS_FIELD(p->tex0, 30, 4), p->tfx, p->tcc);
    if (p->blend.enable)
        printf(", blend %u*%u %u %u c%u fix %02X", p->blend.src, p->blend.dst, p->blend.op, p->blend.exact,
            p->blend.c_source, p->blend.fix);
    if (p->atest != GS_CMP_ALWAYS)
        printf(", atest %u ref %02X fail %u", p->atest, p->aref, p->afail);
    if (p->ztest != GS_CMP_ALWAYS || p->zwrite)
        printf(", z %03X test %u write %u", p->zbp, p->ztest, p->zwrite);
    if (b->count)
        printf(", v0 (%.1f,%.1f st %.3f,%.3f q %.3f rgba %02X%02X%02X%02X)", v->x, v->y, v->s, v->t, v->q, v->r, v->g,
            v->b, v->a);
    printf("\n");
    tr->inner.draw(tr->inner.user, b);
}

static void trace_transfer(void *user, const struct gs_transfer *x, const uint8_t *vram)
{
    struct trace *tr = user;
    printf("transfer %s: dbp %05X/%u psm %u at %d,%d %dx%d\n", x->local ? "local" : "host", x->dbp, x->dbw, x->dpsm,
        x->x, x->y, x->w, x->h);
    tr->inner.transfer(tr->inner.user, x, vram);
}

static void trace_vsync(void *user, const struct gs_display *display, const uint8_t *vram)
{
    struct trace *tr = user;
    printf("vsync\n");
    tr->inner.vsync(tr->inner.user, display, vram);
}

#ifdef SOTC_GSFRAME_GPU
/* --gpu: feeds every callback to the reference backend and the GPU backend. */
struct tee {
    struct gs_ref *ref;
    struct gs_gpu *gpu;
};

static void tee_draw(void *user, const struct gs_batch *b)
{
    struct tee *tee = user;
    gs_ref_draw(tee->ref, b);
    gs_gpu_draw(tee->gpu, b);
}

static void tee_transfer(void *user, const struct gs_transfer *x, const uint8_t *vram)
{
    struct tee *tee = user;
    (void)vram;
    gs_ref_transfer(tee->ref, x);
    gs_gpu_transfer(tee->gpu, x);
}

static void tee_vsync(void *user, const struct gs_display *display, const uint8_t *vram)
{
    struct tee *tee = user;
    (void)vram;
    gs_ref_display(tee->ref, display->privregs);
    gs_gpu_display(tee->gpu, display->privregs);
}

/* Prints how far the GPU's frame is from the reference's. */
static void compare_frames(const uint8_t *ref, const uint8_t *gpu, int w, int h)
{
    uint64_t sum = 0, over8 = 0, over32 = 0;
    int max = 0;
    for (size_t p = 0; p < (size_t)w * h; p++) {
        int worst = 0;
        for (int c = 0; c < 3; c++) {
            int d = ref[p * 4 + c] - gpu[p * 4 + c];
            d = d < 0 ? -d : d;
            sum += (uint64_t)d;
            worst = d > worst ? d : worst;
        }
        max = worst > max ? worst : max;
        over8 += worst > 8;
        over32 += worst > 32;
    }
    double n = (double)w * h;
    printf("GPU vs reference: mean %.3f/255 per channel, max %d; %.3f%% of pixels differ by more than 8, %.3f%% by "
           "more than 32\n",
        (double)sum / (n * 3), max, 100.0 * (double)over8 / n, 100.0 * (double)over32 / n);
}
#endif

#ifdef SOTC_GSFRAME_GPU
/* --gpu --targets: how far each GPU render target is from the reference's (alpha compared up to 0x80). */
static void compare_targets(struct gs_gpu *gpu, const struct gs_ref *ref)
{
    for (int i = 0; i < GS_REF_TARGETS; i++) {
        const struct gs_ref_target *rt = &ref->colour[i];
        uint8_t *g = NULL;
        int w = 0, h = 0;
        if (!rt->used || gs_gpu_read_target(gpu, rt->base, &g, &w, &h, NULL, NULL) != 0 || w != rt->width
            || h != rt->height) {
            free(g);
            continue;
        }
        uint64_t rgb = 0, alpha = 0, over8 = 0;
        for (size_t p = 0; p < (size_t)w * h; p++) {
            const uint8_t *a = rt->rgba + p * 4, *b = g + p * 4;
            int worst = 0;
            for (int c = 0; c < 4; c++) {
                int av = c == 3 && a[c] > 0x80 ? 0x80 : a[c];
                int d = av > b[c] ? av - b[c] : b[c] - av;
                if (c < 3)
                    rgb += (uint64_t)d;
                else
                    alpha += (uint64_t)d;
                worst = d > worst ? d : worst;
            }
            over8 += worst > 8;
        }
        double n = (double)w * h;
        printf("target %03X: GPU vs reference mean %.3f RGB, %.3f alpha; %.3f%% of pixels differ by more than 8\n",
            (unsigned)rt->base, (double)rgb / (n * 3), (double)alpha / n, 100.0 * (double)over8 / n);
        free(g);
    }
}

#endif

/* Writes each colour target as <prefix><fbp>.png, with alpha forced opaque. */
static int write_targets(const struct gs_ref *ref, const char *prefix)
{
    int status = 0;
    for (int i = 0; i < GS_REF_TARGETS; i++) {
        const struct gs_ref_target *rt = &ref->colour[i];
        if (!rt->used)
            continue;
        size_t n = (size_t)rt->width * rt->height * 4;
        uint8_t *img = malloc(n);
        if (!img)
            return 1;
        for (size_t j = 0; j < n; j += 4) {
            memcpy(img + j, rt->rgba + j, 3);
            img[j + 3] = 255;
        }
        char name[1024];
        snprintf(name, sizeof(name), "%s%03X.png", prefix, (unsigned)rt->base);
        if (write_png(name, img, rt->width, rt->height) == 0)
            printf("wrote %s (fbw %u, psm %u, %dx%d)\n", name, (unsigned)rt->fbw, rt->psm, rt->width, rt->height);
        else
            status = 1;
        free(img);
    }
    return status;
}

static void usage(const char *argv0)
{
    fprintf(stderr, "usage: %s <dump.gs> [-o frame.png] [--frame N] [--screenshot shot.png]\n"
                    "       [--targets prefix] [--trace] [--gpu] [--ref ref.png]\n", argv0);
}

int main(int argc, char **argv)
{
    const char *input = NULL, *output = "frame.png", *shot = NULL, *targets = NULL, *ref_output = NULL;
    long stop_frame = 1;
    int trace_on = 0, use_gpu = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc)
            output = argv[++i];
        else if (strcmp(argv[i], "--frame") == 0 && i + 1 < argc)
            stop_frame = strtol(argv[++i], NULL, 10);
        else if (strcmp(argv[i], "--screenshot") == 0 && i + 1 < argc)
            shot = argv[++i];
        else if (strcmp(argv[i], "--trace") == 0)
            trace_on = 1;
        else if (strcmp(argv[i], "--targets") == 0 && i + 1 < argc)
            targets = argv[++i];
        else if (strcmp(argv[i], "--gpu") == 0)
            use_gpu = 1;
        else if (strcmp(argv[i], "--ref") == 0 && i + 1 < argc)
            ref_output = argv[++i];
        else if (!input && argv[i][0] != '-')
            input = argv[i];
        else {
            usage(argv[0]);
            return 2;
        }
    }
    if (!input || stop_frame < 1) {
        usage(argv[0]);
        return 2;
    }
#ifndef SOTC_GSFRAME_GPU
    if (use_gpu || ref_output) {
        fprintf(stderr, "--gpu and --ref need a build with -DSOTC_PORT_SDL=ON\n");
        return 2;
    }
#endif

    size_t size = 0;
    uint8_t *data = read_file(input, &size);
    if (!data) {
        fprintf(stderr, "%s: cannot read\n", input);
        return 1;
    }
    const char *compression = gs_dump_compression(data, size);
    if (compression) {
        fprintf(stderr, "%s: %s-compressed; decompress it first (or set GSDumpCompression to Uncompressed)\n",
            input, compression);
        free(data);
        return 1;
    }
    struct gs_dump dump;
    const char *error = NULL;
    if (gs_dump_open(&dump, data, size, &error) != 0) {
        fprintf(stderr, "%s: %s\n", input, error);
        free(data);
        return 1;
    }
    printf("%s: serial %.*s, crc %08X, state version %u, %zu bytes of packets\n", input, (int)dump.serial_size,
        dump.serial, dump.crc, dump.state_version, dump.packets_size);

    struct gs_freeze freeze;
    if (gs_freeze_parse(dump.state, dump.state_size, &freeze) != 0) {
        fprintf(stderr, "%s: state freeze too small\n", input);
        free(data);
        return 1;
    }

    struct gs_translator t;
    struct gs_ref ref;
    if (gs_translator_init(&t, NULL) != 0) {
        fprintf(stderr, "out of memory\n");
        free(data);
        return 1;
    }
    gs_ref_init(&ref, t.vram);
    t.sink = gs_ref_sink(&ref);
#ifdef SOTC_GSFRAME_GPU
    SDL_GPUDevice *device = NULL;
    struct gs_gpu *gpu = NULL;
    struct tee tee = { &ref, NULL };
    if (use_gpu) {
        if (!SDL_Init(SDL_INIT_VIDEO))
            SDL_ClearError();
        device = gs_gpu_create_device(0);
        gpu = device ? gs_gpu_create(device, t.vram) : NULL;
        if (!gpu) {
            fprintf(stderr, "no GPU backend: %s\n", SDL_GetError());
            if (device)
                SDL_DestroyGPUDevice(device);
            gs_ref_free(&ref);
            gs_translator_free(&t);
            free(data);
            return 1;
        }
        printf("GPU: %s driver\n", SDL_GetGPUDeviceDriver(device));
        tee.gpu = gpu;
        t.sink = (struct gs_sink){ &tee, tee_draw, tee_transfer, tee_vsync };
    }
#endif
    struct trace trace = { t.sink, 0 };
    if (trace_on)
        t.sink = (struct gs_sink){ &trace, trace_draw, trace_transfer, trace_vsync };
    gs_translator_load(&t, &freeze, dump.privregs);

    size_t cursor = 0;
    struct gs_dump_packet packet;
    long frames = 0, pass_start = 0;
    int r;
    for (;;) {
        while ((r = gs_dump_next(&dump, &cursor, &packet)) == 1)
            if (gs_translator_packet(&t, &packet) && ++frames >= stop_frame)
                break;
        /*
         * Past the end, replay the packets from the start, as PCSX2's dump
         * player does. Games that copy last frame's back buffer to the
         * display before drawing need this: the dump's state freeze holds
         * GS memory, not the emulator's render targets, so the first pass
         * copies whatever memory held there.
         */
        if (r != 0 || frames >= stop_frame || frames == pass_start)
            break;
        pass_start = frames;
        cursor = 0;
    }
    if (r < 0)
        fprintf(stderr, "%s: bad packet at offset %zu; stopping there\n", input, cursor);
    if (frames < stop_frame) {
        /* Dumps end without a final vsync: show what was drawn so far. */
        gs_translator_vsync(&t, 0);
        frames++;
        printf("dump ended after %ld vsync(s); showing the state at its end\n", frames - 1);
    }

    const struct gs_stats *s = &t.stats;
    printf("GIF: %llu tags, %llu/%llu/%llu qwords on paths 1/2/3\n", (unsigned long long)s->gif_tags,
        (unsigned long long)s->qwords[1], (unsigned long long)s->qwords[2], (unsigned long long)s->qwords[3]);
    printf("primitives: point %llu, line %llu, line strip %llu, triangle %llu, strip %llu, fan %llu, sprite %llu\n",
        (unsigned long long)s->primitives[0], (unsigned long long)s->primitives[1],
        (unsigned long long)s->primitives[2], (unsigned long long)s->primitives[3],
        (unsigned long long)s->primitives[4], (unsigned long long)s->primitives[5],
        (unsigned long long)s->primitives[6]);
    printf("batches: %llu (%llu vertices); transfers: %llu host, %llu local, %llu readback (%llu bytes)\n",
        (unsigned long long)s->batches, (unsigned long long)s->batch_vertices, (unsigned long long)s->transfers_host,
        (unsigned long long)s->transfers_local, (unsigned long long)s->transfers_readback,
        (unsigned long long)s->transfer_bytes);
    printf("approximated: %llu blends, %llu partial frame masks, %llu without colour clamp; %llu unknown regs\n",
        (unsigned long long)s->blend_approx, (unsigned long long)s->fbmsk_partial,
        (unsigned long long)s->colclamp_off, (unsigned long long)s->unknown_regs);
    printf("reference: %llu pixels, %llu render-target textures (%llu overlaps), %llu mipmapped prims, "
           "%llu bad textures, %llu unsupported targets\n",
        (unsigned long long)ref.stats.pixels, (unsigned long long)ref.stats.rt_textures,
        (unsigned long long)ref.stats.rt_overlaps, (unsigned long long)ref.stats.mip_ignored,
        (unsigned long long)ref.stats.bad_textures, (unsigned long long)ref.stats.unsupported_targets);

    uint64_t pmode, dispfb1, display1, dispfb2, display2;
    memcpy(&pmode, t.privregs + GS_PRIV_PMODE, 8);
    memcpy(&dispfb1, t.privregs + GS_PRIV_DISPFB1, 8);
    memcpy(&display1, t.privregs + GS_PRIV_DISPLAY1, 8);
    memcpy(&dispfb2, t.privregs + GS_PRIV_DISPFB2, 8);
    memcpy(&display2, t.privregs + GS_PRIV_DISPLAY2, 8);
    printf("display: PMODE %llX, DISPFB1 %llX, DISPLAY1 %llX, DISPFB2 %llX, DISPLAY2 %llX\n",
        (unsigned long long)pmode, (unsigned long long)dispfb1, (unsigned long long)display1,
        (unsigned long long)dispfb2, (unsigned long long)display2);

    int status = 0;
#ifdef SOTC_GSFRAME_GPU
    if (gpu) {
        const struct gs_gpu_stats *gs = gs_gpu_get_stats(gpu);
        printf("GPU: %llu passes, %llu snapshots, %llu flushes, %llu textures; approximated: %llu partial masks, %llu FBA blends, "
               "%llu CT16 blends\n",
            (unsigned long long)gs->passes, (unsigned long long)gs->snapshots, (unsigned long long)gs->flushes,
            (unsigned long long)gs->textures,
            (unsigned long long)gs->approx_fbmsk, (unsigned long long)gs->approx_fba_blend,
            (unsigned long long)gs->approx_ct16_blend);
        uint8_t *frame = NULL;
        int fw = 0, fh = 0;
        if (gs_gpu_read_frame(gpu, &frame, &fw, &fh) == 0 && write_png(output, frame, fw, fh) == 0) {
            printf("wrote %s (%dx%d, frame %ld, GPU)\n", output, fw, fh, frames);
            if (ref.frame && fw == ref.frame_width && fh == ref.frame_height)
                compare_frames(ref.frame, frame, fw, fh);
        } else {
            fprintf(stderr, "%s: cannot write the GPU frame (%s)\n", output,
                gs_gpu_error(gpu) ? gs_gpu_error(gpu) : "nothing displayed");
            status = 1;
        }
        free(frame);
        if (gs_gpu_error(gpu))
            fprintf(stderr, "GPU: %llu errors, first: %s\n", (unsigned long long)gs->errors, gs_gpu_error(gpu));
        if (targets)
            compare_targets(gpu, &ref);
        output = ref_output;
    }
#endif
    if (!output) {
        /* --gpu without --ref: the reference frame isn't written. */
    } else if (ref.frame && write_png(output, ref.frame, ref.frame_width, ref.frame_height) == 0)
        printf("wrote %s (%dx%d, frame %ld)\n", output, ref.frame_width, ref.frame_height, frames);
    else {
        fprintf(stderr, "%s: cannot write\n", output);
        status = 1;
    }
    if (targets)
        status |= write_targets(&ref, targets);
    if (shot) {
        if (dump.screenshot
            && write_png(shot, dump.screenshot, (int)dump.screenshot_width, (int)dump.screenshot_height) == 0)
            printf("wrote %s (%ux%u, PCSX2's screenshot)\n", shot, dump.screenshot_width, dump.screenshot_height);
        else {
            fprintf(stderr, "%s: no screenshot in the dump, or cannot write\n", shot);
            status = 1;
        }
    }

#ifdef SOTC_GSFRAME_GPU
    gs_gpu_destroy(gpu);
    if (device)
        SDL_DestroyGPUDevice(device);
    if (use_gpu)
        SDL_Quit();
#endif
    gs_ref_free(&ref);
    gs_translator_free(&t);
    free(data);
    return status;
}
