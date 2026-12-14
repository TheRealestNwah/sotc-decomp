/*
 * libsd over the SPU2 model (sound/sd_spu2.c), and the C driver playing
 * through both: hand-computed register mapping, init defaults, transfers,
 * the looping sound data input with its interrupts, and an ADPCM voice and
 * the PCM stream from driver commands to output samples.
 */
#include "check.h"
#include "sd_spu2.h"
#include "sg2drv.h"

#include <stdlib.h>
#include <string.h>

static struct spu2 *spu;
static uint8_t *iop;
static struct sd_spu2 sd;
static const struct sd_ops *ops = &sd_spu2_ops;

static void reset(void)
{
    spu2_init(spu);
    memset(iop, 0, SG2_IOP_RAM_SIZE);
    sd_spu2_init(&sd, spu, iop, SG2_IOP_RAM_SIZE);
}

static void test_init(void)
{
    reset();
    ops->init(&sd, 0);
    CHECK_EQ(ops->get_param(&sd, 1 | 23 << 1 | SD_VP_PITCH), 0x3FFF);
    CHECK_EQ(ops->get_addr(&sd, 1 | 23 << 1 | SD_VA_SSA), 0x5000u);
    CHECK_EQ(spu->ram[0x2800], 0x0707);
    CHECK_EQ(spu->ram[0x2808], 0);
    CHECK_EQ(ops->get_param(&sd, SD_P_MMIX), 0xFF0);
    CHECK_EQ(ops->get_param(&sd, SD_P_MMIX | 1), 0xFFC);
    CHECK_EQ(ops->get_param(&sd, SD_P_AVOLL), 0);
    CHECK_EQ(ops->get_param(&sd, SD_P_AVOLR | 1), 0x7FFF);
    CHECK_EQ(ops->get_addr(&sd, SD_A_EEA), 0x1DFFFFu);
    CHECK_EQ(ops->get_addr(&sd, SD_A_EEA | 1), 0x1FFFFFu);
    CHECK_EQ(spu->core[0].vmixel, 0xFFFFFFu);
    CHECK_EQ(spu->core[1].voice[5].phase, SPU2_RELEASE); /* keyed on and off */
    CHECK_EQ(spu->core[0].attr & 0x80, 0);                /* effects off after init(0) */
    ops->init(&sd, 1);
    CHECK_EQ(spu->core[0].attr & 0x80, 0x80);
}

static void test_registers(void)
{
    reset();
    uint16_t v = 1 | 23 << 1;
    ops->set_param(&sd, v | SD_VP_VOLL, 0x1234);
    ops->set_param(&sd, v | SD_VP_ADSR2, 0xABCD);
    CHECK_EQ(spu->core[1].voice[23].vol_l, 0x1234);
    CHECK_EQ(ops->get_param(&sd, v | SD_VP_ADSR2), 0xABCD);
    CHECK_EQ(ops->get_param(&sd, v | SD_VP_VOLXL), 0x2468); /* the volume applied */
    ops->set_param(&sd, SD_P_BVOLR | 1, 0x8001);
    CHECK_EQ(spu->core[1].bvol_r, -0x7FFF);

    /* Addresses: bytes to 16-byte-aligned words; EEA keeps its top bits. */
    ops->set_addr(&sd, 2 << 1 | SD_VA_SSA, 0x12345);
    CHECK_EQ(spu->core[0].voice[2].ssa, 0x12340u >> 1);
    CHECK_EQ(ops->get_addr(&sd, 2 << 1 | SD_VA_SSA), 0x12340u);
    ops->set_addr(&sd, SD_A_EEA | 1, 0x1C1234);
    CHECK_EQ(ops->get_addr(&sd, SD_A_EEA | 1), 0x1DFFFFu);

    /* Switches and NAX. */
    spu->core[0].voice[2].adsr1 = 0x7F00;
    ops->set_switch(&sd, SD_S_KON, 1u << 2);
    CHECK_EQ(spu->core[0].voice[2].phase, SPU2_ATTACK);
    CHECK_EQ(ops->get_addr(&sd, 2 << 1 | SD_VA_NAX), 0x12342u); /* word 1: the first data word */
    spu->core[0].voice[2].counter = 27 << 12;
    CHECK_EQ(ops->get_addr(&sd, 2 << 1 | SD_VA_NAX), 0x1234Eu); /* word 7 */
    ops->set_switch(&sd, SD_S_VMIXER | 1, 0xFF000005);
    CHECK_EQ(spu->core[1].vmixer, 5u);
    ops->set_core_attr(&sd, SD_C_NOISE_CLK | 1, 0x3F);
    CHECK_EQ(spu->core[1].attr >> 8 & 0x3F, 0x3F);
    ops->set_core_attr(&sd, SD_C_EFFECT_ENABLE, 1);
    CHECK_EQ(spu->core[0].attr & 0x80, 0x80);
}

