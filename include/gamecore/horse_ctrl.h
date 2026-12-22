#ifndef GAMECORE_HORSE_CTRL_H
#define GAMECORE_HORSE_CTRL_H

#include "common.h"

/* GAMECORE horse control (src/xff/GAMECORE/horse_ctrl.c). */

typedef union {
    struct { float x, y, z, w; } v;
    float f[4];
    s128 q;
} Vec;

/* The horse's control work. */
typedef struct {
    char pad0[4];
    int x4;
    char pad8[8];
    s128 x10;
    int x20;
    char pad24[0x30 - 0x24];
    int x30; /* final attain walk */
    int x34; /* dash */
    int x38; /* wall stop */
    int x3C; /* freeze */
    float x40; /* allowed max speed */
    int x44; /* limit mode */
    char pad48[8];
    s128 x50;
    float x60;
    float x64, x68, x6C, x70, x74;
    float *x78, *x7C, *x80;
    float x84, x88, x8C;
    int x90, x94, x98, x9C;
    float xA0, xA4, xA8;
    int xAC;
    int xB0, xB4;
    char padB8[0xC0 - 0xB8];
    s128 xC0;
    int xD0;
    int xD4;
    char padD8[8];
    s128 xE0;
    float xF0;
} HorseCtrl;

struct HorseLayout;

void createHorseCtrlWork(void *w, HorseCtrl *ctrl, unsigned int *h, void *path);
void updateHorseCtrlWork(void *th, HorseCtrl *ctrl, struct HorseLayout *lay);
void deleteHorseCtrlWork(void);
void setDashHorseCtrlWork(HorseCtrl *ctrl, int value);
void setWallStopHorseCtrlWork(HorseCtrl *ctrl, int value);
void setLimitModeHorseCtrlWork(HorseCtrl *ctrl, int value);
void setFinalAttainWalkHorseCtrlWork(HorseCtrl *ctrl, int value);
void setAllowMaxSpeedHorseCtrlWork(HorseCtrl *ctrl, float speed);
void setFreezeHorseCtrlWork(HorseCtrl *ctrl, int value);

#endif /* GAMECORE_HORSE_CTRL_H */
