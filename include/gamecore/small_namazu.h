#ifndef GAMECORE_SMALL_NAMAZU_H
#define GAMECORE_SMALL_NAMAZU_H

#include "gamecore/small_manager.h"

/* The catfish (namazu) small creature's AI thread. */

/* AI parameters (work + 0x64). */
typedef struct {
    char pad0[0x14];
    float x14;
    float x18;
    float x1C;
    float x20;
    char pad24[0x30 - 0x24];
    float x30;
    char pad34[0x3C - 0x34];
    float x3C;
    float x40;
    float x44;
    float x48;
    char pad4C[0x50 - 0x4C];
    float x50;
    char pad54[0x94 - 0x54];
    float x94;
    float x98;
    float x9C;
    float xA0;
    float xA4;
} AIParam;

/* A small creature's AI work area. */
typedef struct {
    char pad000[0xC];
    int xC;
    char pad010[0x4];
    char x14[0x50];
    AIParam *param;
    char pad068[0x8];
    char x70[0x18];
    float x88;
    char pad08C[0x24];
    float xB0;
    char pad0B4[0x8];
    float xBC;
    char pad0C0[0x10];
    char xD0[0x18];
    float xE8;
    char pad0EC[0x28];
    float x114;
    char pad118[0x8];
    float x120;
    char pad124[0xC];
    Vec4 x130;
    Vec4 x140;
    int x150;
    int x154;
    int x158;
    int x15C;
    int x160;
    int x164;
    int x168;
    int x16C;
    int x170;
    int x174;
    int x178;
    int x17C;
    float x180;
    float x184;
    float x188;
    float x18C;
    float x190;
    float x194;
    char x198[0x4];
    float x19C;
    float x1A0;
    float x1A4;
    char pad1A8[0x8];
    char x1B0[0x10];
    Vec4 x1C0;
    char x1D0[0x20];
    Vec4 x1F0;
    char x200[0x10];
    float x210;
    float x214;
    float x218;
    char pad21C[0x4];
    float x220;
    float x224;
    float x228;
    char pad22C[0x4];
    float x230;
    float x234;
    float x238;
    float x23C;
    int x240;
    int x244;
    int x248;
    float x24C;
    char pad250[0x10];
    float x260;
    float x264;
    int x268;
    float x26C;
    char x270[0x10];
    char x280[0x10];
    char x290[0x10];
    float x2A0;
    float x2A4;
    float x2A8;
    float x2AC;
    char pad2B0[0x38];
    float x2E8;
    float x2EC;
    float x2F0;
    int x2F4;
    float x2F8;
    float x2FC;
    float x300;
    int x304;
    char pad308[0x8];
} SmallWork;

typedef struct {
    int pad0;
    int status;
} ScriptCtrlDef;

extern s128 ZeroVector;
extern char XUnitVector[], IdentityQuaternion[];
extern Vec4 YUnitVector, YUnitVectorInv;
extern float RO_001801CC;
extern int ControlMode_NAMAZU_DEFAULT, ControlMode_NAMAZU_MOVE, ControlMode_NAMAZU_TURN, ControlMode_NAMAZU_DEATH;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStop;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoF;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRFastL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRFastR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRDeath;
extern Vec4 *GetCollisionDBPlane(void *);
extern char *GetCharacterClass(int);
extern char *GetScriptCharacterClass(int);
extern char *GetScriptClass(int);
extern char *SCRGetFirstObj(void *);
extern char *_SCRMallocAlign(char *, int, int);
extern char *getEditWorkInitData(int);
extern float AI_GetAccelA(float, float, float, float);
extern float AI_GetAccelA_at0(float, float, float);
extern float AI_GetAccelB(float, float, float, float);
extern float AI_GetAccelB_at0(float, float, float);
extern float AI_GetTimeOfCurrMotion(void *, float);
extern float iosGetRandom(void);
extern int AI_CheckDamage_Bow(int, int);
extern int AI_CheckDamage_Impact(int, int);
extern int AI_CheckDamage_SoundBow(int, int);
extern int AI_PlayerParentFlag(int, int);
extern int iosCreatePartition(void *, int);
extern int isysGetThisSubThread(void);
extern void AI_GetMotionBasicVelocity(void *, void *, float);
extern void AI_GetRandomVelocity(float *, void *, void *, float, float, float, float);
extern void AI_GetSmallAnimalAIParam(void *, void *, void *, void *, void *, void *);
extern void AI_InitAnimalOptimize(char *);
extern void AI_InitAnimalWork(char *, int);
extern int AI_UpdateVelocity(void *, float, float);
extern void CharaCtrlResetAllScriptCtrlStatus(int);
extern void CharaCtrlResetCtrlStatus(int);
extern void CharaCtrlSetScriptCtrlStatus(int, int);
extern void GAMEUTIL_get_object_scale(char *, int);
extern void SCRCharaTurnDirectInput(int, float);
extern void SCRSetCharaMotionPlaySpeedRatioDirect(int, float);
extern void SetCharacterObjCollisionProcFlag(void *, int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void isysJumpSubThread(void (*)(void), int);
extern void scrRun(void);
extern void scrRunM(int);
extern volatile unsigned char AI_OptFloatFrameSample(int, void *);

void nico_SmallNamazuStart(void);

#endif /* GAMECORE_SMALL_NAMAZU_H */