static void test_effects(void)
{
    reset();
    ops->init(&sd, 0);
    struct spu2_core *c = &spu->core[0];
    struct spu2_reverb *r = &c->reverb;

    /* Room: work area 0x26C0 bytes below EEA 0x1DFFFF; registers in words. */
    struct sd_effect_attr fx = { 0, 1, 0x1000, -0x1000, 0, 0 };
    CHECK_EQ(ops->set_effect_attr(&sd, 0, &fx), 0);
    CHECK_EQ(ops->get_addr(&sd, SD_A_ESA), 0x1DD940u);
    CHECK_EQ(r->pos, 0x1DD940u >> 1);
    CHECK_EQ(r->dapf1, 0x7Du << 2);
    CHECK_EQ(r->vol[SPU2_R_VIIR], 0x6D80);
    CHECK_EQ(r->vol[SPU2_R_VWALL], (int16_t)0xBA80);
    CHECK_EQ(r->addr[SPU2_R_LSAME], 0x4D6u << 2);
    CHECK_EQ(r->addr[SPU2_R_RAPF2], 0x5Cu << 2);
    CHECK_EQ(r->vol[SPU2_R_VRIN], (int16_t)0x8000);
    CHECK_EQ(c->evol_l, 0x1000);
    CHECK_EQ(c->evol_r, -0x1000);
    CHECK_EQ(ops->set_effect_attr(&sd, 0, &(struct sd_effect_attr){ 0, 10, 0, 0, 0, 0 }), -1);

    /* Echo: delay (0x7F + 1) << 5 = 0x1000 (8-byte units) moves the
     * addresses, feedback ((0x40 << 7) + 0x40) << 1 = 0x4080 is vWALL. */
    fx.mode = 7;
    fx.delay = 0x7F;
    fx.feedback = 0x40;
    ops->set_effect_attr(&sd, 1, &fx);
    r = &spu->core[1].reverb;
    CHECK_EQ(r->vol[SPU2_R_VWALL], 0x4080);
    CHECK_EQ(r->addr[SPU2_R_LSAME], (0x2000u - 3) << 2);
    CHECK_EQ(r->addr[SPU2_R_RSAME], (0x1000u - 3) << 2);
    CHECK_EQ(r->addr[SPU2_R_DLSAME], (0x0009u + 0x1000) << 2); /* dRSAME + delay */
    CHECK_EQ(r->addr[SPU2_R_LAPF1], (0x0008u + 0x1000) << 2);
    CHECK_EQ(ops->get_addr(&sd, SD_A_ESA | 1), 0x1FFFFFu - (0x18040 - 2) - 1);

    /* Clearing (0x100) with effects on zeroes the old mode's area, then the
     * new one's; the 0x40 odd bytes go in a first 64-byte transfer. */
    reset();
    ops->init(&sd, 0);
    ops->set_core_attr(&sd, SD_C_EFFECT_ENABLE, 1);
    for (uint32_t i = 0xE0000; i < 0xF0000; i++)
        spu->ram[i] = 0xFFFF;
    fx.mode = 6; /* space: 0xF6C0 bytes */
    ops->set_effect_attr(&sd, 0, &fx);
    CHECK_EQ(spu->ram[0xE84A0], 0xFFFF);
    fx.mode = 0x301; /* room, clear, through DMA channel 1 */
    ops->set_effect_attr(&sd, 0, &fx);
    CHECK_EQ(spu->ram[0xE849F], 0xFFFF);
    CHECK_EQ(spu->ram[0xE84A0], 0);
    CHECK_EQ(spu->ram[0xEECA0], 0);
    CHECK_EQ(spu->ram[0xEFFFF], 0);
    CHECK_EQ(spu->core[0].attr & 0x80, 0x80);
    CHECK_EQ(sd.effect[0].mode, 0x301);

    /* Without effects on, only the new area is cleared. */
    for (uint32_t i = 0xE0000; i < 0xF0000; i++)
        spu->ram[i] = 0xFFFF;
    ops->set_core_attr(&sd, SD_C_EFFECT_ENABLE, 0);
    fx.mode = 0x105;
    ops->set_effect_attr(&sd, 0, &fx);
    /* Hall: 0xADE0 bytes from word 0xEA910. Its 0x60 odd bytes get one
     * 64-byte transfer, so words 0xEA930-0xEA93F stay as they were. */
    CHECK_EQ(spu->ram[0xEA90F], 0xFFFF);
    CHECK_EQ(spu->ram[0xEA910], 0);
    CHECK_EQ(spu->ram[0xEA92F], 0);
    CHECK_EQ(spu->ram[0xEA930], 0xFFFF);
    CHECK_EQ(spu->ram[0xEA940], 0);
    CHECK_EQ(spu->ram[0xEFFFF], 0);
    CHECK_EQ(spu->core[0].attr & 0x80, 0);
}

