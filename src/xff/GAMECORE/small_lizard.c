/* GAMECORE Source group Kite_SucceedKitePathWork .. lizard_tail (no Original file name known): the small lizards and
 * geckos on walls and ground, their movement, spawning and leg placement. Built with -fno-strict-aliasing. */
#include "common.h"
#include "vu0.h"
#include "gamecore/small_lizard.h"

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))

extern int *DldSysUndefSymbol;
extern char *AI_GetCurMotionKind(void *);
extern char *AI_GetCurControlMode(void *);
extern void *isysGetThisSubThread(void);
extern char *GetLayoutClass(void *);
extern void SCRGetCharNodePos(float *, void *, int);
extern int AI_CheckHorseParent(void *);
extern char *GetScriptClass(void *);
extern int ControlMode_GEX_DEATH;
extern int ControlMode_GEX_RE_FALL_DEATH;
extern int ControlMode_GEX_DEATH_RE;
extern int ControlMode_SMALL_KAME_DEATH;
extern int ControlMode_GEX_RE_FALL;
extern int ControlMode_GEX_RE_CUT_TAIL;
extern int ControlMode_GEX_RE_FALL_CUT_TAIL;
extern char *GetCharacterClass(void *);
extern int GetGeometryPointerObject(void *);
extern Vec4 *GetCollisionDBPlane(void *);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern void *memset(void *, int, unsigned int);
extern int AI_CheckDamage_Impact(int, int);
extern int AI_CheckDamage_Sword(int, int);
extern int AI_CheckDamage_Reaction(int, int);
extern int AI_CheckDamage_SoundBow(int, int);
extern int AI_CheckNearArrow(void *, void *, void *);
extern void GAMEUTIL_get_object_scale(void *, int);
extern float iosGetRandom(void);
extern float AI_GetInterRatioOutCut(float, float, float, float, float);
extern char *GetScriptCharacterClass(void *);
extern SObjNode *getSObjNode(void *);
extern void gexsFlagSet(int, int);
extern void SetLayoutObjAccessSwitch(int, int);
extern ScriptDef *ScriptCtrlDef_SCRGoR;
extern ScriptDef *ScriptCtrlDef_SCRGoL;
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void SCRCharaTurnDirectInput(void *, float);
extern Vec4 ZUnitVector;
extern Vec4 ZUnitVectorInv;
extern void AI_GetHitPosPerpendicular(void *, void *, void *, void *, int);
extern int AI_CheckNormZero(void *);
extern GlobalVar gcGlobalVar;
extern void AI_GetSmallAnimalAIParam(void *, void *, void *, void *, void *, void *);
extern ScriptDef *ScriptCtrlDef_SCRDash;
extern ScriptDef *ScriptCtrlDef_SCRGoF;
extern ScriptDef *ScriptCtrlDef_SCRBack;
extern ScriptDef *ScriptCtrlDef_SCRStop;
extern ScriptDef *ScriptCtrlDef_SCRStopL;
extern ScriptDef *ScriptCtrlDef_SCRStopR;
extern ScriptDef *ScriptCtrlDef_SCRReFall;
extern ScriptDef *ScriptCtrlDef_SCRAccel;
extern ScriptDef *ScriptCtrlDef_SCRJump;
extern ScriptDef *ScriptCtrlDef_SCRDeath;
extern ScriptDef *ScriptCtrlDef_SCRDeathFall;
extern ScriptDef *ScriptCtrlDef_SCRShock;
extern ScriptDef *ScriptCtrlDef_SCRTailDamage;
extern ScriptDef *ScriptCtrlDef_SCRTailFallDamage;
extern void SCRSetRootScaleRatio(int, float);
extern void SCRSetCharaMotionPlaySpeedRatioDirect(int, float);
extern ScriptDef *ScriptCtrlDef_SCRFall;
extern int AI_OptFloatFrameSample(int, int);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int (*)(), int, int, int (*)(), int);
extern int AI_JudgeNotCharaObjFunc();
extern int AI_JudgeColAttrFunc();
extern Vec4 YUnitVectorInv;
extern void ParentLayoutObj(int, void *);
extern int StageManagerCheckAreaExist(int);
extern void scrRunM(int);
extern void AI_SetSurprisedArea(void *, float);
extern AnimalTypeTable SH_SmallAnimalTypeDEFAULT;
extern s128 ZeroPoint;
extern Vec4 XUnitVector;
extern Vec4 YUnitVector;
extern void AI_GetRandomCircleOfsXZ(float *, float, float);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void GetGeometryPointerQuaternion(float *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, void *);
extern void DivQuaternion(float *, float *, float *);
extern void AI_GetRandomRectOfsXY(float *, float, float, float, float);
extern void AI_InitAnimalOptimize(void *);
extern void AI_InitSurpriseArrow(void *);
extern void AI_InitGexCommonWork(void *);
extern void AI_SetAnimalWorkParam(void *, void *);
extern char rootPtn[];
extern int iosCreatePartition(void *, int);
extern void CharaCtrlResetCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern int getEditWorkInitData(int);
extern void *SCRGetFirstObj(void *);
extern void scrRun(void);
extern void AI_InitAnimalWork(void *, int);
extern float iosGetTableSin(short);
extern float iosGetTableCos(short);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void AI_GetNegaVector(void *, void *);
extern void *GetGeometryPointerCollisionDB(void *);
extern void SetQuaternionByAxisRotateVWithNoRegularizeRadian(void *, void *, float);
extern void AI_GetYRotQuaternion(void *, void *);
extern float iosGetACosfExact(float);
extern float iosGetATan2fExact(float, float);

#define P(p, o) (*(void **)((char *)(p) + (o)))
#define NEXT(state) I(s, 0x194) = state

/* Picks the next turn (5 none, 6 left, 7 right) once the timer passes the current one's length. */
#define chooseTurn(s, time, left, right) \
    { \
        float r = iosGetRandom(); \
        if (F(s, 0x12C) < F(s, 0x130)) { \
            if (r < left) \
                I(s, 0x19C) = 6; \
            else if (r < right) \
                I(s, 0x19C) = 7; \
            else \
                I(s, 0x19C) = 5; \
            F(s, 0x12C) = time; \
            F(s, 0x130) = 0.0f; \
        } \
    }

#define DT (*(float *)(getGlobals() + 0x190))

#define VU_QUAT_MUL(dst, a, b) \
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n" \
                         "lqc2 vf12, 0x0(%1)\n" \
                         "vmul.xyzw vf13, vf11, vf12\n" \
                         "vaddy.x vf13, vf13, vf13y\n" \
                         "vaddz.x vf13, vf13, vf13z\n" \
                         "vsubx.w vf13, vf13, vf13x\n" \
                         "vmulw.xyz vf14, vf12, vf11w\n" \
                         "vmulw.xyz vf15, vf11, vf12w\n" \
                         "vopmula.xyz ACC, vf12, vf11\n" \
                         "vopmsub.xyz vf16, vf11, vf12\n" \
                         "vadd.xyz vf13, vf14, vf15\n" \
                         "vadd.xyz vf13, vf13, vf16\n" \
                         "sqc2 vf13, 0x0(%2)\n" \
                         : : "r"(a), "r"(b), "r"(dst) : "memory")

#define Q(o) (*(s128 *)(a + (o)))
#define VU_QUAT_MUL_AI_SetQuaternionFromGP(dst, a, b)     __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"                          "lqc2 vf12, 0x0(%1)\n"                          "vmul.xyzw vf13, vf11, vf12\n"                          "vaddy.x vf13, vf13, vf13y\n"                          "vaddz.x vf13, vf13, vf13z\n"                          "vsubx.w vf13, vf13, vf13x\n"                          "vmulw.xyz vf14, vf12, vf11w\n"                          "vmulw.xyz vf15, vf11, vf12w\n"                          "vopmula.xyz ACC, vf12, vf11\n"                          "vopmsub.xyz vf16, vf11, vf12\n"                          "vadd.xyz vf13, vf14, vf15\n"                          "vadd.xyz vf13, vf13, vf16\n"                          "sqc2 vf13, 0x0(%2)\n"                          : : "r"(a), "r"(b), "r"(dst) : "memory")
#define CLIP(geo, from, to) ClipCollisionDirectCallBack(geo, from, to, (char *)&gcGlobalVar + 0x230, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0)

void Kite_SucceedKitePathWork(void *arg0, void *arg1)
{
    (*(long *)((char *)(arg0) + 0x10)) = (long) (*(long *)((char *)(arg1) + 0x10));
    (*(long *)((char *)(arg0) + 0x18)) = (long) (*(long *)((char *)(arg1) + 0x18));
    (*(long *)((char *)(arg0) + 0x20)) = (long) (*(long *)((char *)(arg1) + 0x20));
    (*(long *)((char *)(arg0) + 0x28)) = (long) (*(long *)((char *)(arg1) + 0x28));
    (*(long *)((char *)(arg0) + 0x30)) = (long) (*(long *)((char *)(arg1) + 0x30));
    (*(long *)((char *)(arg0) + 0x38)) = (long) (*(long *)((char *)(arg1) + 0x38));
    (*(long *)((char *)(arg0) + 0x40)) = (long) (*(long *)((char *)(arg1) + 0x40));
    (*(long *)((char *)(arg0) + 0x48)) = (long) (*(long *)((char *)(arg1) + 0x48));
    (*(long *)((char *)(arg0) + 0x50)) = (long) (*(long *)((char *)(arg1) + 0x50));
    (*(long *)((char *)(arg0) + 0x58)) = (long) (*(long *)((char *)(arg1) + 0x58));
    (*(long *)((char *)(arg0) + 0x60)) = (long) (*(long *)((char *)(arg1) + 0x60));
    (*(long *)((char *)(arg0) + 0x68)) = (long) (*(long *)((char *)(arg1) + 0x68));
    (*(long *)((char *)(arg0) + 0x70)) = (long) (*(long *)((char *)(arg1) + 0x70));
    (*(long *)((char *)(arg0) + 0x78)) = (long) (*(long *)((char *)(arg1) + 0x78));
    (*(long *)((char *)(arg0) + 0x80)) = (long) (*(long *)((char *)(arg1) + 0x80));
    (*(long *)((char *)(arg0) + 0x88)) = (long) (*(long *)((char *)(arg1) + 0x88));
    (*(long *)((char *)(arg0) + 0x90)) = (long) (*(long *)((char *)(arg1) + 0x90));
    (*(long *)((char *)(arg0) + 0x98)) = (long) (*(long *)((char *)(arg1) + 0x98));
    (*(long *)((char *)(arg0) + 0xA0)) = (long) (*(long *)((char *)(arg1) + 0xA0));
    (*(long *)((char *)(arg0) + 0xA8)) = (long) (*(long *)((char *)(arg1) + 0xA8));
    (*(long *)((char *)(arg0) + 0xB0)) = (long) (*(long *)((char *)(arg1) + 0xB0));
    (*(long *)((char *)(arg0) + 0xB8)) = (long) (*(long *)((char *)(arg1) + 0xB8));
    (*(long *)((char *)(arg0) + 0xC0)) = (long) (*(long *)((char *)(arg1) + 0xC0));
    (*(long *)((char *)(arg0) + 0xC8)) = (long) (*(long *)((char *)(arg1) + 0xC8));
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
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? t[3] : 0;
}

