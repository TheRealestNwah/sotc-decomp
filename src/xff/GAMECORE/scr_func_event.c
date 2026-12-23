#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* GAMECORE Source group SCRFuncAttackCancelForTwoBoneRay .. SCRFuncSetCreateTempAttain: the script
 * action functions (SCRFunc*), in Original order, with the two static attribute-test callbacks
 * (isSurfaceAttrEqual, isSurfaceAttrAtLeast) the ray checks pass to ClipCollisionDirectCallBack.
 *
 * Script arguments arrive as a flat list of ints/floats; a Dld handle (unsigned *) resolves through
 * the dld* helpers below. createScrEventDemoManager is declared with its float seventh (same EABI
 * registers as the real prototype): that orders mov.s $f12 before $t2 at the call, matching the
 * Original in both SCRFuncStartEventDemo and SCRFuncStartEventDemoGameModeCheck.
 * Needs -fno-strict-aliasing (config/ee_cflags.json). */

#include "port.h"
#include "script_ctrl_work.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/scr_func_event.h"

extern int *DldSysUndefSymbol;
extern char gcGlobalVar[];
extern Vec4 YUnitVector;
extern char IdentityQuaternion[];
extern float RO_00181640;
extern const float RO_0018163C;
extern int *ScriptCtrlDef_SCRStopR;
extern int *ScriptCtrlDef_SCRStopL;
extern int *ScriptCtrlDef_SCRStop;
extern int gstatTimeAttackMode;

extern SCRDataCtrlWork *getSCRDataCtrlWork();
extern ObjLayout *GetLayoutClass(void *);
extern ObjCharacter *GetCharacterClass(void *);
extern char *GetScriptClass(void *);
extern char *GetScriptAnimationClass(void *);
extern int execCondition();
extern int execSCRBaseFunc();
#ifdef TARGET_PC
#define execSCRBaseFunc(...) (((void (*)())execSCRBaseFunc)(__VA_ARGS__), 0)
#endif
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void SetLayoutObjAccessSwitch();
extern int _SCRGetCollisionTwoBoneRay(void *, int, int, void *, void *, void (*)(void), EE_LONG *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, void *);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *);
extern void GetMotionNodeQuaternionPos(void *, void *, void *, int, int);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, s128 *);
extern float iosGetATan2fExact(float, float);
extern float iosGetCosf(float);
extern float *getPassageWork();
extern void _SCRStartLWS(int, int, int, int);
extern void setGameFlagForGameObj(int);
extern int getGameClearCnt(void);
extern int getGameHardMode(void);
extern int _gameFlagChk(int);
extern void _gameFlagSet(int);
extern void _gameFlagCls(int);
extern void _gameWorkSet(int, int);
extern void createScrEventDemoManager(int, int, int, int, int, int, float, int, int, int, int);
#ifdef TARGET_PC
#define createScrEventDemoManager(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10) \
    ((void (*)(int, int, int, int, int, int, int, int, float, int, int))createScrEventDemoManager)(a0, a1, a2, a3, a4, a5, a7, a8, a6, a9, a10)