static int handler_calls;
static uint32_t handler_status[8];

static int record_handler(int channel, void *arg)
{
    (void)arg;
    if (handler_calls < 8)
        handler_status[handler_calls] = ops->block_trans_status(&sd, (int16_t)channel, 0);
    handler_calls++;
    return 1;
}

static void put16(uint8_t *p, int16_t x)
{
    p[0] = (uint8_t)x;
    p[1] = (uint8_t)((uint16_t)x >> 8);
}

static void test_transfers(void)
{
    reset();
    /* Voice transfers move whole 64-byte blocks. */
    for (int i = 0; i < 0x40; i++)
        iop[0x1000 + i] = (uint8_t)(i + 1);
    CHECK_EQ(ops->voice_trans(&sd, 1, SD_TRANS_WRITE, iop + 0x1000, 0x8000, 0x30), 0x30);
    CHECK_EQ(spu->ram[0x4000], 0x0201);
    CHECK_EQ(spu->ram[0x401F], 0x403F);
    CHECK_EQ(spu->ram[0x4020], 0);
    CHECK_EQ(ops->voice_trans_status(&sd, 1, 1), 1u);
    memset(iop + 0x2000, 0, 0x40);
    ops->voice_trans(&sd, 1, SD_TRANS_READ, iop + 0x2000, 0x8000, 4);
    CHECK(memcmp(iop + 0x2000, iop + 0x1000, 0x40) == 0);

    /* A looping block transfer of two 0x400-byte halves into core 0. */
    uint8_t *ring = iop + 0x10000;
    for (int i = 0; i < 256; i++) {
        put16(ring + i * 2, (int16_t)(i + 1));
        put16(ring + 0x200 + i * 2, (int16_t)-(i + 1));
        put16(ring + 0x400 + i * 2, (int16_t)(1000 + i));
        put16(ring + 0x600 + i * 2, (int16_t)(-1000 - i));
    }
    ops->set_trans_intr_handler(&sd, 0, record_handler, 0);
    handler_calls = 0;
    CHECK_EQ(ops->block_trans(&sd, 0, SD_TRANS_WRITE | SD_TRANS_LOOP, ring, 0x800), 0);
    /* Both halves fit in the empty input buffer: two interrupts, each after
     * the halves switch. */
    CHECK_EQ(handler_calls, 2);
    CHECK_EQ(handler_status[0], 0x01010400u); /* half 1, at its IOP address */
    CHECK_EQ(handler_status[1], 0x00010000u);
    CHECK_EQ(ops->block_trans(&sd, 0, SD_TRANS_WRITE, ring, 0x800), SD_SPU2_BUSY);

    int16_t l, r;
    for (int i = 0; i < 256; i++) {
        spu->input(spu->input_user, 0, &l, &r);
        CHECK(l == i + 1 && r == -(i + 1));
    }
    CHECK_EQ(handler_calls, 3); /* the first chunk played: half 0 moves in again */
    CHECK_EQ(handler_status[2], 0x01010400u);
    spu->input(spu->input_user, 0, &l, &r);
    CHECK(l == 1000 && r == -1000);
    spu->input(spu->input_user, 1, &l, &r);
    CHECK(l == 0 && r == 0); /* core 1 has no input */

    /* Stop returns the status and drops the queued input. */
    CHECK_EQ((uint32_t)ops->block_trans(&sd, 0, SD_TRANS_STOP, 0, 0), 0x01010400u);
    CHECK_EQ(ops->block_trans_status(&sd, 0, 0), 0x01000000u);
    spu->input(spu->input_user, 0, &l, &r);
    CHECK(l == 0 && r == 0);

    /* A one-shot transfer interrupts once, when its last chunk is in, and
     * closes the input's dry gates. */
    handler_calls = 0;
    spu->core[0].mmix = 0xFFF;
    CHECK_EQ(ops->block_trans(&sd, 0, SD_TRANS_WRITE, ring, 0x800), 0);
    CHECK_EQ(handler_calls, 1);
    CHECK_EQ(handler_status[0], 0u);
    CHECK_EQ(spu->core[0].mmix, 0xF3F);
}