static int func_000ADF90(char *o)
{
    unsigned int *list = (unsigned int *)dldResolve((unsigned int *)(*(char **)(o + 0x20C) + 0x18));
    char *cur = AI_GetCurMotionKind(*(void **)(o + 0x44));
    int n = 0;
    int i;

    if (list != 0)
        n = dldCount((unsigned int *)(*(char **)(o + 0x20C) + 0x18));
    for (i = 0; i < n; i++) {
        if (cur == dldResolve(&list[i]))
            return 0;
    }
    return 1;
}

static int func_000AE118(char *obj)
{
    unsigned int *list = (unsigned int *)dldResolve((unsigned int *)(*(char **)(obj + 0x20C) + 0x1C));
    char *mode = AI_GetCurControlMode(*(void **)(obj + 0x44));
    int n = 0;
    int i;

    if (mode != 0)
        n = dldCount((unsigned int *)(*(char **)(obj + 0x20C) + 0x1C));
    for (i = 0; i < n; i++) {
        if (mode == dldResolve(&list[i]))
            return 0;
    }
    return 1;
}

static inline char *dldResolveReread(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((*h >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static int func_000AE2A0(char *a)
{
    void *th = isysGetThisSubThread();
    unsigned int *h = (unsigned int *)(*(char **)(a + 0x20C) + 0x20);
    unsigned int v = *h;
    int *t;
    char *p;
    char *lay;
    int n;
    int i;

    t = (v & 0x3FFFF) != 0 ? *(int **)((char *)h - (v & 0x3FFFF)) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        p = (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    else
        p = 0;
    lay = GetLayoutClass(th);
    n = 0;
    if (p != 0)
        n = dldCount((unsigned int *)(*(char **)(a + 0x20C) + 0x20));
    for (i = 0; i < n; i++) {
        float r = ((Ent *)p)[i].r;
        Vec4 pos;
        float d;

        SCRGetCharNodePos(pos.f, *(void **)(a + 0x44), (int)dldResolveReread(&((Ent *)p)[i].h));
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vaddy.x vf7, vf7, vf7y\n"
                             "vaddz.x vf7, vf7, vf7z\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0\n"
                             : "=f"(d) : "r"(pos.f), "r"(*(float **)(lay + 0x134)) : "$2");
        if (d < r * r)
            return 1;
    }
    return 0;
}

static int func_000AE498(HorseAIWork *w)
{
    if (20.0f < w->dist)
        return 0;
    if (w->dist < 3.0f && func_000AE2A0(w))
        return 1;
    if (!func_000ADF90(w))
        return 0;
    if (!func_000AE118(w))
        return 0;
    if (AI_CheckHorseParent(w->parent)) {
        if (w->dist < w->range * 4.0f)
            return 1;
        if (w->dist < 3.0f)
            return 1;
        if (w->dist < 10.0f && 5.0f < w->speed)
            return 1;
    } else {
        if (w->dist < 1.0f)
            return 1;
        if (w->dist < w->range + w->range)
            return 1;
        if (w->dist < 3.0f && 5.0f < w->speed)
            return 1;
    }
    return 0;
}

static inline char *dldBase(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (char *)t[4] : 0;
}

static int func_000AE5E8(char *unused)
{
    void *thread = isysGetThisSubThread();
    char *base = dldBase(*(unsigned int **)(GetScriptClass(thread) + 0x48));
    char *entry = base != 0 ? dldResolve((unsigned int *)base) : 0;
    char *kind;
    char *cur;

    do {
        if (entry == 0)
            return 0;
        kind = dldResolve((unsigned int *)(entry + 0x10));
        cur = AI_GetCurMotionKind(thread);
        if (kind != 0 && cur != 0 && kind == cur)
            return 1;
        return 0;
    } while (0);
}

static int func_000AE758(char *unused)
{
    void *thread = isysGetThisSubThread();
    char *base = dldBase(*(unsigned int **)(GetScriptClass(thread) + 0x48));
    char *entry = base != 0 ? dldResolve((unsigned int *)base) : 0;
    char *kind;
    char *cur;

    do {
        if (entry == 0)
            return 1;
        kind = dldResolve((unsigned int *)(entry + 0x14));
        cur = AI_GetCurMotionKind(thread);
        if (kind != 0 && kind == cur)
            return 0;
        return 1;
    } while (0);
}

static inline char *dldEntry(unsigned int *h)
{
    char *base = dldBase(h);
    return base != 0 ? dldResolve((unsigned int *)base) : 0;
}

static int func_000AE8C0(char *unused)
{
    void *thread = isysGetThisSubThread();
    char *entry = dldEntry(*(unsigned int **)(GetScriptClass(thread) + 0x48));
    char *a;
    char *b;
    char *cur;

    do {
        if (entry == 0)
            return 0;
        a = dldResolve((unsigned int *)(entry + 4));
        b = dldResolve((unsigned int *)(entry + 8));
        cur = AI_GetCurMotionKind(thread);
        if ((a != 0 && cur != 0 && a == cur) || (b != 0 && cur != 0 && b == cur))
            return 1;
        return 0;
    } while (0);
}

static inline int isFalling(int me)
{
    int mode = I(GetCharacterClass(me), 0x750);
    int falling = 1;

    if (mode == ControlMode_GEX_RE_FALL)
        goto done;
    {
        register int ref __asm__("$2") = ControlMode_GEX_RE_FALL_DEATH;

        if (mode == ref)
            goto done;
    }
    {
        register int ref __asm__("$2") = ControlMode_GEX_RE_CUT_TAIL;

        if (mode == ref)
            goto done;
    }
    falling = mode == ControlMode_GEX_RE_FALL_CUT_TAIL;
done:
    return falling;
}

static inline int onSteepGround(int me)
{
    char *layout = GetLayoutClass(me);
    Vec4 n;

    memset(&n, 0, 0x10);
    n.f[1] = 1.0f;
    if (I(layout, 0x124))
        n.q = GetCollisionDBPlane(layout + 0xC0)->q;
    if (n.f[1] <= 0.70710665f)
        return 1;
    return 0;
}

static inline int isDead(char *s)
{
    int me = isysGetThisSubThread();
    int mode = I(GetCharacterClass(me), 0x750);

    if (mode == ControlMode_GEX_DEATH || mode == ControlMode_GEX_RE_FALL_DEATH || mode == ControlMode_GEX_DEATH_RE ||
        mode == ControlMode_SMALL_KAME_DEATH)
        return 1;
    if (I(s, 0x1BC) && AI_CheckDamage_Impact(0, me))
        return 1;
    if (I(s, 0) == 2 && AI_CheckDamage_Sword(0, me))
        return 1;
    return 0;
}

static inline int isHit(char *s)
{
    int me = isysGetThisSubThread();
    char *layout = GetLayoutClass(me);
    Vec4 v;

    if (!I(s, 0x1BC) && AI_CheckDamage_Impact(0, me))
        return 1;
    return AI_CheckNearArrow(&v, P(layout, 0x134), s + 0x1B4);
}

static inline int isStartled(char *s)
{
    int me = isysGetThisSubThread();

    if (I(s, 0) == 2 && (AI_CheckDamage_Reaction(0, me) || AI_CheckDamage_SoundBow(0, me)))
        return 1;
    return 0;
}

static inline int inView(char *s)
{
    if (F(s, 0xF4) < F(s, 0x30) && F(s, 0xF8) < F(s, 0x34) && -F(s, 0x34) < F(s, 0xF8))
        return 1;
    return 0;
}

static inline int atWall(char *s)
{
    if (I(s, 0x1D4) && F(s, 0x1E8) < 0.0f)
        return 1;
    if (I(s, 0x1D8) && F(s, 0x1F8) < 0.0f)
        return 1;
    return 0;
}

static inline int canSee(char *s)
{
    return inView(s) != 0;
}

static inline int isFar(char *s)
{
    if (F(s, 0x134) > 20.0f)
        return 1;
    return 0;
}

/* 1 when the target is out of view and the 0x138 timer has passed 20. */
static inline int isLost(char *s)
{
    if (inView(s))
        return 0;
    if (F(s, 0x138) > 20.0f)
        return 1;
    return 0;
}

static inline int inWater(int me)
{
    char *layout = GetLayoutClass(me);

    if (I(layout, 0x124) && (*GetCollisionDBAttributeAdr(layout + 0xC0) & 0xF80000000) == 0x180000000)
        return 1;
    return 0;
}

static inline float minf(float a, float b)
{
    return a < b ? a : b;
}

/* 1 once the action's time is up and the target is out of range; a horse's range grows with its speed (0x140). */
static inline int isAway(char *s, float range)
{
    if (F(s, 0x128) < F(s, 0x124))
        return 0;
    if (AI_CheckHorseParent(I(s, 0x44))) {
        if (F(s, 0x140) > 3.0f) {
            if (!(F(s, 0x90) < F(s, 0x140) * 3.0f))
                goto away;
            goto near;
        } else {
            if (!(F(s, 0x90) < range))
                goto away;
            goto near;
        }
    away:
        return 1;
    near:
        return 0;
    }
    if (F(s, 0x90) < range)
        return 0;
    return 1;
}

static inline int leftGround(char *s)
{
    int me = isysGetThisSubThread();
    char *layout = GetLayoutClass(I(s, 0x44));

    if (F(s, 0x128) < F(s, 0x124))
        return 0;
    return GetGeometryPointerObject(layout + 0xC0) != me;
}

/* 1 when the animal has sunk more than a tenth of its height below its start (0x1B0). */
static inline int isSunk(char *s)
{
    int me = isysGetThisSubThread();
    char *layout = GetLayoutClass(me);
    Vec4 scale;
    float depth;

    GAMEUTIL_get_object_scale(&scale, me);
    depth = scale.f[1] * 0.1f;
    if (F(P(layout, 0x134), 4) - F(s, 0x1B0) < -depth)
        return 1;
    return 0;
}

static inline int hasStopped(char *s)
{
    if (F(s, 0xC8) <= 0.0f)
        return 1;
    return 0;
}

static inline int onLand(int me)
{
    return !inWater(me);
}

/* Chooses the animal's next action (0x194) from the current one (0x190). */
static void func_000AEAD0(char *s)
{
    if (!I(s, 0x1AC) && isDead(s)) {
        NEXT(28);
        return;
    }
    if (I(s, 0x190) < 28 && I(s, 0x1C4) == 1) {
        if (onSteepGround(isysGetThisSubThread()))
            NEXT(24);
        else
            NEXT(23);
        return;
    }
    if (I(s, 0x190) < 28 && I(s, 0x190) != 23 && I(s, 0x190) != 24 && isHit(s)) {
        NEXT(25);
        return;
    }
    if (I(s, 0x190) < 28 && isStartled(s) && !isFalling(isysGetThisSubThread())) {
        NEXT(26);
        return;
    }
    switch (I(s, 0x190)) {
    case 1:
        if (F(s, 0x128) < F(P(s, 0x40), 4)) {
            if (func_000AE498(s)) {
                if (inView(s))
                    NEXT(4);
                else
                    NEXT(16);
            }
        } else if (func_000AE5E8(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (isFar(s))
            NEXT(19);
        else if (isLost(s))
            NEXT(18);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (func_000AE498(s)) {
            if (inView(s))
                NEXT(4);
            else
                NEXT(16);
        } else if (!inView(s))
            NEXT(14);
        else if (F(s, 0x128) > F(s, 0x124))
            NEXT(2);
        break;
    case 4:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (!inView(s)) {
            if (F(s, 0x90) < 4.0f || !I(s, 0x120))
                NEXT(16);
            else
                NEXT(14);
        } else if (isAway(s, minf(6.0f, F(s, 0x30) * 0.5f)))
            NEXT(1);
        else if (F(s, 0x128) > F(s, 0x124) && !func_000AE498(s))
            NEXT(1);
        break;
    case 2:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (func_000AE498(s)) {
            if (!inView(s))
                NEXT(16);
            else
                NEXT(4);
        } else if (!inView(s)) {
            if (I(s, 0x120))
                NEXT(14);
            else
                NEXT(16);
        } else if (F(s, 0x128) > F(s, 0x124))
            NEXT(1);
        break;
    case 14:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (func_000AE498(s)) {
            if (!inView(s))
                NEXT(16);
            else
                NEXT(4);
        } else if (F(s, 0x128) > F(s, 0x124)) {
            if (inView(s))
                NEXT(15);
            else
                NEXT(20);
        }
        break;
    case 15:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (hasStopped(s))
            NEXT(2);
        break;
    case 16:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (isFar(s))
            NEXT(19);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (isLost(s))
            NEXT(18);
        else if (inView(s) && func_000AE498(s))
            NEXT(4);
        else if (func_000AE498(s))
            NEXT(16);
        else if (isAway(s, minf(6.0f, F(s, 0x30) * 0.5f)))
            NEXT(1);
        break;
    case 20:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (func_000AE498(s))
            NEXT(16);
        else if (isFar(s))
            NEXT(19);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (inView(s))
            NEXT(1);
        else if (isLost(s))
            NEXT(18);
        else if (F(s, 0x128) > F(s, 0x124))
            NEXT(1);
        break;
    case 17:
        if (isFar(s))
            NEXT(19);
        else if (!inWater(isysGetThisSubThread())) {
            if (isLost(s))
                NEXT(18);
            else
                NEXT(2);
        } else if (F(s, 0x128) > F(s, 0x124))
            NEXT(1);
        break;
    case 18:
        if (isFar(s))
            NEXT(19);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (canSee(s))
            NEXT(2);
        else if (func_000AE498(s))
            NEXT(16);
        else if (F(s, 0x128) > F(s, 0x124))
            NEXT(1);
        break;
    case 19:
        if (onLand(isysGetThisSubThread()))
            NEXT(2);
        else if (F(s, 0x128) > F(s, 0x124))
            NEXT(1);
        break;
    case 21:
        if (F(s, 0x128) > F(s, 0x124))
            NEXT(22);
        break;
    case 22:
        if (F(s, 0x128) > F(s, 0x124))
            NEXT(2);
        break;
    case 10:
        if (leftGround(s))
            NEXT(11);
        break;
    case 11:
        if (func_000AE758(s))
            NEXT(1);
        break;
    case 23:
        if (I(s, 0x1CC) && !isFalling(isysGetThisSubThread()))
            NEXT(4);
        break;
    case 24:
        if (I(s, 0x1CC) && !isFalling(isysGetThisSubThread()))
            NEXT(4);
        break;
    case 25:
        NEXT(4);
        break;
    case 26:
        NEXT(4);
        break;
    case 28:
        if (func_000AE8C0(s))
            NEXT(29);
        break;
    case 29:
        if (isSunk(s))
            NEXT(30);
        break;
    }
}

/* 1 when the ground under the animal is steeper than 45 degrees. */
static inline int isSteep(Vec4 *n)
{
    char *lay = GetLayoutClass(isysGetThisSubThread());
    memset(n, 0, sizeof(*n));
    n->f[1] = 1.0f;
    if (*(int *)(lay + 0x124) != 0)
        n->q = GetCollisionDBPlane(lay + 0xC0)->q;
    return n->f[1] <= 0.70710665f;
}

static inline int isReFall(int m)
{
    if (m == ControlMode_GEX_RE_FALL) return 1;
    if (m == ControlMode_GEX_RE_FALL_DEATH) return 1;
    if (m == ControlMode_GEX_RE_CUT_TAIL) return 1;
    return m == ControlMode_GEX_RE_FALL_CUT_TAIL;
}

static void func_000AFCE8(GexWork *w)
{
    Vec4 t;
    Vec4 n;
    int th;

    th = isysGetThisSubThread();
    if (w->state == w->next)
        return;
    w->n12C = 0;
    w->f200 = 1.0f;
    w->n128 = 0;
    switch (w->next) {
    case 1:
        if (w->state == 18)
            w->n138 = 0;
        w->f124 = w->rand40[1] + w->rand40[0] * iosGetRandom();
        break;
    case 2:
        w->n134 = 0;
        w->f124 = iosGetRandom() * 5.0f + 3.0f;
        break;
    case 4:
        w->f124 = AI_GetInterRatioOutCut(w->f140, 3.0f, 10.0f, 1.0f, 1.5f) * 5.0f;
        break;
    case 14:
        w->f124 = 1.5f / w->f1D0;
        break;
    case 16:
        w->f124 = AI_GetInterRatioOutCut(w->f140, 3.0f, 10.0f, 1.0f, 1.5f) * 5.0f;
        if (w->state == 18)
            w->n138 = 0;
        break;
    case 20:
        if (w->state == 18)
            w->n138 = 0;
        w->f124 = 5.0f / w->f1D0;
        break;
    case 17:
        w->f124 = 5.0f / w->f1D0;
        break;
    case 18:
        w->f124 = 5.0f / w->f1D0;
        break;
    case 19:
        w->f124 = 5.0f / w->f1D0;
        break;
    case 21:
        if (w->kind == 2)
            w->f124 = 5.0f;
        else
            w->f124 = 1.5f / w->f1D0;
        if (w->n1D4 != 0)
            t.q = w->v1E0.q;
        else
            t.q = w->v1F0.q;
        if (0.0f <= t.f[0])
            w->n19C = 7;
        else
            w->n19C = 6;
        break;
    case 22:
        w->f124 = 1.0f / w->f1D0;
        break;
    case 10:
        w->f124 = 30.0f;
        break;
    case 23:
        if (isReFall(*(int *)(GetCharacterClass(isysGetThisSubThread()) + 0x750))) {
            ScriptWork *sw = *(ScriptWork **)(GetScriptCharacterClass(th) + 0x1200);
            if (sw != 0 && sw->p10 != 0)
                *sw->p10 = 1;
        } else {
            w->n1A0 = 0x31;
        }
        break;
    case 26:
        if (isSteep(&n))
            w->n1A0 = 0x30;
        else
            w->n1A0 = 0x35;
        break;
    case 28:
        isysGetThisSubThread();
        w->n1AC = 1;
        w->n1C8 = 1;
        if (!isSteep(&n))
            w->n1A0 = 0x32;
        break;
    case 29: {
        int t2 = isysGetThisSubThread();
        SObjNode *o;
        w->f1B0 = *(float *)(*(char **)(GetLayoutClass(t2) + 0x134) + 4) + 0.03f;
        o = getSObjNode(t2);
        if (o != 0)
            gexsFlagSet(o->s50, o->flag);
        break;
    }
    case 30:
        SetLayoutObjAccessSwitch(isysGetThisSubThread(), 0);
        break;
    }
}

static inline void quatRotate(float *out, float *q, float *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(q), "r"(v));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static void func_000B0160(Actor *a, float *pos, int mode, float k)
{
    void *th = isysGetThisSubThread();
    Vec4 d;

    quatRotate(d.f, a->rot.f, pos);
    if (mode == 12) {
        if (0.0f < d.f[0]) {
            a->dir = 6;
            a->speed = -k * a->turn;
        } else {
            a->dir = 7;
            a->speed = k * a->turn;
        }
    } else {
        if (d.f[0] < 0.0f) {
            a->dir = 6;
            a->speed = -k * a->turn;
        } else {
            a->dir = 7;
            a->speed = k * a->turn;
        }
    }
    if (a->speed < 0.0f ? -0.5f < a->speed : a->speed < 0.5f) {
        if (a->speed < 0.0f)
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoL->status);
        else
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoR->status);
        SCRCharaTurnDirectInput(th, a->speed);
    } else {
        if (a->speed < 0.0f)
            a->motion = 0x2C;
        else
            a->motion = 0x2D;
    }
}

static inline void rotateTo(void *out, void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         : : "r"(v));
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         : : "r"(q));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

static inline float vlen(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2", "memory");
    return d;
}

static inline void normalize(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline float vdot(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

/* Steers a rider's mount away from its target: decides on a turn from the distance, the direction and the horse. */
static void func_000B0350(char *s)
{
    Vec4 d;
    Vec4 from;
    Vec4 ahead;
    Vec4 hit;
    Vec4 local;
    int me = isysGetThisSubThread();
    float ratio;
    float len;
    float dot;
    char *target;
    char *mine;

    I(s, 0x1A0) = 0x28;
    if (AI_CheckHorseParent(I(s, 0x44)))
        ratio = AI_GetInterRatioOutCut(F(s, 0x140), 0.0f, 1.0f, 1.0f, 1.1f);
    else
        ratio = AI_GetInterRatioOutCut(F(s, 0x140), 3.0f, 10.0f, 1.0f, 1.1f);
    if (F(s, 0x200) < ratio)
        F(s, 0x200) = ratio;
    target = GetLayoutClass(I(s, 0x44));
    mine = GetLayoutClass(me);
    {
        void *q = P(target, 0x13C);

        rotateTo(&ahead, &ZUnitVector, q);
    }
    vu0_add3(&ahead, P(target, 0x134), &ahead);
    from.q = *(s128 *)P(target, 0x134);
    AI_GetHitPosPerpendicular(&hit, P(mine, 0x134), &from, &ahead, 0);
    vu0_sub3(&d, &hit, P(mine, 0x134));
    len = vlen(&d);
    if (len > 0.0001f)
        vu0_scale4(&d, &d, 1.0f / len);
    else
        d.q = ZUnitVector.q;
    rotateTo(&local, &d, s + 0x180);
    local.f[1] = 0.0f;
    normalize(&local);
    dot = vdot(&ZUnitVectorInv, &local);
    if (len < 0.1f)
        dot = -1.0f;
    if (AI_CheckHorseParent(I(s, 0x44)) && F(s, 0x140) > 3.0f) {
        if (F(s, 0x9C) > -0.5f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, 1.0f);
        } else {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, (dot + 1.0f) * 0.5f);
        }
    } else if (F(s, 0x90) < 5.0f) {
        if (dot > 0.5f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, 1.0f);
        } else if (dot > -0.5f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, 1.0f);
        } else {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, (dot + 1.0f) * 0.5f);
        }
    } else if (F(s, 0x90) < 10.0f) {
        if (dot >= 0.0f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, 1.0f);
        } else {
            I(s, 0x19C) = 5;
            F(s, 0x204) = 0.0f;
            F(s, 0x12C) = 0.0f;
        }
    } else {
        float time = iosGetRandom();

        chooseTurn(s, time, 0.2f, 0.4f);
        switch (I(s, 0x19C)) {
        case 5:
            F(s, 0x204) = 0.0f;
            break;
        case 7:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRGoR->status);
            F(s, 0x204) = F(s, 0x1A4) * 0.25f;
            SCRCharaTurnDirectInput(me, F(s, 0x204));
            break;
        case 6:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRGoL->status);
            F(s, 0x204) = F(s, 0x1A4) * -0.25f;
            SCRCharaTurnDirectInput(me, F(s, 0x204));
            break;
        }
    }
}

