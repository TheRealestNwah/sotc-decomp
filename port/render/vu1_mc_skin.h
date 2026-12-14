/*
 * MC_SKIN and MC_SKIN_DISSOLVE (MicroCode[5] and [6]) as C: the VU1
 * microprogram sets that draw skinned models, the second one fading them.
 * See vu1_mc_skin.c and docs/vu1-microprograms.md.
 */
#ifndef SOTC_PORT_RENDER_VU1_MC_SKIN_H
#define SOTC_PORT_RENDER_VU1_MC_SKIN_H

#include "vu1.h"

/* VIF MSCAL/MSCALF: starts the program at entry `addr` (in 8-byte units). */
void vu1_mc_skin_call(struct vu1 *vu, uint32_t addr);

/* VIF MSCNT: resumes where the last call ended (vu->tpc). */
void vu1_mc_skin_continue(struct vu1 *vu);

/* The same for MC_SKIN_DISSOLVE. */
void vu1_mc_skin_dissolve_call(struct vu1 *vu, uint32_t addr);
void vu1_mc_skin_dissolve_continue(struct vu1 *vu);

#endif
