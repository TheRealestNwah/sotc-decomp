/*
 * The Sound driver in C: see sg2drv.h and docs/sound-driver.md. Comments
 * name the original's behaviour where it is odd; it is kept on purpose.
 */
#include "sg2drv.h"

#include <string.h>

/*
 * 1/16-semitone pitch steps: entry 208 is 1.0 (0x1000), an octave is 192
 * entries. The driver's own table, including its two out-of-sequence
 * entries (64 and 172).
 */
static const uint16_t pitch_table[608] = {
    0x078D, 0x0793, 0x079B, 0x07A2, 0x07A9, 0x07B1, 0x07B7, 0x07BE, 0x07C5, 0x07CC, 0x07D4, 0x07DB, 0x07E2, 0x07EA, 0x07F1, 0x07F8,
    0x0800, 0x0807, 0x080E, 0x0816, 0x081D, 0x0825, 0x082C, 0x0834, 0x083C, 0x0843, 0x084B, 0x0852, 0x085A, 0x0862, 0x086A, 0x0871,
    0x0879, 0x0881, 0x0889, 0x0891, 0x0899, 0x08A1, 0x08A9, 0x08B1, 0x08B9, 0x08C1, 0x08C9, 0x08D1, 0x08D9, 0x08E2, 0x08EA, 0x08F2,
    0x08FA, 0x0903, 0x090B, 0x0913, 0x091C, 0x0924, 0x092D, 0x0935, 0x093E, 0x0946, 0x094F, 0x0957, 0x0960, 0x0969, 0x0972, 0x097A,
    0x0938, 0x098C, 0x0995, 0x099E, 0x09A6, 0x09AF, 0x09B8, 0x09C1, 0x09CA, 0x09D3, 0x09DD, 0x09E6, 0x09EF, 0x09F8, 0x0A01, 0x0A0B,
    0x0A14, 0x0A1D, 0x0A27, 0x0A30, 0x0A39, 0x0A43, 0x0A4C, 0x0A56, 0x0A5F, 0x0A69, 0x0A73, 0x0A7C, 0x0A86, 0x0A90, 0x0A9A, 0x0AA3,
    0x0AAD, 0x0AB7, 0x0AC1, 0x0ACB, 0x0AD5, 0x0ADF, 0x0AE9, 0x0AF3, 0x0AFD, 0x0B08, 0x0B12, 0x0B1C, 0x0B26, 0x0B31, 0x0B3B, 0x0B45,
    0x0B50, 0x0B5A, 0x0B65, 0x0B6F, 0x0B7A, 0x0B85, 0x0B8F, 0x0B9A, 0x0BA5, 0x0BB0, 0x0BBA, 0x0BC5, 0x0BD0, 0x0BDB, 0x0BE6, 0x0BF1,
    0x0BFC, 0x0C07, 0x0C12, 0x0C1E, 0x0C29, 0x0C34, 0x0C3F, 0x0C4B, 0x0C56, 0x0C61, 0x0C6D, 0x0C78, 0x0C84, 0x0C90, 0x0C9B, 0x0CA7,
    0x0CB3, 0x0CBE, 0x0CCA, 0x0CD6, 0x0CE2, 0x0CEE, 0x0CFA, 0x0D06, 0x0D12, 0x0D1E, 0x0D2A, 0x0D36, 0x0D43, 0x0D4F, 0x0D5B, 0x0D68,
    0x0D74, 0x0D80, 0x0D8D, 0x0D99, 0x0DA6, 0x0DB3, 0x0DBF, 0x0DCC, 0x0DD9, 0x0DE6, 0x0DF3, 0x0E00, 0x0D0C, 0x0E1A, 0x0E27, 0x0E34,
    0x0E41, 0x0E4E, 0x0E5B, 0x0E69, 0x0E76, 0x0E83, 0x0E91, 0x0E9E, 0x0EAC, 0x0EB9, 0x0EC7, 0x0ED5, 0x0EE2, 0x0EF0, 0x0EFE, 0x0F0C,
    0x0F1A, 0x0F28, 0x0F36, 0x0F44, 0x0F52, 0x0F60, 0x0F6F, 0x0F7D, 0x0F8B, 0x0F9A, 0x0FA8, 0x0FB6, 0x0FC5, 0x0FD4, 0x0FE2, 0x0FF1,
    0x1000, 0x100E, 0x101D, 0x102C, 0x103B, 0x104A, 0x1059, 0x1068, 0x1078, 0x1087, 0x1096, 0x10A5, 0x10B5, 0x10C4, 0x10D4, 0x10E3,
    0x10F3, 0x1103, 0x1113, 0x1122, 0x1132, 0x1142, 0x1152, 0x1162, 0x1172, 0x1182, 0x1193, 0x11A3, 0x11B3, 0x11C4, 0x11D4, 0x11E5,
    0x11F5, 0x1206, 0x1216, 0x1227, 0x1238, 0x1249, 0x125A, 0x126B, 0x127C, 0x128D, 0x129E, 0x12AF, 0x12C1, 0x12D2, 0x12E3, 0x12F5,
    0x1306, 0x1318, 0x132A, 0x133C, 0x134D, 0x135F, 0x1371, 0x1383, 0x1395, 0x13A7, 0x13BA, 0x13CC, 0x13DE, 0x13F1, 0x1403, 0x1416,
    0x1428, 0x143B, 0x144E, 0x1460, 0x1473, 0x1486, 0x1499, 0x14AC, 0x14BF, 0x14D3, 0x14E6, 0x14F9, 0x150D, 0x1520, 0x1534, 0x1547,
    0x155B, 0x156F, 0x1583, 0x1597, 0x15AB, 0x15BF, 0x15D3, 0x15E7, 0x15FB, 0x1610, 0x1624, 0x1638, 0x164D, 0x1662, 0x1676, 0x168B,
    0x16A0, 0x16B5, 0x16CA, 0x16DF, 0x16F4, 0x170A, 0x171F, 0x1734, 0x174A, 0x175F, 0x1775, 0x178B, 0x17A1, 0x17B6, 0x17CC, 0x17E2,
    0x17F9, 0x180F, 0x1825, 0x183B, 0x1852, 0x1868, 0x187F, 0x1896, 0x18AC, 0x18C3, 0x18DA, 0x18F1, 0x1908, 0x191F, 0x1937, 0x194E,
    0x1965, 0x197D, 0x1995, 0x19AC, 0x19C4, 0x19DC, 0x19F4, 0x1A0C, 0x1A24, 0x1A3C, 0x1A55, 0x1A6D, 0x1A85, 0x1A9E, 0x1AB7, 0x1ACF,
    0x1AE8, 0x1B01, 0x1B1A, 0x1B33, 0x1B4C, 0x1B66, 0x1B7F, 0x1B98, 0x1BB2, 0x1BCC, 0x1BE5, 0x1BFF, 0x1C19, 0x1C33, 0x1C4D, 0x1C67,
    0x1C82, 0x1C9C, 0x1CB7, 0x1CD1, 0x1CEC, 0x1D07, 0x1D22, 0x1D3D, 0x1D58, 0x1D73, 0x1D8E, 0x1DA9, 0x1DC5, 0x1DE0, 0x1DFC, 0x1E18,
    0x1E34, 0x1E50, 0x1E6C, 0x1E88, 0x1EA4, 0x1EC1, 0x1EDD, 0x1EFA, 0x1F16, 0x1F33, 0x1F50, 0x1F6D, 0x1F8A, 0x1FA7, 0x1FC5, 0x1FE2,
    0x2000, 0x201D, 0x203B, 0x2059, 0x2077, 0x2095, 0x20B3, 0x20D1, 0x20F0, 0x210E, 0x212D, 0x214B, 0x216A, 0x2189, 0x21A8, 0x21C7,
    0x21E7, 0x2206, 0x2226, 0x2245, 0x2265, 0x2285, 0x22A5, 0x22C5, 0x22E5, 0x2305, 0x2326, 0x2346, 0x2367, 0x2388, 0x23A9, 0x23CA,
    0x23EB, 0x240C, 0x242D, 0x244F, 0x2470, 0x2492, 0x24B4, 0x24D6, 0x24F8, 0x251A, 0x253D, 0x255F, 0x2583, 0x25A5, 0x25C7, 0x25EA,
    0x260E, 0x2631, 0x2654, 0x2678, 0x269B, 0x26BF, 0x26E3, 0x2707, 0x272B, 0x274F, 0x2774, 0x2798, 0x27BD, 0x27E2, 0x2807, 0x282C,
    0x2851, 0x2876, 0x289C, 0x28C1, 0x28E7, 0x290D, 0x2933, 0x2959, 0x297F, 0x29A6, 0x29CC, 0x29F3, 0x2A1A, 0x2A41, 0x2A68, 0x2A8F,
    0x2AB7, 0x2ADE, 0x2B06, 0x2B2E, 0x2B56, 0x2B7E, 0x2BA6, 0x2BCE, 0x2BF7, 0x2C20, 0x2C49, 0x2C72, 0x2C9B, 0x2CC4, 0x2CED, 0x2D17,
    0x2D41, 0x2D6B, 0x2D95, 0x2DBF, 0x2DE9, 0x2E14, 0x2E3E, 0x2E69, 0x2E94, 0x2EBF, 0x2EEB, 0x2F16, 0x2F42, 0x2F6D, 0x2F99, 0x2FC5,
    0x2FF2, 0x301E, 0x304B, 0x3077, 0x30A4, 0x30D1, 0x30FE, 0x312C, 0x3159, 0x3187, 0x31B5, 0x31E3, 0x3211, 0x323F, 0x326E, 0x329D,
    0x32CC, 0x32FB, 0x332A, 0x3359, 0x3389, 0x33B8, 0x33E8, 0x3418, 0x3449, 0x3479, 0x34AA, 0x34DA, 0x350B, 0x353C, 0x356E, 0x359F,
    0x35D1, 0x3603, 0x3635, 0x3667, 0x3699, 0x36CC, 0x36FF, 0x3731, 0x3765, 0x3798, 0x37CB, 0x37FF, 0x3833, 0x3867, 0x389B, 0x38CF,
    0x3904, 0x3939, 0x396E, 0x39A3, 0x39D8, 0x3A0E, 0x3A44, 0x3A7A, 0x3AB0, 0x3AE6, 0x3B1D, 0x3B53, 0x3B8A, 0x3BC1, 0x3BF9, 0x3C30,
    0x3C68, 0x3CA0, 0x3CD8, 0x3D10, 0x3D49, 0x3D82, 0x3DBB, 0x3DF4, 0x3E2D, 0x3E67, 0x3EA1, 0x3EDB, 0x3F15, 0x3F4F, 0x3F8A, 0x3FC5,
    0x4000, 0x403B, 0x4076, 0x40B2, 0x40EE, 0x412A, 0x4166, 0x41A3, 0x41E0, 0x421D, 0x425A, 0x4297, 0x42D5, 0x4313, 0x4351, 0x438F,
};

