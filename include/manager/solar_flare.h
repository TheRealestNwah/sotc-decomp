#ifndef MANAGER_SOLAR_FLARE_H
#define MANAGER_SOLAR_FLARE_H

/* MANAGER solar_flare.c: the sun's glare and lens ghosts, drawn over the screen. */

#include "common.h"
#include "manager/bg_end.h"

/* The draw buffer, the work buffers of falling size and the last frame's glare. */
typedef struct {
    BgSurface s[6];
} BdeSurfaces;

/* A rectangle (GS 12.4 coordinates) or an RGBA colour. */
typedef struct {
    int x, y, w, h;
} __attribute__((aligned(16))) EffectVec;

typedef union {
    s128 q;
    float f[4];
    int i[4];
} FlareVec;

void solarFlareReset(void);
void solarFlare(void);
void *getSolarFlareSw(void);
void *getSolarFlareBlur(void);
void *getSolarFlareColorR(void);
void *getSolarFlareColorG(void);
void *getSolarFlareColorB(void);
void *getSolarFlareSolarLevel(void);
void *getSolarGlowLevel(void);
void *getSolarFlareSamplePix(void);
void *getSolarFlarePanelZ(void);
void *getSolarFlareReduceOfsU(void);
void *getSolarFlareReduceOfsV(void);
void *getSolarFlareZoomOfsU(void);
void *getSolarFlareZoomOfsV(void);

#endif /* MANAGER_SOLAR_FLARE_H */
