#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* GAMECORE Source group Kite_SucceedKitePathWork .. lizard_tail (no Original file name known): the small lizards and
 * geckos on walls and ground, their movement, spawning and leg placement. Built with -fno-strict-aliasing. */
#include "port.h"
#include "object_class.h"
#include "common.h"
#include "vu0_ext.h"
#include "gamecore/small_lizard.h"

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))

extern int *DldSysUndefSymbol;
extern char *AI_GetCurMotionKind(void *);
extern char *AI_GetCurControlMode(void *);
extern void *isysGetThisSubThread(void);
extern ObjLayout *GetLayoutClass(void *);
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
extern ObjCharacter *GetCharacterClass(void *);
extern int GetGeometryPointerObject(void *);
extern Vec4 *GetCollisionDBPlane(void *);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *);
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

#define CLIP(geo, from, to) ClipCollisionDirectCallBack(geo, from, to, (char *)&gcGlobalVar + 0x230, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0)

void Kite_SucceedKitePathWork(void *arg0, void *arg1)
{
    (*(EE_LONG *)((char *)(arg0) + 0x10)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x10));
    (*(EE_LONG *)((char *)(arg0) + 0x18)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x18));
    (*(EE_LONG *)((char *)(arg0) + 0x20)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x20));
    (*(EE_LONG *)((char *)(arg0) + 0x28)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x28));
    (*(EE_LONG *)((char *)(arg0) + 0x30)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x30));
    (*(EE_LONG *)((char *)(arg0) + 0x38)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x38));
    (*(EE_LONG *)((char *)(arg0) + 0x40)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x40));
    (*(EE_LONG *)((char *)(arg0) + 0x48)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x48));
    (*(EE_LONG *)((char *)(arg0) + 0x50)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x50));
    (*(EE_LONG *)((char *)(arg0) + 0x58)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x58));
    (*(EE_LONG *)((char *)(arg0) + 0x60)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x60));
    (*(EE_LONG *)((char *)(arg0) + 0x68)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x68));
    (*(EE_LONG *)((char *)(arg0) + 0x70)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x70));
    (*(EE_LONG *)((char *)(arg0) + 0x78)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x78));
    (*(EE_LONG *)((char *)(arg0) + 0x80)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x80));
    (*(EE_LONG *)((char *)(arg0) + 0x88)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x88));
    (*(EE_LONG *)((char *)(arg0) + 0x90)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x90));
    (*(EE_LONG *)((char *)(arg0) + 0x98)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x98));
    (*(EE_LONG *)((char *)(arg0) + 0xA0)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0xA0));
    (*(EE_LONG *)((char *)(arg0) + 0xA8)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0xA8));
    (*(EE_LONG *)((char *)(arg0) + 0xB0)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0xB0));
    (*(EE_LONG *)((char *)(arg0) + 0xB8)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0xB8));
    (*(EE_LONG *)((char *)(arg0) + 0xC0)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0xC0));
    (*(EE_LONG *)((char *)(arg0) + 0xC8)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0xC8));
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

static int lizardIsNoticeableMotion(SmallLizard *o)
{
    unsigned int *list = (unsigned int *)dldResolve((unsigned int *)(o->x20C + 0x18));
    char *cur = AI_GetCurMotionKind(*(void **)&o->x044);
    int n = 0;
    int i;

    if (list != 0)
        n = dldCount((unsigned int *)(o->x20C + 0x18));
    for (i = 0; i < n; i++) {
        if (cur == dldResolve(&list[i]))
            return 0;
    }
    return 1;
}