enum {
    VOICE_CHANNEL = 1, /* DMA channel for voice transfers and stream uploads */
    BLOCK_CHANNEL = 0, /* DMA channel (and core) of the PCM stream */
    BLOCK_BUSY = -0xD2 /* sceSdBlockTrans: channel busy */
};

uint8_t *sg2drv_iop_ptr(uint8_t *iop_ram, uint32_t addr, uint32_t size)
{
    uint32_t phys = addr & 0x1FFFFFFFu;
    if (phys >= SG2_IOP_RAM_SIZE || size > SG2_IOP_RAM_SIZE - phys)
        return 0;
    return iop_ram + phys;
}

/* libsd's voice entry for driver voice n (0-47): core n / 24, voice n % 24. */
static uint16_t voice_entry(int32_t n)
{
    return (uint16_t)((n / 24) | ((n % 24) * 2));
}

static uint16_t core_voice(int32_t core, int32_t v)
{
    return (uint16_t)(core | v * 2);
}

static void queue_trans(struct sg2drv *drv, uint32_t type, uint32_t a, uint32_t b, uint32_t c)
{
    struct sg2drv_trans *t = &drv->trans[drv->trans_write];
    t->type = type;
    t->a = a;
    t->b = b;
    t->c = c;
    drv->trans_write = (drv->trans_write + 1) % 64;
    drv->trans_wakeups++; /* WakeupThread */
}

