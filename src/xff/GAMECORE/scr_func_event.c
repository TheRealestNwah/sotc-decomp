/* GAMECORE Source group SCRFuncAttackCancelForTwoBoneRay .. SCRFuncSetCreateTempAttain: the script
 * action functions (SCRFunc*), in Original order, with the two static attribute-test callbacks
 * (func_00119338, func_00119378) the ray checks pass to ClipCollisionDirectCallBack.
 *
 * Script arguments arrive as a flat list of ints/floats; a Dld handle (unsigned *) resolves through
 * the dld* helpers below. createScrEventDemoManager is declared with its float seventh (same EABI
 * registers as the real prototype): that orders mov.s $f12 before $t2 at the call, matching the
 * Original in both SCRFuncStartEventDemo and SCRFuncStartEventDemoGameModeCheck.
 * Needs -fno-strict-aliasing (config/ee_cflags.json). */
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));
typedef union { s128 q; float f[4]; int i[4]; } Quad;
typedef struct { long long x, y; } Pair;

typedef struct {
    int pad0;
    int pad4;
    long m;
    long v;
    char gaze[4];
    float time;
} RelEntry;

typedef struct {
    float timer;
    RelEntry *cur;
} RelState;

typedef struct {
    char *area;
    unsigned *cnt;
    char pad[0x1C];
} PathArea;

typedef struct {
    PathArea a[4];
    char pad[0x90 - 4 * 0x24];
    int n;
} PathInfo;

typedef struct {
    unsigned long mask;
    unsigned long value;
} AttrRange;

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

extern char *getSCRDataCtrlWork();
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern char *GetScriptClass(void *);
extern char *GetScriptAnimationClass(void *);
extern int execCondition();
extern int execSCRBaseFunc();
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void SetLayoutObjAccessSwitch();
extern int _SCRGetCollisionTwoBoneRay(void *, int, int, void *, void *, void (*)(void), long *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, void *);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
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
extern int bossStatStartDemo();
extern void gStatGobjDispGflagSet(void *);
extern void SCRSetCharaMotionPlaySpeedRatio(void *, float);
extern void updateAttackWaistIKWork(void *, void *);
extern void *getPlayerColCont2(int);
extern int ColCont2_IsColStatus(void *, long, long);
extern void setSCRGazeStatus(void *, void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, void *);
extern void SetObjectGeo(void *, float *, float *);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern long nico_GetGeometryPointerAttr(void *);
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
extern int setConditionResultHorse();
extern void setSCRAttainRange(void *, unsigned int *);
extern void *GetCollisionResource(void *);
extern void ChangeCollisionResourceAttribute(void *, int, int, int, int, int, int);
extern void setCreateTempAttain(void *work, int enabled);

static int func_00119338(void *surface, unsigned long *mask);
static int func_00119378(void *collision, AttrRange *range);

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
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out), "r"(quat) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}

static inline void matInverse(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void matApply(float *out, float *m, float *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(out) : "memory");
}

