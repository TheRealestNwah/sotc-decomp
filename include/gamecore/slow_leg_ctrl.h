#ifndef GAMECORE_SLOW_LEG_CTRL_H
#define GAMECORE_SLOW_LEG_CTRL_H

/* GAMECORE slow-leg control (src/xff/GAMECORE/slow_leg_ctrl.c). */

typedef int s128 __attribute__((mode(TI)));

typedef union { s128 q; float f[4]; } LegVec;

typedef struct {
    int x[4];
    char *q[4];
} __attribute__((aligned(8))) Blk;

typedef struct {
    char pad000[0x4];
    char *x4;
    int x8;
    s128 *target;
    int x10;
    char *chr;
    int x18;
    char *x1C;
    float mat[4][4] __attribute__((aligned(16)));
    float inv[4][4] __attribute__((aligned(16)));
    char pad0A0[0x4];
    float a4;
    float xA8;
    char pad0AC[0x4];
    float xB0;
    char pad0B4[0x18];
    void *owner;
    LegVec xD0;
    LegVec xE0;
    LegVec xF0;
    char x100[0x10];
    char x110[0x20];
    LegVec x130;
    LegVec x140;
    float x150;
    float x154;
    float x158;
    float x15C;
    float x160;
    int x164;
    char pad168[0x8];
    char x170[0x10];
    LegVec x180;
    s128 pos;
    Blk blk;
    int x1C0;
    float x1C4;
    float x1C8;
    float x1CC;
    float x1D0;
    float x1D4;
    int x1D8;
    float x1DC;
    int x1E0;
    char pad1E4[0xC];
} SlowLegTmp;

typedef struct {
    char pad0[4];
    int x4;
    char pad8[8];
    s128 x10;
    int x20;
    char pad24[0x40 - 0x24];
    float x40;
} SlowLegCtrl;

typedef struct {
    char pad0[0xA8];
    int xA8;
    char padAC[0xE0 - 0xAC];
    int xE0;
    float xE4;
    char padE8[0x3E0 - 0xE8];
    Blk blk;
} Lay;

#endif /* GAMECORE_SLOW_LEG_CTRL_H */