#endif
extern int bossStatStartDemo();
#ifdef TARGET_PC
#define bossStatStartDemo(...) (((void (*)())bossStatStartDemo)(__VA_ARGS__), 0)
#endif
extern void gStatGobjDispGflagSet(void *);
extern void SCRSetCharaMotionPlaySpeedRatio(void *, float);
extern void updateAttackWaistIKWork(void *, void *);
extern void *getPlayerColCont2(int);
extern int ColCont2_IsColStatus(void *, EE_LONG, EE_LONG);
extern void setSCRGazeStatus(void *, void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, void *);
extern void SetObjectGeo(void *, float *, float *);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern EE_LONG nico_GetGeometryPointerAttr(void *);
extern void setAttainmentPosAndDir(void *, Quad *, Quad *);
extern void setAttainmentPos(char *, Quad *);
extern void setAttainmentPosAndDirPos(void *, int, int);
extern int getHitPosWayCollision(char *, Quad *, int, float);
extern int getPointPosFromEvent(char *, int, Quad *);
extern int GetDebugDispType(void);
extern void glLoadIdentity(void);
extern void glColor4f(float, float, float, float);
extern void glDisable(int);
extern void glEnable(int);
extern void DebugDispRadiusIndicator(void *, float, int);
extern void GAMEUTIL_set_auto_get_flag_boss_interest_position(int);
extern void forceSetPerceptionWork(void *, void *);
extern void forceRenewLastPosPerceptionWork(void *, void *);
extern void resetVelocityWormCtrlWork(int, void *);
extern void setRotColCheckWormCtrlWork(void *, int);
extern void setMiddleTargetWormCtrlWork(void *, int);
extern void setAcceleParamWormCtrlWork(void *, float, float);
extern int setAttainSpeedWormCtrlWork(void *, float);
extern void setObstacleWormCtrlWork(void *, int);
extern void setSearchRadius(char *, float);
extern void setGpCalcDist(void *work, float distance);
extern void *SCRGetFirstObj(void *);
extern float getHorseInterpSpeed(void *);
extern void GetQuaternionByAxisDirZY(Vec4 *, Vec4 *, Vec4 *);
extern void *getWormIKWork(void *);
extern void setWormIKAttainXVector(void *, Vec4 *);
extern PathInfo *getPathInfo(char *);
extern s128 *getPointDataByAreaIdx(char *, unsigned, int);
extern int stagemanager_checkstageAlreadyLoadRequestedByStrptr(char *);
extern void stagemanager_loadstageByStrptrWithTargetObjectAreaCenter(char *, void *);
extern void stagemanager_unloadstageByStrptr(char *);
extern void setLoadingCheckFunc(void *, char *);
extern int stagemanager_getSegmentVariation(void *);
extern void stagemanager_changeSegmentVariation(int);
extern void player_SetGripDamage(int, float);
extern void setPassageRangeData(void *, float, float);
extern void setPerceptionParam(void *, void *);
extern int setConditionResultBoss();
#ifdef TARGET_PC
#define setConditionResultBoss(...) (((void (*)())setConditionResultBoss)(__VA_ARGS__), 0)
#endif
extern int setConditionResultHorse();
#ifdef TARGET_PC
#define setConditionResultHorse(...) (((void (*)())setConditionResultHorse)(__VA_ARGS__), 0)
#endif
extern void setSCRAttainRange(void *, unsigned int *);
extern void *GetCollisionResource(void *);
extern void ChangeCollisionResourceAttribute(void *, int, int, int, int, int, int);
#ifdef TARGET_PC
#define ChangeCollisionResourceAttribute(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, long long, long long, long long, long long, long long, long long))ChangeCollisionResourceAttribute)(a0, a1, a2, a3, a4, a5, a6)
#endif
extern void setCreateTempAttain(void *work, int enabled);

static int isSurfaceAttrEqual(void *surface, unsigned EE_LONG *mask);
static int isSurfaceAttrAtLeast(void *collision, AttrRange *range);

/* Dld handle: low 18 bits are a backwards byte offset to the table, bits 18..29 an element index. */
static inline int *dldBase(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (int *)t[4] : 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

static inline int dldCount(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    vu0_quatToRotation(out, quat);
    vu0_setTrans(out, pos);
}

void SCRFuncAttackCancelForTwoBoneRay(void *actor, int a1, int a2, EE_LONG p0, EE_LONG p1, int a5, unsigned int *from, unsigned int *to,
                                      unsigned int *h)
{
    char work[0x40];
    char *e;
    EE_LONG param[2] = { p0, p1 };

    if (_SCRGetCollisionTwoBoneRay(work, *(int *)(dldResolve(from) + 8), *(int *)(dldResolve(to) + 8), gcGlobalVar + 0x238, actor,
                                   (void (*)(void))isSurfaceAttrEqual, param)) {
        e = dldResolve(h);
        if (e != 0)
            CharaCtrlSetScriptCtrlStatus(actor, *(int *)(e + 4));
    }
}

/* Splitting each scale+add into vu0_scale3 and vu0_add3 matches the Original, which rematerializes the v80 address between the two; the matrix block asm has no memory clobber, and the barrier on pq after assigning it before pp gives the Original prologue order. */
void SCRFuncAttackCancelForOneBoneRay(void *obj, int u1, int u2, long long mask, long long ex, int u3, unsigned int *bone, int u4, unsigned int *key, float limit, float x, float y, float z)
{
    struct { char buf[0x50]; Pair held; Vec4 p70; Vec4 v80; Vec4 q90; Vec4 a0; Vec4 b0; } L;
    char *node;
    char *res;
    float *pq;
    float *pp;

    unsigned int *k = key;
    L.held.x = mask;
    L.held.y = ex;
    L.v80[0] = x;
    L.v80[1] = y;
    L.v80[2] = z;
    L.v80[3] = 1.0f;
    node = dldResolve(bone);
    pq = L.q90;
    pp = L.p70;
    ASM_BARRIER("" : "+r"(pq));
    GetMotionNodeQuaternionPos(pq, pp, obj, *(int *)(node + 8), 1);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(pp);
        EeReg o1 = EE_REG(L.v80);
        EeReg o2 = EE_REG(pq);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_load(18, EE_ADDR(o0, 0x0));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o1, 0x0), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf18, 0x0(%0)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%1)\n"
                         : : "r"(pp), "r"(L.v80), "r"(pq));
