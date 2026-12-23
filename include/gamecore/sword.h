#ifndef GAMECORE_SWORD_H
#define GAMECORE_SWORD_H

typedef struct GameObj GameObj;

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));

typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

/* The sword's transform: position, then its direction at 0xB0. */
typedef struct {
    sceVu0FVECTOR pos;
    char pad10[0xA0];
    sceVu0FVECTOR dir;
} SwordMatrix;

typedef struct SpriteMenuObjDef SpriteMenuObjDef;

typedef struct {
    char pad0[0xC];
    float f0C;
    char pad10[0xC];
    float f1C;
    char pad20[0x20];
} ParticleParam;

typedef unsigned int u_long128 __attribute__((mode(TI)));

/* Collision query for the sword's glow: filled in by glowQueryCallBack. */
typedef struct {
    int a;
    int b;
} SwordCollisionId;

typedef struct {
    u_long128 pos;
    float dist;
    int hit;
    int pad18;
    float power;
    unsigned long attr;
    int part;
    char pad2C[4];
    /* Passed on as a vector: trigger flag and weak-point index as ints,
       then the part's two damage values. */
    sceVu0FVECTOR hitPos;
    char geometry[0x50];
    SwordCollisionId col;
    char pad98[0x38];
} SwordGlowQuery;

typedef struct {
    char pad0[0x178];
    float time;
    char pad17C[0x1AC - 0x17C];
    int pause;
    char pad1B0[0x258 - 0x1B0];
    char colGroup[0x2B0 - 0x258];
    char playerList[0x360 - 0x2B0];
    u_long128 cameraDir;
} GcGlobalVar;

typedef struct {
    int values[11];
} SwordSheets;

/* The original reuses the sheet initializer's scratch space for rotations. */
typedef union {
    SwordSheets initial;
    struct {
        sceVu0FVECTOR line;
        sceVu0FVECTOR z;
        sceVu0FVECTOR pad20;
        sceVu0FVECTOR y;
    } rotations;
} SwordScratch;

typedef struct {
    u_long128 pos;
    float dist;
    int hit;
    float planeDot;
    float power;
    unsigned long attr;
    int part;
    char pad2C[4];
    /* Trigger flag and weak-point index as ints, then two damage values. */
    sceVu0FVECTOR target;
    char geometry[0x50];
    int surface[2];
    char pad98[0x18];
    sceVu0FVECTOR dir;
    float bestDot;
    char padC4[0xC];
} SwordBeamQuery;

/* A glow reaction on something the sword hits. */
typedef struct {
    int active;
    float target;
    float value;
    float time;
    char geometry[0x50];
    struct {
        int id;
        char *emitter;
    } emitters[2];
} SwordReaction;

/* Character collision fields used by the sword ray. */
typedef struct {
    char pad0[0x370];
    short collisionIndex;
    char pad372[0xE38 - 0x372];
    int *attributes;
} SwordCharacterCollision;

typedef union {
    u_long128 q;
    struct {
        float x, y, z, w;
    } v;
} SwordVec;

typedef struct {
    char pad0[0x144];
    struct {
        char pad0[0x260];
        unsigned long flags;
    } *info;
} SwordHitLayout;

typedef struct {
    char pad0[0xC0];
    char geometry[0x124 - 0xC0];
    int hasGeometry;
    char pad128[0x158 - 0x128];
    sceVu0FVECTOR *matrix;
} SwordLayout;

typedef sceVu0FVECTOR sceVu0FMATRIX[4];

typedef struct {
    char pad0[0x90];
    sceVu0FVECTOR scale;
    char padA0[0x15C - 0xA0];
    sceVu0FVECTOR *blurMatrix;
    char pad160[0x168 - 0x160];
    sceVu0FVECTOR *matrix;
    sceVu0FVECTOR *worldMatrix;
} WeaponLayout;

void BossSprStatusBegin(void);
void BossSprStatusEnd(void);
void nico_swordstart(void);
void CancelSwordEffect(void);
void DispWithSwordBlur(GameObj *weapon, GameObj *holder);
void DispWithTorchBlur(GameObj *weapon, GameObj *holder);
int CheckSwordIndicateAimPoint(GameObj *obj);
long GetSwordFlareHitPlaneAttribute(void);
float *getMinAmbient(void);
float *getMaxAmbient(void);
float *getMinAmbientLine(void);
float *getMaxAmbientLine(void);
float *getMinAngle(void);
float *getMaxAngle(void);
float *getMaxLineAngle(void);
float *getMinAmbientWeak(void);
float *getMaxAmbientWeak(void);
float *getMinAmbientLineWeak(void);
float *getMaxAmbientLineWeak(void);
float *getMinAngleWeak(void);
float *getMaxAngleWeak(void);
float *getMaxLineAngleWeak(void);
float *getMaxFogMulVal(void);
float *getFogChangeSpeed(void);
float *getSwordLineWidthMax(void);
float *getSwordLineChangeSpeed(void);
float *getSwordLlineChangeThreshold(void);
float *getBossHPRatioBase(void);
float *getSwordGlowDistMin(void);
float *getSwordGlowDistMax(void);
float *getCollisionGlowSpeed(void);
float *getCollisionGlowTime(void);
float *getCollisionPosOffset(void);
void checkChangeWeaponTypeSwordToOther(int from, int to);
void SCRDirectionalArrowBegin(GameObj *obj);
void SCRDirectionalArrowEnd(GameObj *obj);

#endif /* GAMECORE_SWORD_H */
