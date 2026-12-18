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

int NewCreateFogColClass(char *obj, int flags, int arg);
void InitFogColMan(void);
unsigned char *AddCollMan(void *a, void *b, void *c);

#endif /* MANAGER_FOGCOLL_H */