#endif
    vu0_scale3(L.a0, YUnitVector, limit);
    vu0_add3(L.a0, L.a0, L.v80);
    L.a0[3] = 1.0f;
    vu0_scale3(L.b0, YUnitVector, -limit);
    vu0_add3(L.b0, L.b0, L.v80);
    L.b0[3] = 1.0f;
    if (ClipCollisionDirectCallBack(L.buf, L.a0, L.b0, gcGlobalVar + 0x238, 0, 0, 0, isSurfaceAttrEqual,
                                    &L.held) != 0) {
        res = dldResolve(k);
        if (res != 0)
            CharaCtrlSetScriptCtrlStatus(obj, *(int *)(res + 4));
    }
}

void SCRFuncResetVolumeTime0(void *actor)
{
    *(int *)&getSCRDataCtrlWork(actor)->volumeTime0 = 0;
}

void SCRFuncVolumeTime0Main(void *a, int b, int c, int d, int e, int f, unsigned int *h)
{
    char buf[0x60];
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);
    s128 pos = *(s128 *)w->playerLayout->worldPos;
    char *p = dldResolve(h);

    if (p != 0 && CheckPositionInsideOfJudgeVolumeObject(buf, a, h, &pos))
        w->volumeTime0 += *(float *)(gcGlobalVar + 0x190);
    else
        *(int *)&w->volumeTime0 = 0;
}

void SCRFuncConditionSendKey(void *a, int b, int c, int d, int e, int f, int cond, int i, unsigned int *h)
{
    if (execCondition(a, cond)) {
        char *p = dldResolve(h);

        if (p != 0)
            CharaCtrlSetScriptCtrlStatus(a, *(int *)(p + 4));
    }
}

void SCRFuncSendKeyToGameObj(void *a, int b, int c, int d, int e, unsigned int *obj, int g, int i, unsigned int *h)
{
    int *o = dldBase(obj);
    char *p = dldResolve(h);

    if (o != 0 && o[2] != 0 && p != 0)
        CharaCtrlSetScriptCtrlStatus((void *)o[2], *(int *)(p + 4));
}

void SCRFuncSetDispFlagGameObj(void *a, int b, int c, int d, int e, unsigned int *h)
{
    int *g = dldBase(h);
    if (g != 0 && g[2] != 0)
        SetLayoutObjAccessSwitch(g[2], b);
}

void SCRFuncOutsideSendKeyToGameObj(void *a, int b, int c, int d, int e, unsigned int *obj, int g, int i, unsigned int *h)
{
    int *o = dldBase(obj);
    char *p = dldResolve(h);

    if (o != 0 && o[2] != 0 && p != 0)
        CharaCtrlSetOutsideScriptCtrlStatus((void *)o[2], *(int *)(p + 4));
}

void SCRFuncResetKeyToGameObj(void *a, int b, int c, int d, int e, unsigned int *h)
{
    int *g = dldBase(h);
    if (g != 0 && g[2] != 0)
        CharaCtrlResetAllScriptCtrlStatus((void *)g[2]);
}

int SCRFuncConditionExecFunc(void *a, int b, int c, int d, int e, int f, int cond, int func)
{
    if (execCondition(a, cond))
        return execSCRBaseFunc(a, func);
    return 0;
}

int SCRFuncSubFunc(int a, int b, int c, int d, int e, int f, int g, int h)
{
    return execSCRBaseFunc(a, h);
}

void SCRFuncSetGpCalcDist(void *actor, float r)
{
    setGpCalcDist(getSCRDataCtrlWork(actor), r);
}

void SCRFuncInputRotateMotionKey(void *obj, float deg)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    ObjLayout *l = GetLayoutClass(obj);
    ObjCharacter *c = GetCharacterClass(obj);
    Vec4 m[4];
    Quad d;
    float a;
    float lim;

    quatPosToMatrix(m[0], (float *)(c->motionQuat), l->worldPos);
    vu0_invert(m[0], m[0]);
    vu0_apply(d.f, m[0], w->playerLayout->worldPos);
    d.f[1] = 0;
    vu0_normalize3(d.f, d.f);
    a = iosGetATan2fExact(d.f[0], d.f[2]);
    lim = deg * 0.017453293f;
    if (lim < a)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRStopR[1]);
    else if (a < -lim)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRStopL[1]);
}

void SCRFuncInputRotateMotionKeyToNextPoint(void *obj, float deg)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    ObjLayout *l = GetLayoutClass(obj);
    float *p = getPassageWork(w, 0);
    Vec4 m[4];
    Quad d;
    float a;
    float lim;

    if (p != 0) {
    quatPosToMatrix(m[0], l->worldQuat, l->worldPos);
    vu0_invert(m[0], m[0]);
    vu0_apply(d.f, m[0], p);
    d.f[1] = 0;
    vu0_normalize3(d.f, d.f);
    a = iosGetATan2fExact(d.f[0], d.f[2]);
    lim = deg * 0.017453293f;
    if (lim < a)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRStopR[1]);
    else if (a < -lim)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRStopL[1]);
    } else {
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRStop[1]);
    }
}