static int lizardIsNoticeableMode(SmallLizard *obj)
{
    unsigned int *list = (unsigned int *)dldResolve((unsigned int *)(obj->x20C + 0x1C));
    char *mode = AI_GetCurControlMode(*(void **)&obj->x044);
    int n = 0;
    int i;

    if (mode != 0)
        n = dldCount((unsigned int *)(obj->x20C + 0x1C));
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

static int lizardIsPlayerInArea(SmallLizard *a)
{
    void *th = isysGetThisSubThread();
    unsigned int *h = (unsigned int *)(a->x20C + 0x20);
    unsigned int v = *h;
    int *t;
    char *p;
    ObjLayout *lay;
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
        n = dldCount((unsigned int *)(a->x20C + 0x20));
    for (i = 0; i < n; i++) {
        float r = ((Ent *)p)[i].r;
        Vec4 pos;
        float d;

        SCRGetCharNodePos(pos.f, *(void **)&a->x044, (int)dldResolveReread(&((Ent *)p)[i].h));
        d = vu0_distSq(pos.f, lay->worldPos);
        if (d < r * r)
            return 1;
    }
    return 0;
}

static int lizardNoticesPlayer(HorseAIWork *w)
{
    if (20.0f < w->dist)
        return 0;
    if (w->dist < 3.0f && lizardIsPlayerInArea(w))
        return 1;
    if (!lizardIsNoticeableMotion(w))
        return 0;
    if (!lizardIsNoticeableMode(w))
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

static int lizardIsSheetMotionA(char *unused)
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

static int lizardIsSheetMotionB(char *unused)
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

static int lizardIsSheetMotionC(char *unused)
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
    int mode = *(int *)((char *)(GetCharacterClass(me)) + 0x750);
    int falling = 1;

    if (mode == ControlMode_GEX_RE_FALL)
        goto done;
    {
        register int ref REGPIN("$2") = ControlMode_GEX_RE_FALL_DEATH;

        if (mode == ref)
            goto done;
    }
    {
        register int ref REGPIN("$2") = ControlMode_GEX_RE_CUT_TAIL;

        if (mode == ref)
            goto done;
    }
    falling = mode == ControlMode_GEX_RE_FALL_CUT_TAIL;
done:
    return falling;
}

static inline int onSteepGround(int me)
{
    ObjLayout *layout = GetLayoutClass(me);
    Vec4 n;

    memset(&n, 0, 0x10);
    n.f[1] = 1.0f;
    if (*(int *)((char *)layout + 0x124))
        n.q = GetCollisionDBPlane(layout->parentPoint)->q;
    if (n.f[1] <= 0.70710665f)
        return 1;
    return 0;
}

static inline int isDead(SmallLizard *s)
{
    int me = isysGetThisSubThread();
    int mode = *(int *)((char *)(GetCharacterClass(me)) + 0x750);

    if (mode == ControlMode_GEX_DEATH || mode == ControlMode_GEX_RE_FALL_DEATH || mode == ControlMode_GEX_DEATH_RE ||
        mode == ControlMode_SMALL_KAME_DEATH)
        return 1;
    if (s->x1BC && AI_CheckDamage_Impact(0, me))
        return 1;
    if (s->x000 == 2 && AI_CheckDamage_Sword(0, me))
        return 1;
    return 0;
}

static inline int isHit(SmallLizard *s)
{
    int me = isysGetThisSubThread();
    char *layout = GetLayoutClass(me);
    Vec4 v;

    if (!s->x1BC && AI_CheckDamage_Impact(0, me))
        return 1;
    return AI_CheckNearArrow(&v, *(void **)((char *)layout + 0x134), s->x1B4);
}

static inline int isStartled(SmallLizard *s)
{
    int me = isysGetThisSubThread();

    if (s->x000 == 2 && (AI_CheckDamage_Reaction(0, me) || AI_CheckDamage_SoundBow(0, me)))
        return 1;
    return 0;
}

static inline int inView(SmallLizard *s)
{
    if (s->x0F4 < s->x030 && s->x0F8 < s->x034 && -s->x034 < s->x0F8)
        return 1;
    return 0;
}

static inline int atWall(SmallLizard *s)
{
    if (s->x1D4 && s->x1E0.f[2] < 0.0f)
        return 1;
    if (s->x1D8 && s->x1F0.f[2] < 0.0f)
        return 1;
    return 0;
}

static inline int canSee(SmallLizard *s)
{
    return inView(s) != 0;
}

static inline int isFar(SmallLizard *s)
{
    if (s->x134 > 20.0f)
        return 1;
    return 0;
}

/* 1 when the target is out of view and the 0x138 timer has passed 20. */
static inline int isLost(SmallLizard *s)
{
    if (inView(s))
        return 0;
    if (s->x138 > 20.0f)
        return 1;
    return 0;
}

static inline int inWater(int me)
{
    ObjLayout *layout = GetLayoutClass(me);

    if (*(int *)((char *)layout + 0x124) && (*GetCollisionDBAttributeAdr(layout->parentPoint) & 0xF80000000) == 0x180000000)
        return 1;
    return 0;
}

static inline float minf(float a, float b)
{
    return a < b ? a : b;
}

/* 1 once the action's time is up and the target is out of range; a horse's range grows with its speed (0x140). */
static inline int isAway(SmallLizard *s, float range)
{
    if (s->x128 < s->x124)
        return 0;
    if (AI_CheckHorseParent(s->x044)) {
        if (s->x140 > 3.0f) {
            if (!(s->x090 < s->x140 * 3.0f))
                goto away;
            goto near;
        } else {
            if (!(s->x090 < range))
                goto away;
            goto near;
        }
    away:
        return 1;
    near:
        return 0;
    }
    if (s->x090 < range)
        return 0;
    return 1;
}

static inline int leftGround(SmallLizard *s)
{
    int me = isysGetThisSubThread();
    ObjLayout *layout = GetLayoutClass(s->x044);

    if (s->x128 < s->x124)
        return 0;
    return GetGeometryPointerObject(layout->parentPoint) != me;
}

/* 1 when the animal has sunk more than a tenth of its height below its start (0x1B0). */
static inline int isSunk(SmallLizard *s)
{
    int me = isysGetThisSubThread();
    char *layout = GetLayoutClass(me);
    Vec4 scale;
    float depth;

    GAMEUTIL_get_object_scale(&scale, me);
    depth = scale.f[1] * 0.1f;
    if (*(float *)((char *)(*(void **)((char *)layout + 0x134)) + 4) - s->x1B0 < -depth)
        return 1;
    return 0;
}

static inline int hasStopped(SmallLizard *s)
{
    if (s->x0C0.f[2] <= 0.0f)
        return 1;
    return 0;
}

static inline int onLand(int me)
{
    return !inWater(me);
}

/* Chooses the animal's next action (0x194) from the current one (0x190). */
static void lizardSelectAction(SmallLizard *s)
{
    if (!s->x1AC && isDead(s)) {
        NEXT(28);
        return;
    }
    if (s->x190 < 28 && s->x1C4 == 1) {
        if (onSteepGround(isysGetThisSubThread()))
            NEXT(24);
        else
            NEXT(23);
        return;
    }
    if (s->x190 < 28 && s->x190 != 23 && s->x190 != 24 && isHit(s)) {
        NEXT(25);
        return;
    }
    if (s->x190 < 28 && isStartled(s) && !isFalling(isysGetThisSubThread())) {
        NEXT(26);
        return;
    }
    switch (s->x190) {
    case 1:
        if (s->x128 < *(float *)((char *)(s->x040) + 4)) {
            if (lizardNoticesPlayer(s)) {
                if (inView(s))
                    NEXT(4);
                else
                    NEXT(16);
            }
        } else if (lizardIsSheetMotionA(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (isFar(s))
            NEXT(19);
        else if (isLost(s))
            NEXT(18);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (lizardNoticesPlayer(s)) {
            if (inView(s))
                NEXT(4);
            else
                NEXT(16);
        } else if (!inView(s))
            NEXT(14);
        else if (s->x128 > s->x124)
            NEXT(2);
        break;
    case 4:
        if (lizardIsSheetMotionA(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (!inView(s)) {
            if (s->x090 < 4.0f || !s->x120)
                NEXT(16);
            else
                NEXT(14);
        } else if (isAway(s, minf(6.0f, s->x030 * 0.5f)))
            NEXT(1);
        else if (s->x128 > s->x124 && !lizardNoticesPlayer(s))
            NEXT(1);
        break;
    case 2:
        if (lizardIsSheetMotionA(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (lizardNoticesPlayer(s)) {
            if (!inView(s))
                NEXT(16);
            else
                NEXT(4);
        } else if (!inView(s)) {
            if (s->x120)
                NEXT(14);
            else
                NEXT(16);
        } else if (s->x128 > s->x124)
            NEXT(1);
        break;
    case 14:
        if (lizardIsSheetMotionA(s))
            NEXT(10);
        else if (lizardNoticesPlayer(s)) {
            if (!inView(s))
                NEXT(16);
            else
                NEXT(4);
        } else if (s->x128 > s->x124) {
            if (inView(s))
                NEXT(15);
            else
                NEXT(20);
        }
        break;
    case 15:
        if (lizardIsSheetMotionA(s))
            NEXT(10);
        else if (hasStopped(s))
            NEXT(2);
        break;
    case 16:
        if (lizardIsSheetMotionA(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (isFar(s))
            NEXT(19);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (isLost(s))
            NEXT(18);
        else if (inView(s) && lizardNoticesPlayer(s))
            NEXT(4);
        else if (lizardNoticesPlayer(s))
            NEXT(16);
        else if (isAway(s, minf(6.0f, s->x030 * 0.5f)))
            NEXT(1);
        break;
    case 20:
        if (lizardIsSheetMotionA(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (lizardNoticesPlayer(s))
            NEXT(16);
        else if (isFar(s))
            NEXT(19);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (inView(s))
            NEXT(1);
        else if (isLost(s))
            NEXT(18);
        else if (s->x128 > s->x124)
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
        } else if (s->x128 > s->x124)
            NEXT(1);
        break;
    case 18:
        if (isFar(s))
            NEXT(19);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (canSee(s))
            NEXT(2);
        else if (lizardNoticesPlayer(s))
            NEXT(16);
        else if (s->x128 > s->x124)
            NEXT(1);
        break;
    case 19:
        if (onLand(isysGetThisSubThread()))
            NEXT(2);
        else if (s->x128 > s->x124)
            NEXT(1);
        break;
    case 21:
        if (s->x128 > s->x124)
            NEXT(22);
        break;
    case 22:
        if (s->x128 > s->x124)
            NEXT(2);
        break;
    case 10:
        if (leftGround(s))
            NEXT(11);
        break;
    case 11:
        if (lizardIsSheetMotionB(s))
            NEXT(1);
        break;
    case 23:
        if (s->x1CC && !isFalling(isysGetThisSubThread()))
            NEXT(4);
        break;
    case 24:
        if (s->x1CC && !isFalling(isysGetThisSubThread()))
            NEXT(4);
        break;
    case 25:
        NEXT(4);
        break;
    case 26:
        NEXT(4);
        break;
    case 28:
        if (lizardIsSheetMotionC(s))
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
    ObjLayout *lay = GetLayoutClass(isysGetThisSubThread());
    memset(n, 0, sizeof(*n));
    n->f[1] = 1.0f;
    if (lay->hasParent != 0)
        n->q = GetCollisionDBPlane(lay->parentPoint)->q;
    return n->f[1] <= 0.70710665f;
}

static inline int isReFall(int m)
{
    if (m == ControlMode_GEX_RE_FALL) return 1;
    if (m == ControlMode_GEX_RE_FALL_DEATH) return 1;
    if (m == ControlMode_GEX_RE_CUT_TAIL) return 1;
    return m == ControlMode_GEX_RE_FALL_CUT_TAIL;
}

static void lizardEnterAction(GexWork *w)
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
        if (isReFall(GetCharacterClass(isysGetThisSubThread())->controlMode)) {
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
        w->f1B0 = *(float *)((char *)GetLayoutClass(t2)->worldPos + 4) + 0.03f;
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
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(q);
        EeReg o1 = EE_REG(v);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o0, 0x0));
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
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
    }
#else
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
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

static void lizardTurnToward(Actor *a, float *pos, int mode, float k)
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
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        vu0_load(8, EE_ADDR(o0, 0x0));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         : : "r"(v));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(q);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o0, 0x0));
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
    }
#else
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
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
#endif
}

/* Steers a rider's mount away from its target: decides on a turn from the distance, the direction and the horse. */
static void lizardFlee(SmallLizard *s)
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

    s->x1A0 = 0x28;
    if (AI_CheckHorseParent(s->x044))
        ratio = AI_GetInterRatioOutCut(s->x140, 0.0f, 1.0f, 1.0f, 1.1f);
    else
        ratio = AI_GetInterRatioOutCut(s->x140, 3.0f, 10.0f, 1.0f, 1.1f);
    if (s->x200 < ratio)
        s->x200 = ratio;
    target = GetLayoutClass(s->x044);
    mine = GetLayoutClass(me);
    {
        void *q = *(void **)((char *)target + 0x13C);

        rotateTo(&ahead, &ZUnitVector, q);
    }
    vu0_add3(&ahead, *(void **)((char *)target + 0x134), &ahead);
    from.q = *(s128 *)*(void **)((char *)target + 0x134);
    AI_GetHitPosPerpendicular(&hit, *(void **)((char *)mine + 0x134), &from, &ahead, 0);
    vu0_sub3(&d, &hit, *(void **)((char *)mine + 0x134));
    len = vu0_length3b(&d);
    if (len > 0.0001f)
        vu0_scale4(&d, &d, 1.0f / len);
    else
        d.q = ZUnitVector.q;
    rotateTo(&local, &d, s->x180);
    local.f[1] = 0.0f;
    vu0_unit3(&local);
    dot = vu0_dot3(&ZUnitVectorInv, &local);
    if (len < 0.1f)
        dot = -1.0f;
    if (AI_CheckHorseParent(s->x044) && s->x140 > 3.0f) {
        if (s->x09C > -0.5f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            lizardTurnToward(s, &d, 13, 1.0f);
        } else {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            lizardTurnToward(s, &d, 13, (dot + 1.0f) * 0.5f);
        }
    } else if (s->x090 < 5.0f) {
        if (dot > 0.5f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            lizardTurnToward(s, &d, 13, 1.0f);
        } else if (dot > -0.5f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            lizardTurnToward(s, &d, 13, 1.0f);
        } else {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            lizardTurnToward(s, &d, 13, (dot + 1.0f) * 0.5f);
        }
    } else if (s->x090 < 10.0f) {
        if (dot >= 0.0f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            lizardTurnToward(s, &d, 13, 1.0f);
        } else {
            s->x19C = 5;
            s->x204 = 0.0f;
            s->x12C = 0.0f;
        }
    } else {
        float time = iosGetRandom();

        chooseTurn(s, time, 0.2f, 0.4f);
        switch (s->x19C) {
        case 5:
            s->x204 = 0.0f;
            break;
        case 7:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRGoR->status);
            s->x204 = s->x1A4 * 0.25f;
            SCRCharaTurnDirectInput(me, s->x204);
            break;
        case 6:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRGoL->status);
            s->x204 = s->x1A4 * -0.25f;
            SCRCharaTurnDirectInput(me, s->x204);
            break;
        }
    }
}

static void lizardWatchPlayer(SmallLizard *o)
{
    void *th = isysGetThisSubThread();

    o->x1A0 = 0x29;
    if (!inView(o) && o->x0FC < 0.0f) {
        float t, h, r;
        char *target = o->x040;

        t = iosGetRandom();
        h = *(float *)((char *)target + 8);
        r = iosGetRandom();
        if (o->x12C < o->x130) {
            if (r < h) o->x19C = 6; else if (r < h + h) o->x19C = 7; else o->x19C = 5;
            o->x12C = t;
            *(int *)&o->x130 = 0;
        }
        if ((unsigned)(o->x19C - 6) < 2)
            lizardTurnToward(o, o->x0D0, 12, 0.25f);
    } else {
        float t, r;

        t = iosGetRandom() * 0.5f;
        r = iosGetRandom();
        if (o->x12C < o->x130) {
            if (r < 0.2f) o->x19C = 6; else if (r < 0.4f) o->x19C = 7; else o->x19C = 5;
            o->x12C = t;
            *(int *)&o->x130 = 0;
        }
        switch (o->x19C) {
        case 5:
            *(int *)&o->x204 = 0;
            break;
        case 7:
            o->x204 = o->x1A4 * 0.25f;
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoR->status);
            SCRCharaTurnDirectInput(th, o->x204);
            break;
        case 6:
            o->x204 = o->x1A4 * -0.25f;
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoL->status);
            {
                float f = -o->x204;
                SCRCharaTurnDirectInput(th, f);
            }
            break;
        }
    }
}

