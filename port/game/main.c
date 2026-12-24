/*
 * The Native port (roadmap.md, M3): the Game modules linked whole, with their
 * data loaded from the owner's Disc image, KERNEL's entry run on an EE thread
 * as the Loader would, and one vsync per loop. Anything Game code needs that
 * nothing provides stops loudly (tools/port_link.py).
 */
#include "disc_image.h"
#include "ee_kernel.h"
#include "gs_ref.h"
#include "gs_translate.h"
#include "lowmem.h"
#include "module_data.h"
#include "sd_spu2.h"
#include "sdk_cdvd.h"
#include "sdk_dma.h"
#include "sdk_graph.h"
#include "sdk_hostfs.h"
#include "sdk_iop.h"
#include "sdk_mc2.h"
#include "sdk_pad.h"
#include "sdk_sg2.h"
#include "sdk_vif.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* One NTSC field. */
#define FRAME_USEC 16683u

extern const ModuleData module_KERNEL, module_MANAGER, module_GAMECORE;
extern const void *port_link_resolve(void *context, const char *name);
extern int ioskernel(int verbose, char *version);
extern void padsysInit(void);
extern void port_find_import_sites(const ModuleData *const *modules, int count);
extern char __loader_version_id__[];

/* The UCRT has these only as inlines, and Game code declares its own: taking
 * their addresses here gives them a definition to link to. */
const void *const game_crt[] = {(const void *)sscanf};

static int load_modules(DiscImage *disc)
{
    static const ModuleData *const modules[] = {&module_KERNEL, &module_MANAGER, &module_GAMECORE};

    for (int i = 0; i < 3; i++) {
        const ModuleData *m = modules[i];
        const char *missing = "";
        DiscFile file;
        void *xff = NULL;
        ModuleStatus status;

        if (disc_find_file(disc, m->file, &file) != DISC_OK || !(xff = malloc(file.size)) ||
            disc_read(disc, (uint64_t)file.lsn * DISC_SECTOR_SIZE, xff, file.size) != DISC_OK) {
            fprintf(stderr, "%s: can't read it\n", m->file);
            free(xff);
            return -1;
        }
        status = module_data_load(m, xff, file.size, port_link_resolve, NULL, &missing);
        free(xff);
        if (status != MODULE_OK) {
            fprintf(stderr, "%s: status %d %s\n", m->file, (int)status, missing);
            return -1;
        }
    }
    port_find_import_sites(modules, 3);
    return 0;
}

/* The Sound driver's RPC server on the SPU2 model, with no audio output
 * (shortcut: silent; open sdk_sg2_sdl instead once the port has a window). */
static int start_sound(void)
{
    static struct spu2 spu;
    static struct sd_spu2 sd;
    static struct sdk_sg2 server;

    spu2_init(&spu);
    sd_spu2_init(&sd, &spu, sdk_iop_ram(), SDK_IOP_RAM_SIZE);
    return sdk_sg2_start(&server, &sd_spu2_ops, &sd, NULL, NULL, NULL);
}

/* libgraph and libdma into the Render translator, drawn by the CPU reference
 * backend (shortcut: nothing on screen; present it once the port has a window). */
static struct gs_ref ref;

static int start_graphics(void)
{
    static struct gs_translator translator;

    if (gs_translator_init(&translator, NULL))
        return -1;
    gs_ref_init(&ref, translator.vram);
    translator.sink = gs_ref_sink(&ref);
    sdk_gs_init(&translator);
    return 0;
}

/* The last displayed frame, for looking at what the game drew. */
static void write_ppm(const char *path)
{
    FILE *f;

    if (!ref.frame || !(f = fopen(path, "wb")))
        return;
    fprintf(f, "P6\n%d %d\n255\n", ref.frame_width, ref.frame_height);
    for (int i = 0; i < ref.frame_width * ref.frame_height; i++)
        fwrite(ref.frame + 4 * i, 1, 3, f);
    fclose(f);
}

/* The Loader calls KERNEL's entry as main(argc = 1, argv = its version). */
static void start_kernel(void *arg)
{
    (void)arg;
    ioskernel(1, __loader_version_id__);
    ee_ExitDeleteThread();
}

/* The drawing a display list ends with FINISH is done by the next field. The
 * GS holds the event while its interrupt is masked (IMR bit 9). */
static void gs_finish(void)
{
    static uint64_t raised;
    const struct gs_translator *t = sdk_gs_translator();

    if (t->finishes == raised || (sceGsGetIMR() & 0x200))
        return;
    raised = t->finishes;
    ee_kernel_raise_intc(EE_INTC_GS);
}

