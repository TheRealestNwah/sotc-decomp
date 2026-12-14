/*
 * libsd over the SPU2 model: see sd_spu2.h.
 */
#include "sd_spu2.h"

#include <string.h>

enum {
    ATTR_ON = 0x8000,
    ATTR_MUTE = 0x4000, /* set means not muted, as on the SPU */
    ATTR_EFFECT = 0x0080
};

/*
 * sceSdSetEffectAttr's reverb presets, modes 0-9, in the reverb register
 * order of enum spu2_reverb_addr/vol: dAPF1, dAPF2, the eight volumes
 * from vIIR to vAPF2, the twenty addresses from mLSAME to mRAPF2, vLIN,
 * vRIN. Addresses are in 8-byte units. From ps2sdk's libsd (AFL 2.0);
 * identical to the tables in the game's own LIBSD.IRX.
 */
static const uint16_t presets[10][32] = {
    /* off */
    { 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0001, 0x0001, 0x0000, 0x0000, 0x0000, 0x0000,
      0x0000, 0x0000, 0x0001, 0x0001, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 },
    /* room */
    { 0x007D, 0x005B, 0x6D80, 0x54B8, 0xBED0, 0x0000, 0x0000, 0xBA80, 0x5800, 0x5300, 0x04D6, 0x0333, 0x03F0, 0x0227, 0x0374, 0x01EF,
      0x0336, 0x01B7, 0x0335, 0x01B6, 0x0334, 0x01B5, 0x0334, 0x01B5, 0x0334, 0x01B5, 0x01B4, 0x0136, 0x00B8, 0x005C, 0x8000, 0x8000 },
    /* studio 1 */
    { 0x0033, 0x0025, 0x70F0, 0x4FA8, 0xBCE0, 0x4410, 0xC0F0, 0x9C00, 0x5280, 0x4EC0, 0x03E4, 0x031B, 0x03A4, 0x02AF, 0x0372, 0x0266,
      0x031C, 0x025D, 0x025C, 0x018E, 0x022F, 0x0135, 0x01D2, 0x00B7, 0x018F, 0x00B5, 0x00B4, 0x0080, 0x004C, 0x0026, 0x8000, 0x8000 },
    /* studio 2 */
    { 0x00B1, 0x007F, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xB4C0, 0x5280, 0x4EC0, 0x0904, 0x076B, 0x0824, 0x065F, 0x07A2, 0x0616,
      0x076C, 0x05ED, 0x05EC, 0x042E, 0x050F, 0x0305, 0x0462, 0x02B7, 0x042F, 0x0265, 0x0264, 0x01B2, 0x0100, 0x0080, 0x8000, 0x8000 },
    /* studio 3 */
    { 0x00E3, 0x00A9, 0x6F60, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xA680, 0x5680, 0x52C0, 0x0DFB, 0x0B58, 0x0D09, 0x0A3C, 0x0BD9, 0x0973,
      0x0B59, 0x08DA, 0x08D9, 0x05E9, 0x07EC, 0x04B0, 0x06EF, 0x03D2, 0x05EA, 0x031D, 0x031C, 0x0238, 0x0154, 0x00AA, 0x8000, 0x8000 },
    /* hall */
    { 0x01A5, 0x0139, 0x6000, 0x5000, 0x4C00, 0xB800, 0xBC00, 0xC000, 0x6000, 0x5C00, 0x15BA, 0x11BB, 0x14C2, 0x10BD, 0x11BC, 0x0DC1,
      0x11C0, 0x0DC3, 0x0DC0, 0x09C1, 0x0BC4, 0x07C1, 0x0A00, 0x06CD, 0x09C2, 0x05C1, 0x05C0, 0x041A, 0x0274, 0x013A, 0x8000, 0x8000 },
    /* space */
    { 0x033D, 0x0231, 0x7E00, 0x5000, 0xB400, 0xB000, 0x4C00, 0xB000, 0x6000, 0x5400, 0x1ED6, 0x1A31, 0x1D14, 0x183B, 0x1BC2, 0x16B2,
      0x1A32, 0x15EF, 0x15EE, 0x1055, 0x1334, 0x0F2D, 0x11F6, 0x0C5D, 0x1056, 0x0AE1, 0x0AE0, 0x07A2, 0x0464, 0x0232, 0x8000, 0x8000 },
    /* echo */
    { 0x0003, 0x0003, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x8100, 0x0000, 0x0000, 0x1FFD, 0x0FFD, 0x1009, 0x0009, 0x0000, 0x0000,
      0x1009, 0x0009, 0x1FFF, 0x1FFF, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1008, 0x1004, 0x0008, 0x0004, 0x8000, 0x8000 },
    /* delay */
    { 0x0003, 0x0003, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1FFD, 0x0FFD, 0x1009, 0x0009, 0x0000, 0x0000,
      0x1009, 0x0009, 0x1FFF, 0x1FFF, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1008, 0x1004, 0x0008, 0x0004, 0x8000, 0x8000 },
    /* clear */
    { 0x0017, 0x0013, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0x8500, 0x5F80, 0x54C0, 0x0371, 0x02AF, 0x02E5, 0x01DF, 0x02B0, 0x01D7,
      0x0358, 0x026A, 0x01D6, 0x011E, 0x012D, 0x00B1, 0x011F, 0x0059, 0x01A0, 0x00E3, 0x0058, 0x0040, 0x0028, 0x0014, 0x8000, 0x8000 },
};

