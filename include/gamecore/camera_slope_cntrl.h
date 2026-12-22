#ifndef GAMECORE_CAMERA_SLOPE_CNTRL_H
#define GAMECORE_CAMERA_SLOPE_CNTRL_H

#include "common.h"

/* GAMECORE camera slope control (src/xff/GAMECORE/camera_slope_cntrl.c). */

void CAM_doit_slope_cntrl(char *w, char *cam, int mode, float dt);
void CAM_reset_slope_cntrl(char *c);
float CAM_get_interp_slope_pitch_ofst(void *arg0);

#endif /* GAMECORE_CAMERA_SLOPE_CNTRL_H */
