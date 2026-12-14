/*
 * The Sound driver (SG2IOPM1.IRX) in C, for the Native port
 * (docs/sound-driver.md, ADR 0012). Not a matching translation: the same
 * queues, state and order of libsd calls, so it can be checked call for
 * call against the original on the test oracle (sg2_ref.h).
 *
 * The IOP threads become calls: sg2drv_rpc runs the RPC request handler,
 * then the transfer thread's queue, as the IOP's priorities order them.
 * The PCM stream's transfer interrupt is a callback registered through
 * sd_ops->set_trans_intr_handler.
 */
#ifndef SOTC_PORT_SOUND_SG2DRV_H
#define SOTC_PORT_SOUND_SG2DRV_H

#include "sd.h"
#include "sg2.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SG2DRV_STAGING_SIZE 0x4000u /* ADPCM stream staging buffer, as in the original */

/* One ADPCM stream voice (0x24 bytes in the original). */
struct sg2drv_stream {
    int32_t state;   /* 2 while keyed on */
    int32_t unit;    /* voices interleaved per 2048-byte sector */
    int32_t base;    /* SPU2 buffer address */
    int32_t size;    /* SPU2 buffer size (two halves) */
    int32_t iop;     /* IOP ring address */
    int32_t loop;    /* IOP ring length */
    int32_t pos;     /* position in the ring, reported in the status block */
    int32_t half;    /* the half NAX was last seen in (1 first, 2 second) */
    int32_t last;    /* the half last requested */
};

/* An ADPCM stream request (32 bytes in the original). */
struct sg2drv_request {
    int32_t type; /* 1 upload, 2 key on, 3 key off */
    int32_t voice, half, unit, src, dst, size;
};

struct sg2drv_trans {
    uint32_t type, a, b, c; /* 1 voice write, 2 voice read, 4 effect change, 8 stream upload */
};

struct sg2drv {
    uint8_t *iop_ram; /* SG2_IOP_RAM_SIZE bytes: where command addresses point */
    const struct sd_ops *sd;
    void *sd_user;

    struct sd_effect_attr effect[2];
    struct sg2_cmd ring[SG2_MAX_COMMANDS];
    int ring_read, ring_write;

    struct sg2drv_trans trans[64];
    int trans_read, trans_write, trans_wakeups;
    int trans_state;  /* voice transfer: 0 idle, 1 queued, 2 done (reported once) */
    int upload_state; /* stream upload: 0 idle, 1 queued, 2 done */

    struct sg2drv_stream stream[2][24];
    struct sg2drv_request request[128];
    int request_write, request_read;
    int32_t pending; /* voice | 0x10000 of the upload in flight */
    uint8_t staging[SG2DRV_STAGING_SIZE];

    /* PCM stream */
    uint32_t pcm_flags, pcm_ring, pcm_length;
    int32_t pcm_pos;
    uint16_t pcm_vol_l, pcm_vol_r;
    uint8_t pcm_buffer[0x800];

    uint32_t reply[SG2_REPLY_SIZE / 4];
};

/* The driver's start: clears its state (as its RPC thread does before
 * serving). Makes no libsd calls. */
void sg2drv_init(struct sg2drv *drv, uint8_t *iop_ram, const struct sd_ops *sd, void *sd_user);

/* One RPC call with `count` commands (at most SG2_MAX_COMMANDS); fills
 * `reply` with the status block. */
void sg2drv_rpc(struct sg2drv *drv, const struct sg2_cmd *cmds, int count, uint8_t reply[SG2_REPLY_SIZE]);

/* The pitch the driver sets for a note command's arguments (command 0x04). */
uint16_t sg2drv_note_pitch(uint32_t arg2, uint32_t arg3);

/* A host pointer to `size` bytes at IOP address `addr` (kseg mirrors
 * folded), or null if they're not all in IOP memory. */
uint8_t *sg2drv_iop_ptr(uint8_t *iop_ram, uint32_t addr, uint32_t size);

#ifdef __cplusplus
}
#endif

#endif