/* Work area sizes, in 16-byte units. */
static const uint16_t preset_size[10] = { 0x1, 0x26C, 0x1F4, 0x484, 0x6FE, 0xADE, 0xF6C, 0x1804, 0x1804, 0x3C0 };

enum { MODE_ECHO = 7, MODE_DELAY = 8 };

static struct sd_spu2 *self(void *user)
{
    return user;
}

static struct spu2_voice *voice_of(struct sd_spu2 *sd, uint16_t entry)
{
    return &sd->spu->core[entry & 1].voice[(entry >> 1 & 0x1F) % SPU2_VOICES];
}

/* ---- sound data input ---- */

static void fill_slot(struct sd_spu2_input *in, const uint8_t *src, uint32_t bytes)
{
    int slot = (in->first + in->count) % 2;
    uint8_t chunk[SD_SPU2_CHUNK];
    memset(chunk, 0, sizeof chunk);
    if (src)
        memcpy(chunk, src, bytes < SD_SPU2_CHUNK ? bytes : SD_SPU2_CHUNK);
    for (int i = 0; i < 256; i++) {
        in->chunk[slot][0][i] = (int16_t)(uint16_t)(chunk[i * 2] | chunk[i * 2 + 1] << 8);
        in->chunk[slot][1][i] = (int16_t)(uint16_t)(chunk[0x200 + i * 2] | chunk[0x200 + i * 2 + 1] << 8);
    }
    in->count++;
}

/* Moves chunks of the core's block transfer into its input buffer while
 * there is room; a finished half (or transfer) raises the interrupt. */
static void pump(struct sd_spu2 *sd, int core)
{
    struct sd_spu2_block *b = &sd->block[core];
    struct sd_spu2_input *in = &sd->input[core];
    while (b->active && in->count < 2) {
        uint32_t left = b->size - b->sent;
        fill_slot(in, b->data ? b->data + b->half * b->size + b->sent : 0, left);
        b->sent += left < SD_SPU2_CHUNK ? left : SD_SPU2_CHUNK;
        if (b->sent < b->size)
            continue;
        if (b->loop) {
            b->half ^= 1;
            b->sent = 0;
        } else {
            b->active = 0;
            sd->spu->core[core].mmix &= 0xFF3F; /* the input's dry gates close */
        }
        if (sd->handler[core])
            sd->handler[core](core, sd->handler_arg[core]);
    }
}

static void input(void *user, int core, int16_t *l, int16_t *r)
{
    struct sd_spu2 *sd = user;
    struct sd_spu2_input *in = &sd->input[core];
    if (!in->count) {
        *l = *r = 0;
        return;
    }
    *l = in->chunk[in->first][0][in->pos];
    *r = in->chunk[in->first][1][in->pos];
    if (++in->pos == 256) {
        in->pos = 0;
        in->first ^= 1;
        in->count--;
        pump(sd, core);
    }
}

