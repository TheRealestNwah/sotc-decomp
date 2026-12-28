/*
 * The Native port (roadmap.md, M3): the Game modules linked whole, with their
 * data loaded from the owner's Disc image, KERNEL's entry run on an EE thread
 * as the Loader would, and one vsync per loop. Anything Game code needs that
 * nothing provides stops loudly (tools/port_link.py).
 *
 * Built with SOTC_PORT_SDL and run without --frames, it opens a window with
 * sound and input and runs until the window closes, drawing on the GPU (the
 * CPU reference backend when there is no device for it).
 */
#include "disc_image.h"
#include "drive.h"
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
#include "vu1_mc.h"
#include "vu1_mc_line.h"
#include "vu1_mc_mesh.h"
#include "vu1_mc_particle.h"
#include "vu1_mc_shadow_volume.h"
#include "vu1_mc_skin.h"
#include "vu1_mc_solid.h"
#include "vu1_mc_solid_dissolve.h"
#include "vu1_mc_solid_pointlight.h"
#include "vu1_mc_solid_water.h"
#ifdef SOTC_PORT_SDL
#include <SDL3/SDL_init.h>
#include "gs_gpu.h"
#include "sdl_gs_thread.h"
#include "sdk_sg2_sdl.h"
#include "sdl_platform.h"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* One NTSC field. */
#define FRAME_USEC 16683u

extern const ModuleData module_KERNEL, module_MANAGER, module_GAMECORE;
extern const void *port_link_resolve(void *context, const char *name);
extern int ioskernel(int verbose, char *version);
extern int getVIntrCnt(void);
extern unsigned char padManagerData[];
extern unsigned int opFlag, D_0017B274;
extern int B_001885F0, opflowAdvertiseDemoStat, titleDemoFinishFlag;
extern char B_0019FD40[]; /* the main camera's context */
extern float D_0017B670[]; /* the world position the camera follows */
extern void padsysInit(void);
extern void port_find_import_sites(const ModuleData *const *modules, int count);
extern char __loader_version_id__[];
extern void bossStatTimeAttackJumpSekiban(int n);
extern void *bossStatGetActiveBoss(void);
extern unsigned char D_00179FE4[]; /* the developers' demo enable flag */

/* The UCRT has these only as inlines, and Game code declares its own: taking
 * their addresses here gives them a definition to link to. */
const void *const game_crt[] = {(const void *)sscanf};

#define MC(set, name) [set] = {micro[set], 0, vu1_mc_##name##_call, vu1_mc_##name##_continue}

/* Runs VU1's microprograms as their C translations: each set's image, from
 * MANAGER.XFF, is how the VIF recognizes it. */
static void register_translations(const uint8_t *xff, size_t size)
{
    static uint8_t micro[VU1_MC_COUNT][VU1_MICRO_SIZE];
    static struct sdk_vif_program programs[VU1_MC_COUNT] = {
        MC(VU1_MC_SOLID, solid),
        MC(VU1_MC_SOLID_WATER, solid_water),
        MC(VU1_MC_SOLID_WATER_REFRACT, solid_water_refract),
        MC(VU1_MC_SOLID_DISSOLVE, solid_dissolve),
        MC(VU1_MC_SOLID_POINTLIGHT, solid_pointlight),
        MC(VU1_MC_SKIN, skin),
        MC(VU1_MC_SKIN_DISSOLVE, skin_dissolve),
        MC(VU1_MC_PARTICLE, particle),
        MC(VU1_MC_SOLID_SHADOW_VOLUME, solid_shadow_volume),
        MC(VU1_MC_SKIN_SHADOW_VOLUME, skin_shadow_volume),
        MC(VU1_MC_MESH, mesh),
        MC(VU1_MC_LINE, line),
        MC(VU1_MC_COLLISION, collision),
    };

    for (int i = 0; i < VU1_MC_COUNT; i++) {
        const uint8_t *packet;
        size_t packet_size;
        int pairs = vu1_mc_find(xff, size, i, &packet, &packet_size) ? -1 : vu1_mc_upload(packet, packet_size, micro[i]);

        if (pairs > 0)
            programs[i].size = (size_t)pairs * 8;
        else
            fprintf(stderr, "no VU1 program %s: it runs on the interpreter\n", vu1_mc_symbol(i));
    }
    sdk_vif_set_programs(programs, VU1_MC_COUNT);
}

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
        if (i == 1)
            register_translations(xff, file.size);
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
 * for runs without a window or an audio device. */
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
 * backend, or the GPU one for a window. */
