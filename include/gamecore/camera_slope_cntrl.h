#ifndef GAMECORE_CAMERA_SLOPE_CNTRL_H
#define GAMECORE_CAMERA_SLOPE_CNTRL_H

#include "common.h"
#include "camera_work.h"

/* GAMECORE camera slope control (src/xff/GAMECORE/camera_slope_cntrl.c). */

/* The slope control's state. xNNN fields are not understood yet. */
typedef struct SlopeCntrl {
    char pad000[0x20];
    float x020;
    int x024;
    float x028;
    int x02C;
    int x030;
    int x034;
    float x038;
    char pad03C[0x4];
    char x040[0x20];
    char x060[0x60];
    char x0C0[0x140];
} SlopeCntrl;

void CAM_doit_slope_cntrl(SlopeCntrl *w, CameraWork *cam, int mode, float dt);
void CAM_reset_slope_cntrl(SlopeCntrl *c);
float CAM_get_interp_slope_pitch_ofst(void *arg0);

#endif /* GAMECORE_CAMERA_SLOPE_CNTRL_H */