static void queue_request(struct sg2drv *drv, int32_t type, int32_t voice, int32_t half, int32_t unit, int32_t src,
                          int32_t dst, int32_t size)
{
    struct sg2drv_request *r = &drv->request[drv->request_write];
    drv->request_write = (drv->request_write + 1) % 128;
    r->type = type;
    r->voice = voice;
    r->half = half;
    r->unit = unit;
    r->src = src;
    r->dst = dst;
    r->size = size;
}

/* ---- effects ---- */

static void apply_effect(struct sg2drv *drv, int32_t core)
{
    struct sd_effect_attr *fx = &drv->effect[core];
    const struct sd_ops *sd = drv->sd;
    if (fx->mode & 0x100) {
        /* A work-area clear: mute while libsd clears it (through DMA channel
         * 1, mode flag 0x200). Only the master volume comes back; the flags
         * stay in the stored mode. */
        uint16_t l = sd->get_param(drv->sd_user, (uint16_t)(core | SD_P_MVOLL));
        uint16_t r = sd->get_param(drv->sd_user, (uint16_t)(core | SD_P_MVOLR));
        sd->set_param(drv->sd_user, (uint16_t)(core | SD_P_MVOLL), 0);
        sd->set_param(drv->sd_user, (uint16_t)(core | SD_P_MVOLR), 0);
        sd->set_param(drv->sd_user, (uint16_t)(core | SD_P_EVOLL), 0);
        sd->set_param(drv->sd_user, (uint16_t)(core | SD_P_EVOLR), 0);
        fx->mode |= 0x200; /* VOICE_CHANNEL is not 0 */
        sd->set_effect_attr(drv->sd_user, core, fx);
        sd->set_param(drv->sd_user, (uint16_t)(core | SD_P_MVOLL), l);
        sd->set_param(drv->sd_user, (uint16_t)(core | SD_P_MVOLR), r);
        return;
    }
    sd->set_effect_attr(drv->sd_user, core, fx);
}

/* ---- ADPCM streams ---- */

/* Drops voice n's queued uploads. A queued key on loses the voice's bit in
 * its core 0 mask only, and the shift wraps at 32 like the R3000's. */