static void func_000B0A90(char *o)
{
    void *th = isysGetThisSubThread();

    I(o, 0x1A0) = 0x29;
    if (!inView(o) && F(o, 0xFC) < 0.0f) {
        float t, h, r;
        char *target = *(char **)(o + 0x40);

        t = iosGetRandom();
        h = F(target, 8);
        r = iosGetRandom();
        if (F(o, 0x12C) < F(o, 0x130)) {
            if (r < h) I(o, 0x19C) = 6; else if (r < h + h) I(o, 0x19C) = 7; else I(o, 0x19C) = 5;
            F(o, 0x12C) = t;
            I(o, 0x130) = 0;
        }
        if ((unsigned)(I(o, 0x19C) - 6) < 2)
            func_000B0160(o, o + 0xD0, 12, 0.25f);
    } else {
        float t, r;

        t = iosGetRandom() * 0.5f;
        r = iosGetRandom();
        if (F(o, 0x12C) < F(o, 0x130)) {
            if (r < 0.2f) I(o, 0x19C) = 6; else if (r < 0.4f) I(o, 0x19C) = 7; else I(o, 0x19C) = 5;
            F(o, 0x12C) = t;
            I(o, 0x130) = 0;
        }
        switch (I(o, 0x19C)) {
        case 5:
            I(o, 0x204) = 0;
            break;
        case 7:
            F(o, 0x204) = F(o, 0x1A4) * 0.25f;
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoR->status);
            SCRCharaTurnDirectInput(th, F(o, 0x204));
            break;
        case 6:
            F(o, 0x204) = F(o, 0x1A4) * -0.25f;
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoL->status);
            {
                float f = -F(o, 0x204);
                SCRCharaTurnDirectInput(th, f);
            }
            break;
        }
    }
}

