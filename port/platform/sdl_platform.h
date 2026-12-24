/*
 * The SDL3 window, frame loop and input (ADR 0009).
 *
 * Built only with -DSOTC_PORT_SDL=ON. One window and one pad: the first
 * gamepad connected (the next one takes over if it is removed) combined
 * with the keyboard through pad_map. The caller draws; platform_present puts a
 * CPU frame in the window.
 */
#ifndef SOTC_PORT_SDL_PLATFORM_H
#define SOTC_PORT_SDL_PLATFORM_H

#include "pad.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The NTSC field rate the frame loop paces to: 60000/1001 Hz. */
#define PLATFORM_FRAME_NS (1001000000ull / 60)

typedef struct Platform Platform;
struct SDL_Window;
struct SDL_GPUDevice;
struct SDL_GPUTexture;

/* Opens a resizable window. Returns NULL on failure, with the reason from
 * platform_error. */
Platform *platform_open(const char *title, int width, int height);
void platform_close(Platform *platform);
const char *platform_error(void);

struct SDL_Window *platform_window(Platform *platform);

/* Shows a frame of RGBA8 pixels, stretched to 4:3 and letterboxed. Returns 0,
 * or -1 with the reason from platform_error. */
int platform_present(Platform *platform, const uint8_t *rgba, int width, int height);

/* The same for a GPU texture on `device`, which claims the window; don't mix
 * with platform_present. The device must outlive platform_close. */
int platform_present_texture(Platform *platform, struct SDL_GPUDevice *device, struct SDL_GPUTexture *frame, int width,
                             int height);

/* The mapping input goes through; edit it to rebind. */
PadMapping *platform_pad_mapping(Platform *platform);

/* Handles pending events and reads the pad. Returns 0 once the window has
 * been asked to close. */
int platform_poll(Platform *platform, Ps2PadState *pad);

/* Calls frame once per NTSC field with the pad state until the window
 * closes or frame returns 0. */
void platform_run(Platform *platform, int (*frame)(void *user, const Ps2PadState *pad), void *user);

/* The folder the memory cards live in (ADR 0013): the platform's per-user
 * data folder for the port, such as %APPDATA%\sotc on Windows or
 * ~/.local/share/sotc on Linux, created if missing. Writes it as UTF-8
 * without a trailing separator, for sdk_mc2_set_root. Returns 0, or -1
 * (with the reason from platform_error) when there is none or it doesn't
 * fit in `size` bytes. Needs no window. */
int platform_save_root(char *path, size_t size);

#ifdef __cplusplus
}
#endif

#endif