static void cancel_requests(struct sg2drv *drv, int32_t n)
{
    if (n == (drv->pending & 0xFF))
        drv->pending = 0;
    for (int i = 0; i < 128; i++) {
        struct sg2drv_request *r = &drv->request[i];
        if (r->type == 1) {
            if ((r->voice & 0xFF) == n)
                r->type = 0;
        } else if (r->type == 2) {
            uint32_t bit = (uint32_t)n & 31;
            if ((r->voice >> bit) & 1)
                r->voice = (int32_t)((uint32_t)r->voice & ~(1u << bit));
        }
    }
}

static int upload(struct sg2drv *drv, const struct sg2drv_request *r)
{
    int32_t per = r->unit ? 0x800 / r->unit : 0;
    int32_t count = per ? r->size / per : 0;
    uint32_t src = (uint32_t)r->src;
    for (int32_t i = 0; i < count; i++, src += 0x800) {
        uint8_t *s = sg2drv_iop_ptr(drv->iop_ram, src, (uint32_t)per);
        uint32_t at = (uint32_t)(i * per);
        if (s && at + (uint32_t)per <= SG2DRV_STAGING_SIZE)
            memmove(drv->staging + at, s, (size_t)per);
    }
    /* Loop flags: the first half loops back through its last block's loop
     * end; the second half sets the loop start and runs on. */
    uint32_t last = (uint32_t)(r->size - 16 + 1);
    switch (r->half) {
    case 1:
        drv->staging[1] = 2;
        if (last < SG2DRV_STAGING_SIZE)
            drv->staging[last] = 3;
        break;
    case 2:
        drv->staging[1] = 6;
        if (last < SG2DRV_STAGING_SIZE)
            drv->staging[last] = 2;
        break;
    default: return -1;
    }
    queue_trans(drv, 8, 0, (uint32_t)r->dst, (uint32_t)r->size);
    drv->upload_state = 1;
    drv->pending = r->voice | 0x10000;
    return 0;
}

static void stream_key(struct sg2drv *drv, const struct sg2drv_request *r, int on)
{
    if (r->voice)
        drv->sd->set_switch(drv->sd_user, on ? SD_S_KON : SD_S_KOFF, (uint32_t)r->voice);
    if (r->half)
        drv->sd->set_switch(drv->sd_user, on ? SD_S_KON | 1 : SD_S_KOFF | 1, (uint32_t)r->half);
    int32_t mask[2] = { r->voice, r->half };
    for (int32_t c = 0; c < 2; c++)
        for (int32_t v = 0; v < 24; v++) {
            if (!((mask[c] >> v) & 1))
                continue;
            struct sg2drv_stream *s = &drv->stream[c][v];
            if (on) {
                s->state = 2;
            } else {
                cancel_requests(drv, c * 24 + v);
                s->state = 0;
                s->pos = 0;
            }
            s->last = 0;
            s->half = 0;
        }
}

/* Watches each playing stream voice's NAX and asks for the other half. */
static void stream_monitor(struct sg2drv *drv)
{
    for (int32_t c = 0; c < 2; c++)
        for (int32_t v = 0; v < 24; v++) {
            struct sg2drv_stream *s = &drv->stream[c][v];
            if (!s->state)
                continue;
            int32_t nax = (int32_t)drv->sd->get_addr(drv->sd_user, (uint16_t)(core_voice(c, v) | SD_VA_NAX | 0x40));
            int32_t half = s->size / 2, dst = s->base;
            if (s->base < nax && nax < half + s->base) {
                s->half = 1;
                dst += half;
            }
            if (half + s->base < nax && nax < s->base + s->size)
                s->half = 2;
            if (s->half != s->last) {
                queue_request(drv, 1, c * 24 + v, s->half, s->unit, (int32_t)((uint32_t)s->iop + (uint32_t)s->pos), dst,
                              half);
                s->last = s->half;
            }
        }
}

/* One step of the request queue; nothing while an upload is in flight. */
static void stream_requests(struct sg2drv *drv)
{
    if (drv->upload_state == 1)
        return;
    for (;;) {
        if (drv->upload_state == 2)
            drv->upload_state = 0;
        if (drv->pending && (drv->pending & 0xFF) < 48) {
            int32_t n = drv->pending & 0xFF;
            struct sg2drv_stream *s = &drv->stream[n / 24][n % 24];
            s->pos = (int32_t)((uint32_t)s->pos + (uint32_t)(s->size / 2) * (uint32_t)s->unit);
            if (s->pos != 0 && s->loop != 0)
                s->pos %= s->loop; /* the ring length is 24 bits */
        }
        drv->pending = 0;
        if (drv->request_write == drv->request_read)
            return;
        struct sg2drv_request *r = &drv->request[drv->request_read];
        int skipped = 0;
        switch (r->type) {
        case 1: upload(drv, r); break;
        case 2: stream_key(drv, r, 1); break;
        case 3: stream_key(drv, r, 0); break;
        default: skipped = 1; break;
        }
        r->type = 0;
        drv->request_read = (drv->request_read + 1) % 128;
        if (!skipped)
            return;
    }
}