/* Pins 1.0f to $f20 like the original so 3.0f loads straight into $f13. */
static void func_000B0D08(char *c)
{
    Vec4 v;
    float ratio;
    float f12;
    register float one __asm__("$f20") = 1.0f;
    float three;
    int r;

    *(int *)(c + 0x1A0) = 0x28;
    v.q = *(s128 *)(c + 0xC0);
    v.f[1] = 0.0f;
    three = 3.0f;
    if (AI_CheckHorseParent(*(int *)(c + 0x44)) != 0) {
        ratio = AI_GetInterRatioOutCut(*(float *)(c + 0x140), 0.0f, one, one, 1.0999999047f);
    } else {
        ratio = AI_GetInterRatioOutCut(*(float *)(c + 0x140), three, 10.0f, one, 1.0999999047f);
    }
    if (*(float *)(c + 0x200) < ratio) {
        *(float *)(c + 0x200) = ratio;
    }
    r = AI_CheckNormZero(&v);
    f12 = 0.0f;
    if (r != 0) {
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(&v) : "memory");
        f12 = (v.f[2] + 1.0f) * 0.5f;
    }
    func_000B0160(c, c + 0xD0, 0xC, f12);
}

static inline void turnLeft(Actor *a, void *th)
{
    a->speed = a->turn * -0.25f;
    CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoL->status);
    SCRCharaTurnDirectInput(th, a->speed);
}

static inline void turnRight(Actor *a, void *th)
{
    a->speed = a->turn * 0.25f;
    CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoR->status);
    SCRCharaTurnDirectInput(th, a->speed);
}

static void func_000B0E28(Actor *a)
{
    void *th = isysGetThisSubThread();
    float t = iosGetRandom() + 1.0f;
    float r = iosGetRandom();

    if (a->timer < a->limit) {
        if (r < 0.2f)
            a->dir = 6;
        else if (r < 0.4f)
            a->dir = 7;
        else
            a->dir = 5;
        a->timer = t;
        a->limit = 0.0f;
    }
    a->motion = 0x29;
    switch (a->dir) {
    case 5:
        a->speed = 0.0f;
        break;
    case 7:
        turnRight(a, th);
        break;
    case 6:
        turnLeft(a, th);
        break;
    }
}

