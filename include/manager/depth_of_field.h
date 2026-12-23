#ifndef MANAGER_DEPTH_OF_FIELD_H
#define MANAGER_DEPTH_OF_FIELD_H

#include "manager/bg_end.h"

typedef struct {
    BgSurface s[4];
} DofSurfaces;

typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) DofPosition;

void depthOfField(void);
int *getDepthOfFieldSw(void);
int *getDepthOfFieldLevel(void);
int *getDepthOfFieldPlanes(void);
int *getDepthOfFieldNearZ(void);

#endif /* MANAGER_DEPTH_OF_FIELD_H */
