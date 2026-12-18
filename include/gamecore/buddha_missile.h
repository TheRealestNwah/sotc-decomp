#ifndef GAMECORE_BUDDHA_MISSILE_H
#define GAMECORE_BUDDHA_MISSILE_H

typedef float Vec4[4] __attribute__((aligned(16)));

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef union {
    u_long128 q;
    Vec4 f;
} VecQ;

void SCRBuddhaShoot(void *character);
void SCRFuncBuddhaMissileInit(void *actor);
void SCRFuncBuddhaMissileMain(void *actor, int a1, int a2, int a3, int a4, int a5, int a6, int a7, unsigned int *h);
void SCRFuncBuddhaMissileInit2(void *actor);
void SCRFuncBuddhaMissileMain2(void *actor, int aim, int count, int a3, int a4, int a5, int a6, int a7, unsigned int *h, float interval, float angle, float wait);

#endif /* GAMECORE_BUDDHA_MISSILE_H */