static inline void quatConjSwapped(float *out, float *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static void func_000B0F90(Actor *a)
{
    void *th = isysGetThisSubThread();
    CharWork *ch = GetCharacterClass(th);

    a->hit = 0;
    if (a->state == 7 && (a->hit = ch->target) != 0) {
        char *lay = GetLayoutClass(th);
        Vec4 pos;
        Vec4 d;
        Vec4 q;
        int id;

        id = ch->targetId;
        pos.q = ch->targetPos.q;
        vu0_sub3(d.f, pos.f, *(float **)(lay + 0x134));
        quatConjSwapped(q.f, *(float **)(lay + 0x13C));
        quatRotate(d.f, q.f, d.f);
        a->fallDir.q = d.q;
        if (id == a->id)
            a->hit = 0;
    } else if (a->state == 2) {
        char *lay = GetLayoutClass(th);

        if (*(int *)(lay + 0x124) != 0
            && (*GetCollisionDBAttributeAdr(lay + 0xC0) & (0xF800UL << 20)) == (0xE000UL << 18)) {
            a->fallDir.q = ZUnitVectorInv.q;
            a->hit = 1;
        }
    }
}

static inline void quatRotateVector(Vec4 *out0, float *quat0, Vec4 *vec0)
{
    register Vec4 *vec __asm__("$2") = vec0;
    register Vec4 *out __asm__("$4") = out0;
    register float *quat __asm__("$3") = quat0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

/* The copy into m+0x170 comes before ndir's address so the sq keeps the m+0x170 form; len and g are pinned to $f1 as in the Original. */
static void func_000B1128(char *m)
{
    char sp[0x10] __attribute__((aligned(16)));
    int th = isysGetThisSubThread();
    char *lc = GetLayoutClass(th);
    char *tl = GetLayoutClass(*(int *)(m + 0x44));
    char *cc = GetCharacterClass(th);
    char *ndir;
    char *conj;
    char *dirq;
    register float g __asm__("$f1");
    register float len __asm__("$f1");
    char *gp;

    func_000B0F90(m);
    *(int *)(m + 0x1D8) = 0;
    *(int *)(m + 0x1A0) = 0x27;
    quatRotateVector((Vec4 *)(m + 0x160), (float *)*(char **)(lc + 0x13C), &ZUnitVectorInv);
    *(s128 *)(m + 0x170) = *(s128 *)(m + 0x160);
    ndir = m + 0x170;
    __asm__ __volatile__("" : : : "memory");
    *(int *)(m + 0x174) = 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(ndir) : "memory");
    conj = m + 0x180;
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(*(char **)(lc + 0x13C)), "r"(conj) : "memory");
    dirq = m + 0x160;
    AI_GetSmallAnimalAIParam(m + 0x50, *(char **)(tl + 0x134), *(char **)(lc + 0x134), conj, dirq, ndir);
    AI_GetSmallAnimalAIParam(m + 0xB0, m + 0x20, *(char **)(lc + 0x134), conj, dirq, ndir);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(sp), "r"(m + 0x150), "r"(*(char **)(tl + 0x134)) : "memory");
    gp = (char *)&gcGlobalVar;
    g = *(float *)(gp + 0x190);
    if (0.0f < g) {
        float inv = 1.0f / g;
        __asm__ __volatile__("mfc1 $2, %2\n"
                             "lqc2 vf5, 0x0(%1)\n"
                             "qmtc2.ni $2, vf6\n"
                             "vmulx.xyzw vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf7, 0x0(%1)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             ".word 0x4BA703BD\n"
                             "vwaitq\n"
                             "cfc2.ni $2, $vi22\n"
                             "mtc1 $2, %0\n"
                             : "=f"(len) : "r"(sp), "f"(inv) : "$2", "memory");
        *(float *)(m + 0x140) = len;
        *(float *)(m + 0x148) = (len - *(float *)(m + 0x144)) / *(float *)(gp + 0x190);
    }
    *(float *)(m + 0x1A4) = *(float *)(*(char **)(cc + 0x1140) + 0x44);
}

static inline void quatConj(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(q), "r"(out) : "memory");
}

/* Stands still or looks around: steps away from a target that is close and aware, otherwise picks a random idle. */
static inline void idle(char *s)
{
    int me = isysGetThisSubThread();
    float r = iosGetRandom();

    if ((F(s, 0x13C) >= 2.0f && F(s, 0x90) < 2.0f) || (F(s, 0x13C) >= 3.0f && F(s, 0x90) < 3.0f)) {
        if (F(s, 0x9C) >= 0.0f)
            I(s, 0x1A0) = 0x2A;
        else
            I(s, 0x1A0) = 0x29;
        I(s, 0x19C) = 5;
    } else if (r < 0.002f) {
        I(s, 0x1A0) = 0x2C;
        I(s, 0x19C) = 6;
    } else if (r < 0.004f) {
        I(s, 0x1A0) = 0x2D;
        I(s, 0x19C) = 7;
    } else if (r < 0.006f) {
        I(s, 0x1A0) = 0x2A;
        I(s, 0x19C) = 5;
    } else {
        I(s, 0x1A0) = 0x2B;
        I(s, 0x19C) = 5;
    }
}

static inline void turnToTarget(char *s)
{
    int me = isysGetThisSubThread();
    Vec4 v;
    void *q = s + 0x180;

    rotateTo(&v, s + 0xD0, q);
    if (v.f[0] >= 0.0f) {
        I(s, 0x19C) = 6;
        I(s, 0x1A0) = 0x2C;
    } else {
        I(s, 0x19C) = 7;
        I(s, 0x1A0) = 0x2D;
    }
}

static inline void moveUp(int me, float speed)
{
    F(P(GetLayoutClass(me), 0x134), 4) += gcGlobalVar.dt * speed;
}

static inline void goHome(char *s)
{
    Vec4 v;
    float ratio;

    I(s, 0x1A0) = 0x29;
    v.q = *(s128 *)(s + 0xC0);
    v.f[1] = 0.0f;
    if (AI_CheckNormZero(&v)) {
        normalize(&v);
        {
            register float one __asm__("$f1") = 1.0f;

            ratio = (v.f[2] + one) * 0.5f;
        }
    } else
        ratio = 0.0f;
    func_000B0160(s, s + 0xD0, 12, ratio);
}

/* Walks towards the target point, stopping when it is right behind. "live" keeps $a0 in use across the test, which
 * makes the branch a likely one as in the Original. */
static inline void approach(char *s)
{
    Vec4 d;
    Vec4 local;
    Vec4 inv;
    char *layout = GetLayoutClass(isysGetThisSubThread());
    float ratio;
    float limit;
    register int live __asm__("$4");

    vu0_sub3(&d, s + 0x110, P(layout, 0x134));
    quatConj(&inv, P(layout, 0x13C));
    rotateTo(&local, &d, &inv);
    I(s, 0x1A0) = 0x29;
    local.f[1] = 0.0f;
    if (AI_CheckNormZero(&local)) {
        normalize(&local);
        __asm__("" : "=r"(live));
        limit = -0.9f;
        if (local.f[2] < limit) {
            __asm__("" : : "r"(live));
            ratio = 0.0f;
        } else
            ratio = 1.0f;
    } else
        ratio = 0.0f;
    func_000B0160(s, &d, 12, ratio);
}

/* Runs one frame of the animal's action (0x194): chooses its movement (0x1A0) and starts the matching script. */
static void func_000B1378(char *s)
{
    int me = isysGetThisSubThread();

    switch (I(s, 0x194)) {
    case 4:
        func_000B0350(s);
        break;
    case 2:
        func_000B0A90(s);
        break;
    case 1:
        idle(s);
        F(s, 0x204) = 0.0f;
        break;
    case 14:
        if (I(s, 0x190) != I(s, 0x194)) {
            if (vdot(s + 0xD0, s + 0x160) >= 0.0f) {
                I(s, 0x19C) = 9;
                I(s, 0x1A0) = 0x29;
            } else {
                I(s, 0x19C) = 8;
                I(s, 0x1A0) = 0x2A;
            }
        }
        F(s, 0x204) = 0.0f;
        break;
    case 15:
        {
            turnToTarget(s);
        }
        F(s, 0x204) = 0.0f;
        break;
    case 26:
        F(s, 0x204) = 0.0f;
        break;
    case 16:
        func_000B0D08(s);
        break;
    case 20:
        {
            goHome(s);
        }
        break;
    case 17:
        {
            approach(s);
        }
        break;
    case 18:
    case 19:
        func_000B0E28(s);
        break;
    case 21:
        I(s, 0x1A0) = 0x2A;
        F(s, 0x204) = 0.0f;
        break;
    case 22:
        if (I(s, 0x19C) == 6)
            I(s, 0x1A0) = 0x2C;
        else
            I(s, 0x1A0) = 0x2D;
        break;
    case 10: {
        int th = isysGetThisSubThread();

        if (GetGeometryPointerObject(GetLayoutClass(I(s, 0x44)) + 0xC0) == th)
            F(s, 0x128) = 0.0f;
        F(s, 0x204) = 0.0f;
        break;
    }
    case 11:
        I(s, 0x1A0) = 0x34;
        break;
    case 23:
        if (isFalling(isysGetThisSubThread()))
            I(s, 0x1A0) = 0x36;
        F(s, 0x204) = 0.0f;
        F(s, 0x1C4) = 0.0f;
        break;
    case 24:
        {
        if (onSteepGround(isysGetThisSubThread()))
            I(s, 0x1A0) = 0x30;
        else
            I(s, 0x1A0) = 0x37;
        }
        F(s, 0x204) = 0.0f;
        F(s, 0x1C4) = 0.0f;
        break;
    case 25:
        {
        if (onSteepGround(isysGetThisSubThread()))
            I(s, 0x1A0) = 0x30;
        else
            I(s, 0x1A0) = 0x28;
        }
        F(s, 0x204) = 0.0f;
        break;
    case 28:
        {
        if (onSteepGround(isysGetThisSubThread()))
            I(s, 0x1A0) = 0x33;
        }
        F(s, 0x204) = 0.0f;
        break;
    case 30:
        break;
    case 29: {
        int th = isysGetThisSubThread();

        if (F(s, 0x128) > 3.0f)
            moveUp(th, -0.1f);
        I(s, 0x1A0) = 0x27;
        break;
    }
    }
    SCRSetRootScaleRatio(me, F(s, 0x1A8));
    SCRSetCharaMotionPlaySpeedRatioDirect(me, F(s, 0x200));
    switch (I(s, 0x1A0)) {
    case 0x28:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRDash->status);
        break;
    case 0x29:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRGoF->status);
        break;
    case 0x2A:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRBack->status);
        break;
    case 0x2B:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRStop->status);
        break;
    case 0x2C:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRStopL->status);
        break;
    case 0x2D:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRStopR->status);
        break;
    case 0x30:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRReFall->status);
        break;
    case 0x31:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRAccel->status);
        break;
    case 0x34:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRJump->status);
        break;
    case 0x32:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRDeath->status);
        break;
    case 0x33:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRDeathFall->status);
        break;
    case 0x35:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRShock->status);
        break;
    case 0x36:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRTailDamage->status);
        break;
    case 0x37:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRTailFallDamage->status);
        break;
    case 0x27:
    case 0x2E:
    case 0x2F:
        break;
    }
}

static inline char *getGlobals(void)
{
    return (char *)&gcGlobalVar;
}

static inline int onAttr(void)
{
    char *lay = GetLayoutClass(isysGetThisSubThread());

    if (*(int *)(lay + 0x124) != 0
        && (*GetCollisionDBAttributeAdr(lay + 0xC0) & (0xF800UL << 20)) == (0xC000UL << 17))
        return 1;
    return 0;
}

