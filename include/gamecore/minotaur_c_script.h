#ifndef GAMECORE_MINOTAUR_C_SCRIPT_H
#define GAMECORE_MINOTAUR_C_SCRIPT_H

typedef int s128 __attribute__((mode(TI)));

typedef struct { long long x, y; } Pair;

typedef float Vec4[4] __attribute__((aligned(16)));

/* SCRFuncMinoCSetTemporaryTarget's vectors. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4s;

/* T_0006CF58's vectors. */
typedef union { s128 q; float f[4]; } Vec4u;

typedef struct {
    char p0[0x180];
    float frameTime;
    char p184[0x2B0 - 0x184];
    int list[3];
} GcGlobal;

typedef struct { char pad0[0x20]; void *res; } ColInfo;

typedef struct { char pad0[0x184]; ColInfo *col; } LayoutClass;

typedef struct {
    char pad0[0x10];
    int mode;
} MissileWork;

typedef struct { int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o; } MParam;

void SCRFuncMinoCSetTemporaryTarget(void *obj, int u1, int u2, long long ex, long long ey, float a, float b, float c);
int SCRConditionMinoCBridgeRayChack(void *obj, int u1, int u2, int u3, long long ex0, long long ex1, int u4, int u5, unsigned int *key, float f0, float f1, float f2);
int SCRConditionMinoCBridgeRayChack2(void *obj, int u1, int u2, int u3, long long ex0, long long ex1, int u4, int u5, unsigned int *key, float f0, float f1, float f2);
void SCRMinotourCFallWeapon(void *character);
void SCRMinotourCSetFallWeaponFlag(void *character);
int SCRConditionMinoCTargetWallChangeChack(void *actor);
void SCRFuncMinoCTargetWallReset(void *actor);
void SCRFuncMinoCAtkCountInit(void *actor);
void SCRFuncMinoCAddAtkCount(void *actor);
int SCRConditionMinoCAtkCountChack(int a, int n);
void SCRMinoCSetAddFlag(void *character);
void SCRMinoCResetAddFlag(void *character);
int SCRConditionMinoCAddFlagChack(void *actor);
int SCRConditionMinoCWallCaseFlagChack(void *actor);
void SCRFuncMinoCSetPlayerInCorridorFlag(void *actor);
void SCRFuncMinoCResetPlayerInCorridorFlag(void *actor);
int SCRFuncMinoCPlayerInCorridorFlagChack(void *actor);
void SCRMinotourCResetWeaponCameraFlag(void *character);
void SCRSetupMissile1(void *a, int b, int c, int d);
void nico_missile1start(int arg);

#endif /* GAMECORE_MINOTAUR_C_SCRIPT_H */