void SCRFuncStartStageLayoutLWS(void *a, int mode, int flag, int d, int e, int f, unsigned int *h)
{
    char *p = dldResolve(h);

    _SCRStartLWS(*(int *)(p + 0x48), -1, mode, 0);
    if (flag)
        setGameFlagForGameObj(*(int *)(p + 0x48));
}

void SCRFuncStartGameObjectLWS(void *a, int lws, int flag, int d, int e, unsigned int *h)
{
    int *g = dldBase(h);
    if (g != 0 && g[2] != 0) {
        _SCRStartLWS(g[2], -1, lws, 0);
        if (flag != 0) {
            setGameFlagForGameObj(g[2]);
            g = 0;
        }
    }
}

int SCRFuncStartGameObjectLWSCheckStatus(void *a, int mode, int flag, int d, int e, unsigned int *h)
{
    int *o = dldBase(h);

    if (o != 0 && o[2] != 0) {
        if (mode != *(signed char *)(GetScriptAnimationClass((void *)o[2]) + 0x364)) {
            _SCRStartLWS(o[2], -1, mode, 0);
            if (flag)
                setGameFlagForGameObj(o[2]);
        }
    }
}

void SCRFuncStartEventDemo(int a0, int flag, int a2, EE_LONG a3, int unused, unsigned int *ref1, unsigned int *ref2, int cond, int p6, float f0, float f1, float f2, float f3)
{

    register int lp REGPIN("$22") = p6;
    if (flag != 0 && _gameFlagChk(flag) != 0)
        return;
    if (execCondition((void *)a0, cond) == 0)
        return;
    createScrEventDemoManager(a0, (int)dldBase(ref1), a2, (int)dldResolve(ref2), flag, (int)f1, f0, lp, (int)f2, (int)a3, (int)f3);
}

/* The float parameter f0 is declared before cond: param copies are emitted in declaration
 * order, so cond's live range starts one insn later and outranks a0 in global alloc (cond $s3, a0 $s4).
 * The do-nothing `if (ref1 || f0)` branch gives ref1 $s0 and flag $s1; pad[4] gives the 0x10 bytes of locals. */
void SCRFuncStartEventDemoGameModeCheck(int a0, int flag, int a2, EE_LONG a3, int unused, unsigned int *ref1, unsigned int *ref2, float f0, int cond, float f1, float f2, float f3)
{
    int pad[4];
    if (getGameClearCnt() > 0)
        return;
    if (getGameHardMode() != 0)
        return;
    if (gstatTimeAttackMode != 0)
        return;
    if (flag != 0 && _gameFlagChk(flag) != 0)
        return;
    if (execCondition((void *)a0, cond) == 0) {
        if (ref1 || f0)
            return;
        else
            return;
    }
    createScrEventDemoManager(a0, (int)dldBase(ref1), a2, (int)dldResolve(ref2), flag, (int)f1, f0, cond, (int)f2, (int)a3, (int)f3);
}

int SCRFuncBootBoss(int a, int b, int c, int d)
{
    return bossStatStartDemo(a, b, c, d);
}

void SCRFuncSetGameFlagByGameObj(void *a, int b, int c, int d, int e, unsigned int *h)
{
    int *o = dldBase(h);

    if (o != 0 && o[2] != 0) {
        if (dldResolve((unsigned int *)(o + 4)) != 0)
            gStatGobjDispGflagSet(dldResolve((unsigned int *)(o + 4)));
    }
}

void SCRFuncSetGameFlag(void *context, int flag)
{
    _gameFlagSet(flag);
}

void SCRFuncClsGameFlag(void *context, int flag)
{
    _gameFlagCls(flag);
}

void SCRFuncSetMyselfMotionSpeedRatio(void *actor, float speed)
{
    SCRSetCharaMotionPlaySpeedRatio(actor, speed);
}

int SCRFuncSetAttakIKPosForMotionCheck(void *a, int b, int c, int d, int e, int f, unsigned int *h)
{
    char *m = (char *)GetCharacterClass(a) + 0x1C0;
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);
    char *p = dldResolve(h);

    if (p == *(char **)m)
        updateAttackWaistIKWork(a, w->playerLayout->worldPos);
}

void SCRFuncParentRelateInit(void *actor)
{
    int *w = (int *)(getSCRDataCtrlWork(actor)->parentRelate);

    w[0] = 0;
    w[1] = 0;
}

