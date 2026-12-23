#ifndef GAMECORE_BIRD_CTRL_H
#define GAMECORE_BIRD_CTRL_H

#include "common.h"

typedef union {
    struct { float x, y, z, w; } v;
    float f[4];
    s128 q;
} Vec;

/* The bird's character class. */
typedef struct {
    char pad000[0x360];
    signed char x360;
    char pad361[0x4E4 - 0x361];
    float x4E4;
    char pad4E8[0x510 - 0x4E8];
    int x510; /* root dynamics kind */
    char pad514[0x750 - 0x514];
    int x750;
    char pad754[0x9E0 - 0x754];
    Vec x9E0; /* motion root velocity */
} Chr;

/* The bird's layout object. */
typedef struct {
    char pad000[0x30];
    Vec x30;
    char pad040[0x134 - 0x40];
    Vec *pos;
    char pad138[4];
    Vec *quat;
} Obj;

/* The motion being played. */
typedef struct {
    char *x0;
    char *x4;
    float x8;
    float xC;
} Pass;

/* The controller's per-frame work. */
/* The bird controller, as the per-frame update sees it. */
typedef struct {
    char pad000[0x4];
    int x4;
    char pad008[0x8];
    s128 x10;
    int x20;
    char pad024[0xC];
    int x30;
    int x34;
    int x38;
    int x3C;
    int x40;
    float x44;
    char pad048[0x8];
    Vec x50;
    int x60;
    int x64;
    float x68;
    float x6C;
    char pad070[0x4];
    float x74;
    float x78;
    float x7C;
    float x80;
    float x84;
    float x88;
    float x8C;
    float x90;
    float x94;
    float x98;
    float x9C;
    float xA0;
    float xA4;
    float xA8;
    char pad0AC[0x4];
    float xB0;
    float xB4;
    float xB8;
    char pad0BC[0x4];
    char *xC0;
    char pad0C4[0x4];
    float xC8;
    float xCC;
    char *xD0;
    char pad0D4[0x4];
    float xD8;
    float xDC;
    char pad0E0[0x14];
    float xF4;
    float xF8;
    char pad0FC[0x4];
    float x100;
    float x104;
    char pad108[0x8];
    Vec x110;
    Vec x120;
    float x130;
    float x134;
    float x138;
    char pad13C[0x4];
    Vec x140;
    float x150;
    int x154;
    char pad158[0x8];
    Vec x160;
    Vec x170;
    Vec x180;
    float x190;
    float x194;
    float x198;
    float x19C;
    float x1A0;
    float x1A4;
    int x1A8;
    int x1AC;
    char pad1B0[0x10];
    int x1C0;
    char pad1C4[0x10];
    float x1D4;
    char pad1D8[0xC];
    float x1E4;
    char pad1E8[0x8];
    float x1F0;
    float x1F4;
    float x1F8;
    float x1FC;
    char *x200;
    char pad204[0xC];
    Vec x210;
    float x220;
    float x224;
    float x228;
    float x22C;
    float x230;
    float x234;
    char pad238[0x8];
    Vec x240;
    Vec x250;
    Vec x260;
} Ctrl;

typedef struct {
    char pad000[0x4];
    int x4;
    int x8;
    s128 *target;
    int x10;
    Chr *chr;
    Obj *obj;
    Pass *x1C;
    float inv[4][4] __attribute__((aligned(16)));
    float mat[4][4] __attribute__((aligned(16)));
    char pad0A0[0x20];
    float xC0;
    char pad0C4[0x4];
    int xC8;
    Ctrl *owner; /* the controller */
    Vec xD0;
    Vec xE0;
    Vec xF0;
    Vec x100;
    Vec x110;
    Vec x120;
    Vec x130;
    char x140[0x4];
    char x144[0x4];
    float x148;
    float x14C;
    float x150;
    float x154;
    float x158;
    float x15C;
    float x160;
    char pad164[0xC];
    Vec x170;
    float x180;
    float x184;
    char pad188[0x18];
    float x1A0;
    char pad1A4[0xC];
} Tmp;

typedef struct {
    char pad0[0x190];
    float x190; /* frame time */
    float x194;
    char pad198[0x238 - 0x198];
    char x238[0x2B0 - 0x238];
    char x2B0[1];
} GcGlobal;

#endif
