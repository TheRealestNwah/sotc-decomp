/*
 * Shared by the Sound driver tests: reading the driver from the Disc image,
 * expectations on recorded libsd calls, and a scenario of commands whose
 * libsd calls and status blocks are worked out by hand from
 * docs/sound-driver.md. test_sg2_ref runs it on the original driver (the
 * oracle), test_sg2drv on the C driver.
 */
#ifndef SOTC_PORT_TESTS_SG2_SCENARIO_H
#define SOTC_PORT_TESTS_SG2_SCENARIO_H

#include "check.h"
#include "disc_image.h"
#include "sd_record.h"
#include "sg2.h"

#include <stdlib.h>
#include <string.h>

/* Reads SG2IOPM1.IRX from a Disc image; null if there is none. */
static uint8_t *sg2_read_driver(const char *image, size_t *size)
{
    DiscImage *disc = 0;
    DiscFile file;
    if (disc_open(image, &disc) != DISC_OK)
        return 0;
    uint8_t *data = 0;
    if (disc_find_file(disc, "SG2IOPM1.IRX", &file) == DISC_OK && (data = malloc(file.size)) != 0) {
        if (disc_read(disc, (uint64_t)file.lsn * DISC_SECTOR_SIZE, data, file.size) == DISC_OK) {
            *size = file.size;
        } else {
            free(data);
            data = 0;
        }
    }
    disc_close(disc);
    return data;
}

static struct sd_record rec;
static int mark; /* first call of the current step */

static void expect(int op, uint32_t a, uint32_t b)
{
    if (mark >= rec.count) {
        fprintf(stderr, "missing %s(%X, %X)\n", sd_call_name(op), (unsigned)a, (unsigned)b);
        check_failures++;
        return;
    }
    const struct sd_call *c = &rec.calls[mark++];
    if (c->op != op || c->a != a || c->b != b) {
        fprintf(stderr, "expected %s(%X, %X), got ", sd_call_name(op), (unsigned)a, (unsigned)b);
        sd_call_print(stderr, c);
        check_failures++;
    }
}

/* The status block's ENVX reads, which every call ends with. */
static void expect_status_reads(void)
{
    for (uint32_t core = 0; core < 2; core++)
        for (uint32_t v = 0; v < 24; v++)
            expect(SDC_GET_PARAM, SD_VP_ENVX | core | v << 1, 0);
}

static void expect_end(void)
{
    if (mark != rec.count) {
        fprintf(stderr, "%d unexpected call(s), first: ", rec.count - mark);
        sd_call_print(stderr, &rec.calls[mark]);
        check_failures++;
    }
    mark = rec.count;
}

static uint32_t word(const uint8_t *reply, uint32_t off)
{
    return (uint32_t)reply[off] | (uint32_t)reply[off + 1] << 8 | (uint32_t)reply[off + 2] << 16 |
           (uint32_t)reply[off + 3] << 24;
}

/* The driver under test. */
static int (*scenario_rpc)(void *drv, const struct sg2_cmd *cmds, int n, uint8_t *reply);
static void *scenario_drv;

static void rpc(const struct sg2_cmd *cmds, int n, uint8_t *reply)
{
    if (scenario_rpc(scenario_drv, cmds, n, reply) != 0) {
        fprintf(stderr, "rpc failed\n");
        check_failures++;
    }
}

static uint32_t pitch_cmd(int base, int note, int fine, int bend)
{
    return (uint32_t)base << 24 | (uint32_t)note << 16 | (uint32_t)(uint8_t)fine << 8 | (uint32_t)bend;
}

/* Runs the scenario on a freshly started driver whose libsd calls go to
 * `rec` and whose IOP memory is `ram`. */
