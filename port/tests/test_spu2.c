/*
 * The SPU2 model (sound/spu2.c), on hand-computed values: ADPCM blocks,
 * envelopes, noise, interpolation, loops and the core mixer. The expected
 * numbers follow psx-spx's formulas worked out by hand, not the code.
 */
#include "check.h"
#include "spu2.h"

#include <stdlib.h>
#include <string.h>

static void test_decode(void)
{
    int16_t prev[2] = { 0, 0 }, out[28];
    uint8_t block[16] = { 0 };

    /* Filter 0, shift 0: each nibble is the sample's top 4 bits. */
    block[2] = 0xF1; /* 1, -1 */
    block[3] = 0x87; /* 7, -8 */
    spu2_decode_block(block, prev, out);
    CHECK_EQ(out[0], 0x1000);
    CHECK_EQ(out[1], -0x1000);
    CHECK_EQ(out[2], 0x7000);
    CHECK_EQ(out[3], -0x8000);
    CHECK_EQ(out[4], 0);
    CHECK_EQ(prev[0], 0);
    CHECK_EQ(prev[1], 0);

    /* Shift 4 and the reserved shift 13, which acts as 9. */
    memset(block, 0, sizeof block);
    block[0] = 0x04;
    block[2] = 0x07;
    spu2_decode_block(block, prev, out);
    CHECK_EQ(out[0], 0x700);
    block[0] = 0x0D;
    block[2] = 0xF1;
    spu2_decode_block(block, prev, out);
    CHECK_EQ(out[0], 8);
    CHECK_EQ(out[1], -8);

    /* Filter 1 (60/64) from history 0x100: (0x100 * 60 + 32) >> 6 = 240, ... */
    memset(block, 0, sizeof block);
    block[0] = 0x1C;
    prev[0] = 0x100;
    prev[1] = 0;
    spu2_decode_block(block, prev, out);
    CHECK_EQ(out[0], 240);
    CHECK_EQ(out[1], 225);
    CHECK_EQ(out[2], 211);
    CHECK_EQ(out[3], 198);

    /* Filter 2 (115, -52) rounds down: (-0x100 * 115 + 0x200 * -52 + 32) >> 6 = -876. */
    block[0] = 0x2C;
    prev[0] = -0x100;
    prev[1] = 0x200;
    spu2_decode_block(block, prev, out);
    CHECK_EQ(out[0], -876);
    CHECK_EQ(out[1], -1366);
    CHECK_EQ(out[2], -1743);
    CHECK_EQ(out[3], -2022);
    CHECK_EQ(prev[0], out[27]);
    CHECK_EQ(prev[1], out[26]);

    /* Filter 4 saturates; filters 5-7 act as 4. */
    block[0] = 0x40;
    block[2] = 0x77;
    prev[0] = 0x7000;
    prev[1] = 0;
    spu2_decode_block(block, prev, out);
    CHECK_EQ(out[0], 0x7FFF);
    CHECK_EQ(out[1], 0x7FFF);
    int16_t out7[28], prev7[2] = { 0x7000, 0 };
    block[0] = 0x70;
    spu2_decode_block(block, prev7, out7);
    CHECK(memcmp(out, out7, sizeof out) == 0);
}