/* ---- the routines ---- */

static void sd_set_switch(void *user, uint16_t entry, uint32_t value);

static int sd_init(void *user, int flag)
{
    struct sd_spu2 *sd = self(user);
    struct spu2 *spu = sd->spu;
    flag &= 1;
    if (flag == 0) {
        for (int c = 0; c < 2; c++) {
            sd->block[c].active = 0;
            spu->core[c].mvol_l = spu->core[c].mvol_r = 0;
            spu2_key_off(spu, c, 0xFFFFFF);
        }
        spu->core[1].non = 0;
        /* Mode 0's work area below the effect end address as it stands. */
        for (int c = 0; c < 2; c++) {
            spu->core[c].esa = ((spu->core[c].eea << 1 | 1) - ((uint32_t)preset_size[0] * 16 - 2)) >> 1;
            spu->core[c].reverb.pos = spu->core[c].esa;
        }
    }
    for (int c = 0; c < 2; c++) {
        sd->handler[c] = 0;
        sd->handler_arg[c] = 0;
        memset(&sd->effect[c], 0, sizeof sd->effect[c]);
        sd->effect[c].core = c;
    }

    /* A silent looping block at 0x5000 for every voice to start on. */
    for (uint32_t i = 0; i < 16; i++)
        spu->ram[0x2800 + i] = i < 8 ? 0x0707 : 0;
    for (int c = 0; c < 2; c++) {
        for (int v = 0; v < SPU2_VOICES; v++) {
            struct spu2_voice *voice = &spu->core[c].voice[v];
            voice->vol_l = voice->vol_r = 0;
            voice->pitch = 0x3FFF;
            voice->adsr1 = voice->adsr2 = 0;
            voice->ssa = 0x2800;
        }
        spu2_key_on(spu, c, 0xFFFFFF);
        spu2_key_off(spu, c, 0xFFFFFF);
        spu->core[c].endx = 0;
    }

    for (int c = 0; c < 2; c++) {
        struct spu2_core *core = &spu->core[c];
        core->attr = (uint16_t)(ATTR_ON | ATTR_MUTE | (flag ? ATTR_EFFECT : 0));
        core->vmixl = core->vmixr = core->vmixel = core->vmixer = 0xFFFFFF;
        core->mmix = c ? 0xFFC : 0xFF0;
        if (flag == 0) {
            core->mvol_l = core->mvol_r = 0;
            core->evol_l = core->evol_r = 0;
            core->eea = (c ? 0xFu : 0xEu) << 16 | 0xFFFF;
        }
        core->avol_l = core->avol_r = c ? 0x7FFF : 0;
        core->bvol_l = core->bvol_r = 0;
    }
    return 0;
}

static void sd_set_param(void *user, uint16_t entry, uint16_t value)
{
    struct sd_spu2 *sd = self(user);
    struct spu2_core *c = &sd->spu->core[entry & 1];
    struct spu2_voice *v = voice_of(sd, entry);
    switch (entry >> 8) {
    case 0x00: v->vol_l = value; break;
    case 0x01: v->vol_r = value; break;
    case 0x02: v->pitch = value; break;
    case 0x03: v->adsr1 = value; break;
    case 0x04: v->adsr2 = value; break;
    case 0x05: v->envx = (int16_t)value; break;
    case 0x08: c->mmix = value; break;
    case 0x09: c->mvol_l = value; break;
    case 0x0A: c->mvol_r = value; break;
    case 0x0B: c->evol_l = (int16_t)value; break;
    case 0x0C: c->evol_r = (int16_t)value; break;
    case 0x0D: c->avol_l = (int16_t)value; break;
    case 0x0E: c->avol_r = (int16_t)value; break;
    case 0x0F: c->bvol_l = (int16_t)value; break;
    case 0x10: c->bvol_r = (int16_t)value; break;
    default: break; /* current volumes are read-only */
    }
}

