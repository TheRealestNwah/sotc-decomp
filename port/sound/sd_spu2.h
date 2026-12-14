/*
 * libsd over the SPU2 model (docs/sound-driver.md, ADR 0011): the 13
 * routines the Sound driver imports, as an sd_ops table that drives
 * struct spu2 instead of hardware registers.
 *
 * Register defaults, address encodings and transfer bookkeeping follow
 * ps2sdk's open-source libsd (iop/sound/libsd), which reimplements Sony's.
 *
 * Transfers:
 * - voice transfers (sceSdVoiceTrans) copy at once, in whole 64-byte DMA
 *   blocks, and are complete when the call returns;
 * - block transfers (sceSdBlockTrans) feed a core's sound data input in
 *   0x400-byte chunks (256 left samples, then 256 right), through the
 *   SPU2's two-chunk input buffer: a chunk moves in when the buffer has
 *   room, and plays over 256 output samples. A looping transfer toggles
 *   between its two halves; each finished half raises the transfer
 *   interrupt, which calls the registered handler from inside
 *   spu2_render.
 */
#ifndef SOTC_PORT_SOUND_SD_SPU2_H
#define SOTC_PORT_SOUND_SD_SPU2_H

#include "sd.h"
#include "spu2.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SD_SPU2_CHUNK 0x400 /* bytes of one sound data input chunk */
#define SD_SPU2_BUSY (-0xD2) /* sceSdBlockTrans: the channel is busy */

struct sd_spu2_block {
    int active, loop;
    uint8_t *data;    /* the whole buffer (both halves when looping) */
    uint32_t size;    /* bytes per half (all of it when not looping) */
    uint32_t half;    /* the half being transferred: BlockTransBuff */
    uint32_t sent;    /* bytes of the current half already moved in */
};

struct sd_spu2_input {
    int16_t chunk[2][2][256]; /* [slot][left, right][sample] */
    int count, first;         /* filled slots, the one playing */
    int pos;                  /* sample within the playing slot */
};

struct sd_spu2 {
    struct spu2 *spu;
    const uint8_t *iop_ram; /* for IOP addresses in the block status; may be null */
    uint32_t iop_size;
    sd_trans_handler handler[2];
    void *handler_arg[2];
    struct sd_spu2_block block[2];
    struct sd_spu2_input input[2];
    struct sd_effect_attr effect[2]; /* the last attributes set, flags included */
};

extern const struct sd_ops sd_spu2_ops;

/* Connects the layer to an SPU2 model (and takes over its input hook). */
void sd_spu2_init(struct sd_spu2 *sd, struct spu2 *spu, const uint8_t *iop_ram, uint32_t iop_size);

#ifdef __cplusplus
}
#endif

#endif
