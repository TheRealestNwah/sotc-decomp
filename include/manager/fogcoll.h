#ifndef MANAGER_FOGCOLL_H
#define MANAGER_FOGCOLL_H

#include "common.h"

typedef union { s128 q; float f[4]; int i[4]; } Vec4;

typedef struct { int p; } FogColGroup;

typedef struct FogColMan {
    char pad0[0x90];
    int flags;
    char pad94[4];
    FogColGroup g[3];
    int a[128];
    char pad2A4[0xC];
} FogColMan;

typedef struct {
    int hash;
    char pad4[0x14];
    int flags;
    char pad1C[0x44];
} FsEntry;

/* A fog volume. xNN fields are not understood yet. */
typedef struct FogCol {
    Vec4 position;
    Vec4 quat;
    Vec4 extent;
    Vec4 outerExtent;
    int flags;
    int name;
    float outerRadius;
    char pad04C[0x2];
    unsigned char red1;
    unsigned char green1;
    unsigned char blue1;
    unsigned char red2;
    unsigned char green2;
    unsigned char blue2;
    float x054;
    float x058;
    float x05C;
    float x060;
    float x064;
    float x068;
    float x06C;
    char pad070[0x8];
    int effect;
    int x07C;
    int x080;
    char pad084[0xC];
} FogCol;

int NewCreateFogColClass(char *obj, int flags, int arg);
void InitFogColMan(void);
unsigned char *AddCollMan(void *a, void *b, void *c);

#endif /* MANAGER_FOGCOLL_H */
