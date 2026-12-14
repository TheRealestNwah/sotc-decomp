/*
 * MC_PARTICLE (MicroCode[7]) as C: the VU1 microprogram set that draws
 * particles as camera-facing quads, fans and beams. See vu1_mc_particle.c
 * and docs/vu1-microprograms.md.
 */
#ifndef SOTC_PORT_RENDER_VU1_MC_PARTICLE_H
#define SOTC_PORT_RENDER_VU1_MC_PARTICLE_H

#include "vu1.h"

/*
 * VIF MSCAL/MSCALF: starts the program at `addr` (in 8-byte units). The
 * program has no entry table: 0, which loads the camera, is its only entry.
 */
void vu1_mc_particle_call(struct vu1 *vu, uint32_t addr);

/* VIF MSCNT: resumes where the last call ended (vu->tpc), which draws the packet at TOP. */
void vu1_mc_particle_continue(struct vu1 *vu);

#endif
