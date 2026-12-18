#ifndef GAMECORE_MINOTAUR_B_H
#define GAMECORE_MINOTAUR_B_H

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef int s128 __attribute__((mode(TI)));

typedef struct { long long x, y; } Pair;

void nico_BossMinotaurStart(void);
void SCRFuncMinoBSetTemporaryTarget(void *obj, int u1, int u2, long long ex, long long ey, float a, float b);
void SCRFuncMinoBCanossaWallBreak(void *self, int a1, int a2, int a3, int a4, unsigned int *h, void *vh, unsigned int *bone, float dist);

#endif /* GAMECORE_MINOTAUR_B_H */
