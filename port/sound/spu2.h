/*
 * The SPU2 model (docs/sound-driver.md, "SPU2 features the port needs"):
 * 2 MB of sound memory, two cores of 24 voices, mixed to 48 kHz stereo.
 *
 * Voices play SPU2 ADPCM with loop flags, pitch with 4-point Gaussian
 * interpolation, ADSR envelopes, fixed volumes and noise. Each core sums its
 * voices into dry and effect (wet) paths, adds its sound data input and, on
 * core 1, core 0's output, gates them with MMIX, and applies its master
 * volume; core 1's output is the console's.
 *
 * Registers keep the hardware's encodings (libsd writes them as they are);
 * addresses are in 16-bit words of sound memory, as on the chip.
 * The rules come from the PlayStation's SPU, which the SPU2 cores repeat at
 * 48 kHz (psx-spx, "Sound Processing Unit"). The reverb unit is not
 * modelled yet: the effect path is computed and dropped.
 */
#ifndef SOTC_PORT_SOUND_SPU2_H
#define SOTC_PORT_SOUND_SPU2_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SPU2_RAM_WORDS 0x100000u /* 2 MB */
#define SPU2_VOICES 24
#define SPU2_RATE 48000

enum spu2_phase { SPU2_OFF, SPU2_ATTACK, SPU2_DECAY, SPU2_SUSTAIN, SPU2_RELEASE };

/* MMIX bits: which sources reach the dry output and the effect input. */
enum {
    SPU2_MMIX_EXT_WET_R = 0x001, /* core 1 only: core 0's output */
    SPU2_MMIX_EXT_WET_L = 0x002,
    SPU2_MMIX_EXT_DRY_R = 0x004,
    SPU2_MMIX_EXT_DRY_L = 0x008,
    SPU2_MMIX_IN_WET_R = 0x010, /* sound data input */
    SPU2_MMIX_IN_WET_L = 0x020,
    SPU2_MMIX_IN_DRY_R = 0x040,
    SPU2_MMIX_IN_DRY_L = 0x080,
    SPU2_MMIX_VOICE_WET_R = 0x100, /* the voices */
    SPU2_MMIX_VOICE_WET_L = 0x200,
    SPU2_MMIX_VOICE_DRY_R = 0x400,
    SPU2_MMIX_VOICE_DRY_L = 0x800
};

struct spu2_voice {
    /* registers */
    uint16_t vol_l, vol_r; /* fixed mode: bit 15 clear, bits 0-14 = volume / 2 */
    uint16_t pitch;        /* 0x1000 = one sample per output sample */
    uint16_t adsr1, adsr2;
    uint32_t ssa;  /* start address */
    uint32_t lsax; /* loop address */
    uint32_t nax;  /* address of the block playing */

    /* state */
    int16_t envx; /* envelope level, 0..0x7FFF */
    uint8_t phase;
    uint8_t flags;     /* flag byte of the block playing */
    uint8_t decoded;   /* the block at nax is decoded */
    uint32_t counter;  /* pitch counter: bits 12+ sample within the block, 4-11 interpolation */
    uint32_t env_counter;
    int16_t prev[2];       /* ADPCM decoder history */
    int16_t samples[3 + 28]; /* the previous block's last 3 samples, then this block's */
    int16_t out;           /* last output after the envelope */
};

struct spu2_core {
    struct spu2_voice voice[SPU2_VOICES];
    uint32_t non;                   /* noise on, one bit per voice */
    uint32_t vmixl, vmixr;          /* dry sends */
    uint32_t vmixel, vmixer;        /* effect sends */
    uint32_t endx;                  /* voices that reached a loop end since key on */
    uint16_t mmix;
    uint16_t mvol_l, mvol_r;        /* master volume, encoded like voice volumes */
    int16_t evol_l, evol_r;         /* effect return volume */
    int16_t avol_l, avol_r;         /* external input volume (core 0's output, core 1) */
    int16_t bvol_l, bvol_r;         /* sound data input volume */
    uint16_t attr;                  /* bits 8-13: noise clock */
    uint32_t esa, eea;              /* effect work area */
    int32_t noise_timer;
    uint16_t noise_level;
};

/*
 * Supplies one stereo sample of a core's sound data input; it is called
 * once per core per output sample, before the core mixes.
 */
typedef void (*spu2_input_fn)(void *user, int core, int16_t *l, int16_t *r);

struct spu2 {
    uint16_t ram[SPU2_RAM_WORDS];
    struct spu2_core core[2];
    spu2_input_fn input;
    void *input_user;
};

/* Power-on state: everything zero. */
void spu2_init(struct spu2 *spu);

/* Starts (key on) or releases (key off) the core's voices in mask. */
void spu2_key_on(struct spu2 *spu, int core, uint32_t mask);
void spu2_key_off(struct spu2 *spu, int core, uint32_t mask);

/* Produces frames stereo samples (left, right interleaved). */
void spu2_render(struct spu2 *spu, int16_t *out, int frames);

/* Decodes one 16-byte ADPCM block into 28 samples; prev is the decoder's
 * history (newest first) and is updated. */
void spu2_decode_block(const uint8_t block[16], int16_t prev[2], int16_t out[28]);

/* The voice's NAX as the chip reports it: the word holding the sample
 * playing (the block's header is word 0). */
uint32_t spu2_voice_nax(const struct spu2_voice *v);

/* Steps an envelope phase once, as the voice does each sample. */
void spu2_envelope_tick(struct spu2_voice *v);

/* The volume a voice or master volume register applies: -0x8000..0x7FFE,
 * used as (x * volume) >> 15. */
int32_t spu2_fixed_volume(uint16_t reg);

#ifdef __cplusplus
}
#endif

#endif