static uint16_t sd_get_param(void *user, uint16_t entry)
{
    struct sd_spu2 *sd = self(user);
    struct spu2_core *c = &sd->spu->core[entry & 1];
    struct spu2_voice *v = voice_of(sd, entry);
    switch (entry >> 8) {
    case 0x00: return v->vol_l;
    case 0x01: return v->vol_r;
    case 0x02: return v->pitch;
    case 0x03: return v->adsr1;
    case 0x04: return v->adsr2;
    case 0x05: return (uint16_t)v->envx;
    case 0x06: return (uint16_t)spu2_fixed_volume(v->vol_l);
    case 0x07: return (uint16_t)spu2_fixed_volume(v->vol_r);
    case 0x08: return c->mmix;
    case 0x09: return c->mvol_l;
    case 0x0A: return c->mvol_r;
    case 0x0B: return (uint16_t)c->evol_l;
    case 0x0C: return (uint16_t)c->evol_r;
    case 0x0D: return (uint16_t)c->avol_l;
    case 0x0E: return (uint16_t)c->avol_r;
    case 0x0F: return (uint16_t)c->bvol_l;
    case 0x10: return (uint16_t)c->bvol_r;
    case 0x11: return (uint16_t)spu2_fixed_volume(c->mvol_l);
    case 0x12: return (uint16_t)spu2_fixed_volume(c->mvol_r);
    default: return 0;
    }
}

static void sd_set_switch(void *user, uint16_t entry, uint32_t value)
{
    struct sd_spu2 *sd = self(user);
    int core = entry & 1;
    struct spu2_core *c = &sd->spu->core[core];
    value &= 0xFFFFFF;
    switch (entry >> 8) {
    case 0x14: c->non = value; break;
    case 0x15: spu2_key_on(sd->spu, core, value); break;
    case 0x16: spu2_key_off(sd->spu, core, value); break;
    case 0x17: c->endx = value; break;
    case 0x18: c->vmixl = value; break;
    case 0x19: c->vmixel = value; break;
    case 0x1A: c->vmixr = value; break;
    case 0x1B: c->vmixer = value; break;
    default: break; /* PMON: pitch modulation is not modelled */
    }
}

static void sd_set_addr(void *user, uint16_t entry, uint32_t value)
{
    struct sd_spu2 *sd = self(user);
    struct spu2_core *c = &sd->spu->core[entry & 1];
    struct spu2_voice *v = voice_of(sd, entry);
    /* Byte addresses become 16-byte-aligned word addresses; the effect end
     * address keeps only its upper bits. */
    uint32_t words = value >> 1 & 0xFFFF8;
    switch (entry >> 8) {
    case 0x1C:
        c->esa = words;
        c->reverb.pos = words;
        break;
    case 0x1D: c->eea = (value >> 17 & 0xF) << 16 | 0xFFFF; break;
    case 0x20: v->ssa = words; break;
    case 0x21: v->lsax = words; break;
    case 0x22: v->nax = words; break;
    default: break; /* TSA, IRQA: not used */
    }
}

static uint32_t sd_get_addr(void *user, uint16_t entry)
{
    struct sd_spu2 *sd = self(user);
    struct spu2_core *c = &sd->spu->core[entry & 1];
    struct spu2_voice *v = voice_of(sd, entry);
    switch (entry >> 8) {
    case 0x1C: return c->esa << 1;
    case 0x1D: return c->eea << 1 | 1;
    case 0x20: return v->ssa << 1;
    case 0x21: return v->lsax << 1;
    case 0x22: return spu2_voice_nax(v) << 1;
    default: return 0;
    }
}

static void sd_set_core_attr(void *user, uint16_t entry, uint16_t value)
{
    struct sd_spu2 *sd = self(user);
    struct spu2_core *c = &sd->spu->core[entry & 1];
    static const uint8_t shift[4] = { 7, 6, 14, 8 }; /* effect, IRQ, mute, - */
    switch (entry & ~1) {
    case SD_C_NOISE_CLK: c->attr = (uint16_t)((c->attr & ~0x3F00) | (value & 0x3F) << 8); break;
    case SD_C_SPDIF_MODE: break; /* digital output: nothing to model */
    case SD_C_EFFECT_ENABLE:
    case SD_C_IRQ_ENABLE:
    case SD_C_MUTE_ENABLE: {
        int bit = shift[((entry & ~1) >> 1) - 1];
        c->attr = (uint16_t)((c->attr & ~(1 << bit)) | (value & 1) << bit);
        break;
    }
    default: break;
    }
}