static void rpc(struct sg2drv *drv, uint32_t cmd, uint32_t a1, uint32_t a2, uint32_t a3)
{
    struct sg2_cmd c = { cmd, a1, a2, a3 };
    uint8_t reply[SG2_REPLY_SIZE];
    sg2drv_rpc(drv, &c, 1, reply);
}

static void test_driver(void)
{
    struct sg2drv *drv = calloc(1, sizeof *drv);
    int16_t out[2 * 512];
    if (!drv)
        exit(1);
    reset();
    sg2drv_init(drv, iop, &sd_spu2_ops, &sd);
    rpc(drv, SG2_CHIP_INIT, 0, 0, 0);
    rpc(drv, SG2_MASTER_VOLUME, 0, 0x3FFF, 0x3FFF);
    rpc(drv, SG2_MASTER_VOLUME, 1, 0x3FFF, 0x3FFF);

    /* An ADPCM voice: a looping block of constant 0x1000 at SPU2 0x20000,
     * uploaded through a driver voice transfer. */
    uint8_t *bank = iop + 0x30000;
    bank[0] = 0x00;
    bank[1] = 0x07;
    memset(bank + 2, 0x11, 14);
    rpc(drv, SG2_VOICE_TRANS_WRITE, 0x30000, 0x20000, 16);
    CHECK_EQ(spu->ram[0x10000], 0x0700);
    rpc(drv, SG2_VOICE_SSA, 30, 0x20000, 0);
    /* Attack +0x3800 a sample to 0x7FFF; decay (shift 7) steps once,
     * -0x80 * 0x7FFF >> 15, to reach sustain level 0xF; sustain never steps. */
    rpc(drv, SG2_VOICE_ADSR, 30, 0x007F, 0x1FC0);
    rpc(drv, SG2_VOICE_VOLUME, 30, 0x3FFF, 0x2000);
    rpc(drv, SG2_VOICE_NOTE_PITCH, 30, 0x3C3C0040, 0x1000);
    CHECK_EQ(spu->core[1].voice[6].pitch, 0x1000 * 441 / 480);
    rpc(drv, SG2_KEY_ON, 0, 0, 1u << 6);
    spu2_render(spu, out, 64);
    /* Past the attack and the first samples, voice 6 of core 1 plays 0x1000
     * (the interpolation weights sum to 0x7F7F..0x7F81 of 0x8000, each term
     * rounded down) at envelope 0x7F7F. */
    CHECK_EQ(spu->core[1].voice[6].envx, 0x7F7F);
    int16_t s = spu->core[1].voice[6].out;
    CHECK(s >= 0xFEC * 0x7F7F >> 15 && s <= 0xFF0 * 0x7F7F >> 15);
    int32_t l = (int32_t)s * 0x7FFE >> 15, r = (int32_t)s * 0x4000 >> 15;
    CHECK_EQ(out[2 * 63], l * 0x7FFE >> 15);
    CHECK_EQ(out[2 * 63 + 1], r * 0x7FFE >> 15);
    uint8_t reply[SG2_REPLY_SIZE];
    sg2drv_rpc(drv, 0, 0, reply);
    CHECK_EQ(reply[(24 + 6) * 4] | reply[(24 + 6) * 4 + 1] << 8, 0x7F7F); /* ENVX in the status block */
    rpc(drv, SG2_KEY_OFF, 0, 0, 1u << 6);
    CHECK_EQ(spu->core[1].voice[6].phase, SPU2_RELEASE);
    spu2_render(spu, out, 64);
    CHECK_EQ(spu->core[1].voice[6].phase, SPU2_OFF);

    /* The PCM stream: init (a silent one-shot transfer), routing, volume,
     * start on an IOP ring of 0x1000 bytes. */
    uint8_t *ring = iop + 0x40000;
    for (int c = 0; c < 4; c++)
        for (int i = 0; i < 256; i++) {
            put16(ring + c * 0x400 + i * 2, (int16_t)(c * 0x1000 + i * 4));
            put16(ring + c * 0x400 + 0x200 + i * 2, (int16_t)-(c * 0x1000 + i * 4));
        }
    rpc(drv, SG2_PCM_STREAM_INIT, 0, 0, 0);
    rpc(drv, SG2_PCM_STREAM_EFFECT, 0, 0, 0);
    CHECK_EQ(spu->core[0].mmix, 0xFFC0);
    rpc(drv, SG2_PCM_STREAM_VOLUME, 0x7FFF, 0x4000, 0);
    rpc(drv, SG2_PCM_STREAM_START, 0x40000, 0x1000, 0);
    /* The init transfer's two silent chunks play first. */
    spu2_render(spu, out, 512);
    CHECK_EQ(out[0], 0);
    CHECK_EQ(out[2 * 511], 0);
    for (int c = 0; c < 6; c++) {
        spu2_render(spu, out, 256);
        int ring_chunk = c % 4;
        for (int i = 0; i < 256; i += 51) {
            int32_t x = ring_chunk * 0x1000 + i * 4;
            int32_t el = x * 0x7FFF >> 15, er = -x * 0x4000 >> 15; /* BVOL */
            el = (el * 0x7FFE >> 15) * 0x7FFF >> 15;               /* core 0 master, core 1 AVOL */
            er = (er * 0x7FFE >> 15) * 0x7FFF >> 15;
            CHECK_EQ(out[2 * i], el * 0x7FFE >> 15);
            CHECK_EQ(out[2 * i + 1], er * 0x7FFE >> 15);
        }
    }
    sg2drv_rpc(drv, 0, 0, reply);
    /* Eight interrupts so far: 0x800, then 0x400 each, wrapping at 0x1000. */
    CHECK_EQ(reply[SG2_REPLY_PCM_OFFSET] | reply[SG2_REPLY_PCM_OFFSET + 1] << 8, 0x400);
    rpc(drv, SG2_PCM_STREAM_STOP, 0, 0, 0);
    spu2_render(spu, out, 1);
    CHECK_EQ(out[0], 0);

    /* Reverb through the driver: depth, then hall with a work-area clear
     * (command 0x0D runs on the transfer thread): master volume muted
     * around it and restored, EVOL from the depth. */
    rpc(drv, SG2_EFFECT_DEPTH, 1, 0x3000, 0x3000);
    rpc(drv, SG2_EFFECT_MODE_CLEAR, 1, 5, 0);
    CHECK_EQ(ops->get_addr(&sd, SD_A_ESA | 1), 0x1FFFFFu - (0xADE0 - 2) - 1);
    CHECK_EQ(spu->core[1].evol_l, 0x3000);
    CHECK_EQ(spu->core[1].mvol_l, 0x3FFF);
    CHECK_EQ(sd.effect[1].mode, 0x305);
    /* A voice with only its effect send on: silent while it plays dry,
     * then the hall's tail after it stops. */
    rpc(drv, SG2_EFFECT_SEND, 0, 0, 1u << 6);
    spu->core[1].vmixl = spu->core[1].vmixr = 0;
    rpc(drv, SG2_KEY_ON, 0, 0, 1u << 6);
    spu2_render(spu, out, 256);
    rpc(drv, SG2_KEY_OFF, 0, 0, 1u << 6);
    spu2_render(spu, out, 64);
    CHECK_EQ(spu->core[1].voice[6].phase, SPU2_OFF);
    int tail = 0;
    for (int f = 0; f < 4; f++) {
        spu2_render(spu, out, 512);
        for (int i = 0; i < 2 * 512; i++)
            tail |= out[i] != 0;
    }
    CHECK(tail);
    free(drv);
}

int main(void)
{
    spu = malloc(sizeof *spu);
    iop = malloc(SG2_IOP_RAM_SIZE);
    if (!spu || !iop)
        return 1;
    test_init();
    test_registers();
    test_transfers();
    test_effects();
    test_driver();
    free(iop);
    free(spu);
    return check_finish("test_sd_spu2");
}