void SCRFuncParentRelateMain(void *obj, int a1, int a2, int a3, int a4, unsigned int *h)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    RelState *st = (RelState *)(w->parentRelate);
    RelEntry *e;
    RelEntry *found;
    int count;
    int i;

    st->timer += *(float *)(gcGlobalVar + 0x190);
    if (st->cur != 0 && !(st->cur->time <= st->timer))
        return;
    e = (RelEntry *)dldBase(h);
    found = 0;
    count = dldCount(h);
    for (i = 0; i < count; i++, e++) {
        if (e->m == -1 && e->v == -1) {
            found = e;
            break;
        }
        if (ColCont2_IsColStatus(getPlayerColCont2((int)w->player), e->m, e->v)) {
            found = e;
            break;
        }
    }
    if (found != 0 && found != st->cur) {
        st->cur = found;
        st->timer = 0;
        setSCRGazeStatus(obj, w, found->gaze);
    }
}

static inline void rotQuatY(float *d, float *a, int ang)
{
    Vec4 r;

    SetQuaternionByAxisRotateVWithNoRegularize(r, ang, YUnitVector);
    vu0_quatMul(d, a, r);
}

void SCRFuncSetGeoAndSendKey(void *obj, int a1, int a2, int a3, int a4, int a5, int a6, int a7, unsigned int *h,
                             float x, float y, float z, float deg)
{
    Vec4 pos;
    Vec4 q2;
    char *e;

    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1.0f;
    rotQuatY(q2, (float *)IdentityQuaternion, -((int)(deg * 32768.0f / 180.0f) << 16) >> 16);
    SetObjectGeo(obj, q2, pos);
    e = dldResolve(h);
    if (e != 0)
        CharaCtrlSetScriptCtrlStatus(obj, *(int *)(e + 4));
}

void SCRFuncCheckColAndSendKey(void *obj, int n, int u, long long mask, long long ex, int i1, int i2, int i3, float limit, unsigned int *table)
{
    struct { s128 v10; s128 v20; char buf[0x50]; Pair held; } L;
    s128 *passage;
    char *res;

    passage = (s128 *)getPassageWork(getSCRDataCtrlWork(PS2_IMPLICIT(obj)), 0);
    if (passage == 0)
        return;
    L.v10 = *(s128 *)(void *)GetLayoutClass(obj)->worldPos;
    L.v20 = *passage;
    L.held.x = mask;
    L.held.y = ex;
    if (ClipCollisionDirectCallBack(L.buf, &L.v10, &L.v20, gcGlobalVar + 0x238, 0, 0, 0, isSurfaceAttrAtLeast,
                                    &L.held) != 0) {
        float len;
        char *pa;
        char *pb;
        pa = (char *)&L.v10;
        pb = L.buf + 0x40;
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(pa);
            EeReg o2 = EE_REG(pb);
            EeReg r2 = {{0}};
            vu0_load(5, EE_ADDR(o1, 0x0));
            vu0_load(6, EE_ADDR(o2, 0x0));
            vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
            vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_sqrtq(VF(7).f[3]);
            r2 = vu0_cfc2q();
            o0 = r2;
            EE_OUT(len, o0);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vsqrt Q, vf7w\n"
                             "vwaitq\n"
                             "cfc2.ni $2, $22\n"
                             "mtc1 $2, %0\n"
                             : "=f"(len) : "r"(pa), "r"(pb) : "$2", "memory");
#endif
        if (limit < len)
            return;
        res = dldResolve(table);
        {
            long long idx = ((unsigned long long)(nico_GetGeometryPointerAttr(L.buf) & mask) >> 47) - (ex >> 47);
            if (res != 0 && idx >= 0 && idx < n)
                { int *ent = (int *)(res + (int)idx * 12); CharaCtrlSetScriptCtrlStatus(obj, ent[1]); }
        }
    }
}

void SCRFuncSetAttainForPreParallelTrans(void *obj, float d1, float d2)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    ObjLayout *l = GetLayoutClass(obj);
    char buf[0x50];
    Quad n, pos, tgt, dir;

    if (ClipCollisionDirect(buf, (void *)l->worldPos, w->playerLayout->worldPos, gcGlobalVar + 0x238)) {
        n.q = *GetGeometryPointerSurfacePlane(buf);
        n.f[1] = 0.0f;
        vu0_normalize3(n.f, n.f);
        vu0_scale3(tgt.f, n.f, -d1);
        vu0_add3(tgt.f, tgt.f, GetLayoutClass(obj)->worldPos);
        tgt.f[3] = 1.0f;
        if (ClipCollisionDirect(buf, (void *)GetLayoutClass(obj)->worldPos, &tgt, gcGlobalVar + 0x238)) {
            vu0_scale3(pos.f, n.f, d2);
            vu0_add3(pos.f, pos.f, (float *)(buf + 0x40));
            pos.f[3] = 1.0f;
            vu0_scale3(dir.f, n.f, -1.0f);
            dir.f[3] = 1.0f;
            setAttainmentPosAndDir(w, &pos, &dir);
            if (GetDebugDispType() == 3) {
                glLoadIdentity();
                glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                glDisable(1);
                DebugDispRadiusIndicator(&pos, 2.0f, 5);
                glEnable(1);
            }
        }
    }
}