void SCRFuncAttackCancelForTwoBoneRay(void *actor, int a1, int a2, long p0, long p1, int a5, unsigned int *from, unsigned int *to,
                                      unsigned int *h)
{
    char work[0x40];
    char *e;
    long param[2] = { p0, p1 };

    if (_SCRGetCollisionTwoBoneRay(work, *(int *)(dldResolve(from) + 8), *(int *)(dldResolve(to) + 8), gcGlobalVar + 0x238, actor,
                                   (void (*)(void))func_00119338, param)) {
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
    __asm__("" : "+r"(pq));
    GetMotionNodeQuaternionPos(pq, pp, obj, *(int *)(node + 8), 1);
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
    vu0_scale3(L.a0, YUnitVector, limit);
    vu0_add3(L.a0, L.a0, L.v80);
    L.a0[3] = 1.0f;
    vu0_scale3(L.b0, YUnitVector, -limit);
    vu0_add3(L.b0, L.b0, L.v80);
    L.b0[3] = 1.0f;
    if (ClipCollisionDirectCallBack(L.buf, L.a0, L.b0, gcGlobalVar + 0x238, 0, 0, 0, func_00119338, &L.held) != 0) {
        res = dldResolve(k);
        if (res != 0)
            CharaCtrlSetScriptCtrlStatus(obj, *(int *)(res + 4));
    }
}

void SCRFuncResetVolumeTime0(void *actor)
{
    (*(int *)((char *)(getSCRDataCtrlWork(actor)) + 0x40AC)) = 0;
}

void SCRFuncVolumeTime0Main(void *a, int b, int c, int d, int e, int f, unsigned int *h)
{
    char buf[0x60];
    char *w = getSCRDataCtrlWork(a);
    s128 pos = **(s128 **)(*(char **)(w + 0x407C) + 0x134);
    char *p = dldResolve(h);

    if (p != 0 && CheckPositionInsideOfJudgeVolumeObject(buf, a, h, &pos))
        *(float *)(w + 0x40AC) += *(float *)(gcGlobalVar + 0x190);
    else
        *(int *)(w + 0x40AC) = 0;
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
    char *w = getSCRDataCtrlWork(obj);
    char *l = GetLayoutClass(obj);
    char *c = GetCharacterClass(obj);
    Vec4 m[4];
    Quad d;
    float a;
    float lim;

    quatPosToMatrix(m[0], (float *)(c + 0x470), *(float **)(l + 0x134));
    matInverse(m[0], m[0]);
    matApply(d.f, m[0], *(float **)(*(char **)(w + 0x407C) + 0x134));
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
    char *w = getSCRDataCtrlWork(obj);
    char *l = GetLayoutClass(obj);
    float *p = getPassageWork(w, 0);
    Vec4 m[4];
    Quad d;
    float a;
    float lim;

    if (p != 0) {
    quatPosToMatrix(m[0], *(float **)(l + 0x13C), *(float **)(l + 0x134));
    matInverse(m[0], m[0]);
    matApply(d.f, m[0], p);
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

void SCRFuncStartEventDemo(int a0, int flag, int a2, long a3, int unused, unsigned int *ref1, unsigned int *ref2, int cond, int p6, float f0, float f1, float f2, float f3)
{

    register int lp __asm__("$22") = p6;
    if (flag != 0 && _gameFlagChk(flag) != 0)
        return;
    if (execCondition((void *)a0, cond) == 0)
        return;
    createScrEventDemoManager(a0, (int)dldBase(ref1), a2, (int)dldResolve(ref2), flag, (int)f1, f0, lp, (int)f2, (int)a3, (int)f3);
}

/* The float parameter f0 is declared before cond: param copies are emitted in declaration
 * order, so cond's live range starts one insn later and outranks a0 in global alloc (cond $s3, a0 $s4).
 * The do-nothing `if (ref1 || f0)` branch gives ref1 $s0 and flag $s1; pad[4] gives the 0x10 bytes of locals. */
void SCRFuncStartEventDemoGameModeCheck(int a0, int flag, int a2, long a3, int unused, unsigned int *ref1, unsigned int *ref2, float f0, int cond, float f1, float f2, float f3)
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
    char *m = GetCharacterClass(a) + 0x1C0;
    char *w = getSCRDataCtrlWork(a);
    char *p = dldResolve(h);

    if (p == *(char **)m)
        updateAttackWaistIKWork(a, *(void **)(*(char **)(w + 0x407C) + 0x134));
}

void SCRFuncParentRelateInit(void *actor)
{
    int *w = (int *)(((char *)getSCRDataCtrlWork(actor)) + 0x40D8);

    w[0] = 0;
    w[1] = 0;
}

void SCRFuncParentRelateMain(void *obj, int a1, int a2, int a3, int a4, unsigned int *h)
{
    char *w = getSCRDataCtrlWork(obj);
    RelState *st = (RelState *)(w + 0x40D8);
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
        if (ColCont2_IsColStatus(getPlayerColCont2(*(int *)(w + 0x4078)), e->m, e->v)) {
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

    passage = (s128 *)getPassageWork(getSCRDataCtrlWork(), 0);
    if (passage == 0)
        return;
    L.v10 = *(s128 *)*(void **)(GetLayoutClass(obj) + 0x134);
    L.v20 = *passage;
    L.held.x = mask;
    L.held.y = ex;
    if (ClipCollisionDirectCallBack(L.buf, &L.v10, &L.v20, gcGlobalVar + 0x238, 0, 0, 0, func_00119378, &L.held) != 0) {
        float len;
        char *pa;
        char *pb;
        pa = (char *)&L.v10;
        pb = L.buf + 0x40;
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
    char *w = getSCRDataCtrlWork(obj);
    char *l = GetLayoutClass(obj);
    char buf[0x50];
    Quad n, pos, tgt, dir;

    if (ClipCollisionDirect(buf, *(void **)(l + 0x134), *(void **)(*(char **)(w + 0x407C) + 0x134), gcGlobalVar + 0x238)) {
        n.q = *GetGeometryPointerSurfacePlane(buf);
        n.f[1] = 0.0f;
        vu0_normalize3(n.f, n.f);
        vu0_scale3(tgt.f, n.f, -d1);
        vu0_add3(tgt.f, tgt.f, *(float **)(GetLayoutClass(obj) + 0x134));
        tgt.f[3] = 1.0f;
        if (ClipCollisionDirect(buf, *(void **)(GetLayoutClass(obj) + 0x134), &tgt, gcGlobalVar + 0x238)) {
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
    char *w = getSCRDataCtrlWork(obj);
    char *l = GetLayoutClass(obj);
    char buf[0x50];
    Quad n, pos, tgt, dir;

    if (ClipCollisionDirect(buf, *(void **)(l + 0x134), *(void **)(*(char **)(w + 0x407C) + 0x134), gcGlobalVar + 0x238)) {
        n.q = *GetGeometryPointerSurfacePlane(buf);
        n.f[1] = 0.0f;
        vu0_normalize3(n.f, n.f);
        vu0_scale3(tgt.f, n.f, d1);
        vu0_add3(tgt.f, tgt.f, *(float **)(*(char **)(w + 0x407C) + 0x134));
        tgt.f[3] = 1.0f;
        if (ClipCollisionDirect(buf, &tgt, *(void **)(*(char **)(w + 0x407C) + 0x134), gcGlobalVar + 0x238)) {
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
    char *w = getSCRDataCtrlWork(a);
    if (getHitPosWayCollision(w, &p, *(int *)(*(char **)(w + 0x407C) + 0x134), r))
        setAttainmentPos(w, &p);
}

void SCRFuncSetAttainPointPosForEventID(void *a, int id)
{
    Quad p;
    char *w = getSCRDataCtrlWork(a);
    if (getPointPosFromEvent(w, id, &p))
        setAttainmentPos(w, &p);
}

void SCRFuncSetAngryValue(void *actor, float fparg0)
{
    (*(float *)((char *)(getSCRDataCtrlWork(actor)) + 0x40F8)) = fparg0;
}

void SCRFuncAddAngryValue(void *actor, float fparg0)
{
    void *temp_v0;

    temp_v0 = getSCRDataCtrlWork(actor);
    (*(float *)((char *)(temp_v0) + 0x40F8)) = (float) ((*(float *)((char *)(temp_v0) + 0x40F8)) + fparg0);
}

void SCRFuncSetOrientCheckWork(void *actor, int a1, int a2, int a3, int t0, int t1, unsigned int *h2, int t3, unsigned int *h1)
{
    char *w = getSCRDataCtrlWork(actor);

    *(int *)(w + 0x40B8) = (int)dldResolve(h1);
    *(int *)(w + 0x40BC) = (int)dldResolve(h2);
}

void SCRFuncSetAutoBossGazePos(void)
{
    GAMEUTIL_set_auto_get_flag_boss_interest_position(1);
}

void SCRFuncForceSetPerceptionWork(void *actor)
{
    forceSetPerceptionWork(actor, (char *)getSCRDataCtrlWork(actor) + 16432);
}

void SCRFuncForceRenewLastPos(void *actor)
{
    forceRenewLastPosPerceptionWork(actor, (char *)getSCRDataCtrlWork(actor) + 16432);
}

void SCRFuncResetWormCtrlParam(int arg0)
{
    void *temp_v0;

    temp_v0 = getSCRDataCtrlWork((void *)arg0);
    if ((*(int *)((char *)(temp_v0) + 0x4090)) == 3) {
        resetVelocityWormCtrlWork(arg0, temp_v0 + 0x3D10);
    }
}

void SCRFuncSetRotColCheckWormCtrlParam(void *actor, int v)
{
    char *w = getSCRDataCtrlWork(actor);
    if (*(int *)(w + 0x4090) == 3)
        setRotColCheckWormCtrlWork(w + 0x3D10, v);
}

void SCRFuncSetMiddleTargetWormCtrlParam(void *actor, int v)
{
    char *w = getSCRDataCtrlWork(actor);
    if (*(int *)(w + 0x4090) == 3)
        setMiddleTargetWormCtrlWork(w + 0x3D10, v);
}

void SCRFuncSetAcceleParamWormCtrlParam(void *actor, float speed, float first, float second)
{
    void *data;
    void *work;

    data = getSCRDataCtrlWork(actor);
    if (*(int *)((char *)data + 0x4090) == 3) {
        work = (char *)data + 0x3D10;
        setAttainSpeedWormCtrlWork(work, speed);
        setAcceleParamWormCtrlWork(work, first, second);
    }
}

void SCRFuncResetAcceleParamWormCtrlParam(void *actor)
{
    void *data;
    void *work;
    char *param;

    data = getSCRDataCtrlWork(actor);
    if (*(int *)((char *)data + 0x4090) == 3) {
        work = (char *)data + 0x3D10;
        param = (char *)dldBase(*(unsigned int **)(GetScriptClass(actor) + 0x44));
        setAcceleParamWormCtrlWork(work, *(float *)(param + 0xC), *(float *)(param + 0x10));
    }
}

void SCRFuncSetSearchRadius(void *actor, float radius)
{
    setSearchRadius(getSCRDataCtrlWork(actor), radius);
}

static inline float fsqrt(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

void SCRFuncResetSearchRadius(void)
{
    setSearchRadius(getSCRDataCtrlWork(), fsqrt(RO_0018163C));
}

int SCRFuncSetSpeedByHorseForWormCtrl(void *actor, float minSpeed, float defSpeed, float scale,
                                       int a1, int a2, int a3, int t0, int t1, int cond)
{
    float speed;
    char *data;
    void *work;

    speed = getHorseInterpSpeed(SCRGetFirstObj(gcGlobalVar + 0x2B4));
    data = getSCRDataCtrlWork(actor);

    if (*(int *)(data + 0x4090) == 3) {
        work = data + 0x3D10;
        if (execCondition(actor, cond) && minSpeed <= speed)
            setAttainSpeedWormCtrlWork(work, speed * scale);
        else
            setAttainSpeedWormCtrlWork(work, defSpeed);
    }
}

void SCRFuncSetObstacleWormCtrl(void *actor, int v)
{
    char *w = getSCRDataCtrlWork(actor);
    if (*(int *)(w + 0x4090) == 3)
        setObstacleWormCtrlWork(w + 0x3D10, v);
}

void SCRFuncSetWorkIKAttainVector(void *obj)
{
    char *w = getSCRDataCtrlWork(obj);
    void *p = getPassageWork(w, 0);
    Vec4 v;
    Vec4 q;

    if (*(int *)(w + 0x4090) != 3 || p == 0)
        return;
    {
        char *l = GetLayoutClass(obj);

        vu0_sub4(v, p, *(void **)(l + 0x134));
    }
    vu0_normalize3(v, v);
    v[3] = 1.0f;
    GetQuaternionByAxisDirZY(&q, &v, &YUnitVector);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubz.x vf6, vf7, vf7z\n"
                         "vaddx.y vf6, vf0, vf6x\n"
                         "vsuby.x vf6, vf0, vf5y\n"
                         "vsubz.x vf6, vf6, vf5z\n"
                         "vaddw.z vf6, vf8, vf8w\n"
                         "vsub.w vf6, vf6, vf6\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.x vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(&v), "r"(&q) : "memory");
    setWormIKAttainXVector(getWormIKWork(obj), &v);
}

static inline float distXZ(float *a, float *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

int SCRFuncSetDistByHorseForWormCtrl(void *obj, int b, int c, int d, int e, int f, int cond, float minSpeed,
                                      float speed, float dist)
{
    float hs = getHorseInterpSpeed(SCRGetFirstObj(gcGlobalVar + 0x2B4));
    char *w = getSCRDataCtrlWork(obj);
    char *worm = w + 0x3D10;
    float diff;
    float s;

    if (*(int *)(w + 0x4090) == 3) {
        if (execCondition(obj, cond) && minSpeed <= hs) {
            diff = distXZ(*(float **)(GetLayoutClass(obj) + 0x134), *(float **)(*(char **)(w + 0x407C) + 0x134)) - dist;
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

static inline void quatToDir(float *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

/* c is pinned to $f20 so the degree constant can take $f12, as in the Original. */
void SCRFuncSetAttainPosForEscapeToPlayer(float angle, float minDist)
{
    Vec4 dir;
    Vec4 toPlayer;
    Vec4 best;
    Vec4 tmp;
    int hasPlayer;
    char *ctrl;
    PathInfo *path;
    float bestDist;
    register float c __asm__("$f20");
    float d;
    int i;
    unsigned j;

    ctrl = getSCRDataCtrlWork();
    hasPlayer = 0;
    path = getPathInfo(ctrl);
    quatToDir(dir, *(void **)(*(char **)(ctrl + 0x407C) + 0x13C));
    if (SCRGetFirstObj(gcGlobalVar + 0x2B8) != 0) {
        hasPlayer = 1;
        vu0_sub4(toPlayer, *(void **)(GetLayoutClass(SCRGetFirstObj(gcGlobalVar + 0x2B8)) + 0x134),
                 *(void **)(*(char **)(ctrl + 0x407C) + 0x134));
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

                vu0_sub4(tmp, pt, *(void **)(*(char **)(ctrl + 0x407C) + 0x134));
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
    char *w = getSCRDataCtrlWork(a);

    setPerceptionParam(w + 0x4030, dldResolve(h));
}

void SCRFuncChangeSegmentVariation(void *actor, int v)
{
    if (v != stagemanager_getSegmentVariation(actor))
        stagemanager_changeSegmentVariation(v);
}

void SCRFuncSetGripDamage(int actor, float d)
{
    char *w = getSCRDataCtrlWork(actor);

    player_SetGripDamage(*(int *)(w + 0x4078), d * *(float *)(gcGlobalVar + 0x180));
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
    void *temp_v0;

    temp_s1 = GetLayoutClass((void *)arg0);
    temp_v0 = getSCRDataCtrlWork(arg0);
    setAttainmentPosAndDirPos(temp_v0, (*(int *)((char *)(temp_s1) + 0x134)), (*(int *)((char *)((*(void **)((char *)(temp_v0) + 0x407C))) + 0x134)));
}

void SCRFuncSetCreateTempAttain(void *actor, int enabled)
{
    setCreateTempAttain(getSCRDataCtrlWork(actor), enabled);
}

static int func_00119338(void *surface, unsigned long *mask)
{
    return mask[1] == (*GetCollisionDBAttributeAdr(surface) & mask[0]);
}

static int func_00119378(void *collision, AttrRange *range)
{
    return (*GetCollisionDBAttributeAdr(collision) & range->mask) >= range->value;
}