/* ---- PCM stream ---- */

static int pcm_handler(int channel, void *arg)
{
    struct sg2drv *drv = arg;
    (void)channel;
    uint32_t half = (drv->sd->block_trans_status(drv->sd_user, BLOCK_CHANNEL, 0) & 0x01000000u) ? 0 : 0x400;
    if (drv->pcm_flags & 1) {
        drv->pcm_pos = (int32_t)((uint32_t)drv->pcm_pos + 0x800);
        drv->pcm_flags &= ~1u;
    } else {
        drv->pcm_pos = (int32_t)((uint32_t)drv->pcm_pos + 0x400);
    }
    if (drv->pcm_pos >= (int32_t)drv->pcm_length)
        drv->pcm_pos = 0;
    uint8_t *src = sg2drv_iop_ptr(drv->iop_ram, drv->pcm_ring + (uint32_t)drv->pcm_pos, 0x400);
    if (src)
        memmove(drv->pcm_buffer + half, src, 0x400);
    return 1;
}

/* Waits for the PCM channel to go idle (the original sleeps 500 us after). */
static void pcm_wait(struct sg2drv *drv)
{
    while (drv->sd->block_trans_status(drv->sd_user, BLOCK_CHANNEL, 0) & 0xFFFFFF)
        ;
}

static int pcm_block_trans(struct sg2drv *drv, uint16_t mode, uint8_t *buf, uint32_t size)
{
    int r = drv->sd->block_trans(drv->sd_user, BLOCK_CHANNEL, mode, buf, size);
    while (r == BLOCK_BUSY) {
        pcm_wait(drv);
        r = drv->sd->block_trans(drv->sd_user, BLOCK_CHANNEL, mode, buf, size);
    }
    return r;
}

static void pcm_volume(struct sg2drv *drv, uint16_t l, uint16_t r)
{
    drv->sd->set_param(drv->sd_user, BLOCK_CHANNEL | SD_P_BVOLL, l);
    drv->sd->set_param(drv->sd_user, BLOCK_CHANNEL | SD_P_BVOLR, r);
}

/* ---- commands ---- */

