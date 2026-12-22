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
    char pad00[0x30];
    int x30;
    int x34;
    char pad38[0x18];
    float x50;
    char pad54[0x20];
    float x74;
    float x78;
    char pad7C[0x24];
    int xA0;
    int xA4;
    int xA8;
    int xAC;
    int xB0;
    int xB4;
    int xB8;
    char padBC[8];
    float xC4;
    char padC8[0x4C];
    float x114;
} FastLegCtrl;

/* The per-update scratch work built from FastLegCtrl. */
typedef struct {
    char pad0[8];
    void *x8;
    char *target;
    int x10;
    char *chr;
    char *obj;
    int *x1C;
    float mat[4][4] __attribute__((aligned(16)));
    float inv[4][4] __attribute__((aligned(16)));
    char padA0[4];
    float xA4;
    char padA8[4];
    float xAC;
    char padB0[0x10];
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
    char pad150[0x10];
    Vec x160;
    float x170;
    char pad174[0xC];
    Blk x180;
    int x1A0;
    char pad1A4[0xC];
} FastLegTmp;

void createFastLegCtrlWork(int obj, char *w, unsigned int *def, void *path);
void deleteFastLegCtrlWork(void);
void updateFastLegCtrlWork(void *th, char *ctrl, char *lay);
int sendStopKeyFastLegCtrlWork(int obj, char *w0, char *target, float thr);
void setDashFastLegCtrlWork(void *arg0, int arg1);
void setFinalAttainWalkFastLegCtrlWork(void *arg0, int arg1);
void setAllowMaxSpeedFastLegCtrlWork(void *arg0, float fparg0);
void setBackFastLegCtrlWork(void *arg0, int arg1);
void setNotFastTurnFastLegCtrlWork(void *arg0, int arg1);
void setRunStopTurnFastLegCtrlWork(void *arg0, int arg1);
void setWalkStopTurnFastLegCtrlWork(void *arg0, int arg1);
void setCurveCollisionFastLegCtrlWork(void *arg0, int arg1);
float getChkColWidth(void *arg0);
void setRunStopTurnAngleFastLegCtrlWork(char *p, float f);

#endif /* GAMECORE_FAST_LEG_CTRL_H */