static int sd_voice_trans(void *user, int16_t channel, uint16_t mode, uint8_t *iop, uint32_t spu_addr, uint32_t size)
{
    struct sd_spu2 *sd = self(user);
    int core = channel & 1;
    uint32_t bytes = size;
    /* Whole 64-byte DMA blocks, as far as IOP memory goes. */
    if (sd->iop_ram && iop >= sd->iop_ram && iop < sd->iop_ram + sd->iop_size) {
        uint32_t room = (uint32_t)(sd->iop_ram + sd->iop_size - iop);
        bytes = (size + 63) & ~63u;
        if (bytes > room)
            bytes = room;
    }
    uint32_t word = spu_addr >> 1;
    if (iop) {
        for (uint32_t i = 0; i + 1 < bytes; i += 2, word++) {
            uint16_t *w = &sd->spu->ram[word & (SPU2_RAM_WORDS - 1)];
            if ((mode & 3) == SD_TRANS_WRITE) {
                *w = (uint16_t)(iop[i] | iop[i + 1] << 8);
            } else if ((mode & 3) == SD_TRANS_READ) {
                iop[i] = (uint8_t)*w;
                iop[i + 1] = (uint8_t)(*w >> 8);
            }
        }
    }
    if (sd->handler[core])
        sd->handler[core](core, sd->handler_arg[core]);
    return (int)size;
}

static uint32_t sd_voice_trans_status(void *user, int16_t channel, int16_t flag)
{
    (void)user;
    (void)channel;
    (void)flag;
    return 1; /* voice transfers finish inside the call */
}

static uint32_t block_status(struct sd_spu2 *sd, int core)
{
    struct sd_spu2_block *b = &sd->block[core];
    uint32_t addr = 0;
    if (b->active) {
        const uint8_t *at = b->data ? b->data + b->half * b->size + b->sent : 0;
        if (at && sd->iop_ram && at >= sd->iop_ram && at < sd->iop_ram + sd->iop_size)
            addr = (uint32_t)(at - sd->iop_ram);
        if (!addr)
            addr = 0xFFFFF0; /* a buffer outside IOP memory */
    }
    return b->half << 24 | (addr & 0xFFFFFF);
}

static int sd_block_trans(void *user, int16_t channel, uint16_t mode, uint8_t *iop, uint32_t size)
{
    struct sd_spu2 *sd = self(user);
    int core = channel & 1;
    struct sd_spu2_block *b = &sd->block[core];
    switch (mode & 3) {
    case SD_TRANS_WRITE:
        if (b->active)
            return SD_SPU2_BUSY;
        b->loop = (mode & SD_TRANS_LOOP) != 0;
        b->data = iop;
        b->size = b->loop ? size / 2 : size;
        b->half = 0;
        b->sent = 0;
        b->active = b->size != 0;
        pump(sd, core);
        return 0;
    case SD_TRANS_STOP: {
        int status = (int)block_status(sd, core);
        b->active = 0;
        memset(&sd->input[core], 0, sizeof sd->input[core]);
        return status;
    }
    default: return -1; /* reads from the input are not used */
    }
}

static uint32_t sd_block_trans_status(void *user, int16_t channel, int16_t flag)
{
    (void)flag;
    return block_status(self(user), channel & 1);
}

/* Zeroes a mode's work area below EEA, in voice transfers of up to 1 KB
 * (whole 64-byte blocks), the way libsd does. */
static void clear_work_area(struct sd_spu2 *sd, int core, int mode)
{
    if (mode == 0)
        return;
    uint32_t eea = sd->spu->core[core].eea << 1 | 1;
    int32_t size = preset_size[mode] * 16;
    uint32_t addr = eea - ((uint32_t)size - 2);
    uint32_t start[2] = { addr, 0 };
    int32_t bytes[2] = { 0, 0 };
    if (size & 127) {
        size &= ~127;
        bytes[0] = 64;
        addr = eea - ((uint32_t)size - 2);
    }
    start[1] = addr;
    bytes[1] = size;
    for (int k = 0; k < 2; k++)
        for (int32_t done = 0; done < bytes[k]; done += 1024) {
            int32_t n = bytes[k] - done < 1024 ? bytes[k] - done : 1024;
            uint32_t word = (start[k] + (uint32_t)done) >> 1;
            for (int32_t i = 0; i < ((n + 63) & ~63) / 2; i++)
                sd->spu->ram[(word + (uint32_t)i) & (SPU2_RAM_WORDS - 1)] = 0;
        }
}