/* Pins 1.0f to $f20 like the original so 3.0f loads straight into $f13. */
static void lizardTurnFromEdge(SmallLizard *c)
{
    Vec4 v;
    float ratio;
    float f12;
    register float one REGPIN("$f20") = 1.0f;
    float three;
    int r;

    c->x1A0 = 0x28;
    v.q = c->x0C0.q;
    v.f[1] = 0.0f;
    three = 3.0f;
    if (AI_CheckHorseParent(c->x044) != 0) {
        ratio = AI_GetInterRatioOutCut(c->x140, 0.0f, one, one, 1.0999999047f);
    } else {
        ratio = AI_GetInterRatioOutCut(c->x140, three, 10.0f, one, 1.0999999047f);
    }
    if (c->x200 < ratio) {
        c->x200 = ratio;
    }
    r = AI_CheckNormZero(&v);
    f12 = 0.0f;
    if (r != 0) {
        vu0_unit3(&v);
        f12 = (v.f[2] + 1.0f) * 0.5f;
    }
    lizardTurnToward(c, c->x0D0, 0xC, f12);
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

static void lizardWander(Actor *a)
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

static void lizardCheckHit(Actor *a)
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
        vu0_sub3(d.f, pos.f, ((ObjLayout *)lay)->worldPos);
        vu0_quatConj(q.f, ((ObjLayout *)lay)->worldQuat);
        quatRotate(d.f, q.f, d.f);
        a->fallDir.q = d.q;
        if (id == a->id)
            a->hit = 0;
    } else if (a->state == 2) {
        char *lay = GetLayoutClass(th);

        if (((ObjLayout *)lay)->hasParent != 0
            && (*GetCollisionDBAttributeAdr(((ObjLayout *)lay)->parentPoint) & (0xF800ULL << 20)) == (0xE000ULL << 18)) {
            a->fallDir.q = ZUnitVectorInv.q;
            a->hit = 1;
        }
    }
}

