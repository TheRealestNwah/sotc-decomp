/*
 * The Sound driver on SDL3 audio: see sdk_sg2_sdl.h.
 */
#include "sdk_sg2_sdl.h"

#include "sd_spu2.h"
#include "sdk_iop.h"
#include "sdk_sg2.h"
#include "sdk_sif.h"
#include "sound_out.h"

#include <stdlib.h>

struct sdk_sg2_sdl {
    struct spu2 spu;
    struct sd_spu2 sd;
    struct sdk_sg2 server;
    SoundOut *out;
};

static void lock(void *user)
{
    sound_out_lock(user);
}

static void unlock(void *user)
{
    sound_out_unlock(user);
}

struct sdk_sg2_sdl *sdk_sg2_sdl_open(void)
{
    struct sdk_sg2_sdl *host = calloc(1, sizeof *host);
    int started;

    if (!host)
        return NULL;
    spu2_init(&host->spu);
    sd_spu2_init(&host->sd, &host->spu, sdk_iop_ram(), SDK_IOP_RAM_SIZE);
    host->out = sound_out_open(&host->spu);
    if (!host->out) {
        free(host);
        return NULL;
    }
    /* The audio thread is already rendering; starting the driver writes to
     * the model. */
    sound_out_lock(host->out);
    started = sdk_sg2_start(&host->server, &sd_spu2_ops, &host->sd, lock, unlock, host->out);
    sound_out_unlock(host->out);
    if (started != 0) {
        sound_out_close(host->out);
        free(host);
        return NULL;
    }
    return host;
}

void sdk_sg2_sdl_close(struct sdk_sg2_sdl *host)
{
    if (!host)
        return;
    sound_out_close(host->out);
    sdk_sif_shutdown();
    free(host);
}

uint64_t sdk_sg2_sdl_frames(struct sdk_sg2_sdl *host)
{
    return sound_out_frames(host->out);
}
