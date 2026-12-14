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
    case 0x1C: c->esa = words; break;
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

static int sd_set_effect_attr(void *user, int core, const struct sd_effect_attr *attr)
{
    struct sd_spu2 *sd = self(user);
    sd->effect[core & 1] = *attr;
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