static void sg2_scenario(uint8_t *ram)
{
    uint8_t reply[SG2_REPLY_SIZE];
    expect_end(); /* starting makes no libsd calls */

    /* Chip init: libsd init, volumes off, effects enabled. */
    struct sg2_cmd init = { SG2_CHIP_INIT, 0, 0, 0 };
    rpc(&init, 1, reply);
    expect(SDC_INIT, 0, 0);
    for (uint32_t core = 0; core < 2; core++) {
        static const uint16_t params[] = { SD_P_MVOLL, SD_P_MVOLR, SD_P_EVOLL, SD_P_EVOLR, SD_P_BVOLL, SD_P_BVOLR };
        for (int i = 0; i < 6; i++)
            expect(SDC_SET_PARAM, params[i] | core, 0);
    }
    expect(SDC_SET_CORE_ATTR, SD_C_EFFECT_ENABLE, 1);
    expect(SDC_SET_CORE_ATTR, SD_C_EFFECT_ENABLE | 1, 1);
    expect_status_reads();
    expect_end();
    CHECK_EQ(word(reply, SG2_REPLY_ENVX + 4 * 25),
             (uint32_t)(uint16_t)(((SD_VP_ENVX | 1 | 1 << 1) * 2654435761u + rec.seed) >> 16));
    CHECK_EQ(word(reply, SG2_REPLY_TRANS_BUSY), 0u);

    /* Voice volume: voice 25 is core 1 voice 1; negative values become 0x7FFF + v. */
    struct sg2_cmd vol[] = {
        { SG2_VOICE_VOLUME, 25, 0x3FFF, (uint32_t)-0x100 },
        { SG2_VOICE_ADSR, 3, 0x80FF, 0x5FC0 },
        { SG2_VOICE_SSA, 47, 0x12340, 0 },
        { SG2_KEY_ON, 0, 1, 2 },
        { SG2_KEY_OFF, 0, 4, 8 },
    };
    rpc(vol, 5, reply);
    expect(SDC_SET_PARAM, SD_VP_VOLL | 1 | 1 << 1, 0x3FFF);
    expect(SDC_SET_PARAM, SD_VP_VOLR | 1 | 1 << 1, 0x7EFF);
    expect(SDC_SET_PARAM, SD_VP_ADSR1 | 3 << 1, 0x80FF);
    expect(SDC_SET_PARAM, SD_VP_ADSR2 | 3 << 1, 0x5FC0);
    expect(SDC_SET_ADDR, SD_VA_SSA | 0x40 | 1 | 23 << 1, 0x12340);
    expect(SDC_SET_SWITCH, SD_S_KON, 1);
    expect(SDC_SET_SWITCH, SD_S_KON | 1, 2);
    expect(SDC_SET_SWITCH, SD_S_KOFF, 4);
    expect(SDC_SET_SWITCH, SD_S_KOFF | 1, 8);
    expect_status_reads();
    expect_end();

    /* Pitch from a note: table entry 208 is 1.0 (0x1000), times 441/480. */
    struct sg2_cmd pitch[] = {
        { SG2_VOICE_NOTE_PITCH, 0, pitch_cmd(60, 60, 0, 0x40), 0x1000 },
        { SG2_VOICE_NOTE_PITCH, 0, pitch_cmd(60, 72, 0, 0x40), 0x1000 }, /* an octave up */
        { SG2_VOICE_NOTE_PITCH, 0, pitch_cmd(60, 48, 0, 0x40), 0x1000 }, /* an octave down */
        { SG2_VOICE_NOTE_PITCH, 0, pitch_cmd(60, 60, 0, 0x40), 0x0800 }, /* scale 0.5 */
    };
    rpc(pitch, 4, reply);
    expect(SDC_SET_PARAM, SD_VP_PITCH, 0x1000 * 441 / 480);
    expect(SDC_SET_PARAM, SD_VP_PITCH, 0x2000 * 441 / 480);
    expect(SDC_SET_PARAM, SD_VP_PITCH, (0x2000 >> 2) * 441 / 480);
    expect(SDC_SET_PARAM, SD_VP_PITCH, (0x1000 * 441 / 480) * 0x800 >> 12);
    expect_status_reads();
    expect_end();

    /* A voice transfer runs on the transfer thread after the reply, which
     * reports busy until the call after it finished. */
    struct sg2_cmd trans = { SG2_VOICE_TRANS_WRITE, 0x1000, 0x5000, 0x800 };
    rpc(&trans, 1, reply);
    expect_status_reads();
    expect(SDC_VOICE_TRANS, 1, SD_TRANS_WRITE);
    CHECK(rec.calls[mark - 1].ptr == 1 && rec.calls[mark - 1].c == 0x1000 && rec.calls[mark - 1].d == 0x5000 &&
          rec.calls[mark - 1].e == 0x800);
    expect(SDC_VOICE_TRANS_STATUS, 1, 1);
    expect_end();
    CHECK_EQ(word(reply, SG2_REPLY_TRANS_BUSY), 1u);
    rpc(0, 0, reply);
    expect_status_reads();
    expect_end();
    CHECK_EQ(word(reply, SG2_REPLY_TRANS_BUSY), 0u);

    /* An effect change with a clear, deferred to the transfer thread. */
    struct sg2_cmd fx[] = {
        { SG2_EFFECT_DEPTH, 0, 0x1000, 0x2000 },
        { SG2_EFFECT_DELAY, 0, 0x30, 0 },
        { SG2_EFFECT_FEEDBACK, 0, 0x40, 0 },
        { SG2_MASTER_VOLUME, 0, 0x3000, 0x3100 },
        { SG2_EFFECT_MODE_CLEAR, 0, 5, 0 },
    };
    rpc(fx, 5, reply);
    expect(SDC_SET_PARAM, SD_P_MVOLL, 0x3000);
    expect(SDC_SET_PARAM, SD_P_MVOLR, 0x3100);
    expect_status_reads();
    expect(SDC_GET_PARAM, SD_P_MVOLL, 0);
    expect(SDC_GET_PARAM, SD_P_MVOLR, 0);
    expect(SDC_SET_PARAM, SD_P_MVOLL, 0);
    expect(SDC_SET_PARAM, SD_P_MVOLR, 0);
    expect(SDC_SET_PARAM, SD_P_EVOLL, 0);
    expect(SDC_SET_PARAM, SD_P_EVOLR, 0);
    expect(SDC_SET_EFFECT_ATTR, 0, 0x305);
    CHECK(rec.calls[mark - 1].d == 0x10002000u && rec.calls[mark - 1].e == 0x30 && rec.calls[mark - 1].f == 0x40);
    expect(SDC_SET_PARAM, SD_P_MVOLL, 0x3000);
    expect(SDC_SET_PARAM, SD_P_MVOLR, 0x3100);
    expect_end();

    /* 0x0C stores the mode as given, dropping the clear flags, and applies it at once. */
    struct sg2_cmd fx2 = { SG2_EFFECT_MODE, 0, 5, 0 };
    rpc(&fx2, 1, reply);
    expect(SDC_SET_EFFECT_ATTR, 0, 5);
    expect_status_reads();
    expect_end();

    /* PCM stream: prime the double buffer from the ring, loop it, and refill
     * a half per transfer interrupt. */
    for (uint32_t i = 0; i < 0x2000; i++)
        ram[0x10000 + i] = (uint8_t)(i * 7 + (i >> 8));
    struct sg2_cmd pcm[] = {
        { SG2_PCM_STREAM_VOLUME, 0x2000, 0x2100, 0 },
        { SG2_PCM_STREAM_START, 0x10000, 0x2000, 0 },
    };
    rpc(pcm, 2, reply);
    expect(SDC_SET_PARAM, SD_P_BVOLL, 0x2000);
    expect(SDC_SET_PARAM, SD_P_BVOLR, 0x2100);
    expect(SDC_SET_PARAM, SD_P_BVOLL, 0x2000);
    expect(SDC_SET_PARAM, SD_P_BVOLR, 0x2100);
    expect(SDC_BLOCK_TRANS_STATUS, 0, 0); /* waits for the channel to be idle */
    expect(SDC_SET_TRANS_INTR_HANDLER, 0, 1);
    expect(SDC_BLOCK_TRANS, 0, SD_TRANS_WRITE | SD_TRANS_LOOP);
    CHECK(rec.calls[mark - 1].ptr == 2 && rec.calls[mark - 1].e == 0x800);
    expect_status_reads();
    expect_end();
    CHECK_EQ(word(reply, SG2_REPLY_PCM_OFFSET), 0u);
    uint8_t *buf = rec.block_buffer[0];
    CHECK(buf && memcmp(buf, ram + 0x10000, 0x800) == 0);

    rec.block_status = 0x01000000; /* the first half is free */
    CHECK_EQ(sd_record_fire(&rec, 0), 1);
    expect(SDC_BLOCK_TRANS_STATUS, 0, 0);
    expect_end();
    CHECK(buf && memcmp(buf, ram + 0x10000 + 0x800, 0x400) == 0);
    rec.block_status = 0;
    CHECK_EQ(sd_record_fire(&rec, 0), 1);
    expect(SDC_BLOCK_TRANS_STATUS, 0, 0);
    expect_end();
    CHECK(buf && memcmp(buf + 0x400, ram + 0x10000 + 0xC00, 0x400) == 0);
    rpc(0, 0, reply);
    expect_status_reads();
    expect_end();
    CHECK_EQ(word(reply, SG2_REPLY_PCM_OFFSET), 0xC00u);
}

#endif
