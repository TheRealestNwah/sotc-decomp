#ifndef GAMECORE_ARROW_MANAGER_H
#define GAMECORE_ARROW_MANAGER_H

#include "common.h"

/* GAMECORE in-game demo playback and the arrow manager (src/xff/GAMECORE/arrow_manager.c). */

typedef union {
    struct { float x, y, z, w; } v;
    float f[4];
    s128 q;
} Vec4;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef float FVec4[4] __attribute__((aligned(16)));

typedef struct Arrow {
    Vec4 rot;
    Vec4 hitRot;
    Vec4 x20;
    Vec4 vel;
    float time;
    float x44;
    int kind;
    int result;
    char geom[0x40];
    int bubble;
    void *obj;
    float timer;
    int bubbleKeep;
    short state;
    short xA2;
    short xA4;
    short inWater;
    short xA8;
    short xAA;
    int turning;
    float xB0;
    float waterY;
    float startY;
    float spin;
    struct Arrow *next;
    char padC4[0xC];
} Arrow;

typedef struct { int count; Arrow *head; Arrow *tail; } ArrowList;
typedef struct { Arrow pool[25]; ArrowList active; ArrowList free; int expHit; } ArrowMgr;

typedef struct {
    char pad0[0x30];
    Vec4 vel;
    char pad40[0x124 - 0x40];
    int x124;
    char pad128[0x134 - 0x128];
    Vec4 *pos;
    Vec4 *old;
    Vec4 *rot;
    char pad140[0x158 - 0x140];
    float *mtx;
} Layout;

typedef struct {
    char pad0[0x180];
    float dt;
    float rate;
    char pad188[8];
    float x190;
    char pad194[0x260 - 0x194];
    int x260[20];
    int x2B0[4];
} GcGlobal;

/* initLayoutObj / setLayoutClassInitParam parameters. */
typedef struct {
    int f0;
    void *pos;
    void *rot;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
} ArrowInit;

typedef struct { int a, b; unsigned int h; } Ent;

void st_activedemo(void **d);
void active_demo_end(void);
void st_unload_horse_char(void);
void demo_last_battle1(void);
void demo_brige_resetHorseParent(void);
void demo_brige_resetHorseBridle(void);
void demo_bridge_setHorseBridle(void);
void arrowManagerInit(void);
void SCRSetupArrow1ByPlayer2(int unused, int type, Vec *dir, Vec *pos);
int arrowFilter(void *surface);
int getSoundBowPos(s128 *out, float *pos);
int existSoundBow(void);
int chkNearStickArrow(s128 *out, float *pos, float range);
void allArrowRelease(void);
int arrowObjThrustParent(void *parent);
int getArrowObjParent(void *parent);

#endif /* GAMECORE_ARROW_MANAGER_H */
