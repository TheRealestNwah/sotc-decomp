/*
 * libpad2, libvib and libdbc for the Native port, over the pad mapping in
 * port/platform/pad.h (ADR 0009, ADR 0011; contracts in
 * docs/sdk-adapters.md).
 *
 * The host loop hands in each port's pad state once per frame with
 * sdk_pad_set; Game code reads it through sockets as it would through
 * libpad2. Port 0 is the host's input; a port with no state set has no pad.
 * Motor levels the game sets through libvib are kept for the host's rumble.
 */
#ifndef SOTC_PORT_SDK_PAD_H
#define SOTC_PORT_SDK_PAD_H

#include <stdint.h>

#include "pad.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SDK_PAD_PORTS 2
#define SDK_PAD_MAX_SOCKETS 8

/* scePad2GetState */
#define scePad2StateNoLink 0
#define scePad2StateStable 1

/* What scePad2Read gives: the DualShock 2 report without its two header
 * bytes. */
#define SDK_PAD_READ_SIZE (PAD_REPORT_SIZE - 2)
#define SDK_PAD_PROFILE_SIZE 4

/* The socket parameters, as the game fills them: words, not bytes. */
typedef struct scePad2SocketParam {
    int ftype; /* 2 in the game */
    int port;
    int slot;
    int reserve[5];
} scePad2SocketParam;

/* Host side. */

/* Sets a port's pad (NULL: no pad). */
void sdk_pad_set(int port, const Ps2PadState *state);
/* The motor levels the game last set on a port: small motor 0 or 1, big
 * motor 0..255. Returns 0, or -1 for a bad port. */
int sdk_pad_motors(int port, uint8_t *small, uint8_t *big);
/* Disconnects every pad, stops the motors and closes every socket. */
void sdk_pad_reset(void);

/* libpad2 */

int scePad2Init(int mode);
int scePad2End(void);
/* Returns a socket number (0 or more), or -1. `buffer` is the game's
 * receive area, which the port does not need. */
int scePad2CreateSocket(const scePad2SocketParam *param, void *buffer);
int scePad2DeleteSocket(int socket);
int scePad2GetState(int socket);
/* Fills SDK_PAD_PROFILE_SIZE bytes and returns that many, or returns 0
 * when there is no pad. */
int scePad2GetButtonProfile(int socket, uint8_t *profile);
/* Fills SDK_PAD_READ_SIZE bytes and returns that many, or -1 when there is
 * no pad. */
int scePad2Read(int socket, uint8_t *data);

/* libvib: sets the motors in `profile` (bit 0 small, bit 1 big) from `data`,
 * read as a bit stream in profile order (1 bit small, 8 bits big). Returns
 * 1, or -1 for a bad socket, no pad, or too little data. */
int sceVibSetActParam(int socket, int profile_size, const uint8_t *profile, int data_size, const uint8_t *data);

/* libdbc: the IOP side of libpad2, nothing to start. */
int sceDbcInit(void);

#ifdef __cplusplus
}
#endif

#endif
