/*
 * The SPU2 model: see spu2.h. Rules from psx-spx's "Sound Processing Unit"
 * (ADPCM decoding, pitch counter, Gaussian interpolation, envelope, noise)
 * and the SPU2's core mixer.
 */
#include "spu2.h"

#include <string.h>

/* 4-point Gaussian interpolation weights (psx-spx). Each set of four,
 * gauss[i], gauss[0xFF - i], gauss[0x100 + i], gauss[0x1FF - i], sums to
 * 0x7F7F..0x7F81. */
static const int16_t gauss[512] = {
    -0x001, -0x001, -0x001, -0x001, -0x001, -0x001, -0x001, -0x001,
    -0x001, -0x001, -0x001, -0x001, -0x001, -0x001, -0x001, -0x001,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0002, 0x0002, 0x0002, 0x0003, 0x0003,
    0x0003, 0x0004, 0x0004, 0x0005, 0x0005, 0x0006, 0x0007, 0x0007,
    0x0008, 0x0009, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E,
    0x000F, 0x0010, 0x0011, 0x0012, 0x0013, 0x0015, 0x0016, 0x0018,
    0x0019, 0x001B, 0x001C, 0x001E, 0x0020, 0x0021, 0x0023, 0x0025,
    0x0027, 0x0029, 0x002C, 0x002E, 0x0030, 0x0033, 0x0035, 0x0038,
    0x003A, 0x003D, 0x0040, 0x0043, 0x0046, 0x0049, 0x004D, 0x0050,
    0x0054, 0x0057, 0x005B, 0x005F, 0x0063, 0x0067, 0x006B, 0x006F,
    0x0074, 0x0078, 0x007D, 0x0082, 0x0087, 0x008C, 0x0091, 0x0096,
    0x009C, 0x00A1, 0x00A7, 0x00AD, 0x00B3, 0x00BA, 0x00C0, 0x00C7,
    0x00CD, 0x00D4, 0x00DB, 0x00E3, 0x00EA, 0x00F2, 0x00FA, 0x0101,
    0x010A, 0x0112, 0x011B, 0x0123, 0x012C, 0x0135, 0x013F, 0x0148,
    0x0152, 0x015C, 0x0166, 0x0171, 0x017B, 0x0186, 0x0191, 0x019C,
    0x01A8, 0x01B4, 0x01C0, 0x01CC, 0x01D9, 0x01E5, 0x01F2, 0x0200,
    0x020D, 0x021B, 0x0229, 0x0237, 0x0246, 0x0255, 0x0264, 0x0273,
    0x0283, 0x0293, 0x02A3, 0x02B4, 0x02C4, 0x02D6, 0x02E7, 0x02F9,
    0x030B, 0x031D, 0x0330, 0x0343, 0x0356, 0x036A, 0x037E, 0x0392,
    0x03A7, 0x03BC, 0x03D1, 0x03E7, 0x03FC, 0x0413, 0x042A, 0x0441,
    0x0458, 0x0470, 0x0488, 0x04A0, 0x04B9, 0x04D2, 0x04EC, 0x0506,
    0x0520, 0x053B, 0x0556, 0x0572, 0x058E, 0x05AA, 0x05C7, 0x05E4,
    0x0601, 0x061F, 0x063E, 0x065C, 0x067C, 0x069B, 0x06BB, 0x06DC,
    0x06FD, 0x071E, 0x0740, 0x0762, 0x0784, 0x07A7, 0x07CB, 0x07EF,
    0x0813, 0x0838, 0x085D, 0x0883, 0x08A9, 0x08D0, 0x08F7, 0x091E,
    0x0946, 0x096F, 0x0998, 0x09C1, 0x09EB, 0x0A16, 0x0A40, 0x0A6C,
    0x0A98, 0x0AC4, 0x0AF1, 0x0B1E, 0x0B4C, 0x0B7A, 0x0BA9, 0x0BD8,
    0x0C07, 0x0C38, 0x0C68, 0x0C99, 0x0CCB, 0x0CFD, 0x0D30, 0x0D63,
    0x0D97, 0x0DCB, 0x0E00, 0x0E35, 0x0E6B, 0x0EA1, 0x0ED7, 0x0F0F,
    0x0F46, 0x0F7F, 0x0FB7, 0x0FF1, 0x102A, 0x1065, 0x109F, 0x10DB,
    0x1116, 0x1153, 0x118F, 0x11CD, 0x120B, 0x1249, 0x1288, 0x12C7,
    0x1307, 0x1347, 0x1388, 0x13C9, 0x140B, 0x144D, 0x1490, 0x14D4,
    0x1517, 0x155C, 0x15A0, 0x15E6, 0x162C, 0x1672, 0x16B9, 0x1700,
    0x1747, 0x1790, 0x17D8, 0x1821, 0x186B, 0x18B5, 0x1900, 0x194B,
    0x1996, 0x19E2, 0x1A2E, 0x1A7B, 0x1AC8, 0x1B16, 0x1B64, 0x1BB3,
    0x1C02, 0x1C51, 0x1CA1, 0x1CF1, 0x1D42, 0x1D93, 0x1DE5, 0x1E37,
    0x1E89, 0x1EDC, 0x1F2F, 0x1F82, 0x1FD6, 0x202A, 0x207F, 0x20D4,
    0x2129, 0x217F, 0x21D5, 0x222C, 0x2282, 0x22DA, 0x2331, 0x2389,
    0x23E1, 0x2439, 0x2492, 0x24EB, 0x2545, 0x259E, 0x25F8, 0x2653,
    0x26AD, 0x2708, 0x2763, 0x27BE, 0x281A, 0x2876, 0x28D2, 0x292E,
    0x298B, 0x29E7, 0x2A44, 0x2AA1, 0x2AFF, 0x2B5C, 0x2BBA, 0x2C18,
    0x2C76, 0x2CD4, 0x2D33, 0x2D91, 0x2DF0, 0x2E4F, 0x2EAE, 0x2F0D,
    0x2F6C, 0x2FCC, 0x302B, 0x308B, 0x30EA, 0x314A, 0x31AA, 0x3209,
    0x3269, 0x32C9, 0x3329, 0x3389, 0x33E9, 0x3449, 0x34A9, 0x3509,
    0x3569, 0x35C9, 0x3629, 0x3689, 0x36E8, 0x3748, 0x37A8, 0x3807,
    0x3867, 0x38C6, 0x3926, 0x3985, 0x39E4, 0x3A43, 0x3AA2, 0x3B00,
    0x3B5F, 0x3BBD, 0x3C1B, 0x3C79, 0x3CD7, 0x3D35, 0x3D92, 0x3DEF,
    0x3E4C, 0x3EA9, 0x3F05, 0x3F62, 0x3FBD, 0x4019, 0x4074, 0x40D0,
    0x412A, 0x4185, 0x41DF, 0x4239, 0x4292, 0x42EB, 0x4344, 0x439C,
    0x43F4, 0x444C, 0x44A3, 0x44FA, 0x4550, 0x45A6, 0x45FC, 0x4651,
    0x46A6, 0x46FA, 0x474E, 0x47A1, 0x47F4, 0x4846, 0x4898, 0x48E9,
    0x493A, 0x498A, 0x49D9, 0x4A29, 0x4A77, 0x4AC5, 0x4B13, 0x4B5F,
    0x4BAC, 0x4BF7, 0x4C42, 0x4C8D, 0x4CD7, 0x4D20, 0x4D68, 0x4DB0,
    0x4DF7, 0x4E3E, 0x4E84, 0x4EC9, 0x4F0E, 0x4F52, 0x4F95, 0x4FD7,
    0x5019, 0x505A, 0x509A, 0x50DA, 0x5118, 0x5156, 0x5194, 0x51D0,
    0x520C, 0x5247, 0x5281, 0x52BA, 0x52F3, 0x532A, 0x5361, 0x5397,
    0x53CC, 0x5401, 0x5434, 0x5467, 0x5499, 0x54CA, 0x54FA, 0x5529,
    0x5558, 0x5585, 0x55B2, 0x55DE, 0x5609, 0x5632, 0x565B, 0x5684,
    0x56AB, 0x56D1, 0x56F6, 0x571B, 0x573E, 0x5761, 0x5782, 0x57A3,
    0x57C3, 0x57E2, 0x57FF, 0x581C, 0x5838, 0x5853, 0x586D, 0x5886,
    0x589E, 0x58B5, 0x58CB, 0x58E0, 0x58F4, 0x5907, 0x5919, 0x592A,
    0x593A, 0x5949, 0x5958, 0x5965, 0x5971, 0x597C, 0x5986, 0x598F,
    0x5997, 0x599E, 0x59A4, 0x59A9, 0x59AD, 0x59B0, 0x59B2, 0x59B3,
};

