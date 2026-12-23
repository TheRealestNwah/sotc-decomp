/*
 * The port's IOP memory (docs/sdk-adapters.md).
 *
 * The Native port has no IOP, but Game code still hands out IOP addresses:
 * it reads disc sectors into IOP memory (sceCdReadIOPm), copies sound banks
 * there over SIF DMA, and passes those addresses to the Sound driver in its
 * commands. This is that memory: 2 MB, addressed like the IOP's RAM, with
 * the kseg mirrors folded (an address is masked to its low 29 bits).
 *
 * There is one IOP memory per process, as there is one game memory.
 */
#ifndef SOTC_PORT_SDK_IOP_H
#define SOTC_PORT_SDK_IOP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SDK_IOP_RAM_SIZE 0x200000u

/* The whole IOP memory, SDK_IOP_RAM_SIZE bytes. */
uint8_t *sdk_iop_ram(void);

/* A host pointer to `size` bytes at IOP address `addr`, or NULL if they are
 * not all inside IOP memory. */
uint8_t *sdk_iop_ptr(uint32_t addr, uint32_t size);

/* Zero-fills IOP memory, as an IOP reboot leaves it. */
void sdk_iop_clear(void);

#ifdef __cplusplus
}
#endif

#endif
