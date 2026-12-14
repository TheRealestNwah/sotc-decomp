/*
 * MC_MESH (MicroCode[10]) as C: the VU1 microprogram set that draws meshes
 * whose every other vertex stays in data memory between batches. See
 * vu1_mc_mesh.c and docs/vu1-microprograms.md.
 */
#ifndef SOTC_PORT_RENDER_VU1_MC_MESH_H
#define SOTC_PORT_RENDER_VU1_MC_MESH_H

#include "vu1.h"

/* VIF MSCAL/MSCALF: starts the program at entry `addr` (in 8-byte units). */
void vu1_mc_mesh_call(struct vu1 *vu, uint32_t addr);

/* VIF MSCNT: resumes where the last call ended (vu->tpc). */
void vu1_mc_mesh_continue(struct vu1 *vu);

#endif
