#ifndef GAMECORE_SMALL_BAT_H
#define GAMECORE_SMALL_BAT_H

#include "common.h"

typedef union { s128 q; float f[4]; int i[4]; } Vec4;

/* 32-byte path point copied whole */
typedef struct { int i[8]; } __attribute__((aligned(8))) Pass;

typedef struct {
    char pad0[0x34];
    float maxDist;
    char pad38[0x40 - 0x38];
    float minAngle;
    float maxAngle;
} BatStepParam;

typedef struct {
    char pad0[0x20];
    BatStepParam *param;
    char pad24[0xE0 - 0x24];
    float dist;
    char padE4[0x198 - 0xE4];
    int state;
    char pad19C[0x1A4 - 0x19C];
    int next;
    char pad1A8[0x1AC - 0x1A8];
    int kind;
    char pad1B0[0x1B8 - 0x1B0];
    float time;
    float limit;
    char pad1C0[0x240 - 0x1C0];
    Vec4 plane;
    char pad250[0x26C - 0x250];
    int busy;
} BatStep;

typedef struct {
    char p0[0x48];
    float x;
    float z;
} BatPos;

typedef struct {
    char p0[0x20];
    BatPos *pos;
    char p24[0x278 - 0x24];
    void *path;
    int p27C;
    char kite[4];
    int route;
} BatObj;

typedef struct {
    char pad[0x2C];
    int layout;
    char pad30[0x4];
} AnimalType;

typedef struct {
    char pad[0x10];
    AnimalType *types;
} AnimalTypeTable;

typedef struct {
    char pad[0x20];
    char pos[0x10];
    float f30;
    short type;
    char pad36[0xA];
    float f40;
    char pad44[0xC];
    short s50;
    short s52;
} SObjNode;

typedef union { int i; short s; } IS;

extern char rootPtn[];
typedef struct { char pad[0x190]; float dt; } BatGcGlobal;
extern BatGcGlobal gcGlobalVar;
extern Vec4 ZeroVector, XUnitVector, YUnitVector, ZUnitVector, YUnitVectorInv;
extern float All1Vector[];
extern int *DldSysUndefSymbol;
extern int ControlMode_BAT_DEFAULT;
extern int ControlMode_BAT_FLY;
extern int ControlMode_BAT_DEATH;
extern char *ScriptCtrlDef_SCRFly;
extern char *ScriptCtrlDef_SCRStop;
extern char *ScriptCtrlDef_SCRDeath;
extern AnimalTypeTable SH_SmallAnimalTypeDEFAULT;

