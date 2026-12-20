#ifndef GAMECORE_TORTOISE_UNAGI_H
#define GAMECORE_TORTOISE_UNAGI_H

typedef int s128 __attribute__((mode(TI)));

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

typedef int u128 __attribute__((mode(TI)));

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

extern char rootPtn[];
extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern char *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern int SCRGetSizeOfBossWork(void *);
extern int SCRCharaInitBossWork(int, void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern char *GetScriptClass(void *);
extern void initScriptDataSystem(void *, int);
extern void SetScriptObjDeleteCallBackFunc(void *, void (*)(void), int);
extern void D_000CAA50(void);
extern char *GetSCRCharaAIWorkPtr(void);
extern void *memset(void *, int, unsigned int);
extern float iosGetRandom(void);
extern void iosRotMatrixY(void *, float);
extern char *GetLayoutClass(int);
extern char *getSCRDataCtrlWork(int);
extern void SCRGetCharNodePos(void *, int, int);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void SCRSetupMissile1(int, void *, void *, int);
extern char *GetCharacterClass(void *);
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
extern char *GetSCRCharaAIWorkPtr_v1(int) __asm__("GetSCRCharaAIWorkPtr");
extern int getPlayerColCont2(int);
extern int ColCont2_IsColStatus(int, int, int);
extern int SCRGetCollision(void *, void *, void *, void *);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern int loadObj(char *, void *, void *, void *, int, int);
extern void isysAddGroupWithLinkParam(int, void *, int, int);
extern int DldSysUndefSymbol_v2 __asm__("DldSysUndefSymbol");
extern char *getSCRDataCtrlWork_v3(void *) __asm__("getSCRDataCtrlWork");
extern void *getPlayerColCont2_v4(int) __asm__("getPlayerColCont2");
extern int ColCont2_IsParentObj(void *, void *);
extern int ColCont2_IsColStatus_v5(void *, long, long) __asm__("ColCont2_IsColStatus");
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void updateScriptDataSystem(void *);
extern void scrRunM(int);
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern void D_000CB500(void *character);
extern void D_000CB538(void *character);
extern void D_000CB598(void *character);
extern char *GetSCRCharaAIWorkPtr_v7(void *) __asm__("GetSCRCharaAIWorkPtr");
extern void GetScriptAnimationSubObjectWithTypeFiltering(int, int, void *, void *);
extern void *GetSCRCharaAIWorkPtr_v8(void *) __asm__("GetSCRCharaAIWorkPtr");
extern int _gameFlagChk(int);
extern unsigned char gcGlobalVar_v12[] __asm__("gcGlobalVar");
extern void D_000CB5B8(void *character);
extern char *GetCharacterClass_v18(int) __asm__("GetCharacterClass");
extern int SCRGetFirstObj(void *);
extern char *GetLayoutClass_v26(void *) __asm__("GetLayoutClass");
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern void *getPlayerColCont2_v27(void *) __asm__("getPlayerColCont2");
extern int ColCont2_IsColStatus_v28(void *, long long, long long) __asm__("ColCont2_IsColStatus");
extern void setAttainmentPos(void *, void *);
extern long long RO_00180AD0[];
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern void setAttainmentPosAndDir(void *, void *, void *);
extern int ClipCollisionDirectCallBackOneObj(void *, void *, void *, void *, int, int, void *, int);
extern long nico_GetGeometryPointerAttr(void *);
extern int T_000CB4D0(void *);
extern void *SCRGetFirstObj_v41(void *) __asm__("SCRGetFirstObj");
extern int isysGetThisSubThread_v43(void) __asm__("isysGetThisSubThread");
extern char *GetScriptAnimationClass(int);
extern char *GetDamageClass(int);
extern void CharaCtrlResetAllScriptCtrlStatus_v44(int) __asm__("CharaCtrlResetAllScriptCtrlStatus");
extern void updateScriptDataSystem_v45(int) __asm__("updateScriptDataSystem");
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
extern int SCRGetSizeOfBossWork_v47(int) __asm__("SCRGetSizeOfBossWork");
extern char *GetScriptCharacterClass_v48(int) __asm__("GetScriptCharacterClass");
extern char *GetScriptClass_v49(int) __asm__("GetScriptClass");
extern void CharaCtrlResetCtrlStatus_v50(int) __asm__("CharaCtrlResetCtrlStatus");
extern char *_SCRMallocAlign_v52(char *, int, int) __asm__("_SCRMallocAlign");
extern int SCRCharaInitBossWork_v53(char *, int) __asm__("SCRCharaInitBossWork");
extern void SetScriptCharacterObjReleaseCallBackFunc_v54(int, void *, int) __asm__("SetScriptCharacterObjReleaseCallBackFunc");
extern void initScriptDataSystem_v55(int, int) __asm__("initScriptDataSystem");
extern void setRotColCheckWormCtrlWork(char *, int);
extern void setObstacleWormCtrlWork(char *, int);
extern void setTypeWormCtrlWork(char *, int);
extern void setRealColJudgeFunc(char *, void *);
extern void getWormIKWork(int);
extern float getBossPartsLifeRatio(int, int);
extern int _SCRSetupLWSWithTargetNodeParent(int, int, int);
extern void _SCRStartLWS(int, int, int, int);
extern void bootTexAlphaAnim(int, void *, float, float);
extern void scrRun(void);
extern int loadObj_v56(int, void *, void *, void *, int, int) __asm__("loadObj");
extern void SetScriptObjDeleteCallBackFunc_v57(int, void *, int) __asm__("SetScriptObjDeleteCallBackFunc");
extern void *GetDamageClass_v59(void *) __asm__("GetDamageClass");
extern float getBossPartsLifeRatio_v60(void *, int) __asm__("getBossPartsLifeRatio");
extern void SCRGetCharNodePos_v61(float *, void *, int) __asm__("SCRGetCharNodePos");
extern Vec4 ZDirVector;
extern int CheckCollisionInsideOfSurfaceXZ(void *, void *, void *);
extern int widePathCollisionDirect(void *, void *, void *, float, int, int, int);
extern void execPointListSort(char *, void *, void *);
extern int getNearPoint(char *, int, int *, int *, void *, void *, int, int);
extern void bootTexAlphaAnim_v69(void *, void *, float, float) __asm__("bootTexAlphaAnim");
extern TexAnim D_0017B288_v70 __asm__("D_0017B288");
extern TexAnim D_0017B2A0_v71 __asm__("D_0017B2A0");
extern TexAnim D_0017B2B8_v72 __asm__("D_0017B2B8");
extern TexAnim D_0017B2D0_v73 __asm__("D_0017B2D0");
extern TexAnim D_0017B2E8_v74 __asm__("D_0017B2E8");
extern TexAnim D_0017B300_v75 __asm__("D_0017B300");
extern unsigned long *GetCollisionDBAttributeAdr(void *surface);
extern void dischargeTerm(int);
extern void unloadObj(int);
extern void setSelfColAndNearMinDist(char *, int, float);
extern void setPassageWideRayPathWork(char *, int);
extern void setReductionCosUserPathWork(char *, float);
extern float RO_00180B68;
extern void GAMEUTIL_set_custom_boss_interest_position(s128 *v);
extern void GAMEUTIL_set_auto_get_flag_boss_interest_position(int arg0);
extern int T_000CBF88(void *, int, int);
extern char *GetSCRCharaAIWorkPtr_v85(void *actor) __asm__("GetSCRCharaAIWorkPtr");
extern char *getSCRDataCtrlWork_v86(void *actor) __asm__("getSCRDataCtrlWork");
extern int T_000CBF88_v87(void *actor, int select, int argument) __asm__("T_000CBF88");

#endif /* GAMECORE_TORTOISE_UNAGI_H */
