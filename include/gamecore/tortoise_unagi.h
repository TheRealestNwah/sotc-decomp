#ifndef GAMECORE_TORTOISE_UNAGI_H
#define GAMECORE_TORTOISE_UNAGI_H

#include "port.h"
#include "script_ctrl_work.h"
#include "stage_layout.h"

typedef struct {
    int pad0;
    unsigned int bits;
} NodeDef;

/* Type-based aliasing decides the store order: centre is copied as ints (I4P) so the count load stays
   behind it, the p70/p80 copies and the req[6] float store go through the U4 union so they stay in
   source order, and hit is stored before pos (pos copies hit) in both branches and the retry block. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) V4P;

typedef struct {
    int a[4];
} __attribute__((aligned(8))) I4P;

typedef union {
    s128 q;
    int i[4];
    float f[4];
} U4;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct { long long a, b; } LL2;

typedef union { s128 q; float f[4]; } U;

typedef struct { Vec4 p[5]; } PtList;

typedef union { Vec4 v; s128 q; } U4_t62;

typedef union { s128 q; int i[4]; } QI;

typedef struct {
    int a;
    float b;
    float cur;
    int d;
    void *tex;
    int f;
} TexAnim;

typedef struct {
    char pad[0x5AB0];
    float unk5AB0;
    float unk5AB4;
    float unk5AB8;
    float unk5ABC;
} UnagiWork;

typedef struct { char pad[0x5AC0]; float unk5AC0; float unk5AC4; float unk5AC8; } UnagiWork_t81;

/* The tortoise's AI work. xNNN fields are not understood yet. */
typedef struct KameWork {
    char pad000[0x10];
    char x010[0x407C];
    char *x408C;
    char pad4090[0x120];
    int x41B0;
    char pad41B4[0x4];
    long long x41B8;
    float x41C0;
    int x41C4;
    int x41C8;
    float x41CC;
    int x41D0;
    int x41D4;
    int x41D8;
    int x41DC;
    int x41E0;
    char pad41E4[0x1C];
} KameWork;

/* The unagi's AI work. xNNN fields are not understood yet. */
typedef struct UnagiAIWork {
    char pad000[0x4];
    char x004[0xC];
    char x010[0x3C3C];
    float x3C4C;
    int x3C50;
    char pad3C54[0xCC];
    char x3D20[0x1D60];
    int x5A80;
    int x5A84;
    int x5A88;
    int x5A8C;
    int x5A90;
    int x5A94;
    int x5A98;
    int x5A9C;
    int x5AA0;
    char pad5AA4[0xC];
    float x5AB0;
    float x5AB4;
    float x5AB8;
    float x5ABC;
    float x5AC0;
    float x5AC4;
    float x5AC8;
    int x5ACC;
    char x5AD0[0x20];
    char x5AF0[0x30];
    char x5B20[0x10];
} UnagiAIWork;