static void func_000B1BC8(char *a)
{
    char *l2 = GetLayoutClass(*(void **)(a + 0x44));
    char *l1 = GetLayoutClass(isysGetThisSubThread());

    if (onAttr()) {
        F(a, 0x134) += DT;
    } else {
        F(a, 0x134) = 0;
        *(s128 *)(a + 0x110) = **(s128 **)(l1 + 0x134);
    }
    if (inView(a)) {
        F(a, 0x138) = 0;
    } else if (*(int *)(l1 + 0x124) != 0) {
        F(a, 0x138) += DT;
    } else {
        F(a, 0x138) = 0;
    }
    F(a, 0x130) += DT;
    F(a, 0x128) += DT;
    I(a, 0x190) = I(a, 0x194);
    I(a, 0x198) = I(a, 0x19C);
    F(a, 0x144) = F(a, 0x140);
    F(a, 0x13C) = F(a, 0x90);
    I(a, 0x208) = I(a, 0x1CC);
    *(s128 *)(a + 0x150) = **(s128 **)(l2 + 0x134);
    I(a, 0x120) = inView(a);
}

static inline void rotateByQuat(Vec4 *out, Vec4 *q, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(v), "r"(q));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline void reenter(void)
{
    Vec4 hit[5];
    Vec4 offset;
    Vec4 end;
    Vec4 from;
    int t2 = isysGetThisSubThread();
    char *l2 = GetLayoutClass(t2);

    rotateByQuat(&offset, *(Vec4 **)(l2 + 0x13C), &YUnitVectorInv);
    from.q = **(s128 **)(l2 + 0x134);
    vu0_add3(&end, &from, &offset);
    if (ClipCollisionDirectCallBack(hit, &from, &end, gcGlobalVar.x230, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0) != 0)
        ParentLayoutObj(t2, hit);
    else
        CharaCtrlSetScriptCtrlStatus(t2, ScriptCtrlDef_SCRFall->status);
}

static inline void resetControl(void)
{
    int t = isysGetThisSubThread();

    CharaCtrlResetAllScriptCtrlStatus(t);
    SCRCharaTurnDirectInput(t, 0.0f);
    SCRSetRootScaleRatio(t, 1.0f);
}

static inline void updateFloatFrame(int frameArg)
{
    int t3 = isysGetThisSubThread();
    char *cc = GetCharacterClass(t3);

    if (AI_OptFloatFrameSample(t3, frameArg) != 0)
        *(char *)(cc + 0x52C) = 1;
    else
        *(char *)(cc + 0x52C) = 0;
}

/* Main script loop of a creature on the stage: resets the script control every frame, checks that its stage
 * area exists, and drops it onto the surface below when it comes back into the area. */
static void func_000B1D88(int self)
{
    int inArea = 1;
    int thread = isysGetThisSubThread();
    int frameArg = self + 0x14;

    for (;;) {
        char *layout = GetLayoutClass(thread);

        resetControl();
        if (StageManagerCheckAreaExist(*(int *)(layout + 0x134)) != 0) {
            if (inArea == 0) {
                reenter();
            }
            if (0.0f < gcGlobalVar.dt) {
                func_000B1128(self);
                func_000AEAD0(self);
                func_000AFCE8(self);
                func_000B1378(self);
                updateFloatFrame(frameArg);
                func_000B1BC8(self);
            }
            inArea = 1;
        } else {
            inArea = 0;
        }
        isysGetThisSubThread();
        scrRunM(1);
    }
}

/* AI setup from the script data block: resets the surprise scale, copies the character speed, and when the script
 * entry resolves, stores the entry pointer, its first float and its surprised area. Reading the first float through a
 * pointer/float union keeps the load after the pointer store. */
static void func_000B1FE0(char *a)
{
    void *obj = isysGetThisSubThread();
    char *chr = GetCharacterClass(obj);
    char *scr = GetScriptClass(obj);
    char *d = dldBase(*(unsigned int **)(scr + 0x48));
    float *r;
    float v = *(float *)(*(char **)(chr + 0x1140) + 0x44);

    *(float *)(a + 0x1A8) = 1.0f;
    *(float *)(a + 0x1D0) = v;
    if (d != 0) {
        r = (float *)dldResolve((unsigned int *)d);
        *(float *)(a + 0x18) = *(float *)(d + 4);
        if (r != 0) {
            char *p = a + 0x1B4;
            *(float **)(a + 0x20C) = r;
            *(float *)(a + 0x1A8) = ((UF *)r)->f;
            AI_SetSurprisedArea(p, r[3]);
        }
    }
}

static inline float minfEarlyReturn(float a, float b)
{
    if (a < b)
        return a;
    return b;
}

/* Shoots a ray through a random point of the circle around p and copies the ground it hits into gp. */
static inline GeoPtr *findSpot(GeoPtr *gp, KiteParam *p, AnimalType *types, int flag, float *dir)
{
    Vec4 from;
    Vec4 to;
    Vec4 back;
    Vec4 fwd;
    ClipHit hit;
    Vec4 q;
    Vec4 ofs;
    float r;
    float scale;
    float dist;
    float size;

    if ((unsigned short)(p->flags & 1) && !flag)
        scale = 0.0f;
    else
        scale = minfEarlyReturn(types[p->type].scale, p->f10);
    dist = p->height;
    size = types[p->type].size;
    isysGetThisSubThread();
    r = scale * size;
    GetDifferencialQuaternionWithNoRegularize(q.f, dir, &YUnitVector, &XUnitVector);
    AI_GetRandomCircleOfsXZ(ofs.f, r, scale);
    rotateByQuat(ofs.f, q.f, ofs.f);
    vu0_add3(from.f, p->pos.f, ofs.f);
    to.q = from.q;
    vu0_scale4(fwd.f, dir, dist);
    dist = -dist;
    vu0_scale4(back.f, dir, dist);
    vu0_add3(from.f, from.f, back.f);
    vu0_add3(to.f, to.f, fwd.f);
    if (ClipCollisionDirectCallBack(&hit, from.f, to.f, (char *)&gcGlobalVar + 0x230, AI_JudgeNotCharaObjFunc, 0, 0,
                                    AI_JudgeColAttrFunc, 0) != 0) {
        *gp = hit.g;
        return gp;
    }
    return 0;
}

static inline void quatMul(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void place(float *rot, GeoPtr *g)
{
    Vec4 plane;
    Vec4 inv;
    Vec4 turn;

    plane.q = GetCollisionDBPlane(g)->q;
    plane.f[3] = 1.0f;
    GetGeometryPointerQuaternion(inv.f, g);
    GetDifferencialQuaternionWithNoRegularize(rot, plane.f, &YUnitVector, &XUnitVector);
    SetQuaternionByAxisRotateVWithNoRegularize(turn.f,
        (int)(iosGetRandom() * 6.2831850051879883f * 32768.0f / 3.14159262f), &YUnitVector);
    quatMul(rot, rot, turn.f);
    DivQuaternion(rot, rot, inv.f);
}

/* Puts a small animal on the ground near p: finds the spot, then sets its position and a random heading on
 * the ground plane. Returns the ground geometry, or 0 when there is none. */
void *GexInitCommonFunc(s128 *pos, float *rot, GeoPtr *gp, KiteParam *p, int flag, float *dir)
{
    AnimalType *types = SH_SmallAnimalTypeDEFAULT.types;
    GeoPtr *g;

    if (p == 0)
        return 0;
    if (types == 0)
        return 0;
    g = findSpot(gp, p, types, flag, dir);
    if (g == 0)
        return 0;
    *pos = ZeroPoint;
    place(rot, g);
    return g;
}

static inline void quatRotateInPlace(float *v, float *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(v), "r"(q));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(v) : "memory");
}

static inline void setQuatFromGP(float *q, void *gp, Vec4 *plane, Vec4 *gq, Vec4 *rq)
{
    plane->q = GetCollisionDBPlane(gp)->q;
    plane->f[3] = 1.0f;
    GetGeometryPointerQuaternion(gq->f, gp);
    GetDifferencialQuaternionWithNoRegularize(q, plane->f, &YUnitVector, &XUnitVector);
    SetQuaternionByAxisRotateVWithNoRegularize(rq->f,
        (int)(iosGetRandom() * 6.2831850051879883f * 32768.0f / 3.14159262f), &YUnitVector);
    {
        float *r = rq->f;

        __asm__("" : "+r"(r));
        VU_QUAT_MUL(q, q, r);
    }
    DivQuaternion(q, q, gq->f);
}

/* Picks a random point around a wall animal parameter, probes for a wall along dir and returns the hit geometry
 * pointer with a randomly turned orientation, or 0 when there is no wall. */
void *GetInitWallFunc(s128 *pos, float *rot, GeoPtr *gp, KiteParam *p, int flag, float *dir, float ratio)
{
    Vec4 ofs;
    Vec4 from;
    Vec4 to;
    Vec4 fwd;
    Vec4 back;
    Vec4 q;
    union {
        ClipHit hit;
        struct {
            Vec4 plane;
            Vec4 gq;
            Vec4 rq;
        } s;
    } u;
    AnimalType *types = SH_SmallAnimalTypeDEFAULT.types;
    float dist;
    float scale;
    float height;

    if (p == 0)
        return 0;
    if (types == 0)
        return 0;
    if ((p->flags & 1) && !flag) {
        scale = height = 0.0f;
    } else {
        height = p->height;
        scale = types[p->type].scale < p->f10 ? types[p->type].scale : p->f10;
    }
    dist = p->f10;
    AI_GetRandomRectOfsXY(ofs.f, ratio * types[p->type].size, scale, height * types[p->type].size, height);
    GetDifferencialQuaternionWithNoRegularize(q.f, dir, &ZUnitVectorInv, &YUnitVector);
    quatRotateInPlace(ofs.f, q.f);
    vu0_add4(from.f, p, ofs.f);
    to.q = from.q;
    vu0_scale4(fwd.f, dir, dist);
    vu0_scale4(back.f, dir, -dist);
    vu0_add3(from.f, from.f, back.f);
    vu0_add3(to.f, to.f, fwd.f);
    if (ClipCollisionDirectCallBack(&u.hit, from.f, to.f, (char *)&gcGlobalVar + 0x230, AI_JudgeNotCharaObjFunc, 0, 0,
                                    AI_JudgeColAttrFunc, 0) == 0)
        return 0;
    *gp = u.hit.g;
    *pos = ZeroPoint;
    setQuatFromGP(rot, gp, &u.s.plane, &u.s.gq, &u.s.rq);
    return gp;
}

