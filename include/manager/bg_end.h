#ifndef MANAGER_BG_END_H
#define MANAGER_BG_END_H

#include "common.h"

typedef struct {
    s32 psm;
    s32 fbp;
    s32 tbp;
    s32 tw;
    s32 th;
    s32 width;
    s32 height;
} BgSurface;

typedef struct {
    BgSurface src;
    BgSurface dst;
} BgTransfer;

typedef struct {
    s32 v[4];
} __attribute__((aligned(16))) BgVec;

void bgEnd(void);

#endif /* MANAGER_BG_END_H */
