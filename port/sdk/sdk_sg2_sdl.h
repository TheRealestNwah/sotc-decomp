/*
 * The host side of the game's sound: the SPU2 model, libsd over it, the Sound
 * driver's RPC server (sdk_sg2.h) and the SDL3 output (sound/sound_out.h),
 * with each RPC call and IOP reboot locked against the audio thread. Built
 * only with -DSOTC_PORT_SDL=ON.
 *
 * Open it before the Game code runs. Nothing is needed per frame: SDL's audio
 * thread renders, and the driver runs inside the game's RPC calls.
 */
#ifndef SOTC_PORT_SDK_SG2_SDL_H
#define SOTC_PORT_SDK_SG2_SDL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct sdk_sg2_sdl;

/* Returns NULL on failure (sound_out_error says why when it is the audio
 * device), registering nothing. */
struct sdk_sg2_sdl *sdk_sg2_sdl_open(void);

/* Stops the output, then calls sdk_sif_shutdown, which drops the server
 * along with all other SIF state: for the end of the run only. */
void sdk_sg2_sdl_close(struct sdk_sg2_sdl *host);

/* Output samples (stereo frames) rendered so far. */
uint64_t sdk_sg2_sdl_frames(struct sdk_sg2_sdl *host);

#ifdef __cplusplus
}
#endif

#endif