/* Initialises the work area of a small animal from its stage object and type. */
static void func_000B2890(char *a)
{
    char *lay = GetLayoutClass(isysGetThisSubThread());
    void *th;
    SObjNode *n;

    AI_InitAnimalOptimize(a + 0x14);
    I(a, 0x4C) = 0;
    I(a, 0x198) = 5;
    I(a, 0x19C) = 5;
    I(a, 0x190) = 0;
    I(a, 0x194) = 1;
    I(a, 0x130) = 0;
    I(a, 0x13C) = 0;
    F(a, 0x1A4) = 1.0f;
    I(a, 0x124) = 0;
    I(a, 0x128) = 0;
    I(a, 0x134) = 0;
    I(a, 0x138) = 0;
    I(a, 0x120) = 1;
    I(a, 0x1AC) = 0;
    AI_InitSurpriseArrow(a + 0x1B4);
    I(a, 0x1BC) = 1;
    I(a, 0x1D4) = 0;
    I(a, 0x1D8) = 0;
    F(a, 0x1DC) = 3.40282347e+38f;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(a + 0x1E0) : "memory");
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(a + 0x1F0) : "memory");
    Q(0x110) = **(s128 **)(lay + 0x134);
    Q(0x150) = **(s128 **)(GetLayoutClass(*(void **)(a + 0x44)) + 0x134);
    F(a, 0x200) = 1.0f;
    I(a, 0x140) = 0;
    I(a, 0x148) = 0;
    I(a, 0x204) = 0;
    I(a, 0x208) = 0;
    I(a, 0x20C) = 0;
    AI_InitGexCommonWork(a + 0x1C0);
    AI_SetAnimalWorkParam(a, a + 0x1C0);
    func_000B1FE0(a);
    th = isysGetThisSubThread();
    n = getSObjNode(th);
    if (n != 0) {
        if (SH_SmallAnimalTypeDEFAULT.types != 0)
            I(a, 0x1BC) = SH_SmallAnimalTypeDEFAULT.types[n->type].layout;
        F(a, 0x34) = n->f40;
        F(a, 0x30) = n->f30;
        Q(0x20) = n->pos;
        I(a, 0x8) = n->s52;
        I(a, 0x4) = n->s50;
    } else {
        F(a, 0x34) = 100.0f;
        F(a, 0x30) = 15.0f;
        Q(0x20) = **(s128 **)(GetLayoutClass(th) + 0x134);
    }
}

void nico_SmallKameStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x243);
    char *c;
    char *w;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x210, 0x10);
    *(char **)(c + 0x1200) = w;
    CharaCtrlResetCtrlStatus(th);
    *(int *)(w + 0x40) = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    while ((*(void **)(w + 0x44) = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0)) == 0)
        scrRun();
    AI_InitAnimalWork(w, 7);
    func_000B2890(w);
    isysJumpSubThread(func_000B1D88, w);
}

void nico_SmallLizardStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x243);
    char *c;
    char *w;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x210, 0x10);
    *(char **)(c + 0x1200) = w;
    CharaCtrlResetCtrlStatus(th);
    *(int *)(w + 0x40) = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    while ((*(void **)(w + 0x44) = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0)) == 0)
        scrRun();
    AI_InitAnimalWork(w, 2);
    func_000B2890(w);
    isysJumpSubThread(func_000B1D88, w);
}

void GexCutTail(void *actor) {
    int *temp_v1;
    void *temp_v0;

    temp_v0 = (*(void **)((char *)(GetScriptCharacterClass(actor)) + 0x1200));
    if (temp_v0 != NULL) {
        temp_v1 = (*(int **)((char *)(temp_v0) + 0x10));
        if (temp_v1 != NULL) {
            *temp_v1 = 1;
        }
    }
}

void AI_SetQuaternionFromGP(float *q, void *gp)
{
    Vec4 plane;
    Vec4 gq;
    Vec4 rq;

    plane.q = GetCollisionDBPlane(gp)->q;
    plane.f[3] = 1.0f;
    GetGeometryPointerQuaternion(gq.f, gp);
    GetDifferencialQuaternionWithNoRegularize(q, plane.f, &YUnitVector, &XUnitVector);
    SetQuaternionByAxisRotateVWithNoRegularize(rq.f,
        (int)(iosGetRandom() * 6.2831850051879883f * 32768.0f / 3.14159262f), &YUnitVector);
    VU_QUAT_MUL_AI_SetQuaternionFromGP(q, q, rq.f);
    DivQuaternion(q, q, gq.f);
}

void GexInitFunc(void *a, void *b, void *c, void *d, void *e)
{
    float v[4];
    memset(v, 0, 0x10);
    v[1] = -1.0f;
    GexInitCommonFunc(a, b, c, d, e, v);
}

void GexCeilInitFunc(void *a, void *b, void *c, void *d, void *e)
{
    float v[4];
    memset(v, 0, 0x10);
    v[1] = 1.0f;
    GexInitCommonFunc(a, b, c, d, e, v);
}

void GexWallInitFunc(void *a, void *b, void *c, void *d, void *e)
{
    float v[4];

    v[0] = iosGetTableSin(*(short *)((char *)d + 0x1C) * 0.0174532925f * 32768.0f / 3.14159265f);
    v[1] = 0.0f;
    v[2] = iosGetTableCos(*(short *)((char *)d + 0x1C) * 0.0174532925f * 32768.0f / 3.14159265f);
    v[3] = 0.0f;
    /* no ratio is passed: GetInitWallFunc reads whatever $f12 holds */
    ((void (*)(void *, void *, void *, void *, void *, float *))GetInitWallFunc)(a, b, c, d, e, v);
}

/* The pointer is passed twice: its use count decides which register the caller keeps it in. */
static inline void normalizeTwice(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(v) : "memory");
}