static void test_envelope(void)
{
    struct spu2_voice v;
    memset(&v, 0, sizeof v);

    /* Linear attack, shift 0, step +7: +0x3800 a sample; then exponential
     * decay, shift 0: -0x4000 * level >> 15; sustain level 0 is 0x800. */
    v.adsr1 = 0x0000;
    v.adsr2 = 0x7FC0; /* sustain never steps */
    v.phase = SPU2_ATTACK;
    spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 0x3800);
    spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 0x7000);
    spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 0x7FFF);
    CHECK_EQ(v.phase, SPU2_DECAY);
    static const int16_t decay[] = { 0x3FFF, 0x1FFF, 0x0FFF, 0x07FF };
    for (int i = 0; i < 4; i++) {
        spu2_envelope_tick(&v);
        CHECK_EQ(v.envx, decay[i]);
    }
    CHECK_EQ(v.phase, SPU2_SUSTAIN);
    spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 0x07FF);

    /* Exponential attack: above 0x6000, shift 0 steps a quarter as far. */
    memset(&v, 0, sizeof v);
    v.adsr1 = 0x8000;
    v.phase = SPU2_ATTACK;
    spu2_envelope_tick(&v);
    spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 0x7000);
    spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 0x7000 + 0xE00);

    /* Shift 13: step +7 every fourth sample. */
    memset(&v, 0, sizeof v);
    v.adsr1 = 13 << 10;
    v.phase = SPU2_ATTACK;
    for (int i = 0; i < 3; i++)
        spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 0);
    spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 7);
    for (int i = 0; i < 4; i++)
        spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 14);

    /* All attack rate bits set: never steps. */
    memset(&v, 0, sizeof v);
    v.adsr1 = 0x7F00;
    v.phase = SPU2_ATTACK;
    for (int i = 0; i < 100; i++)
        spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 0);

    /* Linear release, shift 0: -0x4000 a sample, then off. */
    memset(&v, 0, sizeof v);
    v.envx = 0x6000;
    v.phase = SPU2_RELEASE;
    spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 0x2000);
    spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 0);
    CHECK_EQ(v.phase, SPU2_OFF);

    /* Sustain decreasing linear, shift 11, step -8 (0x4000 | 11 << 8). */
    memset(&v, 0, sizeof v);
    v.adsr2 = 0x4000 | 11 << 8;
    v.envx = 0x100;
    v.phase = SPU2_SUSTAIN;
    spu2_envelope_tick(&v);
    CHECK_EQ(v.envx, 0x100 - 8);
}

static void test_volume(void)
{
    CHECK_EQ(spu2_fixed_volume(0x3FFF), 0x7FFE);
    CHECK_EQ(spu2_fixed_volume(0x0001), 2);
    CHECK_EQ(spu2_fixed_volume(0x4000), -0x8000);
    CHECK_EQ(spu2_fixed_volume(0x7FFF), -2);
}

/* A voice held at full envelope (in a sustain that never steps), so its output is the interpolated sample. */
static struct spu2_voice *full_voice(struct spu2 *spu, int core, int n, uint32_t ssa, uint16_t pitch)
{
    struct spu2_voice *v = &spu->core[core].voice[n];
    v->ssa = ssa;
    v->pitch = pitch;
    v->adsr2 = 0x7FC0; /* sustain never steps */
    spu2_key_on(spu, core, 1u << n);
    v->phase = SPU2_SUSTAIN;
    v->envx = 0x7FFF;
    return v;
}

/* Writes an ADPCM block with filter 0 and shift 0 (samples = nibble << 12). */
static void put_block(struct spu2 *spu, uint32_t addr, uint8_t flags, const uint8_t *nibbles28)
{
    uint8_t b[16] = { 0x00, flags };
    for (int i = 0; i < 28; i++)
        b[2 + i / 2] |= (uint8_t)((nibbles28[i] & 0xF) << (i & 1) * 4);
    for (int i = 0; i < 8; i++)
        spu->ram[addr + (uint32_t)i] = (uint16_t)(b[i * 2] | b[i * 2 + 1] << 8);
}

static void core_route_all(struct spu2 *spu, int core, uint32_t voices)
{
    struct spu2_core *c = &spu->core[core];
    c->vmixl = c->vmixr = voices;
    c->mmix = 0xFFF;
    c->mvol_l = c->mvol_r = 0x3FFF;
    c->avol_l = c->avol_r = 0x7FFF;
}