/* The reverb's 39-tap half-band resampling filter (psx-spx). */
static const int16_t fir[39] = {
    -0x0001, 0x0000, 0x0002, 0x0000, -0x000A, 0x0000, 0x0023, 0x0000, -0x0067, 0x0000,
    0x010A,  0x0000, -0x0268, 0x0000, 0x0534, 0x0000, -0x0B90, 0x0000, 0x2806, 0x4000,
    0x2806,  0x0000, -0x0B90, 0x0000, 0x0534, 0x0000, -0x0268, 0x0000, 0x010A, 0x0000,
    -0x0067, 0x0000, 0x0023,  0x0000, -0x000A, 0x0000, 0x0002, 0x0000, -0x0001,
};

static const int8_t filter_pos[5] = { 0, 60, 115, 98, 122 };
static const int8_t filter_neg[5] = { 0, 0, -52, -55, -60 };

static int16_t clamp16(int32_t x)
{
    return (int16_t)(x < -0x8000 ? -0x8000 : x > 0x7FFF ? 0x7FFF : x);
}

void spu2_init(struct spu2 *spu)
{
    memset(spu, 0, sizeof *spu);
}

int32_t spu2_fixed_volume(uint16_t reg)
{
    /* Fixed mode: bits 0-14 hold the volume / 2 as a signed 15-bit value.
     * The driver never writes sweep mode (bit 15); it is played as its
     * low bits. */
    return (int32_t)(int16_t)(uint16_t)(reg << 1);
}

