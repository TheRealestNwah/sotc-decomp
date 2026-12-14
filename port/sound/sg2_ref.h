/*
 * The Sound driver's test oracle: the owner's SG2IOPM1.IRX running on the
 * R3000 interpreter (iop_cpu.h), with its imports answered by the host
 * (docs/sound-driver.md).
 *
 * libsd calls go to an sd_ops table, as the C driver's do, so the two can be
 * compared call for call. Threads are modelled cooperatively, in the order
 * the IOP's priorities give: an RPC call runs the driver's request handler
 * to completion, then the transfer thread runs until it sleeps again.
 * Blocking libsd calls return at once (the sd_ops implementation decides
 * the results); DelayThread doesn't wait.
 *
 * The module is loaded at SG2_REF_BASE, with its thread stacks above it, so
 * IOP memory below that address is free for the test's data.
 */
#ifndef SOTC_PORT_SOUND_SG2_REF_H
#define SOTC_PORT_SOUND_SG2_REF_H

#include "irx.h"
#include "sd.h"
#include "sg2.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SG2_REF_BASE 0x1C0000u

struct sg2_ref;

/* Loads the driver into `iop_ram` (IOP_RAM_SIZE bytes, kept by the caller),
 * runs its start routine and threads until they wait, and returns the
 * oracle in *out. Returns 0 on success; on failure *out is still set (if
 * allocation worked) so sg2_ref_error can say why. */
int sg2_ref_open(struct sg2_ref **out, const uint8_t *irx, size_t size, uint8_t *iop_ram, const struct sd_ops *sd,
                 void *sd_user);

void sg2_ref_close(struct sg2_ref *ref);

/* One RPC call with `count` commands (at most SG2_MAX_COMMANDS); fills
 * `reply` with the status block. Returns 0, or -1 if the driver faulted. */
int sg2_ref_rpc(struct sg2_ref *ref, const struct sg2_cmd *cmds, int count, uint8_t reply[SG2_REPLY_SIZE]);

const char *sg2_ref_error(const struct sg2_ref *ref);
const struct irx_module *sg2_ref_module(const struct sg2_ref *ref);

#ifdef __cplusplus
}
#endif

#endif