static struct gs_ref ref;
static struct gs_translator *cpu_translator;
static struct gs_sink draw_sink; /* what --drive's "draw 1" goes back to */
#ifdef SOTC_PORT_SDL
static SDL_GPUDevice *device;
static struct gs_gpu *gpu;
#endif

static int start_graphics(int window, int draw)
{
    static struct gs_translator translator;

    if (gs_translator_init(&translator, NULL))
        return -1;
    gs_ref_init(&ref, translator.vram);
    cpu_translator = &translator;
    if (draw)
        translator.sink = gs_ref_sink(&ref);
#ifdef SOTC_PORT_SDL
    if (window) {
        if ((device = gs_gpu_create_device(0)) && (gpu = gs_gpu_create(device, translator.vram)))
            translator.sink = gs_gpu_sink(gpu);
        else
            fprintf(stderr, "drawing on the CPU: %s\n", SDL_GetError());
    }
#else
    (void)window;
#endif
    draw_sink = translator.sink;
    if (!draw_sink.draw) /* --draw off: the CPU backend, if --drive asks for a picture */
        draw_sink = gs_ref_sink(&ref);
    sdk_gs_init(&translator);
    return 0;
}

/* The last displayed frame, for looking at what the game drew. */
static void write_ppm(const char *path)
{
    const uint8_t *frame = ref.frame;
    int width = ref.frame_width, height = ref.frame_height;
    uint8_t *read = NULL;
    FILE *f;

#ifdef SOTC_PORT_SDL
    if (gpu && !gs_gpu_read_frame(gpu, &read, &width, &height))
        frame = read;
#endif
    if (frame && (f = fopen(path, "wb"))) {
        fprintf(f, "P6\n%d %d\n255\n", width, height);
        for (int i = 0; i < width * height; i++)
            fwrite(frame + 4 * i, 1, 3, f);
        fclose(f);
    }
    free(read);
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

struct run {
    unsigned long i, frames; /* frames 0: until the window closes */
    unsigned long tap, every, walk;
    unsigned button;
    unsigned long colossus, warp; /* --colossus: warp to its fight at frame `warp` */
    const char *screenshot;
    FILE *state; /* --state: a Reference run's state.jsonl */
    int state_frame;
    Ps2PadState pad;
    int drive, draw; /* --drive: a controller on stdin; draw: whether its frames are rasterized */
    uint8_t *pads; /* --pads: an Input Recording to replay, frame for frame */
    unsigned long pad_frames;
#ifdef SOTC_PORT_SDL
    Platform *window;
#endif
};

/* A version 1 .p2m2 file and the number of frames it holds, or NULL. */
static uint8_t *read_recording(const char *path, unsigned long *frames)
{
    FILE *f = fopen(path, "rb");
    uint8_t *data = NULL;
    long size = -1;

    if (f && !fseek(f, 0, SEEK_END))
        size = ftell(f);
    if (size >= PAD_RECORDING_HEADER && !fseek(f, 0, SEEK_SET) && (data = malloc((size_t)size)) &&
        (fread(data, 1, (size_t)size, f) != (size_t)size || data[0] != 1)) {
        free(data);
        data = NULL;
    }
    if (f)
        fclose(f);
    if (data)
        *frames = (unsigned long)(size - PAD_RECORDING_HEADER) / PAD_RECORDING_FRAME;
    return data;
}

/* The fields of the boot-to-title Reference run (config/refrun/state.toml),
 * once per vsync count, for tools/refrun.py diff. */
static void write_state(struct run *r)
{
    int frame = getVIntrCnt();

    if (frame == r->state_frame)
        return;
    r->state_frame = frame;
    float camera[3];

    memcpy(camera, B_0019FD40 + 0x140, sizeof(camera));
    fprintf(r->state,
            "{\"frame\": %d, \"fields\": {\"op_flag\": %u, \"opflow_menu_state\": %u, \"advertise_demo_status\": %u, "
            "\"title_menu_state\": %u, \"title_demo_finished\": %u, \"camera_position\": [%.9g, %.9g, %.9g], "
            "\"camera_target_position\": [%.9g, %.9g, %.9g], \"pad_manager_head\": \"",
            frame, opFlag, (unsigned)B_001885F0, (unsigned)opflowAdvertiseDemoStat, D_0017B274,
            (unsigned)titleDemoFinishFlag, camera[0], camera[1], camera[2], D_0017B670[0], D_0017B670[1],
            D_0017B670[2]);
    for (int i = 0; i < 96; i++)
        fprintf(r->state, "%02x", padManagerData[i]);
    fprintf(r->state, "\"}}\n");
    fflush(r->state);
}

/* One field. `host` is the window's pad state, NULL without one. Returns 0
 * after the last frame. */
static int step(void *user, const Ps2PadState *host)
{
    struct run *r = user;

    if (host)
        r->pad = *host;
    if (r->tap) { /* presses `button` for a few frames every `tap`, to get past menus */
        r->pad.buttons = r->i % r->tap < 4 && !(r->walk && r->i >= r->walk) ? r->button : 0;
        memset(r->pad.pressure, r->pad.buttons ? 0xFF : 0, sizeof(r->pad.pressure));
    }
    if (r->walk && r->i >= r->walk) /* holds the left stick down */
        r->pad.ly = 0xFF; /* toward the camera: the altar is ahead at the start */
    if (r->pads) { /* port 1 of the recording; nothing held after its end */
        if (r->i < r->pad_frames)
            pad_from_recording(r->pads + PAD_RECORDING_HEADER + r->i * PAD_RECORDING_FRAME, &r->pad);
        else
            pad_neutral(&r->pad);
    }
    char shot[1024] = "";

    if (r->drive) {
        int draw = r->draw;

        drive_state(r->i);
        if (!drive_read(&r->pad, &draw, shot, sizeof(shot)))
            return 0;
        if (draw != r->draw) {
            static const struct gs_sink none;

#ifdef SOTC_PORT_SDL
            gs_thread_sync();
#endif
            r->draw = draw;
            cpu_translator->sink = draw ? draw_sink : none;
        }
    }
    sdk_pad_set(0, &r->pad);
    if (r->colossus && r->i == r->warp) {
        if (!bossStatGetActiveBoss()) /* no game is running yet */
            fprintf(stderr, "port: --warp %lu: no boss is active, not warping\n", r->warp);
        else {
            printf("port: warping to colossus %lu at frame %lu\n", r->colossus, r->i);
            bossStatTimeAttackJumpSekiban((int)r->colossus - 1); /* the game's own, as time attack */
        }
    }
    ee_kernel_run();
#ifdef SOTC_PORT_SDL
    gs_thread_sync(); /* before the picture and the GS interrupt are read */
#endif
    if (r->state)
        write_state(r);
    if (shot[0])
        write_ppm(shot);
    if (r->every && r->screenshot && r->i % r->every == 0) { /* file.ppm.<frame> */
        char path[1024];
        snprintf(path, sizeof(path), "%s.%lu", r->screenshot, r->i);
        write_ppm(path);
    }
    ee_kernel_advance_time(FRAME_USEC);
    vsync();
#ifdef SOTC_PORT_SDL
    if (r->window) {
        int width = ref.frame_width, height = ref.frame_height, status = 0;
        SDL_GPUTexture *frame = gpu ? gs_gpu_frame(gpu, &width, &height) : NULL;

        if (frame)
            status = platform_present_texture(r->window, device, frame, width, height);
        else if (!gpu && ref.frame)
            status = platform_present(r->window, ref.frame, width, height);
        if (status)
            fprintf(stderr, "can't show the frame: %s\n", platform_error());
    }
#endif
    return ++r->i != r->frames;
}

int main(int argc, char **argv)
{
    DiscImage *disc = NULL;
    EeThreadParam param = {0};
    struct run r = {.button = PAD_CROSS};
    const char *saves = NULL;
    static char save_root[1024];
    int window = 0, draw = 1, gs_on_thread = 1, offscreen = 0;
#ifdef SOTC_PORT_SDL
    struct sdk_sg2_sdl *sound = NULL;
#endif

    setvbuf(stdout, NULL, _IONBF, 0); /* so a stop doesn't lose the log */
    for (int i = 2; i + 1 < argc; i += 2) {
        if (!strcmp(argv[i], "--frames"))
            r.frames = strtoul(argv[i + 1], NULL, 10);
        else if (!strcmp(argv[i], "--screenshot"))
            r.screenshot = argv[i + 1];
        else if (!strcmp(argv[i], "--state")) {
            if (!(r.state = fopen(argv[i + 1], "w"))) {
                fprintf(stderr, "can't write %s\n", argv[i + 1]);
                return 1;
            }
        } else if (!strcmp(argv[i], "--pads")) {
            if (!(r.pads = read_recording(argv[i + 1], &r.pad_frames))) {
                fprintf(stderr, "can't read the Input Recording %s\n", argv[i + 1]);
                return 1;
            }
        } else if (!strcmp(argv[i], "--draw"))
            draw = strcmp(argv[i + 1], "off") != 0; /* off: faster runs without pictures */
        else if (!strcmp(argv[i], "--drive"))
            r.drive = strcmp(argv[i + 1], "off") != 0;
        else if (!strcmp(argv[i], "--gpu"))
            offscreen = strcmp(argv[i + 1], "off") != 0; /* draw on the GPU without a window */
        else if (!strcmp(argv[i], "--gs-thread"))
            gs_on_thread = strcmp(argv[i + 1], "off") != 0;
        else if (!strcmp(argv[i], "--saves"))
            saves = argv[i + 1];
        else if (!strcmp(argv[i], "--tap"))
            r.tap = strtoul(argv[i + 1], NULL, 10);
        else if (!strcmp(argv[i], "--every"))
            r.every = strtoul(argv[i + 1], NULL, 10);
        else if (!strcmp(argv[i], "--walk"))
            r.walk = strtoul(argv[i + 1], NULL, 10);
        else if (!strcmp(argv[i], "--colossus")) {
            r.colossus = strtoul(argv[i + 1], NULL, 10);
            if (r.colossus < 1 || r.colossus > 16) {
                fprintf(stderr, "--colossus takes 1 to 16\n");
                return 1;
            }
        } else if (!strcmp(argv[i], "--warp"))
            r.warp = strtoul(argv[i + 1], NULL, 10);
        else if (!strcmp(argv[i], "--button"))
            r.button = strcmp(argv[i + 1], "start") ? PAD_CROSS : PAD_START;
    }
    if (argc < 2 || argc % 2 || disc_open(argv[1], &disc) != DISC_OK) {
        fprintf(stderr, "usage: sotc <Disc image> [--frames N] [--screenshot file.ppm] [--saves folder] [--tap frames] [--button cross|start] [--walk frame] [--every frames] [--state file.jsonl] [--draw on|off] [--gpu on|off] [--pads file.p2m2] [--drive on] [--gs-thread on|off] [--colossus 1-16 --warp frame]\n");
        return 1;
    }
    if (!lowmem_init() || ee_kernel_init(0) || load_modules(disc))
        return 1;
    printf("port: game RAM %#x-%#x\n", (unsigned)lowmem_init(), LOWMEM_EE_RAM_END);
    sdk_cdvd_attach(disc);
    if (r.colossus) /* no title or opening: straight into a new game, so --warp can be early */
        memset(D_00179FE4, 0, 4);
#ifdef SOTC_PORT_SDL
    window = !r.frames && !r.drive;
    if (window) {
        if (!(r.window = platform_open("sotc", 1280, 960))) {
            fprintf(stderr, "can't open a window: %s\n", platform_error());
            return 1;
        }
        if (!saves && !platform_save_root(save_root, sizeof(save_root)))
            saves = save_root;
    }
#endif
    if (!window && !r.frames && !r.drive) /* a controller ends the run itself */
        r.frames = 600;
    r.draw = draw;
#ifdef SOTC_PORT_SDL
    if (offscreen && !window && !SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "--gpu: %s\n", SDL_GetError());
        return 1;
    }
#else
    if (offscreen) {
        fprintf(stderr, "--gpu needs a SOTC_PORT_SDL build\n");
        return 1;
    }
#endif
    /* The memory card in slot 1, as a folder (ADR 0013). */
    if (!saves)
        saves = "saves";
    if (hostfs_mkdirs(saves)) {
        fprintf(stderr, "can't make the save folder %s\n", saves);
        return 1;
    }
    sdk_mc2_set_root(saves);
    sdk_mc2_insert(0, 1);
    pad_neutral(&r.pad);
    sdk_pad_set(0, &r.pad);
    padsysInit(); /* as the Loader does before KERNEL */
#ifdef SOTC_PORT_SDL
    if (window && !(sound = sdk_sg2_sdl_open()))
        fprintf(stderr, "no sound: can't open the audio output\n");
    if (start_graphics(window || offscreen, draw) || (!sound && start_sound())) {
#else
    if (start_graphics(window, draw) || start_sound()) {
#endif
        fprintf(stderr, "can't start graphics or sound\n");
        return 1;
    }
#ifdef SOTC_PORT_SDL
    if (gs_on_thread && gs_thread_start(sdk_gs_translator()))
        fprintf(stderr, "drawing on the game's thread: %s\n", SDL_GetError());
#else
    (void)gs_on_thread;
#endif

    param.entry = start_kernel;
    param.initPriority = 2;
    ee_StartThread(ee_CreateThread(&param), NULL);
#ifdef SOTC_PORT_SDL
    if (window)
        platform_run(r.window, step, &r);
    else
#endif
        while (step(&r, NULL))
            ;
#ifdef SOTC_PORT_SDL
    gs_thread_stop();
#endif
    printf("port: ran %lu frames; DMA: %llu sends, %llu tags, %llu errors; VU1: %llu calls (%llu translated), %llu failed; drew %llu pixels\n",
           r.i, (unsigned long long)sdk_dma_stats()->sends, (unsigned long long)sdk_dma_stats()->tags,
           (unsigned long long)sdk_dma_stats()->errors, (unsigned long long)sdk_vif_stats()->runs,
           (unsigned long long)sdk_vif_stats()->translated,
           (unsigned long long)sdk_vif_stats()->ignored,
           (unsigned long long)ref.stats.pixels);
    if (r.screenshot)
        write_ppm(r.screenshot);
#ifdef SOTC_PORT_SDL
    if (sound)
        sdk_sg2_sdl_close(sound);
    gs_gpu_destroy(gpu);
    platform_close(r.window);
    if (device)
        SDL_DestroyGPUDevice(device);
#endif
    ee_kernel_shutdown();
    disc_close(disc);
    return 0;
}