static void command(struct sg2drv *drv, const struct sg2_cmd *cmd)
{
    const struct sd_ops *sd = drv->sd;
    void *u = drv->sd_user;
    int32_t a1 = (int32_t)cmd->arg1, a2 = (int32_t)cmd->arg2, a3 = (int32_t)cmd->arg3;
    int32_t c, v;

    switch (cmd->command) {
    case SG2_VOICE_VOLUME:
        /* Negative volumes become 0x7FFF + v, one below the exact negation. */
        if (a2 < 0)
            a2 = (int32_t)(0x7FFFu + (uint32_t)a2);
        if (a3 < 0)
            a3 = (int32_t)(0x7FFFu + (uint32_t)a3);
        sd->set_param(u, (uint16_t)(voice_entry(a1) | SD_VP_VOLL), (uint16_t)a2);
        sd->set_param(u, (uint16_t)(voice_entry(a1) | SD_VP_VOLR), (uint16_t)a3);
        break;
    case SG2_VOICE_ADSR:
        sd->set_param(u, (uint16_t)(voice_entry(a1) | SD_VP_ADSR1), (uint16_t)a2);
        sd->set_param(u, (uint16_t)(voice_entry(a1) | SD_VP_ADSR2), (uint16_t)a3);
        break;
    case SG2_VOICE_SSA: sd->set_addr(u, (uint16_t)(voice_entry(a1) | SD_VA_SSA | 0x40), (uint32_t)a2); break;
    case SG2_VOICE_NOTE_PITCH:
        sd->set_param(u, (uint16_t)(voice_entry(a1) | SD_VP_PITCH), sg2drv_note_pitch(cmd->arg2, cmd->arg3));
        break;
    case SG2_CORE_ATTR:
        if (a1 == 0)
            sd->set_core_attr(u, (uint16_t)((a2 / 24) | SD_C_NOISE_CLK), (uint16_t)a3);
        else if (a1 == 1)
            sd->set_core_attr(u, SD_C_SPDIF_MODE, (uint16_t)a2);
        break;
    case SG2_MASTER_VOLUME:
        sd->set_param(u, (uint16_t)(cmd->arg1 | SD_P_MVOLL), (uint16_t)a2);
        sd->set_param(u, (uint16_t)(cmd->arg1 | SD_P_MVOLR), (uint16_t)a3);
        break;
    case SG2_KEY_ON:
        sd->set_switch(u, SD_S_KON, cmd->arg2);
        sd->set_switch(u, SD_S_KON | 1, cmd->arg3);
        break;
    case SG2_KEY_OFF:
        sd->set_switch(u, SD_S_KOFF, cmd->arg2);
        sd->set_switch(u, SD_S_KOFF | 1, cmd->arg3);
        break;
    case SG2_EFFECT_SEND:
        sd->set_switch(u, SD_S_VMIXEL, cmd->arg2);
        sd->set_switch(u, SD_S_VMIXER, cmd->arg2);
        sd->set_switch(u, SD_S_VMIXEL | 1, cmd->arg3);
        sd->set_switch(u, SD_S_VMIXER | 1, cmd->arg3);
        break;
    case SG2_NOISE_ON:
        sd->set_switch(u, SD_S_NON, cmd->arg2);
        sd->set_switch(u, SD_S_NON | 1, cmd->arg3);
        break;
    case SG2_EFFECT_END_ADDR: sd->set_addr(u, (uint16_t)(cmd->arg1 | SD_A_EEA), cmd->arg2); break;
    case SG2_EFFECT_MODE:
        if (cmd->arg1 < 2) {
            drv->effect[a1].mode = a2;
            apply_effect(drv, a1);
        }
        break;
    case SG2_EFFECT_MODE_CLEAR:
        if (cmd->arg1 < 2) {
            if (drv->effect[a1].mode != a2)
                drv->effect[a1].mode = a2 | 0x100;
            queue_trans(drv, 4, cmd->arg1, 0, 0);
        }
        break;
    case SG2_EFFECT_DEPTH:
        if (cmd->arg1 < 2) {
            drv->effect[a1].depth_l = (int16_t)a2;
            drv->effect[a1].depth_r = (int16_t)a3;
        }
        break;
    case SG2_EFFECT_DELAY:
        if (cmd->arg1 < 2)
            drv->effect[a1].delay = a2;
        break;
    case SG2_EFFECT_FEEDBACK:
        if (cmd->arg1 < 2)
            drv->effect[a1].feedback = a2;
        break;
    case SG2_CHIP_INIT:
        if (a1 == 0) {
            sd->init(u, 0);
            for (c = 0; c < 2; c++) {
                sd->set_param(u, (uint16_t)(c | SD_P_MVOLL), 0);
                sd->set_param(u, (uint16_t)(c | SD_P_MVOLR), 0);
                sd->set_param(u, (uint16_t)(c | SD_P_EVOLL), 0);
                sd->set_param(u, (uint16_t)(c | SD_P_EVOLR), 0);
                sd->set_param(u, (uint16_t)(c | SD_P_BVOLL), 0);
                sd->set_param(u, (uint16_t)(c | SD_P_BVOLR), 0);
            }
        } else if (a1 == 1) {
            sd->init(u, 1);
        }
        sd->set_core_attr(u, SD_C_EFFECT_ENABLE, 1);
        sd->set_core_attr(u, SD_C_EFFECT_ENABLE | 1, 1);
        break;
    case SG2_TRANS_HANDLER_CLEAR: sd->set_trans_intr_handler(u, VOICE_CHANNEL, 0, 0); break;
    case SG2_VOICE_TRANS_WRITE:
        drv->trans_state = 1;
        queue_trans(drv, 1, cmd->arg1, cmd->arg2, cmd->arg3);
        break;
    case SG2_VOICE_TRANS_READ:
        drv->trans_state = 1;
        queue_trans(drv, 2, cmd->arg1, cmd->arg2, cmd->arg3);
        break;
    case SG2_EFFECT_RETURN_VOLUME:
        sd->set_param(u, (uint16_t)(cmd->arg1 | SD_P_EVOLL), (uint16_t)a2);
        sd->set_param(u, (uint16_t)(cmd->arg1 | SD_P_EVOLR), (uint16_t)a3);
        break;
    case SG2_ADPCM_STREAM_INIT:
        memset(drv->stream, 0, sizeof drv->stream);
        memset(drv->request, 0, sizeof drv->request);
        drv->upload_state = 0;
        drv->pending = 0;
        drv->request_read = drv->request_write = 0;
        break;
    case SG2_ADPCM_STREAM_OPEN: {
        uint32_t n = cmd->arg1 >> 24;
        c = (int32_t)(n / 24);
        v = (int32_t)(n % 24);
        int32_t base = (int32_t)((cmd->arg1 & 0xFF) << 16 | cmd->arg2 >> 16);
        if (c < 2) { /* the original writes past its table for voices 48 and up */
            struct sg2drv_stream *s = &drv->stream[c][v];
            s->unit = (int32_t)(cmd->arg1 >> 16 & 0xFF);
            s->iop = (int32_t)(cmd->arg3 & 0xFFFFFF);
            s->loop = (int32_t)((cmd->arg2 & 0xFFFF) << 8 | cmd->arg3 >> 24);
            s->base = base;
            s->size = (int32_t)(cmd->arg1 & 0xFF00);
        }
        sd->set_addr(u, (uint16_t)(core_voice(c, v) | SD_VA_SSA | 0x40), (uint32_t)base);
        sd->set_param(u, (uint16_t)(core_voice(c, v) | SD_VP_ADSR1), 0x8080);
        sd->set_param(u, (uint16_t)(core_voice(c, v) | SD_VP_ADSR2), 0x808A);
        break;
    }
    case SG2_ADPCM_STREAM_CLOSE:
        c = a1 / 24;
        v = a1 % 24;
        cancel_requests(drv, v); /* the voice within its core, not a1 */
        if (c >= 0 && c < 2 && v >= 0)
            memset(&drv->stream[c][v], 0, sizeof drv->stream[c][v]);
        break;
    case SG2_ADPCM_STREAM_VOLUME: {
        int32_t mask[2] = { a1, a2 };
        for (c = 0; c < 2; c++)
            for (v = 0; v < 24; v++)
                if ((mask[c] >> v) & 1) {
                    sd->set_param(u, (uint16_t)(core_voice(c, v) | SD_VP_VOLL), (uint16_t)(cmd->arg3 >> 16));
                    sd->set_param(u, (uint16_t)(core_voice(c, v) | SD_VP_VOLR), (uint16_t)cmd->arg3);
                }
        break;
    }
    case SG2_ADPCM_STREAM_PITCH: {
        int32_t mask[2] = { a1, a2 };
        int32_t pitch = (int32_t)(cmd->arg3 << 12) / 48000;
        for (c = 0; c < 2; c++)
            for (v = 0; v < 24; v++)
                if ((mask[c] >> v) & 1)
                    sd->set_param(u, (uint16_t)(core_voice(c, v) | SD_VP_PITCH), (uint16_t)pitch);
        break;
    }
    case SG2_ADPCM_STREAM_PLAY: {
        int32_t mask[2] = { a1, a2 };
        for (c = 0; c < 2; c++)
            for (v = 0; v < 24; v++)
                if ((mask[c] >> v) & 1) {
                    struct sg2drv_stream *s = &drv->stream[c][v];
                    queue_request(drv, 1, c * 24 + v, 2, s->unit, s->iop, s->base, s->size / 2);
                }
        queue_request(drv, 2, a1, a2, 0, 0, 0, 0);
        break;
    }
    case SG2_ADPCM_STREAM_STOP:
        if (a1 | a2)
            queue_request(drv, 3, a1, a2, 0, 0, 0, 0);
        break;
    case SG2_PCM_STREAM_INIT:
        memset(drv->pcm_buffer, 0, sizeof drv->pcm_buffer);
        drv->pcm_flags = drv->pcm_ring = drv->pcm_length = 0;
        drv->pcm_pos = 0;
        drv->pcm_vol_l = drv->pcm_vol_r = 0;
        pcm_volume(drv, 0, 0);
        pcm_block_trans(drv, SD_TRANS_WRITE, drv->pcm_buffer, sizeof drv->pcm_buffer);
        break;
    case SG2_PCM_STREAM_QUIT:
        sd->set_trans_intr_handler(u, BLOCK_CHANNEL, 0, 0);
        pcm_volume(drv, 0, 0);
        pcm_block_trans(drv, SD_TRANS_STOP, 0, 0);
        break;
    case SG2_PCM_STREAM_START: {
        drv->pcm_ring = cmd->arg1;
        drv->pcm_length = cmd->arg2;
        drv->pcm_pos = 0;
        uint8_t *src = sg2drv_iop_ptr(drv->iop_ram, drv->pcm_ring, sizeof drv->pcm_buffer);
        if (src)
            memmove(drv->pcm_buffer, src, sizeof drv->pcm_buffer);
        drv->pcm_flags |= 1;
        pcm_volume(drv, drv->pcm_vol_l, drv->pcm_vol_r);
        pcm_wait(drv);
        sd->set_trans_intr_handler(u, BLOCK_CHANNEL, pcm_handler, drv);
        pcm_block_trans(drv, SD_TRANS_WRITE | SD_TRANS_LOOP, drv->pcm_buffer, sizeof drv->pcm_buffer);
        break;
    }
    case SG2_PCM_STREAM_STOP:
        sd->set_trans_intr_handler(u, BLOCK_CHANNEL, 0, 0);
        pcm_volume(drv, 0, 0);
        sd->block_trans(u, BLOCK_CHANNEL, SD_TRANS_STOP, 0, 0);
        break;
    case SG2_PCM_STREAM_VOLUME:
        drv->pcm_vol_l = (uint16_t)a1;
        drv->pcm_vol_r = (uint16_t)a2;
        pcm_volume(drv, drv->pcm_vol_l, drv->pcm_vol_r);
        break;
    case SG2_PCM_STREAM_EFFECT:
        if (a1 == 0) {
            sd->set_param(u, SD_P_MMIX, 0xFFC0);
            sd->set_param(u, SD_P_MMIX | 1, 0xFFCC);
        } else if (a1 == 1) {
            sd->set_param(u, SD_P_MMIX, 0xFFF0);
            sd->set_param(u, SD_P_MMIX | 1, 0xFFFC);
        }
        break;
    default: /* 0x00, 0x17; the original has no entries past 0x23 */
        break;
    }
}