static void test_voice(struct spu2 *spu)
{
    spu2_init(spu);
    uint8_t nib[28] = { 0 };
    nib[0] = 4;
    nib[1] = 2;
    nib[2] = 1;
    put_block(spu, 0x5000, 0x00, nib);
    memset(nib, 0, sizeof nib);
    put_block(spu, 0x5008, 0x01, nib); /* end, no repeat */
    struct spu2_voice *v = full_voice(spu, 0, 3, 0x5000, 0x1000);
    v->vol_l = v->vol_r = 0x3FFF;
    core_route_all(spu, 0, 1u << 3);
    core_route_all(spu, 1, 0);

    /* At pitch 0x1000 the interpolation index stays 0: the output is
     * (gauss[0xFF] s[-3] >> 15) + (gauss[0x1FF] s[-2] >> 15)
     * + (gauss[0x100] s[-1] >> 15) + (gauss[0] s[0] >> 15),
     * with gauss[0] = -1, gauss[0xFF] = 0x12C7, gauss[0x100] = 0x1307,
     * gauss[0x1FF] = 0x59B3. Samples: 0x4000, 0x2000, 0x1000, 0, ... */
    int32_t expect[6];
    expect[0] = (-1 * 0x4000) >> 15;                                                /* -1 */
    expect[1] = (0x1307 * 0x4000 >> 15) + ((-1 * 0x2000) >> 15);                   /* 0x983 - 1 */
    expect[2] = (0x59B3 * 0x4000 >> 15) + (0x1307 * 0x2000 >> 15) + ((-0x1000) >> 15);
    expect[3] = (0x12C7 * 0x4000 >> 15) + (0x59B3 * 0x2000 >> 15) + (0x1307 * 0x1000 >> 15);
    expect[4] = (0x12C7 * 0x2000 >> 15) + (0x59B3 * 0x1000 >> 15);
    expect[5] = 0x12C7 * 0x1000 >> 15;
    int16_t out[2 * 64];
    for (int i = 0; i < 6; i++) {
        int32_t env = expect[i] * 0x7FFF >> 15;
        int32_t voice = env * 0x7FFE >> 15;
        int32_t master = voice * 0x7FFE >> 15; /* core 0's master volume */
        int32_t chained = master * 0x7FFF >> 15; /* core 1's AVOL, then its master volume */
        chained = chained * 0x7FFE >> 15;
        spu2_render(spu, out, 1);
        CHECK_EQ(v->out, env);
        CHECK_EQ(out[0], chained);
        CHECK_EQ(out[1], chained);
    }

    /* The next block starts after 28 samples; its end flag without repeat
     * stops the voice after it, sets ENDX and jumps to the loop address. */
    spu2_render(spu, out, 28 - 6);
    CHECK_EQ(v->nax, 0x5008u);
    CHECK_EQ(spu->core[0].endx, 0u);
    spu2_render(spu, out, 28);
    CHECK_EQ(spu->core[0].endx, 1u << 3);
    CHECK_EQ(v->phase, SPU2_OFF);
    CHECK_EQ(v->envx, 0);
    CHECK_EQ(v->nax, 0u); /* lsax was never set */

    /* Key on clears ENDX and restarts from the start address. */
    spu2_key_on(spu, 0, 1u << 3);
    CHECK_EQ(spu->core[0].endx, 0u);
    CHECK_EQ(v->nax, 0x5000u);
    CHECK_EQ(v->phase, SPU2_ATTACK);
}