extern char rootPtn[];
extern int iosCreatePartition(void *, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern void SetScriptObjDeleteCallBackFunc(void *, void (*)(void), int);
extern void D_000CAA50(void);
extern void *memset(void *, int, unsigned int);
extern float iosGetRandom(void);
extern void iosRotMatrixY(void *, float);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void SCRSetupMissile1(int, void *, void *, int);
extern float getexpressiondatapoint(int, int);
extern void _setRootXYZHPB(int, int, void *, void *, void *, float, float, float, float, float, float);
extern NodeDef *MotRootHeightAdjustNodeDef_KAME_FRONT_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_KAME_FRONT_LEFT;
extern NodeDef *MotRootHeightAdjustNodeDef_KAME_REAR_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_KAME_REAR_LEFT;
extern char gcGlobalVar[];
extern char ZeroPoint[];
extern char RO_00180AC0[];
extern void *DldSysUndefSymbol;
extern int SCRGetCollision(void *, void *, void *, void *);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern void isysAddGroupWithLinkParam(int, void *, int, int);
extern int ColCont2_IsParentObj(void *, void *);
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void scrRunM(int);
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern void D_000CB500(void *character);
extern void D_000CB538(void *character);
extern void D_000CB598(void *character);
extern void GetScriptAnimationSubObjectWithTypeFiltering(int, int, void *, void *);
extern int _gameFlagChk(int);
extern void D_000CB5B8(void *character);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern void setAttainmentPos(void *, void *);
extern long long RO_00180AD0[];
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern void setAttainmentPosAndDir(void *, void *, void *);
extern int ClipCollisionDirectCallBackOneObj(void *, void *, void *, void *, int, int, void *, int);
extern EE_LONG nico_GetGeometryPointerAttr(void *);
extern char *GetScriptAnimationClass(int);
extern int GetWaterSurfacePositionY(float *, float *, void *, float, float);
extern void setDischargeParam(int, void *, float, float);
extern int nico_GetCharacterAttackedGPAttr(int, int);
extern char IdentityQuaternion[];
extern int GameObject_EEL_DISCHARGE;
extern int ScriptAnimationObjDef_EEL_THUNDER_A;
extern int ScriptAnimationObjDef_EEL_THUNDER_B;
extern int ScriptAnimationObjDef_EEL_THUNDER_C;
extern int SkelFocusDef_WORM_HEAD2;
extern int SkelFocusDef_WORM_KUBI4;
extern int SkelFocusDef_WORM_MUNE4;
extern char D_0017B288[];
extern char D_0017B2A0[];
extern char D_0017B2B8[];
extern char D_0017B2D0[];
extern char D_0017B2E8[];
extern char D_0017B300[];
extern void setRotColCheckWormCtrlWork(char *, int);
extern void setObstacleWormCtrlWork(char *, int);
extern void setTypeWormCtrlWork(char *, int);
extern void setRealColJudgeFunc(char *, void *);
extern void getWormIKWork(int);
extern int _SCRSetupLWSWithTargetNodeParent(int, int, int);
extern void _SCRStartLWS(int, int, int, int);
extern void scrRun(void);
extern Vec4 ZDirVector;
extern int CheckCollisionInsideOfSurfaceXZ(void *, void *, void *);
extern int widePathCollisionDirect(void *, void *, void *, float, int, int, int);
extern void execPointListSort(char *, void *, void *);
extern int getNearPoint(char *, int, int *, int *, void *, void *, int, int);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *surface);
extern void dischargeTerm(int);
extern void unloadObj(int);
extern void setSelfColAndNearMinDist(char *, int, float);
extern void setPassageWideRayPathWork(char *, int);
extern void setReductionCosUserPathWork(char *, float);
extern float RO_00180B68;
extern void GAMEUTIL_set_custom_boss_interest_position(s128 *v);
extern void GAMEUTIL_set_auto_get_flag_boss_interest_position(int arg0);

extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern int ColCont2_IsColStatus(void *, long long, long long);
extern char *GetCharacterClass(void *);
extern char *GetDamageClass(void *);
extern char *GetLayoutClass(void *);
extern char *GetSCRCharaAIWorkPtr();
extern char *GetScriptCharacterClass(void *);
extern char *GetScriptClass(void *);
extern int SCRCharaInitBossWork(char *, void *);
extern void SCRGetCharNodePos(void *, void *, int);
extern void *SCRGetFirstObj(void *);
extern int SCRGetSizeOfBossWork(void *);
extern int T_000CBF88(void *, int, int);
extern char *_SCRMallocAlign(char *, int, int);
extern void bootTexAlphaAnim(void *, void *, float, float);
extern float getBossPartsLifeRatio(void *, int);
extern void *getPlayerColCont2(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern void initScriptDataSystem(void *, int);
extern void *isysGetThisSubThread(void);
extern int loadObj(char *, void *, void *, void *, int, int);
extern void updateScriptDataSystem(void *);

#endif /* GAMECORE_TORTOISE_UNAGI_H */