void spu2_decode_block(const uint8_t block[16], int16_t prev[2], int16_t out[28])
{
    int shift = block[0] & 0x0F;
    int filter = block[0] >> 4 & 7;
    if (shift > 12)
        shift = 9; /* 13-15 act as 9 */
    if (filter > 4)
        filter = 4;
    for (int i = 0; i < 28; i++) {
        int nibble = block[2 + i / 2] >> (i & 1) * 4 & 0xF;
        int32_t t = (int32_t)(int16_t)(uint16_t)(nibble << 12) >> shift;
        int32_t s = t + ((prev[0] * filter_pos[filter] + prev[1] * filter_neg[filter] + 32) >> 6);
        prev[1] = prev[0];
        prev[0] = out[i] = clamp16(s);
    }
}

/* ---- envelope ---- */

struct rate {
    int exponential, decreasing;
    int shift, step; /* step 0..3 */
    int never;       /* all rate bits set: the level never steps */
};

static struct rate phase_rate(const struct spu2_voice *v)
{
    struct rate r = { 0, 0, 0, 0, 0 };
    switch (v->phase) {
    case SPU2_ATTACK:
        r.exponential = v->adsr1 >> 15 & 1;
        r.shift = v->adsr1 >> 10 & 0x1F;
        r.step = v->adsr1 >> 8 & 3;
        r.never = (v->adsr1 >> 8 & 0x7F) == 0x7F;
        break;
    case SPU2_DECAY:
        r.exponential = 1;
        r.decreasing = 1;
        r.shift = v->adsr1 >> 4 & 0xF;
        break;
    case SPU2_SUSTAIN:
        r.exponential = v->adsr2 >> 15 & 1;
        r.decreasing = v->adsr2 >> 14 & 1;
        r.shift = v->adsr2 >> 8 & 0x1F;
        r.step = v->adsr2 >> 6 & 3;
        r.never = (v->adsr2 >> 6 & 0x7F) == 0x7F;
        break;
    case SPU2_RELEASE:
        r.exponential = v->adsr2 >> 5 & 1;
        r.decreasing = 1;
        r.shift = v->adsr2 & 0x1F;
        r.never = r.shift == 0x1F;
        break;
    default: break;
    }
    return r;
}