void SCRFuncSetAttainForParallelTrans(void *obj, float d1, float d2)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    ObjLayout *l = GetLayoutClass(obj);
    char buf[0x50];
    Quad n, pos, tgt, dir;

    if (ClipCollisionDirect(buf, (void *)l->worldPos, w->playerLayout->worldPos, gcGlobalVar + 0x238)) {
        n.q = *GetGeometryPointerSurfacePlane(buf);
        n.f[1] = 0.0f;
        vu0_normalize3(n.f, n.f);
        vu0_scale3(tgt.f, n.f, d1);
        vu0_add3(tgt.f, tgt.f, w->playerLayout->worldPos);
        tgt.f[3] = 1.0f;
        if (ClipCollisionDirect(buf, &tgt, w->playerLayout->worldPos, gcGlobalVar + 0x238)) {
            vu0_scale3(pos.f, n.f, d2);
            vu0_add3(pos.f, pos.f, (float *)(buf + 0x40));
            pos.f[3] = 1.0f;
            vu0_scale3(dir.f, n.f, -1.0f);
            dir.f[3] = 1.0f;
            setAttainmentPosAndDir(w, &pos, &dir);
            if (GetDebugDispType() == 3) {
                glLoadIdentity();
                glColor4f(0.0f, 1.0f, 1.0f, 1.0f);
                glDisable(1);
                DebugDispRadiusIndicator(&pos, 2.0f, 5);
                glEnable(1);
            }
        }
    }
}

void SCRFuncSetAttainHitPosByWayCollision(void *a, float r)
{
    Quad p;
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);
    if (getHitPosWayCollision(w, &p, (int)w->playerLayout->worldPos, r))
        setAttainmentPos(w, &p);
}

void SCRFuncSetAttainPointPosForEventID(void *a, int id)
{
    Quad p;
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);
    if (getPointPosFromEvent(w, id, &p))
        setAttainmentPos(w, &p);
}

void SCRFuncSetAngryValue(void *actor, float fparg0)
{
    *(float *)((char *)getSCRDataCtrlWork(actor) + 0x40F8) = fparg0;
}

void SCRFuncAddAngryValue(void *actor, float fparg0)
{
    SCRDataCtrlWork *temp_v0;

    temp_v0 = getSCRDataCtrlWork(actor);
    (*(float *)((char *)(temp_v0) + 0x40F8)) = (float) ((*(float *)((char *)(temp_v0) + 0x40F8)) + fparg0);
}

void SCRFuncSetOrientCheckWork(void *actor, int a1, int a2, int a3, int t0, int t1, unsigned int *h2, int t3, unsigned int *h1)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(actor);

    *(int *)&w->orientCheckKey = (int)dldResolve(h1);
    *(int *)&w->orientCheckMotion = (int)dldResolve(h2);
}

void SCRFuncSetAutoBossGazePos(void)
{
    GAMEUTIL_set_auto_get_flag_boss_interest_position(1);
}

void SCRFuncForceSetPerceptionWork(void *actor)
{
    forceSetPerceptionWork(actor, getSCRDataCtrlWork(actor)->perception);
}

void SCRFuncForceRenewLastPos(void *actor)
{
    forceRenewLastPosPerceptionWork(actor, getSCRDataCtrlWork(actor)->perception);
}

void SCRFuncResetWormCtrlParam(int arg0)
{
    SCRDataCtrlWork *temp_v0;

    temp_v0 = getSCRDataCtrlWork((void *)arg0);
    if ((temp_v0->moveType) == 3) {
        resetVelocityWormCtrlWork(arg0, temp_v0->moveCtrl);
    }
}

void SCRFuncSetRotColCheckWormCtrlParam(void *actor, int v)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(actor);
    if (w->moveType == 3)
        setRotColCheckWormCtrlWork(w->moveCtrl, v);
}

void SCRFuncSetMiddleTargetWormCtrlParam(void *actor, int v)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(actor);
    if (w->moveType == 3)
        setMiddleTargetWormCtrlWork(w->moveCtrl, v);
}

void SCRFuncSetAcceleParamWormCtrlParam(void *actor, float speed, float first, float second)
{
    SCRDataCtrlWork *data;
    void *work;

    data = getSCRDataCtrlWork(actor);
    if (data->moveType == 3) {
        work = data->moveCtrl;
        setAttainSpeedWormCtrlWork(work, speed);
        setAcceleParamWormCtrlWork(work, first, second);
    }
}

