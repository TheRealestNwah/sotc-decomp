#ifndef GAMECORE_ANIMAL_AI_H
#define GAMECORE_ANIMAL_AI_H

#include "common.h"

typedef union { s128 q; float f[4]; int i[4]; } AIVector;

typedef struct { long long w[8]; } AILayoutHit;

typedef struct {
    int inView;
    float minRadius;
    float radius;
} AIFrameSample;

typedef struct {
    s128 pos;
    float radius;
    float height;
} AnimalLayout;

typedef struct {
    char pad0[0x50];
    char frames[0xC];
    int fps;
} AIMotionResource;

typedef struct {
    AIMotionResource *res;
    char pad4[0x28];
    float rate;
} AIMotionState;

typedef struct {
    char pad0[0x44];
    float speed;
} AIMotionCtrl;

typedef struct {
    char pad0[0x1C0];
    AIMotionState motion;
    char pad1F0[0xF50];
    AIMotionCtrl *ctrl;
} AIObj;

AILayoutHit *AI_GetGeometryPointerOfLayout(AILayoutHit *out, AIVector *pos, AIVector *dir, float min, float max, float len);
int AI_CheckNoAngleVec(float *a, float *b);
int AI_GetQuaternionNodeDirTarget(AIVector *out0, AIVector *pos, AIVector *offset, AIVector *direction, AIVector *target);
int AI_CheckSightOn(void *obj, float rad);
void AI_InitAnimalOptimize(char *pa0);
int AI_OptFloatFrameSample(void *obj, AIFrameSample *s);
void AI_InitAnimalLayout(AnimalLayout *layout);
void AI_SetAnimalLayout(AnimalLayout *layout, s128 *pos, float radius, float height);
int AI_CheckInAnimalLayout(AnimalLayout *layout, float *pos);
void AI_InitAnimalWork(char *pa0, int xa1);
void AI_SetAnimalWorkParam(void *arg0, int arg1);
void AI_InitGexCommonWork(char *p);
void AI_InitSurpriseArrow(char *p);
void AI_SetSurprisedArea(void *arg0, float fparg0);
int AI_CheckNearArrow(int a, int b, float *c);
void AI_GetSmallAnimalAIParam(float *p, AIVector *pos, float *trg, float *quat, float *dirA, float *dirB);
void AI_GetYRotQuaternion(float *quaternion, float *src);
int AI_UpdateVelocity(float *vel, float target, float accel);
float AI_UpdateVelocity2(float from, float to, float vel, float t);
void AI_GetRandomVelocity(float *arg0, float *arg1, float *arg2, float fparg0, float fparg1, float fparg2, float fparg3);
float AI_GetRandomRange(float fparg0, float fparg1);
void AI_GetMotionBasicVelocity(float *out, float *motion, float time);
float AI_GetAccelB(float x0, float x1, float d, float dt);
float AI_GetAccelA(float x0, float x1, float dt, float v0);
float AI_GetAccelA_at0(float x0, float x1, float dt);
float AI_GetAccelB_at0(float a, float b, float t);
float AI_GetAccelA3(float fparg0, float fparg1, float fparg2, float fparg3, float fparg4, float fparg5);
void AI_GetAccelA3XYZ(float *out, float *a, float *b, float *c, float *d, float *e, float t);
float AI_GetAccelB3(float fparg0, float fparg1, float fparg2, float fparg3, float fparg4, float fparg5);
void AI_GetAccelB3XYZ(float *out, float *a, float *b, float *c, float *d, float *e, float t);
float AI_GetAccelC3(float fparg0, float fparg1, float fparg2, float fparg3, float fparg4, float fparg5);
void AI_GetAccelC3XYZ(float *out, float *a, float *b, float *c, float *d, float *e, float t);
float AI_GetTimeFromAccelC3(float a, float b, float c, float d);
float AI_GetVelocity2(float fparg0, float fparg1, float fparg2, float fparg3);
float AI_GetVelocity3(float fparg0, float fparg1, float fparg2, float fparg3, float fparg4);
void AI_GetVelocity3XYZ(float *out, float *a, float *b, float *c, float *d, float t);
float AI_GetPosition3(float fparg0, float fparg1, float fparg2, float fparg3, float fparg4, float fparg5);
void AI_GetPosition3XYZ(float *out, float *a, float *b, float *c, float *d, float *e, float t);
float AI_GetRotVelocity(float cur, float diff, float c, float d);
float AI_GetTimeOfCurrMotion(AIObj *obj, float scale);
int AI_GetCurMotionKind(void *actor);
int AI_GetCurControlMode(void *actor);
float AI_GetInterRatio(float x, float start, float end, float low, float high);
float AI_GetInterRatioOutCut(float value, float low, float high, float start, float end);
void AI_GetHitPosPerpendicular(float *out, float *p, float *o, float *e, int clamp);
float AI_GetLengthSquarePerpendicular(float *o, float *dir, float *p);
float AI_GetAreaDistScale(float fparg0, float fparg1);
float AI_GetAreaDistScale2(float fparg0, float fparg1);
void AI_GetTrgDir(float *output, float *state, float time);
int AI_PlayerParentFlag(int parent, void *actor);
int AI_CheckNormZero(float *v);
int AI_GetSideSignalFromDirLev(float *a, float *b);
void AI_GetRandomCircleOfsXZ(float *out, float min, float max);
void AI_GetRandomCircleOfsXY(float *out, float min, float max);
void AI_GetRandomRectOfsXY(float *out, float minX, float maxX, float minY, float maxY);
void AI_GetRandomCylinderOfs(float *out, float minR, float maxR, float minH, float maxH);
void AI_GetNegaVector(void *arg0, void *arg1);
int AI_CheckDamage_Bow(void *self, void *actor);
int AI_CheckDamage_SoundBow(void *self, void *actor);
int AI_CheckDamage_Impact(void *a, void *obj);
int AI_CheckDamage_Sword(void *a, void *obj);
int AI_CheckDamage_Reaction(void *a, void *obj);
int AI_JudgeNotCharaObjFunc(void *actor);
int AI_JudgeColAttrFunc(void *surface);
int AI_CheckViewInCameraClipVolume(AIVector *out, AIVector *pos);
int AI_GetQuaternionNodeDirTargetExt(AIVector *outq0, AIVector *pos0, AIVector *offset, AIVector *direction, AIVector *target);

#endif
