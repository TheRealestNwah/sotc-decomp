/*
 * The Sound driver's command interface (docs/sound-driver.md): what the
 * EE's Sg2RemoteTickProc sends to SG2IOPM1.IRX each tick, and the status
 * block it gets back.
 */
#ifndef SOTC_PORT_SOUND_SG2_H
#define SOTC_PORT_SOUND_SG2_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SG2_RPC_SERVER 0x11223344u
#define SG2_IOP_RAM_SIZE 0x200000u /* IOP memory, which command addresses point into */
#define SG2_MAX_COMMANDS 512   /* commands per call (the driver's ring) */
#define SG2_REPLY_SIZE 0x190u  /* status block */

/* Status block offsets. */
#define SG2_REPLY_ENVX 0x000u       /* 48 words */
#define SG2_REPLY_STREAM_POS 0x0C0u /* 48 words */
#define SG2_REPLY_PCM_OFFSET 0x180u
#define SG2_REPLY_TRANS_BUSY 0x184u
#define SG2_REPLY_DSP_STATUS 0x188u /* 2 words, never written */

struct sg2_cmd {
    uint32_t command, arg1, arg2, arg3;
};

enum sg2_command {
    SG2_NOP = 0x00,
    SG2_VOICE_VOLUME = 0x01,
    SG2_VOICE_ADSR = 0x02,
    SG2_VOICE_SSA = 0x03,
    SG2_VOICE_NOTE_PITCH = 0x04,
    SG2_CORE_ATTR = 0x05,
    SG2_MASTER_VOLUME = 0x06,
    SG2_KEY_ON = 0x07,
    SG2_KEY_OFF = 0x08,
    SG2_EFFECT_SEND = 0x09,
    SG2_NOISE_ON = 0x0A,
    SG2_EFFECT_END_ADDR = 0x0B,
    SG2_EFFECT_MODE = 0x0C,
    SG2_EFFECT_MODE_CLEAR = 0x0D,
    SG2_EFFECT_DEPTH = 0x0E,
    SG2_EFFECT_DELAY = 0x0F,
    SG2_EFFECT_FEEDBACK = 0x10,
    SG2_CHIP_INIT = 0x11,
    SG2_TRANS_HANDLER_CLEAR = 0x12,
    SG2_VOICE_TRANS_WRITE = 0x13,
    SG2_VOICE_TRANS_READ = 0x14,
    SG2_EFFECT_RETURN_VOLUME = 0x15,
    SG2_ADPCM_STREAM_INIT = 0x16,
    SG2_ADPCM_STREAM_QUIT = 0x17,
    SG2_ADPCM_STREAM_OPEN = 0x18,
    SG2_ADPCM_STREAM_CLOSE = 0x19,
    SG2_ADPCM_STREAM_VOLUME = 0x1A,
    SG2_ADPCM_STREAM_PITCH = 0x1B,
    SG2_ADPCM_STREAM_PLAY = 0x1C,
    SG2_ADPCM_STREAM_STOP = 0x1D,
    SG2_PCM_STREAM_INIT = 0x1E,
    SG2_PCM_STREAM_QUIT = 0x1F,
    SG2_PCM_STREAM_START = 0x20,
    SG2_PCM_STREAM_STOP = 0x21,
    SG2_PCM_STREAM_VOLUME = 0x22,
    SG2_PCM_STREAM_EFFECT = 0x23,
    SG2_COMMAND_COUNT = 0x24
};

#ifdef __cplusplus
}
#endif

#endif
