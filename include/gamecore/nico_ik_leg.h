#ifndef GAMECORE_NICO_IK_LEG_H
#define GAMECORE_NICO_IK_LEG_H

#include "common.h"

typedef float Vec4[4] __attribute__((aligned(16)));

/* The same vector as a union, for the functions that read or copy it as one. */
typedef union {
    s128 q;
    float f[4];
} VecQ;

/* One node of a skeleton. */
typedef struct {
    Vec4 pad0;
    Vec4 pos;
    Vec4 quat;
    int child;
    int sibling;
    int parent;
    int pad3C;
} SkeletonNode;

/* A point fixed to a node, such as the tip of a foot. */
typedef struct {
    Vec4 pad0;
    Vec4 pos;
    Vec4 quat;
    int parent;
    char pad34[0xC];
} OptionNode;

typedef struct {
    int pad0;
    int nodeCount;
    SkeletonNode *nodes;
    char padC[0x14];
    int optionCount; /* 0x20 */
    OptionNode *options;
} Skeleton;

/* What an IK callback gets: the character, its quaternions and matrices, and the node to solve. */
typedef struct {
    int obj;
    Vec4 *quats;
    Vec4 (*matrices)[4];
    Vec4 *baseQuats;
    Skeleton *skeleton;
    int node;
    unsigned int *ref; /* reference to the callback's parameters */
    char pad1C[4];
    Vec4 dir;
    Vec4 world[4];
    Vec4 inv[4];
    char padB0[4];
    int matA;
    int matB;
} IkLegWork;

/* Parameters of a foot, resolved from IkLegWork.ref. */
typedef struct {
    short id;
    signed int direct : 1;
    signed int toolQuat : 1;
    signed int land : 1;
    signed int arc : 1;
    float step;
    int mode;
    float near;
    float far;
    float turnTime;
    float moveTime;
    float holdTime;
    float slip;
    char pad24[4];
    float maxAngle;
    char pad2C[4];
    float swingTime;
    float swing;
    float swingRate;
    unsigned int motion;
    unsigned int effect; /* 0x40: played when the foot lands */
    float effectOffset[3];
    float effectAngle[3]; /* degrees */
} FootPrm;

/* Parameters of a leg, resolved from IkLegWork.ref. */
typedef struct {
    char pad0[0x1C];
    float blendTime; /* 0x1C */
    int pad20;
    int invert; /* 0x24: bends the other way */
    int pad28;
    float untwist; /* 0x2C: percent */
} LegPrm;

/* The curve a foot follows from one step to the next. */
typedef struct {
    Vec4 p0;
    Vec4 t0;
    Vec4 t1;
    Vec4 p1;
    float len;
    char pad44[0xC];
} FootArc;

/* State of one foot, at character class offset 0x31C. */
typedef struct {
    char geo[0x40];
    Vec4 ground;
    Vec4 hold;
    char pad60[0x10];
    Vec4 rot;
    Vec4 plane;
    Vec4 nodeQuat;
    Vec4 turn;
    float left;
    float swing;
    float slip;
    float time;
    float angle;
    signed char locked;
    signed char hit;
    char padC6[0xA];
} FootWork;

/* A foot pinned to a target by script, at character class offset 0x1110. */
typedef struct {
    VecQ pos;
    VecQ dir;
    VecQ target;
    int node;
    float weight;
    float time;
    int flag;
} PinAttackIK;

/* A collision hit: a geometry pointer with the hit position. */
typedef struct {
    char pad00[0x40];
    VecQ pos;
} HitGeo;

typedef struct {
    long b[0xC];
} VolInfo;

void SCRBossDebugDeath(void *character);
void SCRMammothBreaksWall(void *character);
int character_ikcolsearch(void *out, int mode, float *base, float *dir, float *pos, float *mtx, float *inv, int direct,
                          float near, float far, void *db);
void nico_IK_footPosCalc(IkLegWork *f);
void nico_IK_footPosCalcLeafDirectConnect(IkLegWork *f);
void nico_IK_footPosCalc_AimPositionXZ(IkLegWork *f);
void nico_IK_footPosCalcLeafDirectConnect_AimPositionXZ(IkLegWork *f);
void nico_IK_legGetLower(IkLegWork *leg);
void nico_IK_legCalcAndSetUpper(IkLegWork *leg);
void nico_IK_legSetLower(IkLegWork *leg);
void nico_IK_legSetLowerFit(IkLegWork *leg);
void nico_neckFitToParentInvDirIK(IkLegWork *w);
int character_ikcolattrfilter(void *surface);
int getPinAttackIKWorkSize(void *character);
void initPinAttackIKWork(void *object, void *arg1, PinAttackIK *ik);
void SCRSetCharacterObjPinAttackIKTargetInfo(void *object, int index, const VecQ *target,
                                             const unsigned int *targetObject, int flags);
void GetVolumeClippedTargetPos(s128 *out, int obj, unsigned int *ref, s128 *pos);
void nico_IK_getParentPoint(IkLegWork *w);
void nico_IK_getAddSubPosition(float *out, IkLegWork *leg, float *v);
void nico_IK_legAddSubPosition(IkLegWork *leg);
void nico_IK_legGetUpper(IkLegWork *leg);
void nico_IK_leafSetWithMotion(void);
void nico_IK_recomputeAll(IkLegWork *w);
void nico_IK_idDetect(IkLegWork *w);
int nico_IK_TargetFromRoot(IkLegWork *w);
void nico_neckFitToParentInvDirIKBankReverse(IkLegWork *w);

#endif /* GAMECORE_NICO_IK_LEG_H */