static void test_loop(struct spu2 *spu)
{
    spu2_init(spu);
    uint8_t nib[28] = { 0 };
    put_block(spu, 0x100, 0x04, nib); /* loop start */
    put_block(spu, 0x108, 0x00, nib);
    put_block(spu, 0x110, 0x03, nib); /* loop end + repeat */
    struct spu2_voice *v = full_voice(spu, 1, 23, 0x100, 0x2000);
    int16_t out[2 * 64];
    spu2_render(spu, out, 1);
    CHECK_EQ(v->lsax, 0x100u);
    spu2_render(spu, out, 13);
    CHECK_EQ(v->nax, 0x108u); /* 14 samples at pitch 0x2000 = one block */
    spu2_render(spu, out, 14);
    CHECK_EQ(v->nax, 0x110u);
    spu2_render(spu, out, 14);
    CHECK_EQ(v->nax, 0x100u);
    CHECK_EQ(spu->core[1].endx, 1u << 23);
    CHECK_EQ(v->phase, SPU2_SUSTAIN); /* repeating keeps it playing */

    /* Pitch above 0x3FFF plays at 0x4000: one block per 7 samples. */
    v->pitch = 0xFFFF;
    spu2_render(spu, out, 7);
    CHECK_EQ(v->nax, 0x108u);

    /* Key off starts the release. */
    spu2_key_off(spu, 1, 1u << 23);
    CHECK_EQ(v->phase, SPU2_RELEASE);
}

static void test_noise(struct spu2 *spu)
{
    spu2_init(spu);
    struct spu2_core *c = &spu->core[0];
    c->attr = 0xF << 10; /* shift 15, step 4: a new level every sample */
    static const uint16_t levels[] = { 0x1, 0x3, 0x7, 0xF, 0x1F, 0x3F, 0x7F, 0xFF, 0x1FF, 0x3FF, 0x7FF, 0xFFE, 0x1FFD, 0x3FFA };
    struct spu2_voice *v = full_voice(spu, 0, 0, 0, 0);
    c->non = 1;
    int16_t out[2];
    for (int i = 0; i < 14; i++) {
        spu2_render(spu, out, 1);
        CHECK_EQ(c->noise_level, levels[i]);
        CHECK_EQ(v->out, (int16_t)levels[i] * 0x7FFF >> 15);
    }

    /* Shift 0, step 4: the first sample shifts, the next 32767 don't. */
    spu2_init(spu);
    c->attr = 0;
    spu2_render(spu, out, 1);
    CHECK_EQ(c->noise_level, 1);
    for (int i = 0; i < 32767; i++)
        spu2_render(spu, out, 1);
    CHECK_EQ(c->noise_level, 1);
    spu2_render(spu, out, 1);
    CHECK_EQ(c->noise_level, 3);
}

struct input_feed {
    int calls[2];
    int16_t l, r;
};

static void feed(void *user, int core, int16_t *l, int16_t *r)
{
    struct input_feed *f = user;
    f->calls[core]++;
    *l = f->l;
    *r = f->r;
}

