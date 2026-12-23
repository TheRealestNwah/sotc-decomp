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
    char x0C0[0x60];
    char pad120[0x20];
    int x140;
    int x144;
    char pad148[0x4];
    int x14C;
    float x150;
    char pad154[0xC];
    CamQuad x160;
    float x170;
    float x174;
    char pad178[0x8];
    CamQuad x180;
    char x190[0x10];
    CamQuad x1A0;
    CamQuad x1B0;
    float x1C0;
    char pad1C4[0xC];
    CamQuad x1D0;
    float x1E0;
    float x1E4;
    float x1E8;
    float x1EC;
    float x1F0;
    float x1F4;
    float x1F8;
    int x1FC;
    CamQuad x200;
    CamQuad x210;
    int x220;
    char pad224[0xC];
    CamQuad x230;
    CamQuad x240;
    CamQuad x250;
    int x260;
    char pad264[0xC];
    CamQuad x270;
    CamQuad x280;
    CamQuad x290;
    int x2A0;
    char pad2A4[0xC];
    CamQuad x2B0;
} SlopeCntrl;

void CAM_doit_slope_cntrl(SlopeCntrl *w, CameraWork *cam, int mode, float dt);
void CAM_reset_slope_cntrl(SlopeCntrl *c);
float CAM_get_interp_slope_pitch_ofst(void *arg0);

#endif /* GAMECORE_CAMERA_SLOPE_CNTRL_H */