static int32_t sustain_level(const struct spu2_voice *v)
{
    int32_t level = ((v->adsr1 & 0xF) + 1) << 11;
    return level > 0x7FFF ? 0x7FFF : level;
}

void spu2_envelope_tick(struct spu2_voice *v)
{
    if (v->phase == SPU2_OFF)
        return;
    struct rate r = phase_rate(v);
    int32_t level = v->envx;
    if (!r.never) {
        int32_t step = r.decreasing ? -8 + r.step : 7 - r.step;
        step *= 1 << (r.shift < 11 ? 11 - r.shift : 0);
        int32_t inc = r.shift > 11 ? 0x8000 >> (r.shift - 11) : 0x8000;
        if (r.exponential && !r.decreasing && level > 0x6000) {
            if (r.shift < 10) {
                step /= 4;
            } else if (r.shift >= 11) {
                inc /= 4;
            } else {
                step /= 2;
                inc /= 2;
            }
        } else if (r.exponential && r.decreasing) {
            step = step * level >> 15;
        }
        if (inc < 1)
            inc = 1;
        v->env_counter += (uint32_t)inc;
        if (v->env_counter & 0x8000) {
            v->env_counter = 0;
            level += step;
            if (!r.decreasing)
                level = level > 0x7FFF ? 0x7FFF : level < -0x8000 ? -0x8000 : level;
            else if (level < 0)
                level = 0;
            v->envx = (int16_t)level;
        }
    }
    int next = 0;
    switch (v->phase) {
    case SPU2_ATTACK: next = level >= 0x7FFF; break;
    case SPU2_DECAY: next = level <= sustain_level(v); break;
    case SPU2_RELEASE: next = level <= 0; break;
    default: break;
    }
    if (next) {
        v->phase = v->phase == SPU2_RELEASE ? SPU2_OFF : (uint8_t)(v->phase + 1);
        v->env_counter = 0;
    }
}

/* ---- voices ---- */

void spu2_key_on(struct spu2 *spu, int core, uint32_t mask)
{
    struct spu2_core *c = &spu->core[core & 1];
    for (int i = 0; i < SPU2_VOICES; i++) {
        if (!(mask >> i & 1))
            continue;
        struct spu2_voice *v = &c->voice[i];
        v->nax = v->ssa;
        v->counter = 0;
        v->decoded = 0;
        v->prev[0] = v->prev[1] = 0;
        memset(v->samples, 0, sizeof v->samples);
        v->envx = 0;
        v->env_counter = 0;
        v->phase = SPU2_ATTACK;
        c->endx &= ~(1u << i);
    }
}

void spu2_key_off(struct spu2 *spu, int core, uint32_t mask)
{
    struct spu2_core *c = &spu->core[core & 1];
    for (int i = 0; i < SPU2_VOICES; i++)
        if (mask >> i & 1 && c->voice[i].phase != SPU2_OFF) {
            c->voice[i].phase = SPU2_RELEASE;
            c->voice[i].env_counter = 0;
        }
}

uint32_t spu2_voice_nax(const struct spu2_voice *v)
{
    return (v->nax + 1 + (v->counter >> 14)) & (SPU2_RAM_WORDS - 1);
}

static void decode_at(struct spu2 *spu, struct spu2_voice *v)
{
    uint8_t block[16];
    for (int i = 0; i < 8; i++) {
        uint16_t w = spu->ram[(v->nax + (uint32_t)i) & (SPU2_RAM_WORDS - 1)];
        block[i * 2] = (uint8_t)w;
        block[i * 2 + 1] = (uint8_t)(w >> 8);
    }
    /* Keep the last three samples for the interpolation. */
    v->samples[0] = v->samples[28];
    v->samples[1] = v->samples[29];
    v->samples[2] = v->samples[30];
    spu2_decode_block(block, v->prev, v->samples + 3);
    v->flags = block[1];
    if (v->flags & 4)
        v->lsax = v->nax; /* loop start */
    v->decoded = 1;
}

