#ifndef GAMECORE_EFFECT_LEAF_WATER_H
#define GAMECORE_EFFECT_LEAF_WATER_H

#include "common.h"

/* GAMECORE rock script, fallen-leaf effect and arrow water ripples (src/xff/GAMECORE/effect_leaf_water.c). */

typedef union { s128 q; float f[4]; } Vec4;

typedef union {
    struct {
        float x, y, z, w;
    };
    s128 q;
} Vec;

typedef struct { long a[2]; } L2;

typedef union { char *c; float f; } PU;

typedef union { char *c; int i; float f; } PI;

typedef struct {
    float x, y, z, w;
} V4h __attribute__((aligned(8)));

typedef struct {
    long lo;
    long hi;
} Pair;

typedef struct { float x; int y; float z; int w; } __attribute__((aligned(8))) Ofs;

typedef struct {
    char pad0[0x104];
    float speed;
    char pad108[0x140 - 0x108];
    Vec4 pos;
} Body;

typedef struct {
    Body *body;
    char pad4[0x60 - 4];
    Vec4 vel;
    float time;
    float limit;
    int moving;
} Wander;

typedef struct Particle Particle;
struct Particle {
    s128 pos;
    float sc[2];
    char pad18[8];
    int active;
    float pad24;
    float life;
    float size;
    char pad30[4];
    void *owner;
    Particle *next;
};

typedef struct {
    char pad0[0x34];
    float range;
    char pad38[8];
    float count;
    float emitLimit;
    char pad48[0x14];
    float size;
    char pad60[4];
    float decay;
    float decayMin;
    float spread;
} EmitParams;

typedef struct {
    char pad0[0xFC];
    float rA;
    float rB;
    char pad104[0x10];
    EmitParams *params;
    char pad118[8];
    int slotsPad;
    Particle *freeList;
} Emitter;

typedef struct {
    Emitter *em;
    float rate;
    float amount;
    float limit;
    float pad10;
    int counter;
    char pad18[8];
    s128 origin;
} Spawner;

typedef struct { int pad; Particle *head; } List;

typedef struct {
    char pad0[0x48];
    float length;
    float fadeIn;
    float fadeOut;
    float level;
    float accel;
    char pad5C[4];
    float maxSpeed;
} WaveParam;

typedef struct {
    char pad0[0x114];
    WaveParam *param;
} WaveObj;

typedef struct {
    WaveObj *obj;
    float scale;
} WaveOwner;

typedef struct Wave {
    char pad0[0x20];
    int active;
    float level;
    float dist;
    float speed;
    float time;
    WaveOwner *owner;
    struct Wave *next;
} Wave;

typedef struct {
    int pad0;
    Wave *free;
} WaveList;

typedef struct {
    float v[4];
    int a;
    int b;
    int pad[2];
} Slot;

typedef struct {
    int zero;
    int pad4[3];
    Slot slot[7];
    float f0;
    int count;
    int ref;
    float f1;
    float f2;
    float f3;
    float f4;
    float f5;
    int pad110;
    int r114;
    int pad118[2];
    int z120;
    int z124;
    int pad128[2];
    float tail[4];
    int pad140[4];
    int z150;
} EditWork;

typedef struct {
    char pad0[0x20];
    int x20;
    int x24;
    int x28;
    int x2C;
    int x30;
    int pad34;
    int next;
    int pad3C;
} LeafGroup;

typedef struct {
    int count;
    LeafGroup *list;
} LeafGroups;

/* One arrow ripple in the water (B_0018AD70). */
typedef struct {
    int on;
    int prev;
    int layout;
    float t;
    int needsPlace;
} ArrowWater;

typedef struct {
    char pad0[0x190];
    float dt;
    char pad194[0x9C];
    char waterFinder[4];
} GcGlobal;

void SCRRockFall(void *character);
void SCRRockReset(void *character);
void fallenLeafInit(char *obj);
void fallenLeafMain(char *obj);
void arrowWaterInit(char *obj);
void arrowWaterMain(char *obj);

#endif /* GAMECORE_EFFECT_LEAF_WATER_H */
