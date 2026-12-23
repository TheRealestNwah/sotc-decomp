#ifndef GAMECORE_SCR_FUNC_EVENT_H
#define GAMECORE_SCR_FUNC_EVENT_H

#include "port.h"

typedef int s128 __attribute__((mode(TI)));

typedef float Vec4[4] __attribute__((aligned(16)));

typedef union { s128 q; float f[4]; int i[4]; } Quad;

typedef struct { long long x, y; } Pair;

typedef struct {
    int pad0;
    int pad4;
    EE_LONG m;
    EE_LONG v;
    char gaze[4];
    float time;
} RelEntry;

typedef struct {
    float timer;
    RelEntry *cur;
} RelState;

typedef struct {
    char *area;
    unsigned *cnt;
    char pad[0x1C];
} PathArea;

typedef struct {
    PathArea a[4];
    char pad[0x90 - 4 * 0x24];
    int n;
} PathInfo;

typedef struct {
    unsigned EE_LONG mask;
    unsigned EE_LONG value;
} AttrRange;

void SCRFuncAttackCancelForTwoBoneRay(void *actor, int a1, int a2, EE_LONG p0, EE_LONG p1, int a5, unsigned int *from, unsigned int *to, unsigned int *h);
void SCRFuncAttackCancelForOneBoneRay(void *obj, int u1, int u2, long long mask, long long ex, int u3, unsigned int *bone, int u4, unsigned int *key, float limit, float x, float y, float z);
void SCRFuncResetVolumeTime0(void *actor);
void SCRFuncVolumeTime0Main(void *a, int b, int c, int d, int e, int f, unsigned int *h);
void SCRFuncConditionSendKey(void *a, int b, int c, int d, int e, int f, int cond, int i, unsigned int *h);
void SCRFuncSendKeyToGameObj(void *a, int b, int c, int d, int e, unsigned int *obj, int g, int i, unsigned int *h);
void SCRFuncSetDispFlagGameObj(void *a, int b, int c, int d, int e, unsigned int *h);
void SCRFuncOutsideSendKeyToGameObj(void *a, int b, int c, int d, int e, unsigned int *obj, int g, int i, unsigned int *h);
void SCRFuncResetKeyToGameObj(void *a, int b, int c, int d, int e, unsigned int *h);
int SCRFuncConditionExecFunc(void *a, int b, int c, int d, int e, int f, int cond, int func);
int SCRFuncSubFunc(int a, int b, int c, int d, int e, int f, int g, int h);
void SCRFuncSetGpCalcDist(void *actor, float r);
void SCRFuncInputRotateMotionKey(void *obj, float deg);
void SCRFuncInputRotateMotionKeyToNextPoint(void *obj, float deg);
void SCRFuncStartStageLayoutLWS(void *a, int mode, int flag, int d, int e, int f, unsigned int *h);
void SCRFuncStartGameObjectLWS(void *a, int lws, int flag, int d, int e, unsigned int *h);
int SCRFuncStartGameObjectLWSCheckStatus(void *a, int mode, int flag, int d, int e, unsigned int *h);
void SCRFuncStartEventDemo(int a0, int flag, int a2, EE_LONG a3, int unused, unsigned int *ref1, unsigned int *ref2, int cond, int p6, float f0, float f1, float f2, float f3);
void SCRFuncStartEventDemoGameModeCheck(int a0, int flag, int a2, EE_LONG a3, int unused, unsigned int *ref1, unsigned int *ref2, float f0, int cond, float f1, float f2, float f3);
int SCRFuncBootBoss(int a, int b, int c, int d);
void SCRFuncSetGameFlagByGameObj(void *a, int b, int c, int d, int e, unsigned int *h);
void SCRFuncSetGameFlag(void *context, int flag);
void SCRFuncClsGameFlag(void *context, int flag);
void SCRFuncSetMyselfMotionSpeedRatio(void *actor, float speed);
int SCRFuncSetAttakIKPosForMotionCheck(void *a, int b, int c, int d, int e, int f, unsigned int *h);
void SCRFuncParentRelateInit(void *actor);
void SCRFuncParentRelateMain(void *obj, int a1, int a2, int a3, int a4, unsigned int *h);
void SCRFuncSetGeoAndSendKey(void *obj, int a1, int a2, int a3, int a4, int a5, int a6, int a7, unsigned int *h, float x, float y, float z, float deg);
void SCRFuncCheckColAndSendKey(void *obj, int n, int u, long long mask, long long ex, int i1, int i2, int i3, float limit, unsigned int *table);
void SCRFuncSetAttainForPreParallelTrans(void *obj, float d1, float d2);
void SCRFuncSetAttainForParallelTrans(void *obj, float d1, float d2);
void SCRFuncSetAttainHitPosByWayCollision(void *a, float r);
void SCRFuncSetAttainPointPosForEventID(void *a, int id);
void SCRFuncSetAngryValue(void *actor, float fparg0);
void SCRFuncAddAngryValue(void *actor, float fparg0);
void SCRFuncSetOrientCheckWork(void *actor, int a1, int a2, int a3, int t0, int t1, unsigned int *h2, int t3, unsigned int *h1);
void SCRFuncSetAutoBossGazePos(void);
void SCRFuncForceSetPerceptionWork(void *actor);
void SCRFuncForceRenewLastPos(void *actor);
void SCRFuncResetWormCtrlParam(int arg0);
void SCRFuncSetRotColCheckWormCtrlParam(void *actor, int v);
void SCRFuncSetMiddleTargetWormCtrlParam(void *actor, int v);
void SCRFuncSetAcceleParamWormCtrlParam(void *actor, float speed, float first, float second);
void SCRFuncResetAcceleParamWormCtrlParam(void *actor);
void SCRFuncSetSearchRadius(void *actor, float radius);
void SCRFuncResetSearchRadius(PS2_VOID(void *actor));
int SCRFuncSetSpeedByHorseForWormCtrl(void *actor, float minSpeed, float defSpeed, float scale, int a1, int a2, int a3, int t0, int t1, int cond);
void SCRFuncSetObstacleWormCtrl(void *actor, int v);
void SCRFuncSetWorkIKAttainVector(void *obj);
int SCRFuncSetDistByHorseForWormCtrl(void *obj, int b, int c, int d, int e, int f, int cond, float minSpeed, float speed, float dist);
void SCRFuncSetAttainPosForEscapeToPlayer(PS2_IMPLICIT(void *actor,) float angle, float minDist);
void SCRFuncSegmentLoadRequestByMyself(void *a, int b, int c, int d, int e, int f, char *name);
void SCRFuncSegmentUnloadRequest(void *actor, int a, int b, int c, int d, int e, char *name);
void SCRFuncSegmentLoadWait(void *actor, int a, int b, int c, int d, int e, char *name);
void SCRFuncSetPerceptionParam(void *a, int b, int c, int d, int e, int f, unsigned int *h);
void SCRFuncChangeSegmentVariation(void *actor, int v);
void SCRFuncSetGripDamage(int actor, float d);
void SCRFuncSetPassageRangeData(void *actor, float fparg0, float fparg1);
int setConditionBoss(int a, int b, int c, int d, int e, int f, int g);
int setConditionHorse(int a, int b, int c, int d, int e, int f, int g);
void SCRFuncSetGameWork(void *context, int index, int value);
void SCRFuncSetAttainRange(void *a, int b, int c, int d, int e, int f, int g, unsigned int *h);
void SCRFuncChangedColDamageOn(void *a, int b, int c, int d, int e, int f, unsigned int *h);
void SCRFuncChangedColDamageOff(void *a, int b, int c, int d, int e, int f, unsigned int *h);
void SCRFuncSetPlayerAttainDir(int arg0);
void SCRFuncSetCreateTempAttain(void *actor, int enabled);

#endif /* GAMECORE_SCR_FUNC_EVENT_H */
