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
    char pad000[0x4];
    int x4;
    char pad008[0x8];
    s128 x10;
    int x20;
    char pad024[0xC];
    int x30; /* final attain walk */
    int x34; /* dash */
    int x38; /* wall stop */
    int x3C; /* freeze */
    float x40; /* allowed max speed */
    int x44; /* limit mode */
    char pad048[0x8];
    s128 x50;
    float x60;
    float x64;
    float x68;
    float x6C;
    float x70;
    float x74;
    float *x78;
    float *x7C;
    float *x80;
    float x84;
    float x88;
    float x8C;
    int x90;
    int x94;
    int x98;
    int x9C;
    float xA0;
    float xA4;
    float xA8;
    int xAC;
    int xB0;
    int xB4;
    char pad0B8[0x8];
    s128 xC0;
    int xD0;
    int xD4;
    char pad0D8[0x8];
    s128 xE0;
    float xF0;
} HorseCtrl;

struct HorseLayout;

/* The per-update scratch work built from HorseCtrl. xNNN fields are not understood yet. */
typedef struct HorseCtrlTmp {
    char pad000[0x4];
    char *x004;
    void *x008;
    void *x00C;
    void *x010;
    char *x014;
    char *x018;
    char *x01C;
    char x020[0x40];
    char x060[0x40];
    float x0A0;
    float x0A4;
    char pad0A8[0x4];
    float x0AC;
    char pad0B0[0x1C];
    char *x0CC;
    Vec x0D0;
    Vec x0E0;
    Vec x0F0;
    char x100[0x10];
    char x110[0x10];
    char x120[0x10];
    float x130;
    float x134;
    float x138;
    float x13C;
    float x140;
    int x144;
    char pad148[0x8];
    char x150[0x10];
    float x160;
    char pad164[0x4C];
} HorseCtrlTmp;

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
