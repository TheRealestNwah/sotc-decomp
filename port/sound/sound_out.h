/*
 * SDL3 audio output for the SPU2 model (docs/sound-driver.md). Built only
 * with -DSOTC_PORT_SDL=ON.
 *
 * Opens the default playback device as 48 kHz 16-bit stereo, the SPU2's
 * own output format, and renders the model from SDL's audio thread as the
 * device asks for samples. The SPU2's transfer interrupts (the PCM stream
 * handler) therefore run on that thread too: hold sound_out_lock around
 * anything else that touches the model, the libsd layer or the driver,
 * such as an RPC call.
 */
#ifndef SOTC_PORT_SOUND_SOUND_OUT_H
#define SOTC_PORT_SOUND_SOUND_OUT_H

#include "spu2.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SoundOut SoundOut;

/* Starts playing spu's output. Returns NULL on failure, with the reason
 * from sound_out_error. */
SoundOut *sound_out_open(struct spu2 *spu);
void sound_out_close(SoundOut *out);
const char *sound_out_error(void);

/* Keeps the audio thread from rendering between the two calls. */
void sound_out_lock(SoundOut *out);
void sound_out_unlock(SoundOut *out);

/* Output samples (stereo frames) rendered so far. */
uint64_t sound_out_frames(SoundOut *out);

#ifdef __cplusplus
}
#endif

#endif
