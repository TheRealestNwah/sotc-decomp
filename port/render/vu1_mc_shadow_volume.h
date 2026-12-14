/*
 * MC_SOLID_SHADOW_VOLUME and MC_SKIN_SHADOW_VOLUME (MicroCode[8] and [9]) as
 * C: the VU1 microprogram sets that draw the shadow volumes of rigid and
 * skinned models. See vu1_mc_shadow_volume.c and docs/vu1-microprograms.md.
 */
#ifndef SOTC_PORT_RENDER_VU1_MC_SHADOW_VOLUME_H
#define SOTC_PORT_RENDER_VU1_MC_SHADOW_VOLUME_H

#include "vu1.h"

/* VIF MSCAL/MSCALF: starts the program at entry `addr` (in 8-byte units). */
void vu1_mc_solid_shadow_volume_call(struct vu1 *vu, uint32_t addr);

/* VIF MSCNT: resumes where the last call ended (vu->tpc). */
void vu1_mc_solid_shadow_volume_continue(struct vu1 *vu);

void vu1_mc_skin_shadow_volume_call(struct vu1 *vu, uint32_t addr);
void vu1_mc_skin_shadow_volume_continue(struct vu1 *vu);

#endif