/* The transfer thread: one queued job per wakeup. */
static void run_transfers(struct sg2drv *drv)
{
    const struct sd_ops *sd = drv->sd;
    void *u = drv->sd_user;
    while (drv->trans_wakeups > 0) {
        drv->trans_wakeups--;
        struct sg2drv_trans *t = &drv->trans[drv->trans_read];
        switch (t->type) {
        case 1:
        case 2:
            sd->voice_trans(u, VOICE_CHANNEL, t->type == 1 ? SD_TRANS_WRITE : SD_TRANS_READ,
                            sg2drv_iop_ptr(drv->iop_ram, t->a, t->c), t->b, t->c);
            sd->voice_trans_status(u, VOICE_CHANNEL, 1);
            drv->trans_state = 2;
            break;
        case 4:
            if (t->a < 2)
                apply_effect(drv, (int32_t)t->a);
            break;
        case 8:
            sd->voice_trans(u, VOICE_CHANNEL, SD_TRANS_WRITE, drv->staging, t->b, t->c);
            sd->voice_trans_status(u, VOICE_CHANNEL, 1);
            drv->upload_state = 2;
            break;
        default: break;
        }
        if (t->type) {
            t->type = 0;
            drv->trans_read = (drv->trans_read + 1) % 64;
        }
    }
}

