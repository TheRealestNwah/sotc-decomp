#ifndef GAMECORE_FAST_LEG_CTRL_H
#define GAMECORE_FAST_LEG_CTRL_H

#include "common.h"

/* GAMECORE fast-leg control (src/xff/GAMECORE/fast_leg_ctrl.c). */

typedef float FVec4[4] __attribute__((aligned(16)));

typedef union {
    struct { float x, y, z, w; } v;
    float f[4];
    s128 q;
} Vec;

typedef struct { long long a, b, c, d; } Blk;

typedef struct { int pad; int status; } ScriptCtrlDef;

/* The fast-leg control work kept between frames. */
typedef struct {
    char pad000[0x4];
    int x4;
    char pad008[0x8];
    Vec x10;
    int x20;
    void *x24;
    char pad028[0x8];
    int x30;
    int x34;
    int x38;
    int x3C;
    int x40;
    int x44;
    int x48;
    float x4C;
    float x50;
    char pad054[0xC];
    Vec x60;
    float x70;
    float x74;
    float x78;
    float x7C;
    float x80;
    float x84;
    float x88;
    int x8C;
    int x90;
    int x94;
    int x98;
    float x9C;
    int xA0;
    int xA4;
    int xA8;
    int xAC;
    int xB0;
    int xB4;
    int xB8;
    int xBC;
    float xC0;
    float xC4;
    float xC8;
    float xCC;
    float xD0;
    float xD4;
    float xD8;
    int xDC;
    Vec xE0;
    int xF0;
    int xF4;
    char pad0F8[0x8];
    Vec x100;
    float x110;
    float x114;
    char pad118[0x8];
    Vec x120;
} FastLegCtrl;

/* The per-update scratch work built from FastLegCtrl. */
typedef struct {
    char pad000[0x4];
    char *x4;
    void *x8;
    char *target;
    int x10;
    char *chr;
    char *obj;
    int *x1C;
    float mat[4][4] __attribute__((aligned(16)));
    float inv[4][4] __attribute__((aligned(16)));
    float xA0;
    float xA4;
    char pad0A8[0x4];
    float xAC;
    float xB0;
    float xB4;
    char pad0B8[0x8];
    float xC0;
    int xC4;
    int xC8;
    FastLegCtrl *ctrl;
    Vec xD0;
    Vec xE0;
    Vec xF0;
    Vec x100;
    Vec x110;
    Vec x120;
    float x130;
    float x134;
    float x138;
    float x13C;
    float x140;
    int x144;
    int x148;
    int x14C;
    Vec x150;
    Vec x160;
    float x170;
    char pad174[0xC];
    Blk x180;
    int x1A0;
    char pad1A4[0xC];
} FastLegTmp;

void createFastLegCtrlWork(int obj, FastLegCtrl *w, unsigned int *def, void *path);
void deleteFastLegCtrlWork(void);
void updateFastLegCtrlWork(void *th, FastLegCtrl *ctrl, char *lay);
int sendStopKeyFastLegCtrlWork(int obj, FastLegCtrl *w0, char *target, float thr);
void setDashFastLegCtrlWork(void *arg0, int arg1);
void setFinalAttainWalkFastLegCtrlWork(void *arg0, int arg1);
void setAllowMaxSpeedFastLegCtrlWork(void *arg0, float fparg0);
void setBackFastLegCtrlWork(void *arg0, int arg1);
void setNotFastTurnFastLegCtrlWork(void *arg0, int arg1);
void setRunStopTurnFastLegCtrlWork(void *arg0, int arg1);
void setWalkStopTurnFastLegCtrlWork(void *arg0, int arg1);
void setCurveCollisionFastLegCtrlWork(void *arg0, int arg1);
float getChkColWidth(void *arg0);
void setRunStopTurnAngleFastLegCtrlWork(FastLegCtrl *p, float f);

#endif /* GAMECORE_FAST_LEG_CTRL_H */