extern void *isysGetThisSubThread(void);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern char *GetScriptCharacterClass(int);
extern char *GetScriptClass(void *);
extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern Vec4 *GetCollisionDBPlane(void *);
extern SObjNode *getSObjNode(void *);
extern char *getEditWorkInitData(int);
extern void *SCRGetFirstObj(void *);
extern char *_SCRMallocAlign(int, int, int);
extern int iosCreatePartition(void *, int);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void iosAbsVector(void *, void *);
extern float iosGetRandom(void);
extern float iosGetSinf(float);
extern float iosGetCosf(float);
extern float iosGetASinfExact(float);
extern float iosGetACosfExact(float);
extern void scrRun(void);
extern void scrRunM(int);
extern void SetQuaternionByCosineAxisRotateVWithNoRegularize(float *, float, Vec4 *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern char *AI_GetCurMotionKind(void *);
extern float AI_GetTimeOfCurrMotion(void *, float);
extern int AI_CheckDamage_Bow(int, int);
extern int AI_CheckDamage_Sword(int, int);
extern int AI_CheckDamage_SoundBow(int, int);
extern int AI_CheckDamage_Impact(int, int);
extern float AI_GetAccelA(float, float, float, float);
extern float AI_GetAccelB(float, float, float, float);
extern float AI_GetVelocity2(float, float, float, float);
extern int AI_UpdateVelocity(float *, float, float);
extern int AI_GetSideSignalFromDirLev(void *, void *);
extern float AI_GetRotVelocity(float, float, float, float);
extern void AI_GetSmallAnimalAIParam(void *, void *, void *, void *, void *, void *);
extern void AI_InitAnimalWork(void *, int);
extern void AI_InitAnimalOptimize(void *);
extern void AI_UpdateLeaderPathWork(int, void *);
extern void AI_UpdateChildPathWork(void *);
extern void AI_OptFloatFrameSample(void *, void *);
extern void setDataHeaderFromAreaIdx(int);
extern void createUserPathWork(void *, void *, int, float, float);
extern void setStabilizeYPathWork(void *, int);
extern void setUserPathMode(void *, int);
extern void Kite_InitKitePathWork(void *, void *, float, float);
extern void Kite_SetAnimalID_KitePathWork(void *, int);
extern void Kite_SucceedKitePathWork(void *, void *);
extern void Kite_InitKitePathPoint(void *);
extern void Kite_InitEventCheck(void *);
extern void Kite_StartEventCheck(void *, int);
extern void Kite_EndEventCheck(char *);
extern void Kite_ResetEventFrameCheck(void *);
extern void Kite_GetPassageWork(void *, int, void *, void *, int);
extern void Kite_SetAnimalLayout(void *, void *, float, float, float);
extern void SetCharacterObjCollisionProcFlag(void *, int);
extern void SetLayoutObjAccessSwitch(void *, int);
extern void SetScriptObjDeleteCallBackFunc(void *, void (*)(void), void *);
extern void SCRSetCharaMotionPlaySpeedRatioDirect(void *, float);
extern void SCRCharaTurnDirectInput(void *, float);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);

/* A small bat's work area. xNNN fields are not understood yet. */
typedef struct SmallBat {
    float x000;
    int x004;
    int x008;
    float x00C;
    char pad010[0x4];
    char x14[0xC];
    char *x020;
    void *x24;
    int x028;
    int x02C;
    char *x030;
    int x034;
    char pad038[0x8];
    Vec4 x040;
    char pad050[0x50];
    char x0A0[0x20];
    char xC0[0x20];
    float xE0;
    char pad0E4[0x1C];
    char x100[0x20];
    char x120[0x20];
    char x140[0x20];
    char x160[0x10];
    char x170[0x10];
    char x180[0x10];
    int x190;
    int x194;
    int x198;
    int x19C;
    int x1A0;
    int x1A4;
    int x1A8;
    int x1AC;
    int x1B0;
    int x1B4;
    float x1B8;
    float x1BC;
    float x1C0;
    float x1C4;
    float x1C8;
    float x1CC;
    float x1D0;
    char pad1D4[0xC];
    char x1E0[0x10];
    char x1F0[0x10];
    char x200[0x10];
    Vec4 x210;
    char x220[0x4];
    char x224[0x4];
    char x228[0x8];
    int x230;
    float x234;
    char pad238[0x8];
    char x240[0x10];
    Vec4 x250;
    float x260;
    float x264;
    float x268;
    int x26C;
    int x270;
    int x274;
    char *x278;
    char pad27C[0x4];
    char x280[0x4];
    int x284;
    char pad288[0x8];
    char x290[0x20];
    char x2B0[0x60];
    char x310[0x20];
    char x330[0x20];
    Vec4 x350;
    char pad360[0xC];
    int x36C;
    char pad370[0x10];
    char x380[0x110];
    int x490;
    int x494;
    char pad498[0x8];
    Vec4 x4A0;
    char x4B0[0x10];
    char x4C0[0x10];
    Vec4 x4D0;
    char x4E0[0x10];
    Vec4 x4F0;
    int x500;
    int x504;
    char pad508[0x8];
    char x510[0x10];
    int x520;
    int x524;
    char pad528[0x8];
    char x530[0x10];
    int x540;
    char pad544[0xC];
    char x550[0x10];
    int x560;
    char pad564[0xC];
    char x570[0x20];
    char x590[0x10];
} SmallBat;

void AI_GetYRotQuaternionFromVector(float *quaternion, Vec4 *vector);
void nico_SmallBatStart(void);

#endif /* GAMECORE_SMALL_BAT_H */
