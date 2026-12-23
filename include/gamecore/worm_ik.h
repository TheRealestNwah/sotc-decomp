#ifndef GAMECORE_WORM_IK_H
#define GAMECORE_WORM_IK_H

#include "port.h"
#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef float V4[4] __attribute__((aligned(16)));

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) F4;

/* One IK joint's dynamics. */
typedef struct {
    Vec4 direction;
    Vec4 position;
    Vec4 velocity;
    Vec4 target;
    float parameter; /* turn limit */
} WormNode;

/* The head's path: a ring of 32 nodes. */
typedef struct {
    Vec4 pos;
    Vec4 dir;
    Vec4 tangent;
} TrailNode;

typedef struct {
    TrailNode node[32];
    float len; /* node spacing */
    int idx;
    int cur;
    signed char full; /* set: fill the whole ring with the next pose */
    signed char fresh[32];
} Trail;

typedef struct {
    float f0;
    float f4;
    float f8;
    float fC;
    float f10;
    float f14;
    int n18;
} Spring;

typedef struct {
    WormNode node[32];
    int attainX; /* 0xA00 */
    char padA04[0xC];
    Vec4 attainVector; /* 0xA10 */
    Vec4 rot[32];      /* 0xA20 */
    Vec4 lastPos[32];  /* 0xC20 */
    float f[32];       /* 0xE20 */
    signed char a[32]; /* 0xEA0 */
    signed char b[32]; /* 0xEC0 */
    signed char c[32]; /* 0xEE0 */
    Spring seg[32];    /* 0xF00 */
    float bounceRate;    /* 0x1280 */
    float gravity;      /* 0x1284 */
    float bounceRatio;  /* 0x1288 */
    float bankInterpSec; /* 0x128C */
    float length;        /* 0x1290 */
    int count;           /* 0x1294: joint count */
    signed char unk1298;
    signed char unk1299;
    signed char unk129A;
    signed char unk129B;
    char pad129C[0x4];
    Trail trail; /* 0x12A0 */
} WormWork;

typedef struct {
    char pad0[8];
    char (*mtx)[0x40];
} BaseMotion;

/* The motion system's argument to the worm node callbacks. */
typedef struct {
    int id;
    Vec4 *rot;
    char (*mtx)[0x40];
    void *xC;
    BaseMotion *motion;
    int idx;
    char pad18[0xB4 - 0x18];
    int xB4;
    int xB8;
} WormCtrl;

typedef struct {
    char pad0[0x190];
    float f190;
    float f194;
    char pad198[0xA0];
    char col238[0x10];
} GcGlobal;

extern int D_0017B8C8;
extern int D_0017B8CC;
extern Vec4 B_001A5B50;
extern Vec4 ZeroVector;
extern Vec4 YUnitVector;
extern Vec4 ZUnitVector;
extern GcGlobal gcGlobalVar;

extern void *memset(void *, int, unsigned int);
extern EE_LONG *GetCollisionDBAttributeAdr(void *);
extern float iosFloatModulo(float, float);
extern char *GetSCRCharaAIWorkPtr(int);
extern char *GetCharacterClass(int);
extern char *GetLayoutClass(int);
extern float getRatioFromInterp(float, float);
extern float getValueInterp(float, float, float, float);
extern void GetEulerYXZFromQuaternion(void *, void *);
extern void GetQuaternionByEulerYXZ(void *, float, float, float);
extern void GetQuaternionByAxisDirZX(void *, void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(float *, float *, float *, float *);
extern void DivQuaternion(float *, float *, float *);
extern short GetLimitationQuaternion(float *, float *, float);
extern void GetMotionMatrix(int, int, int, int, int, int);
extern void GetMotionMatrixOfTargetFromRoot(void *, void *, void *, void *, int, int, int);
extern void GetMotionMatrixOfTargetFromParent(void *, void *, void *, void *, int, int, int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, int (*)(void *), int);
extern int SlideCollisionFinder4DCB(void *, void *, void *, void *, int, int (*)(void *), int, float, float);
extern void charrootdyn_getCollisionDB(void *, void *, int, void *, void *, float, int);

void ReflectIK_initWormDynamics(WormNode *work, Vec4 *position, Vec4 *direction, Vec4 *target, float parameter);
void initWormIKWork(int obj, float k);
void nico_calcWormGenealogicalNodeHeadBase(WormCtrl *m);
void nico_restartWormGenealogicalNodeFromOtherIK(WormCtrl *ctrl);
void nico_calcWormGenealogicalNodeNextBase(WormCtrl *ctrl);
void nico_calcWormGenealogicalNodeHead(WormCtrl *arg);
void nico_calcWormGenealogicalNodeTailBase(WormCtrl *ctrl);
void nico_calcWormGenealogicalNodeDownHead(WormCtrl *ctrl);
void nico_calcWormGenealogicalNodeDownNext(WormCtrl *arg);
void *getWormIKWork(int actor);
void setWormIKBoundDynamics(WormWork *w, float f1, float f2, float f3);
void setWormIKNodeLimit(WormWork *w, float limit);
void setWormIKBankInterpSec(WormWork *w, float sec);
void setWormIKAttainXVector(WormWork *w, Vec4 *v);
int coliJudgeNotWater(void *collision);
void nico_restartWormGenealogicalNodeFromDemo(WormCtrl *ctrl);
void nico_calcWormGenealogicalNodeNext(WormCtrl *arg);
void nico_calcWormGenealogicalNodeTail(WormCtrl *a);
void nico_calcWormGenealogicalNodeDownTail(WormCtrl *a);
void nico_calcWormGenealogicalNodeDownNextLast(WormCtrl *arg);

#endif /* GAMECORE_WORM_IK_H */
