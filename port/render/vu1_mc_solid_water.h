/*
 * MC_SOLID_WATER and MC_SOLID_WATER_REFRACT (MicroCode[1] and [2]) as C:
 * the VU1 microprogram sets that draw water surfaces. See
 * vu1_mc_solid_water.c and docs/vu1-microprograms.md.
 */
#ifndef SOTC_PORT_RENDER_VU1_MC_SOLID_WATER_H
#define SOTC_PORT_RENDER_VU1_MC_SOLID_WATER_H

#include "vu1.h"

/* VIF MSCAL/MSCALF: starts the program at entry `addr` (in 8-byte units). */
void vu1_mc_solid_water_call(struct vu1 *vu, uint32_t addr);
void vu1_mc_solid_water_refract_call(struct vu1 *vu, uint32_t addr);

/* VIF MSCNT: resumes where the last call ended (vu->tpc). */
void vu1_mc_solid_water_continue(struct vu1 *vu);
void vu1_mc_solid_water_refract_continue(struct vu1 *vu);

#endif