static void test_mixer(struct spu2 *spu)
{
    struct input_feed f = { { 0, 0 }, 0x4000, -0x4000 };
    int16_t out[2];
    spu2_init(spu);
    spu->input = feed;
    spu->input_user = &f;
    struct spu2_core *c0 = &spu->core[0], *c1 = &spu->core[1];

    /* Nothing routed: silence, but the input is still read once a core. */
    spu2_render(spu, out, 1);
    CHECK_EQ(out[0], 0);
    CHECK_EQ(out[1], 0);
    CHECK_EQ(f.calls[0], 1);
    CHECK_EQ(f.calls[1], 1);

    /* Core 0's sound data input: BVOL, the dry input gate, core 0's master
     * volume, then core 1's external input. */
    c0->bvol_l = 0x4000;
    c0->bvol_r = 0x7FFF;
    c0->mmix = SPU2_MMIX_IN_DRY_L | SPU2_MMIX_IN_DRY_R;
    c0->mvol_l = c0->mvol_r = 0x3FFF;
    c1->avol_l = c1->avol_r = 0x7FFF;
    c1->mmix = SPU2_MMIX_EXT_DRY_L | SPU2_MMIX_EXT_DRY_R;
    c1->mvol_l = 0x3FFF;
    c1->mvol_r = 0x2000; /* half */
    spu2_render(spu, out, 1);
    int32_t l = 0x4000 * 0x4000 >> 15;     /* 0x2000 */
    int32_t r = -0x4000 * 0x7FFF >> 15;    /* -0x4000 */
    l = (l * 0x7FFE >> 15) * 0x7FFF >> 15; /* core 0 master, core 1 AVOL */
    r = (r * 0x7FFE >> 15) * 0x7FFF >> 15;
    CHECK_EQ(out[0], l * 0x7FFE >> 15);
    CHECK_EQ(out[1], r * 0x4000 >> 15);

    /* Core 1 drops the external input when its gate is off; core 0 ignores
     * its external gates. */
    c1->mmix = SPU2_MMIX_EXT_WET_L | SPU2_MMIX_EXT_WET_R;
    spu2_render(spu, out, 1);
    CHECK_EQ(out[0], 0);
    c0->mmix = 0xFFF & ~(SPU2_MMIX_IN_DRY_L | SPU2_MMIX_IN_DRY_R);
    c1->mmix = SPU2_MMIX_EXT_DRY_L;
    spu2_render(spu, out, 1);
    CHECK_EQ(out[0], 0);

    /* Saturation: two full voices of 0x7000 clamp at 0x7FFF. */
    spu2_init(spu);
    uint8_t nib[28];
    memset(nib, 7, sizeof nib);
    put_block(spu, 0x200, 0x03, nib);
    for (int n = 0; n < 2; n++) {
        struct spu2_voice *v = full_voice(spu, 1, n, 0x200, 0);
        v->vol_l = v->vol_r = 0x3FFF;
    }
    core_route_all(spu, 1, 3);
    /* Pitch 0 holds the counter: at sample 3, all four taps are 0x7000,
     * about 0x6F8F a voice, 0xDF1A for both. */
    for (int n = 0; n < 2; n++)
        spu->core[1].voice[n].counter = 3 << 12;
    spu2_render(spu, out, 1);
    CHECK_EQ(out[0], 0x7FFF * 0x7FFE >> 15);
}

/* A reverb area of 0x100 words at 0x1000, every register at its own
 * address so each stage can be read back. */
static struct spu2_core *reverb_core(struct spu2 *spu)
{
    spu2_init(spu);
    struct spu2_core *c = &spu->core[0];
    struct spu2_reverb *r = &c->reverb;
    c->esa = 0x1000;
    c->eea = 0x10FF;
    c->attr = 0x80;
    r->pos = 0x1000;
    static const uint32_t addr[SPU2_R_ADDRS] = {
        0x10, 0x30, 0xA0, 0xA8, 0xB0, 0xB8, 0xF0, 0xF0, 0x40, 0x58,
        0xC0, 0xC8, 0xD0, 0xD8, 0xF0, 0xF0, 0x60, 0x70, 0x80, 0x90,
    };
    memcpy(r->addr, addr, sizeof addr);
    return c;
}

