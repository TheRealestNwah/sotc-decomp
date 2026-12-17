/*
 * The Sound driver behind SIF RPC with SDL3's dummy audio driver rendering it:
 * a voice keyed on over RPC shows an envelope level in a later status block,
 * which only the audio thread can have produced. Exits 77 (skipped) when no
 * audio device can be opened.
 */
#include "check.h"
#include "sdk_sg2_sdl.h"
#include "sdk_sif.h"
#include "sg2drv.h"
#include "sound_out.h"

#include <SDL3/SDL.h>

#include <string.h>

#define VOICE 30 /* core 1, voice 6 */

static sceSifClientData client;
static uint8_t reply[SG2_REPLY_SIZE];

static void call(struct sg2_cmd *cmds, int count)
{
    CHECK_EQ(sceSifCallRpc(&client, 0, SIF_RPCM_NOWAIT, cmds, count * (int)sizeof *cmds, reply, SG2_REPLY_SIZE,
                           NULL, NULL),
             0);
}

static uint32_t envx(void)
{
    uint32_t level;
    memcpy(&level, reply + SG2_REPLY_ENVX + VOICE * 4, sizeof level);
    return level;
}

/* Keys a silent looping block on and waits for its envelope to rise. */
static void play(void)
{
    /* One block that loops on itself: loop end, repeat, loop start. */
    static const uint8_t block[64] = { 0, 0x07 };
    sceSifDmaData dma = { block, sceSifAllocIopHeap(sizeof block), sizeof block, 0 };
    CHECK(sceSifSetDma(&dma, 1) != 0);
    struct sg2_cmd cmds[] = {
        { SG2_CHIP_INIT, 0, 0, 0 },
        { SG2_VOICE_TRANS_WRITE, dma.addr, 0x20000, sizeof block },
        { SG2_VOICE_SSA, VOICE, 0x20000, 0 },
        { SG2_VOICE_ADSR, VOICE, 0x00FF, 0x1FC8 },
        { SG2_KEY_ON, 0, 0, 1u << (VOICE - 24) },
    };
    call(cmds, (int)(sizeof cmds / sizeof cmds[0]));

    uint64_t start = SDL_GetTicks();
    do {
        SDL_Delay(10);
        call(cmds, 0);
    } while (!envx() && SDL_GetTicks() - start < 5000);
    CHECK(envx() != 0);
}

int main(void)
{
    SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");
    struct sdk_sg2_sdl *host = sdk_sg2_sdl_open();
    if (!host) {
        printf("test_sdk_sg2_sdl: skipped (%s)\n", sound_out_error());
        return 77;
    }
    CHECK_EQ(sceSifBindRpc(&client, SG2_RPC_SERVER, 0), 0);
    CHECK(client.serve != NULL);
    play();

    /* A reboot restarts the driver and leaves it bound and working. */
    CHECK_EQ(sceSifRebootIop("cdrom0:\\MODULES\\IOPRP.IMG;1"), 1);
    play();
    CHECK(sdk_sg2_sdl_frames(host) > 0);

    sdk_sg2_sdl_close(host);
    CHECK_EQ(sceSifBindRpc(&client, SG2_RPC_SERVER, 0), 0);
    CHECK(client.serve == NULL);
    SDL_Quit();
    return check_finish("test_sdk_sg2_sdl");
}