void SCRFuncResetAcceleParamWormCtrlParam(void *actor)
{
    SCRDataCtrlWork *data;
    void *work;
    char *param;

    data = getSCRDataCtrlWork(actor);
    if (data->moveType == 3) {
        work = data->moveCtrl;
        param = (char *)dldBase(*(unsigned int **)(GetScriptClass(actor) + 0x44));
        setAcceleParamWormCtrlWork(work, *(float *)(param + 0xC), *(float *)(param + 0x10));
    }
}

void SCRFuncSetSearchRadius(void *actor, float radius)
{
    setSearchRadius(getSCRDataCtrlWork(actor), radius);
}

void SCRFuncResetSearchRadius(PS2_VOID(void *actor))
{
    setSearchRadius(getSCRDataCtrlWork(PS2_IMPLICIT(actor)), vu0_sqrt(RO_0018163C));
}

int SCRFuncSetSpeedByHorseForWormCtrl(void *actor, float minSpeed, float defSpeed, float scale,
                                       int a1, int a2, int a3, int t0, int t1, int cond)
{
    float speed;
    SCRDataCtrlWork *data;
    void *work;

    speed = getHorseInterpSpeed(SCRGetFirstObj(gcGlobalVar + 0x2B4));
    data = getSCRDataCtrlWork(actor);

    if (data->moveType == 3) {
        work = data->moveCtrl;
        if (execCondition(actor, cond) && minSpeed <= speed)
            setAttainSpeedWormCtrlWork(work, speed * scale);
        else
            setAttainSpeedWormCtrlWork(work, defSpeed);
    }
}

void SCRFuncSetObstacleWormCtrl(void *actor, int v)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(actor);
    if (w->moveType == 3)
        setObstacleWormCtrlWork(w->moveCtrl, v);
}

void SCRFuncSetWorkIKAttainVector(void *obj)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    void *p = getPassageWork(w, 0);
    Vec4 v;
    Vec4 q;

    if (w->moveType != 3 || p == 0)
        return;
    {
        ObjLayout *l = GetLayoutClass(obj);

        vu0_sub4(v, p, (void *)l->worldPos);
    }
    vu0_normalize3(v, v);
    v[3] = 1.0f;
    GetQuaternionByAxisDirZY(&q, &v, &YUnitVector);
    vu0_axisX(&v, &q);
    setWormIKAttainXVector(getWormIKWork(obj), &v);
}

int SCRFuncSetDistByHorseForWormCtrl(void *obj, int b, int c, int d, int e, int f, int cond, float minSpeed,
                                      float speed, float dist)
{
    float hs = getHorseInterpSpeed(SCRGetFirstObj(gcGlobalVar + 0x2B4));
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    char *worm = w->moveCtrl;
    float diff;
    float s;

    if (w->moveType == 3) {
        if (execCondition(obj, cond) && minSpeed <= hs) {
            diff = vu0_distXZ(GetLayoutClass(obj)->worldPos, w->playerLayout->worldPos) - dist;
            s = hs;
            if (__builtin_fabsf(diff) > 1.0f) {
                if (diff > 0.0f) {
                    s *= 1.2f;
                } else {
                    s *= 0.8f;
                }
            }
            setAttainSpeedWormCtrlWork(worm, s);
        } else {
            setAttainSpeedWormCtrlWork(worm, speed);
        }
    }
}

/* c is pinned to $f20 so the degree constant can take $f12, as in the Original. */
void SCRFuncSetAttainPosForEscapeToPlayer(PS2_IMPLICIT(void *actor,) float angle, float minDist)
{
    Vec4 dir;
    Vec4 toPlayer;
    Vec4 best;
    Vec4 tmp;
    int hasPlayer;
    SCRDataCtrlWork *ctrl;
    PathInfo *path;
    float bestDist;
    register float c REGPIN("$f20");
    float d;
    int i;
    unsigned j;

    ctrl = getSCRDataCtrlWork(PS2_IMPLICIT(actor));
    hasPlayer = 0;
    path = getPathInfo(ctrl);
    vu0_axisZ(dir, ctrl->playerLayout->worldQuat);
    if (SCRGetFirstObj(gcGlobalVar + 0x2B8) != 0) {
        hasPlayer = 1;
        vu0_sub4(toPlayer, (void *)GetLayoutClass(SCRGetFirstObj(gcGlobalVar + 0x2B8))->worldPos,
                 ctrl->playerLayout->worldPos);
        vu0_normalize3(toPlayer, toPlayer);
        toPlayer[3] = 1.0f;
    }
    c = iosGetCosf(angle * 0.017453293f);
    bestDist = RO_00181640;
    for (i = 0; i < path->n; i++) {
        unsigned *cnt = path->a[i].cnt;
        int area = *(int *)(path->a[i].area + 0x1C);

        if (cnt != 0) {
            for (j = 0; j < *cnt; j++) {
                s128 *pt = getPointDataByAreaIdx(ctrl, j, area);

                vu0_sub4(tmp, pt, ctrl->playerLayout->worldPos);
                d = vu0_length3(tmp);
                tmp[1] = 0.0f;
                vu0_normalize3(tmp, tmp);
                tmp[3] = 1.0f;
                if (minDist < d && d < bestDist && vu0_dot3(tmp, dir) < c
                    && (hasPlayer == 0 || vu0_dot3(tmp, toPlayer) < c)) {
                    bestDist = d;
                    *(s128 *)best = *pt;
                }
            }
        }
    }
    if (bestDist != RO_00181640)
        setAttainmentPos(ctrl, (Quad *)best);
}

