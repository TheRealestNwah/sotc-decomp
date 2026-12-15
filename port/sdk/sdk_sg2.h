/*
 * The Sound driver as the SIF RPC server Game code binds to
 * (docs/sound-driver.md step 6, docs/sdk-adapters.md).
 *
 * Registers server 0x11223344 with the driver's 0x2000-byte receive buffer.
 * Each call hands the commands to sg2drv_rpc, which runs them and the
 * transfer queue, and replies with the 0x190-byte status block. The driver's
 * IOP addresses point into sdk_iop.h's IOP memory, so the sd_ops it is given
 * should read transfers from sdk_iop_ram() too.
 *
 * In the SDL build the audio thread renders the SPU2 model while Game code
 * makes calls; pass sound_out_lock/sound_out_unlock as lock and unlock so
 * each call runs with the audio thread held off.
 */
#ifndef SOTC_PORT_SDK_SG2_H
#define SOTC_PORT_SDK_SG2_H

#include "sg2drv.h"

#ifdef __cplusplus
extern "C" {
#endif

struct sdk_sg2 {
    struct sg2drv drv;
    const struct sd_ops *sd;
    void *sd_user;
    void (*lock)(void *user);
    void (*unlock)(void *user);
    void *lock_user;
    struct sg2_cmd cmds[SG2_MAX_COMMANDS];
    uint8_t reply[SG2_REPLY_SIZE];
};

/* Starts the driver on the port's IOP memory and registers its server.
 * lock and unlock may be NULL. `server` must stay alive while registered.
 * Returns 0, or -1 if the server can't be registered. */
int sdk_sg2_start(struct sdk_sg2 *server, const struct sd_ops *sd, void *sd_user, void (*lock)(void *user),
                  void (*unlock)(void *user), void *lock_user);

#ifdef __cplusplus
}
#endif

#endif