static void noise_tick(struct spu2_core *c)
{
    int step = (c->attr >> 8 & 3) + 4, shift = c->attr >> 10 & 0xF;
    int parity = (c->noise_level >> 15 ^ c->noise_level >> 12 ^ c->noise_level >> 11 ^ c->noise_level >> 10 ^ 1) & 1;
    c->noise_timer -= step;
    if (c->noise_timer < 0) {
        c->noise_level = (uint16_t)(c->noise_level * 2 + parity);
        c->noise_timer += 0x20000 >> shift;
        if (c->noise_timer < 0)
            c->noise_timer += 0x20000 >> shift;
    }
}

/* One output sample of a voice, after its envelope. */
static int32_t voice_tick(struct spu2 *spu, struct spu2_core *c, int n)
{
    struct spu2_voice *v = &c->voice[n];
    if (v->phase == SPU2_OFF) {
        v->out = 0;
        return 0;
    }
    if (!v->decoded)
        decode_at(spu, v);

    int32_t sample;
    if (c->non >> n & 1) {
        sample = (int16_t)c->noise_level;
    } else {
        uint32_t i = v->counter >> 4 & 0xFF, s = (v->counter >> 12) + 3;
        sample = gauss[0x0FF - i] * v->samples[s - 3] >> 15;
        sample += gauss[0x1FF - i] * v->samples[s - 2] >> 15;
        sample += gauss[0x100 + i] * v->samples[s - 1] >> 15;
        sample += gauss[0x000 + i] * v->samples[s] >> 15;
    }
    int32_t out = sample * v->envx >> 15;
    v->out = (int16_t)out;

    spu2_envelope_tick(v);

    uint32_t step = v->pitch > 0x3FFF ? 0x4000 : v->pitch;
    v->counter += step;
    if ((v->counter >> 12) >= 28) {
        v->counter -= 28 << 12;
        v->decoded = 0;
        if (v->flags & 1) { /* loop end */
            c->endx |= 1u << n;
            v->nax = v->lsax;
            if (!(v->flags & 2)) { /* no repeat: the voice stops */
                v->phase = SPU2_OFF;
                v->envx = 0;
            }
        } else {
            v->nax = (v->nax + 8) & (SPU2_RAM_WORDS - 1);
        }
    }
    return out;
}

/* ---- reverb ---- */

static uint32_t rev_addr(const struct spu2_core *c, int32_t off)
{
    uint32_t size = c->eea - c->esa + 1;
    int64_t a = (int64_t)c->reverb.pos - c->esa + off;
    a %= size;
    if (a < 0)
        a += size;
    return (c->esa + (uint32_t)a) & (SPU2_RAM_WORDS - 1);
}

static int32_t rev_read(struct spu2 *spu, const struct spu2_core *c, int32_t off)
{
    return (int16_t)spu->ram[rev_addr(c, off)];
}

static void rev_write(struct spu2 *spu, const struct spu2_core *c, int32_t off, int32_t x)
{
    if (c->attr & 0x80)
        spu->ram[rev_addr(c, off)] = (uint16_t)clamp16(x);
}

static int32_t mul(int32_t a, int32_t b)
{
    return a * b >> 15;
}