static void test_reverb(struct spu2 *spu)
{
    struct spu2_core *c = reverb_core(spu);
    struct spu2_reverb *r = &c->reverb;
    int32_t l, rr;

    /* Same side: (Lin + [dLSAME] vWALL - [mLSAME - 1]) vIIR + [mLSAME - 1],
     * Lin = vLIN * 0x2000 = 0x1000: (0x1000 - 0x800) / 2 + 0x800 = 0xC00.
     * Different side, from zero memory: 0x1000 / 2 = 0x800. */
    r->vol[SPU2_R_VLIN] = 0x4000;
    r->vol[SPU2_R_VIIR] = 0x4000;
    spu->ram[0x100F] = 0x0800;
    /* Comb: vCOMB1 [mLCOMB1] = 0x2000 / 2 = 0x1000. APF1 with vAPF1 1/4 and
     * [mLAPF1 - 0x10] = 0x400: 0x1000 - 0x100 = 0xF00 is stored, and
     * 0xF00 / 4 + 0x400 = 0x7C0 goes on. APF2 with vAPF2 0 stores 0x7C0 and
     * passes on just [mLAPF2 - 8] = 0x123. */
    r->vol[SPU2_R_VCOMB1] = 0x4000;
    spu->ram[0x10A0] = 0x2000;
    r->vol[SPU2_R_VAPF1] = 0x2000;
    r->dapf1 = 0x10;
    spu->ram[0x1050] = 0x0400;
    r->dapf2 = 8;
    spu->ram[0x1078] = 0x0123;
    spu2_reverb_step(spu, 0, 0x2000, 0, &l, &rr);
    CHECK_EQ(spu->ram[0x1010], 0x0C00);
    CHECK_EQ(spu->ram[0x1040], 0x0800);
    CHECK_EQ(spu->ram[0x1030], 0);
    CHECK_EQ(spu->ram[0x1060], 0x0F00);
    CHECK_EQ(spu->ram[0x1080], 0x07C0);
    CHECK_EQ(l, 0x123);
    CHECK_EQ(rr, 0);
    CHECK_EQ(r->pos, 0x1001u);

    /* Addresses wrap within the area; the position wraps at EEA. */
    c = reverb_core(spu);
    r = &c->reverb;
    r->pos = 0x10FF;
    r->vol[SPU2_R_VLIN] = 0x4000;
    r->vol[SPU2_R_VIIR] = 0x7FFF;
    spu2_reverb_step(spu, 0, 0x2000, 0, &l, &rr);
    CHECK_EQ(spu->ram[0x100F], 0x0FFF); /* 0x10FF + 0x10 */
    CHECK_EQ(r->pos, 0x1000u);

    /* Effect writes off: nothing is stored, the reads still produce output. */
    c = reverb_core(spu);
    r = &c->reverb;
    c->attr = 0;
    r->vol[SPU2_R_VLIN] = 0x4000;
    r->vol[SPU2_R_VIIR] = 0x4000;
    r->dapf2 = 8;
    spu->ram[0x1078] = 0x0123;
    spu2_reverb_step(spu, 0, 0x2000, 0, &l, &rr);
    CHECK_EQ(spu->ram[0x1010], 0);
    CHECK_EQ(l, 0x123);

    /* At 48 kHz: a work area full of 0x1000 read back through APF2 gives a
     * constant reverb output at 24 kHz; the zero-stuffed resampling filter
     * turns it into 0x1000 and 0x1000 * 0x3FFE >> 14 = 0xFFF, alternately
     * (its even and odd taps sum to 0x3FFE and 0x4000). Core 1's EVOL and
     * master volume carry it to the output. */
    spu2_init(spu);
    c = &spu->core[1];
    c->esa = 0x1000;
    c->eea = 0x10FF;
    for (uint32_t i = 0x1000; i <= 0x10FF; i++)
        spu->ram[i] = 0x1000;
    c->evol_l = c->evol_r = 0x7FFF;
    c->mvol_l = c->mvol_r = 0x3FFF;
    int16_t out[2 * 80];
    spu2_render(spu, out, 80);
    int32_t hi = (0x1000 * 0x7FFF >> 15) * 0x7FFE >> 15, lo = (0xFFF * 0x7FFF >> 15) * 0x7FFE >> 15;
    int seen_hi = 0, seen_lo = 0;
    for (int i = 40; i < 80; i++) {
        CHECK(out[2 * i] == hi || out[2 * i] == lo);
        CHECK_EQ(out[2 * i], out[2 * i + 1]);
        seen_hi += out[2 * i] == hi;
        seen_lo += out[2 * i] == lo;
    }
    CHECK_EQ(seen_hi, 20);
    CHECK_EQ(seen_lo, 20);
    CHECK_EQ(spu->ram[0x1000], 0x1000); /* effect writes are off */
}

int main(void)
{
    struct spu2 *spu = malloc(sizeof *spu);
    if (!spu)
        return 1;
    test_decode();
    test_envelope();
    test_volume();
    test_voice(spu);
    test_loop(spu);
    test_noise(spu);
    test_mixer(spu);
    test_reverb(spu);
    free(spu);
    return check_finish("test_spu2");
}