static inline void quatRotateVector(Vec4 *out0, float *quat0, Vec4 *vec0)
{
    register Vec4 *vec REGPIN("$2") = vec0;
    register Vec4 *out REGPIN("$4") = out0;
    register float *quat REGPIN("$3") = quat0;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(vec);
        EeReg o1 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
    }
#else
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
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

/* The copy into m+0x170 comes before ndir's address so the sq keeps the m+0x170 form; len and g are pinned to $f1 as in the Original. */
static void lizardSense(SmallLizard *m)
{
    char sp[0x10] __attribute__((aligned(16)));
    int th = isysGetThisSubThread();
    ObjLayout *lc = GetLayoutClass(th);
    ObjLayout *tl = GetLayoutClass(m->x044);
    char *cc = GetCharacterClass(th);
    char *ndir;
    char *conj;
    char *dirq;
    register float g REGPIN("$f1");
    register float len REGPIN("$f1");
    char *gp;

    lizardCheckHit(m);
    m->x1D8 = 0;
    m->x1A0 = 0x27;
    quatRotateVector(&m->x160, (float *)(char *)lc->worldQuat, &ZUnitVectorInv);
    m->x170.q = m->x160.q;
    ndir = (char *)&m->x170;
    ASM_BARRIER_VOLATILE("" : : : "memory");
    *(int *)&m->x170.f[1] = 0;
    vu0_unit3(ndir);
    conj = m->x180;
    vu0_quatConj(conj, (char *)lc->worldQuat);
    dirq = (char *)&m->x160;
    AI_GetSmallAnimalAIParam(m->x050, (char *)tl->worldPos, (char *)lc->worldPos, conj, dirq, ndir);
    AI_GetSmallAnimalAIParam(m->x0B0, (char *)&m->x20, (char *)lc->worldPos, conj, dirq, ndir);
    vu0_sub3(sp, (char *)&m->x150, (char *)tl->worldPos);
    gp = (char *)&gcGlobalVar;
    g = *(float *)(gp + 0x190);
    if (0.0f < g) {
        float inv = 1.0f / g;
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(sp);
            EeReg o2 = EE_REG((float)(inv));
            EeReg r2 = {{0}};
            r2 = o2;
            vu0_load(5, EE_ADDR(o1, 0x0));
            vu0_qmtc2(6, r2);
            vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
            vu0_store(EE_ADDR(o1, 0x0), 5);
            vu0_load(7, EE_ADDR(o1, 0x0));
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
#endif
        m->x140 = len;
        m->x148 = (len - m->x144) / *(float *)(gp + 0x190);
    }
    m->x1A4 = *(float *)(*(char **)(cc + 0x1140) + 0x44);
}

