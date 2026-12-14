/*
 * The game's VU1 microprogram sets, read from the owner's MANAGER.XFF
 * (docs/vu1-microprograms.md). Nothing from the game is built into the port;
 * these helpers exist for local tests and tools that run the original
 * microcode through the reference interpreter (vu1.h).
 *
 * Each set is a DMA "ret" packet in MANAGER's .vutext, exported as MC_<NAME>:
 * a DMA tag whose upper half carries VIF codes, then MPG uploads of up to
 * 256 instruction pairs each, filling VU1 micro memory from address 0.
 * The game calls it with transMicroCode(index), index into MicroCode[].
 */
#ifndef SOTC_PORT_RENDER_VU1_MC_H
#define SOTC_PORT_RENDER_VU1_MC_H

#include <stddef.h>
#include <stdint.h>

/* The sets in MicroCode[] order (the argument to transMicroCode). */
enum vu1_mc_set {
    VU1_MC_SOLID = 0,
    VU1_MC_SOLID_WATER,
    VU1_MC_SOLID_WATER_REFRACT,
    VU1_MC_SOLID_DISSOLVE,
    VU1_MC_SOLID_POINTLIGHT,
    VU1_MC_SKIN,
    VU1_MC_SKIN_DISSOLVE,
    VU1_MC_PARTICLE,
    VU1_MC_SOLID_SHADOW_VOLUME,
    VU1_MC_SKIN_SHADOW_VOLUME,
    VU1_MC_MESH,
    VU1_MC_LINE,
    VU1_MC_COLLISION,
    VU1_MC_COUNT
};

/* "MC_SOLID" and so on, or NULL. */
const char *vu1_mc_symbol(int set);

/*
 * Finds a set's DMA packet in an xff2 module (MANAGER.XFF) held in memory.
 * Returns 0 and the packet's bytes (to the end of .vutext), or -1.
 */
int vu1_mc_find(const uint8_t *xff, size_t xff_size, int set, const uint8_t **packet, size_t *packet_size);

/*
 * Runs a set's DMA "ret" packet through VIF1 as far as the microcode goes:
 * every MPG lands in `micro` (VU1 micro memory, 16 KiB). Returns the number
 * of instruction pairs uploaded, or -1 for anything but NOP and MPG codes.
 */
int vu1_mc_upload(const uint8_t *packet, size_t packet_size, uint8_t *micro);

/* Reads a whole file into a malloc'd buffer. Returns NULL if it can't. */
uint8_t *vu1_mc_read_file(const char *path, size_t *size);

#endif
