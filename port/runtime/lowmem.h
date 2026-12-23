/*
 * The low address space of ADR 0020: a program linked below 2 GB, so game
 * code's 4-byte pointers hold any of its addresses, with game RAM and the
 * scratchpad at their PS2 addresses.
 *
 * RAM is a static array inside the image (mapped before the OS places
 * stacks and heaps), so it starts after the program's own code and data and
 * ends at the PS2's 32 MB. Lower PS2 addresses are not available.
 *
 * Only targets linked with sotc_low_memory() (port/CMakeLists.txt) have it.
 */
#ifndef SOTC_PORT_LOWMEM_H
#define SOTC_PORT_LOWMEM_H

#include <stdint.h>

/* Twice the console's 32 MB (ADR 0020): the port's own code and data take more
 * of the space below the game's heap than the Original's modules did. */
#define LOWMEM_EE_RAM_END 0x04000000u
#define LOWMEM_SCRATCHPAD_BASE 0x70000000u
#define LOWMEM_SCRATCHPAD_SIZE 0x00004000u

/* Maps the scratchpad. Returns the first usable PS2 RAM address (64 KB
 * aligned; RAM runs from there to LOWMEM_EE_RAM_END, zero-filled), or 0 if
 * the program was not linked low or the scratchpad's address is taken.
 * Calling it again returns the same address. */
uint32_t lowmem_init(void);

#endif
