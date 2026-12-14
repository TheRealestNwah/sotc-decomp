/*
 * Plays a few notes through the whole Sound chain, to hear it by hand: the
 * C driver (sound/sg2drv.c) on libsd over the SPU2 model, out through SDL3
 * audio. The instrument is a synthetic ADPCM sine, the notes a C major
 * arpeggio with the hall reverb. Needs no game data.
 *
 *   soundcheck [--dry]     --dry leaves the reverb off
 */
#include "sd_spu2.h"
#include "sg2drv.h"
#include "sound_out.h"

#include <SDL3/SDL.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VOICE 30         /* core 1, voice 6 */
#define BANK_IOP 0x10000 /* the instrument in IOP memory */
#define BANK_SPU 0x20000 /* and in SPU2 memory */

struct check {
    SoundOut *out;
    struct sg2drv *drv;
};

static void rpc(struct check *c, uint32_t cmd, uint32_t a1, uint32_t a2, uint32_t a3)
{
    struct sg2_cmd command = { cmd, a1, a2, a3 };
    uint8_t reply[SG2_REPLY_SIZE];
    sound_out_lock(c->out);
    sg2drv_rpc(c->drv, &command, 1, reply);
    sound_out_unlock(c->out);
}

/* One period of a sine over four ADPCM blocks (112 samples), filter 0,
 * shift 1: samples are nibble << 11. The last block loops to the first. */
static void make_sine(uint8_t *bank)
{
    memset(bank, 0, 64);
    for (int b = 0; b < 4; b++) {
        uint8_t *block = bank + b * 16;
        block[0] = 0x01;
        block[1] = b == 0 ? 0x04 : b == 3 ? 0x03 : 0x00;
        for (int i = 0; i < 28; i++) {
            double x = sin(2 * 3.14159265358979 * (b * 28 + i) / 112.0);
            int nibble = (int)lround(x * 7.0) & 0xF;
            block[2 + i / 2] |= (uint8_t)(nibble << (i & 1) * 4);
        }
    }
}

int main(int argc, char **argv)
{
    int reverb = !(argc > 1 && strcmp(argv[1], "--dry") == 0);
    struct spu2 *spu = calloc(1, sizeof *spu);
    uint8_t *iop = calloc(1, SG2_IOP_RAM_SIZE);
    struct sd_spu2 *sd = calloc(1, sizeof *sd);
    struct check c = { 0, calloc(1, sizeof *c.drv) };
    if (!spu || !iop || !sd || !c.drv) {
        fprintf(stderr, "soundcheck: out of memory\n");
        return 1;
    }
    spu2_init(spu);
    sd_spu2_init(sd, spu, iop, SG2_IOP_RAM_SIZE);
    sg2drv_init(c.drv, iop, &sd_spu2_ops, sd);
    c.out = sound_out_open(spu);
    if (!c.out) {
        fprintf(stderr, "soundcheck: %s\n", sound_out_error());
        return 1;
    }

    rpc(&c, SG2_CHIP_INIT, 0, 0, 0);
    rpc(&c, SG2_MASTER_VOLUME, 0, 0x3FFF, 0x3FFF);
    rpc(&c, SG2_MASTER_VOLUME, 1, 0x3FFF, 0x3FFF);
    make_sine(iop + BANK_IOP);
    rpc(&c, SG2_VOICE_TRANS_WRITE, BANK_IOP, BANK_SPU, 64);
    rpc(&c, SG2_VOICE_SSA, VOICE, BANK_SPU, 0);
    rpc(&c, SG2_VOICE_ADSR, VOICE, 0x00FF, 0x1FC8); /* fast attack, held, release shift 8 */
    rpc(&c, SG2_VOICE_VOLUME, VOICE, 0x2000, 0x2000);
    if (reverb) {
        rpc(&c, SG2_EFFECT_DEPTH, 1, 0x2800, 0x2800);
        rpc(&c, SG2_EFFECT_MODE_CLEAR, 1, 5, 0); /* hall */
        rpc(&c, SG2_EFFECT_SEND, 0, 0, 1u << (VOICE - 24));
    }

    /* The sine's base note: 112 samples at 48 kHz is about A4 (69) at
     * 428.6 Hz; the driver's 441/480 conversion makes it lower still. */
    static const int notes[] = { 60, 64, 67, 72, 67, 64, 60 };
    printf("soundcheck: %s\n", reverb ? "hall reverb" : "dry");
    for (size_t i = 0; i < sizeof notes / sizeof notes[0]; i++) {
        rpc(&c, SG2_VOICE_NOTE_PITCH, VOICE, 69u << 24 | (uint32_t)notes[i] << 16 | 0x40, 0x1000);
        rpc(&c, SG2_KEY_ON, 0, 0, 1u << (VOICE - 24));
        printf("  note %d\n", notes[i]);
        fflush(stdout);
        SDL_Delay(350);
        rpc(&c, SG2_KEY_OFF, 0, 0, 1u << (VOICE - 24));
        SDL_Delay(100);
    }
    SDL_Delay(reverb ? 2000 : 500);
    printf("soundcheck: %llu samples played\n", (unsigned long long)sound_out_frames(c.out));
    sound_out_close(c.out);
    SDL_Quit();
    free(c.drv);
    free(sd);
    free(iop);
    free(spu);
    return 0;
}