/* Stands still or looks around: steps away from a target that is close and aware, otherwise picks a random idle. */
static inline void idle(SmallLizard *s)
{
    int me = isysGetThisSubThread();
    float r = iosGetRandom();

    if ((s->x13C >= 2.0f && s->x090 < 2.0f) || (s->x13C >= 3.0f && s->x090 < 3.0f)) {
        if (s->x09C >= 0.0f)
            s->x1A0 = 0x2A;
        else
            s->x1A0 = 0x29;
        s->x19C = 5;
    } else if (r < 0.002f) {
        s->x1A0 = 0x2C;
        s->x19C = 6;
    } else if (r < 0.004f) {
        s->x1A0 = 0x2D;
        s->x19C = 7;
    } else if (r < 0.006f) {
        s->x1A0 = 0x2A;
        s->x19C = 5;
    } else {
        s->x1A0 = 0x2B;
        s->x19C = 5;
    }
}

static inline void turnToTarget(SmallLizard *s)
{
    int me = isysGetThisSubThread();
    Vec4 v;
    void *q = s->x180;

    rotateTo(&v, s->x0D0, q);
    if (v.f[0] >= 0.0f) {
        s->x19C = 6;
        s->x1A0 = 0x2C;
    } else {
        s->x19C = 7;
        s->x1A0 = 0x2D;
    }
}

static inline void moveUp(int me, float speed)
{
    *(float *)((char *)(*(void **)((char *)(GetLayoutClass(me)) + 0x134)) + 4) += gcGlobalVar.dt * speed;
}

static inline void goHome(SmallLizard *s)
{
    Vec4 v;
    float ratio;

    s->x1A0 = 0x29;
    v.q = s->x0C0.q;
    v.f[1] = 0.0f;
    if (AI_CheckNormZero(&v)) {
        vu0_unit3(&v);
        {
            register float one REGPIN("$f1") = 1.0f;

            ratio = (v.f[2] + one) * 0.5f;
        }
    } else
        ratio = 0.0f;
    lizardTurnToward(s, s->x0D0, 12, ratio);
}

/* Walks towards the target point, stopping when it is right behind. "live" keeps $a0 in use across the test, which
 * makes the branch a likely one as in the Original. */