static void vsync(void)
{
    gs_finish();
    sdk_gs_vsync();
    ee_kernel_raise_intc(EE_INTC_VBLANK_START);
    ee_kernel_raise_intc(EE_INTC_VBLANK_END);
}

int main(int argc, char **argv)
{
    DiscImage *disc = NULL;
    EeThreadParam param = {0};
    unsigned long frames = 600;
    const char *screenshot = NULL, *saves = "saves";
    unsigned long tap = 0, every = 0, walk = 0;
    unsigned button = PAD_CROSS;
    Ps2PadState pad;

    setvbuf(stdout, NULL, _IONBF, 0); /* so a stop doesn't lose the log */
    for (int i = 2; i + 1 < argc; i += 2) {
        if (!strcmp(argv[i], "--frames"))
            frames = strtoul(argv[i + 1], NULL, 10);
        else if (!strcmp(argv[i], "--screenshot"))
            screenshot = argv[i + 1];
        else if (!strcmp(argv[i], "--saves"))
            saves = argv[i + 1];
        else if (!strcmp(argv[i], "--tap"))
            tap = strtoul(argv[i + 1], NULL, 10);
        else if (!strcmp(argv[i], "--every"))
            every = strtoul(argv[i + 1], NULL, 10);
        else if (!strcmp(argv[i], "--walk"))
            walk = strtoul(argv[i + 1], NULL, 10);
        else if (!strcmp(argv[i], "--button"))
            button = strcmp(argv[i + 1], "start") ? PAD_CROSS : PAD_START;
    }
    if (argc < 2 || argc % 2 || disc_open(argv[1], &disc) != DISC_OK) {
        fprintf(stderr, "usage: sotc <Disc image> [--frames N] [--screenshot file.ppm] [--saves folder] [--tap frames] [--button cross|start] [--walk frame] [--every frames]\n");
        return 1;
    }
    if (!lowmem_init() || ee_kernel_init(0) || load_modules(disc))
        return 1;
    printf("port: game RAM %#x-%#x\n", (unsigned)lowmem_init(), LOWMEM_EE_RAM_END);
    sdk_cdvd_attach(disc);
    /* The memory card in slot 1, as a folder (ADR 0013). */
    if (hostfs_mkdirs(saves)) {
        fprintf(stderr, "can't make the save folder %s\n", saves);
        return 1;
    }
    sdk_mc2_set_root(saves);
    sdk_mc2_insert(0, 1);
    pad_neutral(&pad);
    sdk_pad_set(0, &pad);
    padsysInit(); /* as the Loader does before KERNEL */
    if (start_graphics() || start_sound()) {
        fprintf(stderr, "can't start graphics or sound\n");
        return 1;
    }

    param.entry = start_kernel;
    param.initPriority = 2;
    ee_StartThread(ee_CreateThread(&param), NULL);
    for (unsigned long i = 0; i < frames; i++) {
        if (tap) { /* presses `button` for a few frames every `tap`, to get past menus */
            pad.buttons = i % tap < 4 && !(walk && i >= walk) ? button : 0;
            memset(pad.pressure, pad.buttons ? 0xFF : 0, sizeof(pad.pressure));
            sdk_pad_set(0, &pad);
        }
        if (walk && i >= walk) { /* holds the left stick down */
            pad.ly = 0xFF; /* toward the camera: the altar is ahead at the start */
            sdk_pad_set(0, &pad);
        }
        ee_kernel_run();
        if (every && screenshot && i % every == 0) { /* file.ppm.<frame> */
            char path[1024];
            snprintf(path, sizeof(path), "%s.%lu", screenshot, i);
            write_ppm(path);
        }
        ee_kernel_advance_time(FRAME_USEC);
        vsync();
    }
    printf("port: ran %lu frames; DMA: %llu sends, %llu tags, %llu errors; VU1: %llu calls, %llu failed; drew %llu pixels\n",
           frames, (unsigned long long)sdk_dma_stats()->sends, (unsigned long long)sdk_dma_stats()->tags,
           (unsigned long long)sdk_dma_stats()->errors, (unsigned long long)sdk_vif_stats()->runs,
           (unsigned long long)sdk_vif_stats()->ignored,
           (unsigned long long)ref.stats.pixels);
    if (screenshot)
        write_ppm(screenshot);
    ee_kernel_shutdown();
    disc_close(disc);
    return 0;
}
