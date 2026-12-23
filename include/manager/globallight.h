#ifndef MANAGER_GLOBALLIGHT_H
#define MANAGER_GLOBALLIGHT_H

#include "common.h"

/* MANAGER global lights (src/xff/MANAGER/globallight.c): stage lights with an
 * ambient colour and up to three distant lights, blended by how far a
 * character is inside their envelope. */

typedef union {
    s128 q;
    float f[4];
} LightVec;

/* One distant light (0x40 bytes). */
typedef struct {
    LightVec dir;
    LightVec color;
    float brightness;
    float power;
    float absBrightness; /* |brightness * power| */
    int unk2C;
    s8 id;
    char pad31[0xF];
} DistantLight;

/* A light picked for one lit object. */
typedef struct {
    LightVec pos;
    LightVec dir;
    LightVec color;
    int flags;
    int id;
    float impact;
    float range;
} WorkLight;

/* GlobalLightWork.flags */
#define GLOBAL_LIGHT_SPHERE 1
#define GLOBAL_LIGHT_BOX 2
#define GLOBAL_LIGHT_AMBIENT 4 /* has its own ambient colour */
#define GLOBAL_LIGHT_DISTANT 0x38
#define GLOBAL_LIGHT_KIND 0x3C
#define GLOBAL_LIGHT_READY 0x600
#define GLOBAL_LIGHT_UPDATED 0x10000
#define GLOBAL_LIGHT_ENVELOPE 0x20000

/* A global light object's work, behind its 0x20-byte object header. */
typedef struct {
    DistantLight distant[3];
    LightVec pos;
    LightVec rot;
    LightVec inRange;
    LightVec outRange;
    LightVec ambient;
    int flags;
    int unk114;
    float distanceLimit; /* squared distance beyond which the light is skipped */
    float rate;
    int distantNum;
    int unk124;
    float distance; /* squared, from the lit object */
    float ambientPower;
    float ambientAbsBrightness;
    float priority; /* lights are blended smallest first */
    float weight;
    float strength;
    float ambientBrightness;
    int available;
    char pad148[8];
} GlobalLightWork;

/* The parameters of a script's light update; they follow a 0x10-byte header. */
typedef struct {
    LightVec pos;
    LightVec rot;
    LightVec size;
    float strength;
} GlobalLightRangeParam;

typedef struct {
    LightVec color;
    char pad10[0x14];
    float power;
} GlobalLightAmbientParam;

typedef struct {
    LightVec dir;
    float power;
    int id;
    float color[3];
} GlobalLightDistantParam;

/* The parameters behind the header of a light update. */
#define LIGHT_UPDATE_PARAM(type, update) ((type *)((char *)(update) + 0x10))

/* Per-object lighting work for ExecGlobalLightMan. */
typedef struct {
    char pad0[0xB0];
    s128 inverse[4];
    GlobalLightWork ambient; /* the stage's default light */
    GlobalLightWork out;     /* the blended result */
    DistantLight saved[3];   /* ambient's distant lights, restored afterwards */
    WorkLight work[3];
    int count;
    char pad514[0x1C];
    int workNum; /* 0x530 */
    WorkLight *activeWork[3];
    GlobalLightWork *selected[0x21];
    GlobalLightWork *list[1];
} GlobalLightContext;

/* A light's definition in an animation. */
typedef struct {
    char pad0[0x24];
    int id;
} GlobalLightDef;

typedef struct {
    s128 pos;
    char pad10[8];
    int mode;
} LitObject;

void DeleteGlobalLight(GlobalLightWork *target);
void GlobalLightConsistencyWorkGrp(void *arg);
int ExecGlobalLightMan(LitObject *obj, GlobalLightContext *gl);
GlobalLightWork *GetGlobalLightClass(u8 *obj);
void SetGlobalLightAvailable(GlobalLightWork *w, int available);
void deleteGlobalLightObj(void);
void ForceDelGlobalLighObj(u8 *obj);
float GlobalLightCalcOutSideParam(GlobalLightWork *w);
void ForceGlobalLightFlagEnvelope(GlobalLightWork *w);
int IsEnvelopeGlobalLightType(GlobalLightWork *w);
void SetColorParamAmbientLight(GlobalLightWork *w, GlobalLightAmbientParam *param);
void UpdateGlobalLightInRange(GlobalLightWork *w, void *update);
void UpdateGlobalLightOutRange(GlobalLightWork *w, void *update);
void UpdateGlobalLightAmbient(GlobalLightWork *w, void *update);
void UpdateGlobalLightDistant(GlobalLightWork *w, void *update);
int IsEnvelopeDistantLightType(GlobalLightWork *w, GlobalLightDef *def);
int globalLightCalcLightNum(GlobalLightWork *w, int type);
void CalcColorParamDistantLight(DistantLight *light);
void CalcColorParamAmbientLight(GlobalLightWork *w);
void SetWorkFromGlobalLight(GlobalLightContext *gl);

/* src/xff/MANAGER/worklight.c */
WorkLight *GetNextWorkLightClass(GlobalLightContext *gl);
WorkLight *GetImpactWorstWorkLightClass(GlobalLightContext *gl);
void GetDirColorFromWorkLight(s128 *dir, void *color, WorkLight *light);

#endif /* MANAGER_GLOBALLIGHT_H */