static inline void approach(SmallLizard *s)
{
    Vec4 d;
    Vec4 local;
    Vec4 inv;
    char *layout = GetLayoutClass(isysGetThisSubThread());
    float ratio;
    float limit;
    register int live REGPIN("$4");

    vu0_sub3(&d, (char *)&s->x110, *(void **)((char *)layout + 0x134));
    vu0_quatConj(&inv, *(void **)((char *)layout + 0x13C));
    rotateTo(&local, &d, &inv);
    s->x1A0 = 0x29;
    local.f[1] = 0.0f;
    if (AI_CheckNormZero(&local)) {
        vu0_unit3(&local);
        ASM_BARRIER("" : "=r"(live));
        limit = -0.9f;
        if (local.f[2] < limit) {
            ASM_BARRIER("" : : "r"(live));
            ratio = 0.0f;
        } else
            ratio = 1.0f;
    } else
        ratio = 0.0f;
    lizardTurnToward(s, &d, 12, ratio);
}

/* Runs one frame of the animal's action (0x194): chooses its movement (0x1A0) and starts the matching script. */
static void lizardExecAction(SmallLizard *s)
{
    int me = isysGetThisSubThread();

    switch (s->x194) {
    case 4:
        lizardFlee(s);
        break;
    case 2:
        lizardWatchPlayer(s);
        break;
    case 1:
        idle(s);
        s->x204 = 0.0f;
        break;
    case 14:
        if (s->x190 != s->x194) {
            if (vu0_dot3(s->x0D0, &s->x160) >= 0.0f) {
                s->x19C = 9;
                s->x1A0 = 0x29;
            } else {
                s->x19C = 8;
                s->x1A0 = 0x2A;
            }
        }
        s->x204 = 0.0f;
        break;
    case 15:
        {
            turnToTarget(s);
        }
        s->x204 = 0.0f;
        break;
    case 26:
        s->x204 = 0.0f;
        break;
    case 16:
        lizardTurnFromEdge(s);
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
        lizardWander(s);
        break;
    case 21:
        s->x1A0 = 0x2A;
        s->x204 = 0.0f;
        break;
    case 22:
        if (s->x19C == 6)
            s->x1A0 = 0x2C;
        else
            s->x1A0 = 0x2D;
        break;
    case 10: {
        int th = isysGetThisSubThread();

        if (GetGeometryPointerObject(GetLayoutClass(s->x044)->parentPoint) == th)
            s->x128 = 0.0f;
        s->x204 = 0.0f;
        break;
    }
    case 11:
        s->x1A0 = 0x34;
        break;
    case 23:
        if (isFalling(isysGetThisSubThread()))
            s->x1A0 = 0x36;
        s->x204 = 0.0f;
        *(float *)&s->x1C4 = 0.0f;
        break;
    case 24:
        {
        if (onSteepGround(isysGetThisSubThread()))
            s->x1A0 = 0x30;
        else
            s->x1A0 = 0x37;
        }
        s->x204 = 0.0f;
        *(float *)&s->x1C4 = 0.0f;
        break;
    case 25:
        {
        if (onSteepGround(isysGetThisSubThread()))
            s->x1A0 = 0x30;
        else
            s->x1A0 = 0x28;
        }
        s->x204 = 0.0f;
        break;
    case 28:
        {
        if (onSteepGround(isysGetThisSubThread()))
            s->x1A0 = 0x33;
        }
        s->x204 = 0.0f;
        break;
    case 30:
        break;
    case 29: {
        int th = isysGetThisSubThread();

        if (s->x128 > 3.0f)
            moveUp(th, -0.1f);
        s->x1A0 = 0x27;
        break;
    }
    }
    SCRSetRootScaleRatio(me, s->x1A8);
    SCRSetCharaMotionPlaySpeedRatioDirect(me, s->x200);
    switch (s->x1A0) {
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
    ObjLayout *lay = GetLayoutClass(isysGetThisSubThread());

    if (lay->hasParent != 0
        && (*GetCollisionDBAttributeAdr(lay->parentPoint) & (0xF800ULL << 20)) == (0xC000ULL << 17))
        return 1;
    return 0;
}

static void lizardUpdateGround(SmallLizard *a)
{
    ObjLayout *l2 = GetLayoutClass(*(void **)&a->x044);
    ObjLayout *l1 = GetLayoutClass(isysGetThisSubThread());

    if (onAttr()) {
        a->x134 += DT;
    } else {
        a->x134 = 0;
        a->x110.q = *(s128 *)l1->worldPos;
    }
    if (inView(a)) {
        a->x138 = 0;
    } else if (l1->hasParent != 0) {
        a->x138 += DT;
    } else {
        a->x138 = 0;
    }
    a->x130 += DT;
    a->x128 += DT;
    a->x190 = a->x194;
    a->x198 = a->x19C;
    a->x144 = a->x140;
    a->x13C = a->x090;
    a->x208 = a->x1CC;
    a->x150.q = *(s128 *)l2->worldPos;
    a->x120 = inView(a);
}

static inline void reenter(void)
{
    Vec4 hit[5];
    Vec4 offset;
    Vec4 end;
    Vec4 from;
    int t2 = isysGetThisSubThread();
    ObjLayout *l2 = GetLayoutClass(t2);

    vu0_quatRotate(&offset, (Vec4 *)l2->worldQuat, &YUnitVectorInv);
    from.q = *(s128 *)l2->worldPos;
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
static void lizardMain(int self)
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
                lizardSense(self);
                lizardSelectAction(self);
                lizardEnterAction(self);
                lizardExecAction(self);
                updateFloatFrame(frameArg);
                lizardUpdateGround(self);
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
static void lizardApplySheet(SmallLizard *a)
{
    void *obj = isysGetThisSubThread();
    char *chr = GetCharacterClass(obj);
    char *scr = GetScriptClass(obj);
    char *d = dldBase(*(unsigned int **)(scr + 0x48));
    float *r;
    float v = *(float *)(*(char **)(chr + 0x1140) + 0x44);

    a->x1A8 = 1.0f;
    a->x1D0 = v;
    if (d != 0) {
        r = (float *)dldResolve((unsigned int *)d);
        a->x018 = *(float *)(d + 4);
        if (r != 0) {
            char *p = a->x1B4;
            *(float **)&a->x20C = r;
            a->x1A8 = ((UF *)r)->f;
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
    vu0_quatRotate(ofs.f, q.f, ofs.f);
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
    vu0_quatMul(rot, rot, turn.f);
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
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(q);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
    }
#else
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
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(v) : "memory");
#endif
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

        ASM_BARRIER("" : "+r"(r));
        vu0_quatMul(q, q, r);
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
static void lizardInit(SmallLizard *a)
{
    ObjLayout *lay = GetLayoutClass(isysGetThisSubThread());
    void *th;
    SObjNode *n;

    AI_InitAnimalOptimize(a->x014);
    a->x04C = 0;
    a->x198 = 5;
    a->x19C = 5;
    a->x190 = 0;
    a->x194 = 1;
    *(int *)&a->x130 = 0;
    *(int *)&a->x13C = 0;
    a->x1A4 = 1.0f;
    *(int *)&a->x124 = 0;
    *(int *)&a->x128 = 0;
    *(int *)&a->x134 = 0;
    *(int *)&a->x138 = 0;
    a->x120 = 1;
    a->x1AC = 0;
    AI_InitSurpriseArrow(a->x1B4);
    a->x1BC = 1;
    a->x1D4 = 0;
    a->x1D8 = 0;
    a->x1DC = 3.40282347e+38f;
    vu0_clear((char *)&a->x1E0);
    vu0_clear((char *)&a->x1F0);
    a->x110.q = *(s128 *)lay->worldPos;
    a->x150.q = *(s128 *)GetLayoutClass(*(void **)&a->x044)->worldPos;
    a->x200 = 1.0f;
    *(int *)&a->x140 = 0;
    *(int *)&a->x148 = 0;
    *(int *)&a->x204 = 0;
    a->x208 = 0;
    *(int *)&a->x20C = 0;
    AI_InitGexCommonWork(&a->x1C0);
    AI_SetAnimalWorkParam(a, &a->x1C0);
    lizardApplySheet(a);
    th = isysGetThisSubThread();
    n = getSObjNode(th);
    if (n != 0) {
        if (SH_SmallAnimalTypeDEFAULT.types != 0)
            a->x1BC = SH_SmallAnimalTypeDEFAULT.types[n->type].layout;
        a->x034 = n->f40;
        a->x030 = n->f30;
        a->x20.q = n->pos;
        a->x008 = n->s52;
        a->x004 = n->s50;
    } else {
        a->x034 = 100.0f;
        a->x030 = 15.0f;
        a->x20.q = *(s128 *)GetLayoutClass(th)->worldPos;
    }
}

void nico_SmallKameStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x243);
    char *c;
    SmallLizard *w;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x210, 0x10);
    *(char **)(c + 0x1200) = w;
    CharaCtrlResetCtrlStatus(th);
    *(int *)&w->x040 = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    while ((*(void **)&w->x044 = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0)) == 0)
        scrRun();
    AI_InitAnimalWork(w, 7);
    lizardInit(w);
    isysJumpSubThread(lizardMain, w);
}

