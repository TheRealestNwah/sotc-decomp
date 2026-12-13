#ifndef GAMECORE_KIRIN_BOSS_H
#define GAMECORE_KIRIN_BOSS_H

#include "common.h"

typedef struct {
    int pad0;
    unsigned int bits;
    int node;
} KirinNodeDef;

typedef struct { float v[4]; } __attribute__((aligned(8))) KirinV4;
typedef struct {
    s128 q0;
    char pad10[0x124];
    union { float *p; float f; } pos;
} KirinLayout;

void nico_kirinBossStart(void);
void nico_kirinBodyExpression(void *obj);
void SCRFuncKirinCaveFallRockLWSLoad(void *obj, int a1, int a2, int a3, int t0, int t1, unsigned int *ref);
void SCRFuncKirinSlopeFallRockLWSLoad(void *obj, int a1, int a2, int a3, int t0, int t1, unsigned int *ref);

#endif /* GAMECORE_KIRIN_BOSS_H */