void spu2_reverb_step(struct spu2 *spu, int core, int32_t in_l, int32_t in_r, int32_t *out_l, int32_t *out_r)
{
    struct spu2_core *c = &spu->core[core & 1];
    struct spu2_reverb *r = &c->reverb;
    int32_t a[SPU2_R_ADDRS], v[SPU2_R_VOLS];
    if (c->eea <= c->esa) {
        *out_l = *out_r = 0;
        return;
    }
    for (int i = 0; i < SPU2_R_ADDRS; i++)
        a[i] = (int32_t)r->addr[i];
    for (int i = 0; i < SPU2_R_VOLS; i++)
        v[i] = r->vol[i];
    int32_t lin = mul(v[SPU2_R_VLIN], in_l), rin = mul(v[SPU2_R_VRIN], in_r);
    int32_t viir = v[SPU2_R_VIIR], vwall = v[SPU2_R_VWALL];

    /* Same side and different side reflections. */
    int32_t prev = rev_read(spu, c, a[SPU2_R_LSAME] - 1);
    rev_write(spu, c, a[SPU2_R_LSAME],
              mul(lin + mul(rev_read(spu, c, a[SPU2_R_DLSAME]), vwall) - prev, viir) + prev);
    prev = rev_read(spu, c, a[SPU2_R_RSAME] - 1);
    rev_write(spu, c, a[SPU2_R_RSAME],
              mul(rin + mul(rev_read(spu, c, a[SPU2_R_DRSAME]), vwall) - prev, viir) + prev);
    prev = rev_read(spu, c, a[SPU2_R_LDIFF] - 1);
    rev_write(spu, c, a[SPU2_R_LDIFF],
              mul(lin + mul(rev_read(spu, c, a[SPU2_R_DRDIFF]), vwall) - prev, viir) + prev);
    prev = rev_read(spu, c, a[SPU2_R_RDIFF] - 1);
    rev_write(spu, c, a[SPU2_R_RDIFF],
              mul(rin + mul(rev_read(spu, c, a[SPU2_R_DLDIFF]), vwall) - prev, viir) + prev);

    /* Early echo: the comb filter. */
    int32_t lout = mul(v[SPU2_R_VCOMB1], rev_read(spu, c, a[SPU2_R_LCOMB1])) +
                   mul(v[SPU2_R_VCOMB2], rev_read(spu, c, a[SPU2_R_LCOMB2])) +
                   mul(v[SPU2_R_VCOMB3], rev_read(spu, c, a[SPU2_R_LCOMB3])) +
                   mul(v[SPU2_R_VCOMB4], rev_read(spu, c, a[SPU2_R_LCOMB4]));
    int32_t rout = mul(v[SPU2_R_VCOMB1], rev_read(spu, c, a[SPU2_R_RCOMB1])) +
                   mul(v[SPU2_R_VCOMB2], rev_read(spu, c, a[SPU2_R_RCOMB2])) +
                   mul(v[SPU2_R_VCOMB3], rev_read(spu, c, a[SPU2_R_RCOMB3])) +
                   mul(v[SPU2_R_VCOMB4], rev_read(spu, c, a[SPU2_R_RCOMB4]));

    /* Late reverb: two all-pass filters. */
    static const int apf_addr[2][2] = { { SPU2_R_LAPF1, SPU2_R_RAPF1 }, { SPU2_R_LAPF2, SPU2_R_RAPF2 } };
    for (int k = 0; k < 2; k++) {
        int32_t d = (int32_t)(k ? r->dapf2 : r->dapf1), vapf = v[k ? SPU2_R_VAPF2 : SPU2_R_VAPF1];
        int32_t *outs[2] = { &lout, &rout };
        for (int ch = 0; ch < 2; ch++) {
            int32_t at = a[apf_addr[k][ch]];
            int32_t delayed = rev_read(spu, c, at - d);
            int32_t x = clamp16(*outs[ch] - mul(vapf, delayed));
            rev_write(spu, c, at, x);
            *outs[ch] = mul(x, vapf) + delayed;
        }
    }
    *out_l = clamp16(lout);
    *out_r = clamp16(rout);

    r->pos = r->pos + 1 > c->eea || r->pos < c->esa ? c->esa : r->pos + 1;
}

static int32_t fir_at(const int16_t *hist, int at)
{
    int32_t sum = 0;
    for (int i = 0; i < 39; i++)
        sum += fir[i] * hist[(at - 38 + i) & 63];
    return sum;
}

/* The reverb at 48 kHz: the effect sends are filtered down to 24 kHz, the
 * reverb steps on every other sample, and its output is filtered back up
 * (zero-stuffed, so the filter's gain is doubled). */
static void reverb_tick(struct spu2 *spu, int core, int32_t wet_l, int32_t wet_r, int32_t *out_l, int32_t *out_r)
{
    struct spu2_reverb *r = &spu->core[core].reverb;
    int at = r->at;
    r->in[0][at] = clamp16(wet_l);
    r->in[1][at] = clamp16(wet_r);
    int32_t l = 0, rr = 0;
    if (r->phase) {
        spu2_reverb_step(spu, core, clamp16(fir_at(r->in[0], at) >> 15), clamp16(fir_at(r->in[1], at) >> 15), &l,
                         &rr);
    }
    r->out[0][at] = (int16_t)l;
    r->out[1][at] = (int16_t)rr;
    *out_l = clamp16(fir_at(r->out[0], at) >> 14);
    *out_r = clamp16(fir_at(r->out[1], at) >> 14);
    r->phase ^= 1;
    r->at = (uint8_t)((at + 1) & 63);
}