static int sd_set_effect_attr(void *user, int core, const struct sd_effect_attr *attr)
{
    struct sd_spu2 *sd = self(user);
    struct spu2_core *c = &sd->spu->core[core & 1];
    struct spu2_reverb *r = &c->reverb;
    int mode = attr->mode & 0xFF;
    int clear = (attr->mode & 0x100) != 0; /* 0x200 picks the DMA channel for it */
    int last = sd->effect[core & 1].mode & 0xFF;
    core &= 1;
    if (mode > 9)
        return -1;

    uint16_t data[32];
    memcpy(data, presets[mode], sizeof data);
    sd->effect[core] = *attr;
    sd->effect[core].core = core;
    if (mode == MODE_ECHO || mode == MODE_DELAY) {
        uint16_t delay = (uint16_t)((attr->delay + 1) << 5);
        uint16_t feedback = (uint16_t)(((attr->feedback << 7) + attr->feedback) << 1);
        data[7] = feedback;
        data[10] = (uint16_t)((delay << 1) - data[0]);
        data[11] = (uint16_t)(delay - data[1]);
        data[16] = (uint16_t)(data[17] + delay);
        data[12] = (uint16_t)(data[13] + delay);
        data[27] = (uint16_t)(data[29] + delay);
        data[26] = (uint16_t)(data[28] + delay);
    }

    /* Writes to the work area stop while it changes. */
    int enabled = (c->attr & 0x80) != 0;
    c->attr &= (uint16_t)~0x80;
    if (enabled && clear)
        clear_work_area(sd, core, last <= 9 ? last : 0);
    c->evol_l = attr->depth_l;
    c->evol_r = attr->depth_r;
    r->dapf1 = (uint32_t)data[0] << 2;
    r->dapf2 = (uint32_t)data[1] << 2;
    for (int i = 0; i < 8; i++)
        r->vol[SPU2_R_VIIR + i] = (int16_t)data[2 + i];
    for (int i = 0; i < SPU2_R_ADDRS; i++)
        r->addr[i] = (uint32_t)data[10 + i] << 2;
    r->vol[SPU2_R_VLIN] = (int16_t)data[30];
    r->vol[SPU2_R_VRIN] = (int16_t)data[31];
    c->esa = ((c->eea << 1 | 1) - ((uint32_t)preset_size[mode] * 16 - 2)) >> 1;
    r->pos = c->esa;
    if (clear)
        clear_work_area(sd, core, mode);
    if (enabled)
        c->attr |= 0x80;
    return 0;
}

static void sd_set_trans_intr_handler(void *user, int channel, sd_trans_handler fn, void *arg)
{
    struct sd_spu2 *sd = self(user);
    sd->handler[channel & 1] = fn;
    sd->handler_arg[channel & 1] = arg;
}

const struct sd_ops sd_spu2_ops = {
    sd_init,
    sd_set_param,
    sd_get_param,
    sd_set_switch,
    sd_set_addr,
    sd_get_addr,
    sd_set_core_attr,
    sd_voice_trans,
    sd_voice_trans_status,
    sd_block_trans,
    sd_block_trans_status,
    sd_set_effect_attr,
    sd_set_trans_intr_handler,
};

void sd_spu2_init(struct sd_spu2 *sd, struct spu2 *spu, const uint8_t *iop_ram, uint32_t iop_size)
{
    memset(sd, 0, sizeof *sd);
    sd->spu = spu;
    sd->iop_ram = iop_ram;
    sd->iop_size = iop_size;
    spu->input = input;
    spu->input_user = sd;
    for (int c = 0; c < 2; c++)
        sd->effect[c].core = c;
}
