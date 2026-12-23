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
    char pad0[0x14];
    char x14[0x50];
    AIParam *param;
    char pad68[0xE8 - 0x68];
    float xE8;
    char padEC[0x120 - 0xEC];
    float x120;
    char pad124[0x150 - 0x124];
    int x150;
    int x154;
    int x158;
    int x15C;
    int x160;
    int x164;
    int x168;
    char pad16C[4];
    int x170;
    char pad174[4];
    int x178;
    int x17C;
    char pad180[4];
    float x184;
    char pad188[4];
    float x18C;
    float x190;
    float x194;
    char pad198[4];
    float x19C;
    char pad1A0[0x210 - 0x1A0];
    float x210;
    float x214;
    float x218;
    char pad21C[4];
    float x220;
    float x224;
    float x228;
    char pad22C[4];
    float x230;
    float x234;
    float x238;
    float x23C;
    char pad240[0x260 - 0x240];
    float x260;
    float x264;
    char pad268[0x2E8 - 0x268];
    float x2E8;
    float x2EC;
    float x2F0;
    char pad2F4[0x304 - 0x2F4];
    int x304;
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
