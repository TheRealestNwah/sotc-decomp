/*
 * MC_LINE and MC_COLLISION (MicroCode[11] and [12]) as C: the VU1
 * microprogram sets for debug lines and triangles, and for collision
 * triangles. See vu1_mc_line.c and docs/vu1-microprograms.md.
 */
#ifndef SOTC_PORT_RENDER_VU1_MC_LINE_H
#define SOTC_PORT_RENDER_VU1_MC_LINE_H

#include "vu1.h"

/* VIF MSCAL/MSCALF: starts the program at entry `addr` (in 8-byte units). */
void vu1_mc_line_call(struct vu1 *vu, uint32_t addr);

/* VIF MSCNT: resumes where the last call ended (vu->tpc). */
void vu1_mc_line_continue(struct vu1 *vu);

void vu1_mc_collision_call(struct vu1 *vu, uint32_t addr);
void vu1_mc_collision_continue(struct vu1 *vu);

#endif
