#ifndef MANAGER_REFRACTION_H
#define MANAGER_REFRACTION_H

#include "common.h"

typedef struct {
    f32 s, t;
    f32 amplitude;
    f32 speedS, speedT;
    f32 phaseS, phaseT;
} RefractionVertex;

void waterRefractionBegin(float brightness);
void inWaterEffectInit(int alloc);
void refractionEnd(void);
void refractionBegin(float brightness);
void waterRefractionEnd(void);
void *getIsInWater(void);
void *getRefractBlurSpeed(void);
void *getRefractBlurSpeedRand(void);
void *getRefractBlurLevel(void);
void *getRefractBlurLevelRand(void);
void *getRefractLengthRatio(void);
void *getRefractBlendRatio(void);
void *getRefractBrightness(void);

#endif /* MANAGER_REFRACTION_H */
