#ifndef GAMECORE_LEO_BOSS_H
#define GAMECORE_LEO_BOSS_H

#include "script_ctrl_def.h"
#include "script_class.h"
#include "gc_global.h"
#include "common.h"
#include "stage_layout.h"

typedef union {
    struct {
        float x, y, z, w;
    };
    s128 q;
} Vec;

extern char rootPtn[];
extern Vec ZUnitVector;
extern Vec YUnitVector;
extern int *ScrParam_leoTorchLimit;
extern ScriptCtrlDef *ScriptCtrlDef_SCRLeoTorchFinish;
extern ScriptCtrlDef *ScriptCtrlDef_SCRTorchRebirth;
extern int SkelFocusDef_LEO_NECK_A;
extern int SkelFocusDef_LEO_CHEST;
extern int SkelFocusDef_LEO_WAIST;
extern int SkelFocusDef_LEO_TAIL_A;
extern int ScriptAnimationObjDef_LEO_ARMER0;
extern int ScriptAnimationObjDef_LEO_ARMER1;
extern int ScriptAnimationObjDef_LEO_ARMER2;
extern int ScriptAnimationObjDef_LEO_ARMER3;
extern StageLayout *StageLayout_LEO_TORCH0;
extern StageLayout *StageLayout_LEO_TORCH1;
extern StageLayout *StageLayout_LEO_TORCH2;
extern StageLayout *StageLayout_LEO_TORCH3;
extern StageLayout *StageLayout_LEO_TORCH0_ANIM;
extern StageLayout *StageLayout_LEO_TORCH1_ANIM;
extern StageLayout *StageLayout_LEO_TORCH2_ANIM;
extern StageLayout *StageLayout_LEO_TORCH3_ANIM;
extern int B_0018AF80;

extern void *isysGetThisSubThread(void);
extern void isysJumpSubThread(void (*)(void), void *);
extern int iosCreatePartition(void *, int);
extern void *SCRGetFirstObj(void *);
extern char *GetLayoutClass(void *);
extern ScriptCharacter *GetScriptCharacterClass(void *);
extern ScriptClass *GetScriptClass(void *);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, int, int, int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, int, void *);
extern void torchAttached(int, float);
extern void *getTorchObj(void *);
extern void torchObjRelease(void *);
extern void scrRunM(int);
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void CharaCtrlSetScriptCtrlStatus(int, int);
extern void updateScriptDataSystem(void *);
extern int _omakeGetFlagChk(int);
extern int _gameFlagChk(int);
extern int nico_GetGeometryPointerAttr(void *);
extern char *_SCRMallocAlign(int, int, int);
extern int SCRGetSizeOfBossWork(void *);
extern int SCRCharaInitBossWork(int, void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern void SetScriptObjDeleteCallBackFunc(void *, void (*)(void), int);
extern void initScriptDataSystem(void *, int);
extern int _SCRSetupLWSWithTargetNodeParent(int, void *, int);
extern void _SCRStartLWS(int, int, int, int);
/* volatile: gives the Original's register choice for the torch loads (permuter find) */
extern volatile int SetLayoutObjAccessSwitch(int, int);

void leoTorch(void);
void nico_leoBossStart(void);

#endif /* GAMECORE_LEO_BOSS_H */
