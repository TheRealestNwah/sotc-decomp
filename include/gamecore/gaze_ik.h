#ifndef GAMECORE_GAZE_IK_H
#define GAMECORE_GAZE_IK_H

#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 r[4];
} Mat;

typedef float V4[4] __attribute__((aligned(16)));

#define Q(x) (*(s128 *)(x))

typedef struct {
    char pad0[0x10];
    Vec4 pos;
    Vec4 q;
    char pad30[8];
    int parent;
    int pad3C;
} Node;

typedef struct {
    char pad0[0x30];
    int parent;
    char pad34[0xC];
} OptNode;

typedef struct {
    int pad0[2];
    Node *nodes;
    int padC[6];
    OptNode *opts;
} Skel;

typedef struct {
    int obj;
    int arg4;
    int arg8;
    int argC;
    Skel *sk;
    int idx;
    unsigned int *h;
    char pad1C[0xB4 - 0x1C];
    int argB4;
    int argB8;
} GazeIK;

typedef struct {
    Vec4 pos;
    Vec4 q10;
    Vec4 q20;
    int enable;
    float s34;
    float s38;
    float s3C;
    float yawLimit;
    char pad44[0xC];
    Vec4 dir50;
    int mode;
    int prevAll;
    int active;
    int moving;
    float f70;
    float f74;
    char pad78[8];
    Vec4 q80;
    float timer;
    int f94;
    float f98;
    char pad9C[4];
    Vec4 qA0;
    int fB0;
    char padB4[8];
    float *info;
} GazeWork;

typedef struct {
    char pad0[0x10];
    int a;
    int c;
    int b;
    char pad1C[4];
} BuriesIKNode;

typedef struct {
    int nodes;
    int n;
} BuriesIKWork;

extern int DldSysUndefSymbol;
extern Vec4 IdentityQuaternion;
extern Vec4 ZUnitVector;
extern float chkTime2Int;
extern char gcGlobalVar[];

#define GC_DT (*(float *)(gcGlobalVar + 0x190))
#define D2R 0.0174532924f

extern char *GetCharacterClass(int);
extern char *GetLayoutClass(int);
extern int GetCharacterClassInitParamNbOptionNodes(void *);
extern void SetCharacterClassGazeAdditionChannelInfo(void *chr, unsigned int *channel, float x, float y);
extern void GetMotionMatrix(int, int, int, int, int, int);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void ExchangeLWQuaternion(void *, void *);
extern void GetCharacterClassOptionNodeLocalQuaternionPos(void *, void *, void *, int, int);
extern void GetQuaternionByAxisDirZYExact(void *, void *, void *);
extern float GetTurnYAngleFromGlobalDir(void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern void adjustQuaternionYXZForLimit2(void *, void *, float, float, float, float);
extern float getRatioFromInterp(float, float);
extern float iosGetCosf(float);
extern float iosGetACosfExact(float);
extern float adjustAnglePI(float);
extern void SetQuaternionByAxisRotateVExact(void *, void *, float);
extern void calcMoveQuaternion(void *, void *, void *, float);
extern void GetAdjustQuaternion(void *, void *, float);
extern void GetLimitationQuaternion(void *, void *, float);
extern void getTurnAndPitchFromDir(void *, float *, float *);
extern int func_00127A48(int, char *);
extern void func_00127AC8(float *, void *, float *, int, char *);

void initBuriesIKWork(void *obj, void *param, BuriesIKWork *w);
void nico_gazeHeadIK4(GazeIK *w);
void setRatioGazeIKWork(char *p, float x, float y, float z);
void setGoingAngleGazeIKWork(char *p, float a);
void setGazeDirGazeIKWork(char *p, s128 *v);
void setSubParamGazeIKWork(char *p, float *info);
void setGazeModeGazeIKWork(char *p, int a);
void setExecRootQuatGazeIKWork(char *p, int a);
void setExecGazeIKWork(char *p, int a);
void updateGazeIKWork(char *p, s128 *target);

#endif /* GAMECORE_GAZE_IK_H */
