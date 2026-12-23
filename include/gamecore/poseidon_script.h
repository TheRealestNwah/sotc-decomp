#ifndef GAMECORE_POSEIDON_SCRIPT_H
#define GAMECORE_POSEIDON_SCRIPT_H

typedef int s128 __attribute__((mode(TI)));

typedef union { s128 q; float f[4]; } Vec4;

typedef float Vec4_SCRFuncPoseidonParallelTrans[4] __attribute__((aligned(16)));

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef union { u_long128 q; Vec4_SCRFuncPoseidonParallelTrans f; } VecQ;

typedef float Vec4_poseidonShootAt[4] __attribute__((aligned(16)));

typedef union {
    u_long128 q;
    Vec4_poseidonShootAt f;
} VecQ_poseidonShootAt;

float SCRGetPlayerTiredParam(void *actor);
void nico_poseidonStart(void);
void SCRFuncPoseidonParallelTrans(void *chara, int high, int low, float deg, float radius, float step);
void SCRPoseidonShoot(void *character);
void nico_poseidonToothFTexAnimStrat(void);
void nico_poseidonToothFTexAnimEnd(void);
void nico_poseidonToothRTexAnimStrat(void);
void nico_poseidonToothRTexAnimEnd(void);
void nico_poseidonToothLTexAnimStrat(void);
void nico_poseidonToothLTexAnimEnd(void);
void nico_poseidonToothTexAnimInit(void);
int SCRConditoinPoseidonPlayerRayChack(void *actor, int interval);
void SCRFuncPoseidonModifyGP2AttainPos(void *arg0);

#endif /* GAMECORE_POSEIDON_SCRIPT_H */