void SCRFuncSegmentLoadRequestByMyself(void *a, int b, int c, int d, int e, int f, char *name)
{
    if (!stagemanager_checkstageAlreadyLoadRequestedByStrptr(name))
        stagemanager_loadstageByStrptrWithTargetObjectAreaCenter(name, a);
}

void SCRFuncSegmentUnloadRequest(void *actor, int a, int b, int c, int d, int e, char *name)
{
    if (stagemanager_checkstageAlreadyLoadRequestedByStrptr(name))
        stagemanager_unloadstageByStrptr(name);
}

void SCRFuncSegmentLoadWait(void *actor, int a, int b, int c, int d, int e, char *name)
{
    if (!stagemanager_checkstageAlreadyLoadRequestedByStrptr(name))
        setLoadingCheckFunc(stagemanager_checkstageAlreadyLoadRequestedByStrptr, name);
}

void SCRFuncSetPerceptionParam(void *a, int b, int c, int d, int e, int f, unsigned int *h)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);

    setPerceptionParam(w->perception, dldResolve(h));
}

void SCRFuncChangeSegmentVariation(void *actor, int v)
{
    if (v != stagemanager_getSegmentVariation(actor))
        stagemanager_changeSegmentVariation(v);
}

void SCRFuncSetGripDamage(int actor, float d)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(actor);

    player_SetGripDamage((int)w->player, d * *(float *)(gcGlobalVar + 0x180));
}

void SCRFuncSetPassageRangeData(void *actor, float fparg0, float fparg1) {
    setPassageRangeData(getSCRDataCtrlWork(actor), fparg0, fparg1);
}

int setConditionBoss(int a, int b, int c, int d, int e, int f, int g)
{
    return setConditionResultBoss(execCondition(a, g));
}

int setConditionHorse(int a, int b, int c, int d, int e, int f, int g)
{
    return setConditionResultHorse(execCondition(a, g));
}

void SCRFuncSetGameWork(void *context, int index, int value)
{
    _gameWorkSet(index, value);
}

void SCRFuncSetAttainRange(void *a, int b, int c, int d, int e, int f, int g, unsigned int *h)
{
    setSCRAttainRange(getSCRDataCtrlWork(a), h);
}

void SCRFuncChangedColDamageOn(void *a, int b, int c, int d, int e, int f, unsigned int *h)
{
    ChangeCollisionResourceAttribute(GetCollisionResource(dldResolve(h)), d, e, 8, 0, 8, 8);
}

void SCRFuncChangedColDamageOff(void *a, int b, int c, int d, int e, int f, unsigned int *h)
{
    ChangeCollisionResourceAttribute(GetCollisionResource(dldResolve(h)), d, e, 8, 8, 8, 0);
}

void SCRFuncSetPlayerAttainDir(int arg0)
{
    void *temp_s1;
    SCRDataCtrlWork *temp_v0;

    temp_s1 = GetLayoutClass((void *)arg0);
    temp_v0 = getSCRDataCtrlWork(arg0);
    setAttainmentPosAndDirPos(temp_v0, (*(int *)((char *)(temp_s1) + 0x134)), (*(int *)((char *)(((char *)temp_v0->playerLayout)) + 0x134)));
}

void SCRFuncSetCreateTempAttain(void *actor, int enabled)
{
    setCreateTempAttain(getSCRDataCtrlWork(actor), enabled);
}

static int isSurfaceAttrEqual(void *surface, unsigned EE_LONG *mask)
{
    return mask[1] == (*GetCollisionDBAttributeAdr(surface) & mask[0]);
}

static int isSurfaceAttrAtLeast(void *collision, AttrRange *range)
{
    return (*GetCollisionDBAttributeAdr(collision) & range->mask) >= range->value;
}