void nico_SmallLizardStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x243);
    char *c;
    SmallLizard *w;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x210, 0x10);
    *(char **)(c + 0x1200) = w;
    CharaCtrlResetCtrlStatus(th);
    *(int *)&w->x040 = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    while ((*(void **)&w->x044 = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0)) == 0)
        scrRun();
    AI_InitAnimalWork(w, 2);
    lizardInit(w);
    isysJumpSubThread(lizardMain, w);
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
    vu0_quatMul(q, q, rq.f);
    DivQuaternion(q, q, gq.f);
}

GEX_RESULT GexInitFunc(void *a, void *b, void *c, void *d, void *e)
{
    float v[4];
    memset(v, 0, 0x10);
    v[1] = -1.0f;
    GEX_RETURN GexInitCommonFunc(a, b, c, d, e, v);
}

GEX_RESULT GexCeilInitFunc(void *a, void *b, void *c, void *d, void *e)
{
    float v[4];
    memset(v, 0, 0x10);
    v[1] = 1.0f;
    GEX_RETURN GexInitCommonFunc(a, b, c, d, e, v);
}

GEX_RESULT GexWallInitFunc(void *a, void *b, void *c, void *d, void *e)
{
    float v[4];

    v[0] = iosGetTableSin(*(short *)((char *)d + 0x1C) * 0.0174532925f * 32768.0f / 3.14159265f);
    v[1] = 0.0f;
    v[2] = iosGetTableCos(*(short *)((char *)d + 0x1C) * 0.0174532925f * 32768.0f / 3.14159265f);
    v[3] = 0.0f;
    /* no ratio is passed: GetInitWallFunc reads whatever $f12 holds */
#ifdef TARGET_PC
    /* the port cannot know that value; 1.0 keeps the types' own size */
    return GetInitWallFunc((s128 *)a, (float *)b, (GeoPtr *)c, (KiteParam *)d, (int)e, v, 1.0f);
#else
    ((void (*)(void *, void *, void *, void *, void *, float *))GetInitWallFunc)(a, b, c, d, e, v);
#endif
}