uint16_t sg2drv_note_pitch(uint32_t arg2, uint32_t arg3)
{
    int32_t base = (int32_t)(arg2 >> 24), note = (int32_t)(arg2 >> 16 & 0xFF);
    int32_t fine = (int8_t)(arg2 >> 8), bend = (int32_t)(arg2 & 0xFF);
    int32_t range = (int32_t)(arg3 >> 24), scale = (int32_t)(arg3 & 0xFFFF);
    int32_t offset = ((bend - 0x40) * range >> 2) + 0xD0 + fine;
    int32_t idx;
    uint32_t pitch;
    /* Indices outside the table read neighbouring data in the original; the
     * port clamps them (no game data reaches them). */
    if (note >= base) {
        int32_t d = note - base;
        idx = d % 12 * 16 + offset;
        idx = idx < 0 ? 0 : idx > 607 ? 607 : idx;
        pitch = (uint32_t)pitch_table[idx] << (d / 12);
    } else {
        int32_t d = base - note;
        idx = (12 - d % 12) * 16 + offset;
        idx = idx < 0 ? 0 : idx > 607 ? 607 : idx;
        pitch = (uint32_t)((int32_t)pitch_table[idx] >> (d / 12 + 1));
    }
    pitch = pitch * 441 / 480; /* 44.1 kHz samples on a 48 kHz SPU2 */
    return (uint16_t)((uint32_t)scale * pitch >> 12);
}

void sg2drv_init(struct sg2drv *drv, uint8_t *iop_ram, const struct sd_ops *sd, void *sd_user)
{
    memset(drv, 0, sizeof *drv);
    drv->iop_ram = iop_ram;
    drv->sd = sd;
    drv->sd_user = sd_user;
}

void sg2drv_rpc(struct sg2drv *drv, const struct sg2_cmd *cmds, int count, uint8_t reply[SG2_REPLY_SIZE])
{
    for (int i = 0; i < count; i++) {
        drv->ring[drv->ring_write] = cmds[i];
        drv->ring_write = (drv->ring_write + 1) % SG2_MAX_COMMANDS;
    }
    while (drv->ring_read != drv->ring_write) {
        command(drv, &drv->ring[drv->ring_read]);
        drv->ring_read = (drv->ring_read + 1) % SG2_MAX_COMMANDS;
    }

    drv->reply[SG2_REPLY_PCM_OFFSET / 4] = (uint32_t)drv->pcm_pos;
    switch (drv->trans_state) {
    case 0: drv->reply[SG2_REPLY_TRANS_BUSY / 4] = 0; break;
    case 1: drv->reply[SG2_REPLY_TRANS_BUSY / 4] = 1; break;
    case 2:
        drv->reply[SG2_REPLY_TRANS_BUSY / 4] = 0;
        drv->trans_state = 0;
        break;
    }
    for (int32_t c = 0; c < 2; c++)
        for (int32_t v = 0; v < 24; v++)
            drv->reply[c * 24 + v] = drv->sd->get_param(drv->sd_user, (uint16_t)(core_voice(c, v) | SD_VP_ENVX));
    for (int32_t c = 0; c < 2; c++)
        for (int32_t v = 0; v < 24; v++)
            drv->reply[SG2_REPLY_STREAM_POS / 4 + (uint32_t)(c * 24 + v)] = (uint32_t)drv->stream[c][v].pos;
    stream_monitor(drv);
    stream_requests(drv);

    for (uint32_t i = 0; i < SG2_REPLY_SIZE / 4; i++)
        for (int b = 0; b < 4; b++)
            reply[i * 4 + (uint32_t)b] = (uint8_t)(drv->reply[i] >> (8 * b));

    run_transfers(drv);
}