static inline float vdist(void *a, void *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline float heightOn(void *v, void *q)
{
    Vec4 conj;
    Vec4 local;

    quatConj(&conj, q);
    rotateTo(&local, v, &conj);
    return local.f[1];
}

/* Builds the leg's axes from its three joints. */
static inline void legFrame(Vec4 *side, Vec4 *up, Vec4 *dir, Vec4 *root, Vec4 *joint, Vec4 *foot, void *q)
{
    Vec4 lower;
    Vec4 upper;
    Vec4 v;
    Vec4 conj;

    vu0_sub3(&lower, joint, foot);
    vu0_sub3(&upper, root, joint);
    normalizeTwice(&lower);
    normalizeTwice(&upper);
    vu0_sub3(dir, root, foot);
    normalizeTwice(dir);
    quatConj(&conj, q);
    rotateTo(&v, dir, &conj);
    vu0_cross(side, &YUnitVector, &v);
    normalizeTwice(side);
    rotateTo(side, side, q);
    vu0_cross(up, dir, side);
}

/* Reads the three joints of a lizard's leg and looks for the ground or wall under its foot. Returns 0 for none, 1 when the
 * leg itself hits, 2 when a ray past the foot does. */
static int func_000B2FC0(LegCtrl *c, Vec4 *pos, Vec4 *normal, LegWork *w)
{
    Geometry geo;
    char *layout = GetLayoutClass(c->object);

    w->parent = c->tree->nodes[c->node].parent;
    w->child = c->tree->nodes[c->node].child;
    w->root.q = c->matrices[w->parent].pos;
    w->joint.q = c->matrices[c->node].pos;
    w->foot.q = c->matrices[w->child].pos;
    legFrame(&w->side, &w->up, &w->dir, &w->root, &w->joint, &w->foot, P(layout, 0x13C));
    GetQuaternionByAxisDirZY(&w->quat, &w->dir, &w->up);
    quatConj(&w->inverse, &w->quat);
    w->contact = 0;
    {
        Vec4 from;
        Vec4 to;
        Vec4 step;
        Vec4 dir;
        float margin = 0.05f;
        float len = vdist(&w->foot, &w->root);

        vu0_sub3(&dir, &w->foot, &w->root);
        normalizeTwice(&dir);
        vu0_scale4(&step, &dir, len + margin);
        from.q = (&w->root)->q;
        vu0_add3(&to, &w->root, &step);
        if (CLIP(&geo, &from, &to)) {
            pos->q = geo.hit;
            if (vdist(&w->root, pos) > margin) {
                vu0_scale4(&step, &dir, -margin);
                vu0_add3(pos, pos, &step);
            }
            normal->q = GetCollisionDBPlane(GetGeometryPointerCollisionDB(&geo))->q;
            normal->f[3] = 0.0f;
            w->contact = 1;
            return 1;
        }
        {
            Vec4 from;
            Vec4 to;

            from.q = w->foot.q;
            AI_GetNegaVector(&to, &w->up);
            vu0_scale4(&to, &to, 0.2f);
            vu0_add3(&to, &from, &to);
            if (CLIP(&geo, &from, &to)) {
                void *db = GetGeometryPointerCollisionDB(&geo);

                pos->q = geo.hit;
                normal->q = GetCollisionDBPlane(db)->q;
                normal->f[3] = 0.0f;
                if (heightOn(normal, P(layout, 0x13C)) > 0.9848077f)
                    return 0;
                w->contact = 2;
                return 2;
            }
            from.q = to.q;
            vu0_scale4(&to, &w->dir, 0.3f);
            vu0_add3(&to, &from, &to);
            if (CLIP(&geo, &from, &to)) {
                void *db = GetGeometryPointerCollisionDB(&geo);

                pos->q = geo.hit;
                normal->q = GetCollisionDBPlane(db)->q;
                normal->f[3] = 0.0f;
                w->contact = 2;
                return 2;
            }
            w->contact = 0;
            return 0;
        }
    }
}

/* Solves a * x * x + b * x + c = 0; returns the discriminant. */
static inline float solveQuadratic(float a, float b, float c, float *x1, float *x2)
{
    float det = b * b - 4.0f * a * c;

    if (!(det < 0.0f)) {
        float root;

        __asm__ __volatile__("sqrt.s %0, %1" : "=f"(root) : "f"(det));
        *x1 = (root - b) / (2.0f * a);
        *x2 = (-b - root) / (2.0f * a);
    }
    return det;
}

/* Distance along a ray at which a point is `reach` away, or -1 when it never is. */
static inline float solveReach(float cs, float reach, float dist)
{
    float x1;
    float x2;
    float reach2 = reach * reach;
    float det = solveQuadratic(1.0f, dist * -2.0f * cs, dist * dist - reach2, &x1, &x2);
    float far;

    if (det < 0.001f)
        return -1.0f;
    far = x2 < x1 ? x1 : x2;
    if (far <= 0.0f)
        return -1.0f;
    return far;
}

/* 1 when the leg points along the slope or well away from it, `ratio` when it is level with it. */
static inline float reachRatio(float cs, float ratio)
{
    float lo = -0.7071067f;
    float hi = 0.0f;
    float from = 1.0f;
    register float r __asm__("$f21") = from;
    float to;

    if (!(cs < lo)) {
        to = ratio;
        if (!(cs < hi)) {
            if (!(cs < 0.7071067f))
                return r;
            lo = hi;
            hi = 0.7071067f;
            to = from;
            from = ratio;
        }
        r = AI_GetInterRatioOutCut(cs, lo, hi, from, to);
    }
    return r;
}

/* Angles of the two bones that bring the end of the leg to `goal`. */
static inline void solveLeg(Vec4 *upperQuat, Vec4 *lowerQuat, Vec4 *root, Vec4 *kneePos, Vec4 *foot, Vec4 *goal, Vec4 *inverse)
{
    Vec4 reach;
    Vec4 local;
    float upper;
    float lower;
    float len;
    float upper2;
    float lower2;
    float len2;
    float bend;
    float knee;
    float angle;

    vu0_sub3(&reach, goal, root);
    normalizeTwice(&reach);
    rotateTo(&local, &reach, inverse);
    upper = vdist(root, kneePos);
    lower = vdist(foot, kneePos);
    len = vdist(root, goal);
    len2 = len * len;
    upper2 = upper * upper;
    lower2 = lower * lower;
    bend = iosGetACosfExact((len2 + upper2 - lower2) / (len * 2.0f * upper));
    if (local.f[1] < 0.0f)
        bend = -bend;
    knee = iosGetACosfExact((upper2 + lower2 - len2) / (upper * 2.0f * lower)) + -3.1415927f;
    if (local.f[1] < 0.0f)
        knee = -knee;
    angle = iosGetATan2fExact(-local.f[1], -local.f[2]) + bend;
    SetQuaternionByAxisRotateVWithNoRegularizeRadian(upperQuat, &XUnitVector, angle);
    __asm__("" : "+r"(lowerQuat));
    SetQuaternionByAxisRotateVWithNoRegularizeRadian(lowerQuat, &XUnitVector, angle + knee);
}

/* Adds the bones' own twist, seen from the leg's frame. */
static inline void addTwist(Vec4 *upperQuat, Vec4 *lowerQuat, Vec4 *inverse, Vec4 *upperGlobal, Vec4 *lowerGlobal)
{
    Vec4 upperTwist;
    Vec4 lowerTwist;

    vu0_quatMul(&upperTwist, inverse, upperGlobal);
    vu0_quatMul(&lowerTwist, inverse, lowerGlobal);
    AI_GetYRotQuaternion(&upperTwist, &upperTwist);
    AI_GetYRotQuaternion(&lowerTwist, &lowerTwist);
    vu0_quatMul(upperQuat, upperQuat, &upperTwist);
    vu0_quatMul(lowerQuat, lowerQuat, &lowerTwist);
}

static inline void writeLeg(Vec4 *upperLocal, Vec4 *lowerLocal, Vec4 *upperQuat, Vec4 *lowerQuat, Vec4 *frame)
{
    Vec4 lowerGlobal;
    Vec4 upperInverse;

    vu0_quatMul(upperLocal, frame, upperQuat);
    quatConj(&upperInverse, upperLocal);
    vu0_quatMul(&lowerGlobal, frame, lowerQuat);
    vu0_quatMul(lowerLocal, &upperInverse, &lowerGlobal);
}

static inline void rotateBy(Vec4 *out, Vec4 *q, Vec4 *v)
{
    rotateTo(out, v, q);
}

/* Places a lizard's leg on the ground or wall it touches: finds where the foot goes, then turns both leg bones to reach it.
 * `ratio` is how far the foot may be pulled in. Returns 1 when the leg was moved. */
static int func_000B3698(LegCtrl *c, float ratio)
{
    LegWork w;
    Vec4 pos;
    Vec4 off;
    Vec4 normal;
    Vec4 slide;
    Vec4 goal;
    Vec4 inverse;
    Vec4 frame;
    Vec4 axis;
    Vec4 up;
    Vec4 dir;
    Vec4 root;
    Vec4 joint;
    Vec4 foot;
    Vec4 nega;
    Vec4 step;
    Vec4 turn;
    Vec4 lean;
    Vec4 upperQuat;
    Vec4 lowerQuat;
    int parent;
    int child;
    NodeInfo *node;
    char *layout = GetLayoutClass(c->object);
    float t;

    {
        NodeInfo *nodes = c->tree->nodes;

        node = (NodeInfo *)(c->node * 0x40 + (int)nodes);
    }
    parent = node->parent;
    child = node->child;
    root.q = c->matrices[parent].pos;
    joint.q = c->matrices[c->node].pos;
    foot.q = c->matrices[child].pos;
    if (!func_000B2FC0(c, &pos, &normal, &w))
        return 0;
    vu0_cross(&slide, &normal, &w.side);
    normalizeTwice(&slide);
    if (w.contact == 2) {
        AI_GetNegaVector(&nega, &slide);
        vu0_sub3(&off, &pos, &root);
        rotateTo(&off, &off, &w.inverse);
        rotateBy(&step, &w.inverse, &nega);
        if (!(step.f[1] > 0.1736481f))
            return 0;
        t = off.f[1] / step.f[1];
        if (t < 0.0f)
            t = -t;
        vu0_scale4(&step, &step, t);
        vu0_add3(&off, &off, &step);
        rotateTo(&pos, &off, &w.quat);
        vu0_add3(&pos, &root, &pos);
    }
    GetDifferencialQuaternionWithNoRegularize(&turn, &normal, &w.up, &w.side);
    rotateTo(&slide, &w.dir, &turn);
    AI_GetNegaVector(&slide, &slide);
    dir.q = w.dir.q;
    if (w.contact == 1)
        vu0_cross(&axis, &slide, &w.dir);
    else
        vu0_cross(&axis, &w.dir, &slide);
    normalizeTwice(&axis);
    vu0_cross(&up, &dir, &axis);
    GetQuaternionByAxisDirZY(&frame, &dir, &up);
    quatConj(&inverse, &frame);
    if (w.contact == 1) {
        float cs = vdot(&slide, &dir);
        float len0 = vdist(&root, &foot);
        float d = vdist(&root, &pos);
        float s = solveReach(cs, len0, d);
        float r;

        if (s < 0.0f)
            return 0;
        r = reachRatio(cs, ratio);
        {
            /* Pinned: the Original keeps the scale and its product with the distance in two registers. */
            register float scale __asm__("$f15");
            float pull;
            register float length __asm__("$f0");

            pull = (1.0f - r) * AI_GetInterRatioOutCut(d, 0.0f, len0, 1.0f, ratio);
            scale = r + pull;
            length = s * scale;
            __asm__("" : "+f"(length));
            vu0_scale4(&goal, &slide, length);
        }
        vu0_add3(&goal, &pos, &goal);
    } else if (w.contact == 2) {
        float cs = vdot(&slide, &dir);
        float len0;
        float d;
        float s;
        float r;

        if (off.f[2] > 0.0f)
            cs = -cs;
        len0 = vdist(&root, &foot);
        d = vdist(&root, &pos);
        s = solveReach(cs, len0, d);
        if (s < 0.0f)
            return 0;
        vu0_scale4(&goal, &slide, s);
        vu0_add3(&goal, &pos, &goal);
        r = 1.0f;
        vu0_sub3(&upperQuat, &goal, &root);
        vu0_normalize3(&lowerQuat, &upperQuat);
        if (len0 * 0.7f < d)
            r = AI_GetInterRatioOutCut(d, len0 * 0.7f, len0, 0.9f, r);
        else
            r = AI_GetInterRatioOutCut(d, 0.0f, len0 * 0.7f, r, 0.9f);
        if (off.f[2] > 0.0f)
            r = 1.0f;
        t = iosGetACosfExact(-vdot(&lowerQuat, &dir));
        SetQuaternionByAxisRotateVWithNoRegularizeRadian(&lean, &axis, -AI_GetInterRatioOutCut(t, 0.0f, 1.5707963f, 0.0f, 0.78539813f));
        rotateTo(&upperQuat, &upperQuat, &lean);
        vu0_scale4(&upperQuat, &upperQuat, r);
        vu0_add3(&goal, &root, &upperQuat);
    }
    vu0_sub3(&lean, &joint, &root);
    rotateTo(&lean, &lean, &inverse);
    lean.f[0] = 0.0f;
    rotateTo(&lean, &lean, &frame);
    vu0_add3(&lean, &root, &lean);
    solveLeg(&upperQuat, &lowerQuat, &root, &lean, &foot, &goal, &inverse);
    addTwist(&upperQuat, &lowerQuat, &inverse, &c->global[parent], &c->global[c->node]);
    writeLeg(&c->local[parent], &c->local[c->node], &upperQuat, &lowerQuat, &frame);
    return 1;
}

void lizard_head(void)
{

}

/* Places the leg at rate 0.7; obj is passed straight through. */
void lizard_chest(void *obj)
{
    func_000B3698(obj, 0.7f);
}

void lizard_waist(void)
{

}

void lizard_tail(void *obj)
{
    func_000B3698(obj, 0.5f);
}