/* The pointer is passed twice: its use count decides which register the caller keeps it in. */
static inline void normalizeTwice(void *v)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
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
#endif
}

static inline float heightOn(void *v, void *q)
{
    Vec4 conj;
    Vec4 local;

    vu0_quatConj(&conj, q);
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
    vu0_unit3(&lower);
    vu0_unit3(&upper);
    vu0_sub3(dir, root, foot);
    vu0_unit3(dir);
    vu0_quatConj(&conj, q);
    rotateTo(&v, dir, &conj);
    vu0_cross(side, &YUnitVector, &v);
    vu0_unit3(side);
    rotateTo(side, side, q);
    vu0_cross(up, dir, side);
}

/* Reads the three joints of a lizard's leg and looks for the ground or wall under its foot. Returns 0 for none, 1 when the
 * leg itself hits, 2 when a ray past the foot does. */
static int lizardFindFootGround(LegCtrl *c, Vec4 *pos, Vec4 *normal, LegWork *w)
{
    Geometry geo;
    char *layout = GetLayoutClass(c->object);

    w->parent = c->tree->nodes[c->node].parent;
    w->child = c->tree->nodes[c->node].child;
    w->root.q = c->matrices[w->parent].pos;
    w->joint.q = c->matrices[c->node].pos;
    w->foot.q = c->matrices[w->child].pos;
    legFrame(&w->side, &w->up, &w->dir, &w->root, &w->joint, &w->foot, *(void **)((char *)layout + 0x13C));
    GetQuaternionByAxisDirZY(&w->quat, &w->dir, &w->up);
    vu0_quatConj(&w->inverse, &w->quat);
    w->contact = 0;
    {
        Vec4 from;
        Vec4 to;
        Vec4 step;
        Vec4 dir;
        float margin = 0.05f;
        float len = vu0_dist3(&w->foot, &w->root);

        vu0_sub3(&dir, &w->foot, &w->root);
        normalizeTwice(&dir);
        vu0_scale4(&step, &dir, len + margin);
        from.q = (&w->root)->q;
        vu0_add3(&to, &w->root, &step);
        if (CLIP(&geo, &from, &to)) {
            pos->q = geo.hit;
            if (vu0_dist3(&w->root, pos) > margin) {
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
                if (heightOn(normal, *(void **)((char *)layout + 0x13C)) > 0.9848077f)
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

        root = vu0_sqrt(det);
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
    register float r REGPIN("$f21") = from;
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
    vu0_unit3(&reach);
    rotateTo(&local, &reach, inverse);
    upper = vu0_dist3(root, kneePos);
    lower = vu0_dist3(foot, kneePos);
    len = vu0_dist3(root, goal);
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
    ASM_BARRIER("" : "+r"(lowerQuat));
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
    vu0_quatConj(&upperInverse, upperLocal);
    vu0_quatMul(&lowerGlobal, frame, lowerQuat);
    vu0_quatMul(lowerLocal, &upperInverse, &lowerGlobal);
}

static inline void rotateBy(Vec4 *out, Vec4 *q, Vec4 *v)
{
    rotateTo(out, v, q);
}

/* Places a lizard's leg on the ground or wall it touches: finds where the foot goes, then turns both leg bones to reach it.
 * `ratio` is how far the foot may be pulled in. Returns 1 when the leg was moved. */
static int lizardPlaceLeg(LegCtrl *c, float ratio)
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
    if (!lizardFindFootGround(c, &pos, &normal, &w))
        return 0;
    vu0_cross(&slide, &normal, &w.side);
    vu0_unit3(&slide);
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
    vu0_unit3(&axis);
    vu0_cross(&up, &dir, &axis);
    GetQuaternionByAxisDirZY(&frame, &dir, &up);
    vu0_quatConj(&inverse, &frame);
    if (w.contact == 1) {
        float cs = vu0_dot3(&slide, &dir);
        float len0 = vu0_dist3(&root, &foot);
        float d = vu0_dist3(&root, &pos);
        float s = solveReach(cs, len0, d);
        float r;

        if (s < 0.0f)
            return 0;
        r = reachRatio(cs, ratio);
        {
            /* Pinned: the Original keeps the scale and its product with the distance in two registers. */
            register float scale REGPIN("$f15");
            float pull;
            register float length REGPIN("$f0");

            pull = (1.0f - r) * AI_GetInterRatioOutCut(d, 0.0f, len0, 1.0f, ratio);
            scale = r + pull;
            length = s * scale;
            ASM_BARRIER("" : "+f"(length));
            vu0_scale4(&goal, &slide, length);
        }
        vu0_add3(&goal, &pos, &goal);
    } else if (w.contact == 2) {
        float cs = vu0_dot3(&slide, &dir);
        float len0;
        float d;
        float s;
        float r;

        if (off.f[2] > 0.0f)
            cs = -cs;
        len0 = vu0_dist3(&root, &foot);
        d = vu0_dist3(&root, &pos);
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
        t = iosGetACosfExact(-vu0_dot3(&lowerQuat, &dir));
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
    lizardPlaceLeg(obj, 0.7f);
}

void lizard_waist(void)
{

}

void lizard_tail(void *obj)
{
    lizardPlaceLeg(obj, 0.5f);
}
