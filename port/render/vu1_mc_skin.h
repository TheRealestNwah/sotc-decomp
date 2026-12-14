/*
 * MC_SKIN (MicroCode[5]) as C: the VU1 microprogram set that draws skinned
 * models. See vu1_mc_skin.c and docs/vu1-microprograms.md.
 */
#ifndef SOTC_PORT_RENDER_VU1_MC_SKIN_H
#define SOTC_PORT_RENDER_VU1_MC_SKIN_H

#include "vu1.h"

/* VIF MSCAL/MSCALF: starts the program at entry `addr` (in 8-byte units). */
void vu1_mc_skin_call(struct vu1 *vu, uint32_t addr);

/* VIF MSCNT: resumes where the last call ended (vu->tpc). */
void vu1_mc_skin_continue(struct vu1 *vu);

#endif