static int32_t gate(uint16_t mmix, uint16_t bit, int32_t x)
{
    return mmix & bit ? x : 0;
}

static int32_t vol(int32_t x, int32_t volume)
{
    return x * volume >> 15;
}

/* Mixes one sample of a core. ext is core 0's output for core 1. */
static void core_tick(struct spu2 *spu, int n, int32_t ext_l, int32_t ext_r, int32_t *out_l, int32_t *out_r)
{
    struct spu2_core *c = &spu->core[n];
    int32_t dry_l = 0, dry_r = 0, wet_l = 0, wet_r = 0;
    noise_tick(c);
    for (int i = 0; i < SPU2_VOICES; i++) {
        struct spu2_voice *v = &c->voice[i];
        int32_t s = voice_tick(spu, c, i);
        int32_t l = vol(s, spu2_fixed_volume(v->vol_l)), r = vol(s, spu2_fixed_volume(v->vol_r));
        if (c->vmixl >> i & 1)
            dry_l += l;
        if (c->vmixr >> i & 1)
            dry_r += r;
        if (c->vmixel >> i & 1)
            wet_l += l;
        if (c->vmixer >> i & 1)
            wet_r += r;
    }
    dry_l = clamp16(dry_l);
    dry_r = clamp16(dry_r);
    wet_l = clamp16(wet_l);
    wet_r = clamp16(wet_r);

    int16_t in_l = 0, in_r = 0;
    if (spu->input)
        spu->input(spu->input_user, n, &in_l, &in_r);
    int32_t inp_l = vol(in_l, c->bvol_l), inp_r = vol(in_r, c->bvol_r);
    if (n == 0)
        ext_l = ext_r = 0; /* core 0 has no external input here */
    ext_l = vol(ext_l, c->avol_l);
    ext_r = vol(ext_r, c->avol_r);

    uint16_t m = c->mmix;
    int32_t l = gate(m, SPU2_MMIX_VOICE_DRY_L, dry_l) + gate(m, SPU2_MMIX_IN_DRY_L, inp_l) +
                gate(m, SPU2_MMIX_EXT_DRY_L, ext_l);
    int32_t r = gate(m, SPU2_MMIX_VOICE_DRY_R, dry_r) + gate(m, SPU2_MMIX_IN_DRY_R, inp_r) +
                gate(m, SPU2_MMIX_EXT_DRY_R, ext_r);
    int32_t wl = gate(m, SPU2_MMIX_VOICE_WET_L, wet_l) + gate(m, SPU2_MMIX_IN_WET_L, inp_l) +
                 gate(m, SPU2_MMIX_EXT_WET_L, ext_l);
    int32_t wr = gate(m, SPU2_MMIX_VOICE_WET_R, wet_r) + gate(m, SPU2_MMIX_IN_WET_R, inp_r) +
                 gate(m, SPU2_MMIX_EXT_WET_R, ext_r);
    int32_t rev_l, rev_r;
    reverb_tick(spu, n, wl, wr, &rev_l, &rev_r);
    l += vol(rev_l, c->evol_l);
    r += vol(rev_r, c->evol_r);
    *out_l = clamp16(vol(clamp16(l), spu2_fixed_volume(c->mvol_l)));
    *out_r = clamp16(vol(clamp16(r), spu2_fixed_volume(c->mvol_r)));
}

void spu2_render(struct spu2 *spu, int16_t *out, int frames)
{
    for (int f = 0; f < frames; f++) {
        int32_t l0, r0, l1, r1;
        core_tick(spu, 0, 0, 0, &l0, &r0);
        core_tick(spu, 1, l0, r0, &l1, &r1);
        out[f * 2] = (int16_t)l1;
        out[f * 2 + 1] = (int16_t)r1;
    }
}
