#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "script_ctrl_work.h"
#include "object_class.h"
#include "gamecore/attack_work.h"

extern AttackGlobals gcGlobalVar;
extern ObjCharacter *GetCharacterClass(void *);
extern ObjLayout *GetLayoutClass(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern float iosGetRandom(void);
extern int *DldSysUndefSymbol;
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, void *);
extern int ScriptAnimationObjOfJudgeVolumeObject(void *, int);
extern int SetCharacterObjMotionShiftCallBackEntry(void *, int, void *, AttackMotionCallback,
                                                   AttackMotionCallback, void *);
extern int equipmentInvisibilityCloak(void);
#ifdef TARGET_PC
#define equipmentInvisibilityCloak(...) ((int (*)())equipmentInvisibilityCloak)(0, 0, 0, 0)
#endif
extern int execCondition(void *, void *);
extern int getWayFinish(void *);
extern void *GetJudgeVolumeClass(void *);
extern void *GetJudgeVolumeClassObjectGroup(void *, void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void ExchangeLWQuaternion(void *, void *);
extern void SCRSetCharacterObjPinAttackIKTargetInfo(void *, int, void *, void *, int);
extern void isysGroupForExit(int, int);
extern void setAttainRangeData(void *, void *, float, float, float, float);
extern void setSCRAttainRange(void *, void *);
extern void setTmpBasePos(void *, void *);

static void selectAttack(void *obj, void *arg);
static int isAttackModeAllowed(void *obj, unsigned int *h);
static void attackMotionShifted(void *actor, void *a1, void *a2, char *src);
static void attackMotionStarted(void *actor, void *a1, void *a2, char *src);
static void setAttackCooldown(void *actor, void *a1, void *a2, char *src);
static int isAttackStateAllowed(void *actor, char *s);
static inline int hasSecondAttack(void *ctx, char *p);
static unsigned int *getAttackMotion(void *ctx, char *p);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

/* Resolve both script controls before applying either status. */
static inline void setCtrl(void *obj, char *e2)
{
    int *a = (int *)dldResolve((unsigned int *)(e2 + 0x34));
    int *b;

    e2 += 0x38;
    /* Keep the first result live and leave v1 and a0 free for the
       second handle lookup. The entry cursor then stays in a1. */
    ASM_BARRIER("" : "+r"(a) : : "$3", "$4");
    b = (int *)dldResolve((unsigned int *)e2);
    if (a != 0)
        CharaCtrlSetScriptCtrlStatus(obj, a[1]);
    if (b != 0)
        CharaCtrlSetScriptCtrlStatus(obj, b[1]);
}

/* This lookup reloads the handle to extract its element index. */
static inline char *dldResolveR(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((*h >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

static inline int *dldPtr(unsigned int *h)
{
    int off = *h & 0x3FFFF;

    return off != 0 ? *(int **)((char *)h - off) : 0;
}

/* Select a valid attack entry, update the attainable range and apply
   the active entry's script controls and pin-attack IK target. */
void updateAttackWork(void *obj, void *arg)
{
    char buf[0x60] __attribute__((aligned(16)));
    s128 mtx[4];
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    char *range = dldResolve(*(unsigned int**)&w->mode);
    AttackWork *aw = (AttackWork *)(w->attack);
    char *list;
    ObjLayout *lay = GetLayoutClass(arg);
    char *p;
    char *e;
    char *current;
    float t;
    float z;
    int i;
    int n;

    z = 0.0f;
    aw->motionTime += gcGlobalVar.dt;
    t = aw->cooldown;
    aw->elapsed += gcGlobalVar.dt;
    if (z < t) {
        float d = t - gcGlobalVar.dt;
        float r = z;

        aw->cooldown = d;
        if (!(d <= r))
            r = d;
        aw->cooldown = r;
    }
    if (aw->active != 0)
        hasSecondAttack(obj, aw->active);
    list = aw->list;
    if (list == 0)
        return;
    p = list;
    n = 0;
    while (dldResolve((unsigned int *)(p + 0x24)) != 0) {
        SetCharacterObjMotionShiftCallBackEntry(obj, n++, dldResolve((unsigned int *)(p + 0x3C)),
                                             attackMotionStarted, attackMotionShifted, p);
        p += 0x54;
    }
    if (equipmentInvisibilityCloak() != 0) {
        aw->active = 0;
        e = 0;
    } else if ((e = aw->active) == 0 || *(float *)(e + 0x14) < aw->elapsed) {
        void *jv = GetJudgeVolumeClass(obj);
        int found = -1;
        int first;
        int hit;
        int o;
        int *it;

        for (p = list, i = 0, first = -1; dldResolve((unsigned int *)(p + 0x24)) != 0; p += 0x54, i++) {
            if (dldResolve((unsigned int *)(p + 0x20)) != 0 && execCondition(obj, p + 0x1C) != 0 &&
                isAttackModeAllowed(obj, (unsigned int *)(p + 0xC)) != 0 &&
                CheckPositionInsideOfJudgeVolumeObject(buf, obj, p + 0x20, (void *)lay->worldPos) != 0 &&
                isAttackStateAllowed(obj, p) != 0) {
                found = i;
                break;
            }
            if (first == -1 && *(int *)(p + 0x10) == 1)
                first = i;
        }
        if (found == -1) {
            for (p = list, i = 0; dldResolve((unsigned int *)(p + 0x24)) != 0; p += 0x54, i++) {
                if (dldResolve((unsigned int *)(p + 0x24)) != 0 && execCondition(obj, p + 0x1C) != 0 &&
                    isAttackModeAllowed(obj, (unsigned int *)(p + 0xC)) != 0 &&
                    CheckPositionInsideOfJudgeVolumeObject(buf, obj, getAttackMotion(obj, p),
                                                           (void *)lay->worldPos) != 0 &&
                    isAttackStateAllowed(obj, p) != 0) {
                    found = i;
                    break;
                }
            }
            /* Use the first default entry only after both scans miss. */
            if (found == -1) {
                if (first == found) {
                    setSCRAttainRange(w, range + 0x18);
                    resetAttackWork(obj);
                    return;
                }
                found = first;
            }
        }
        hit = 0;
        o = 0;
        for (it = isysGroupForFirst(GetJudgeVolumeClassObjectGroup(jv, list + found * 0x54 + 0x30), 0);
             it != 0; it = isysGroupForNext(it, 0)) {
            o = *it;
            if (ScriptAnimationObjOfJudgeVolumeObject(buf, o) != 0) {
                hit = 1;
                break;
            }
        }
        if (o != 0)
            isysGroupForExit(o, 0);
        if (hit == 0)
            return;
        {
            char *selected = list + found * 0x54;
            if (aw->active != selected) {
                aw->elapsed = 0.0f;
                setTmpBasePos(obj, w);
            }
            aw->active = selected;
        }
        ExchangeLWQuaternion(buf + 0x30, buf + 0x30);
        {
            register s128 *m REGPIN("$3") = mtx;
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(buf + 0x30);
                EeReg o1 = EE_REG(m);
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
                vu0_store(EE_ADDR(o1, 0x0), 14);
                vu0_store(EE_ADDR(o1, 0x10), 15);
                vu0_store(EE_ADDR(o1, 0x20), 16);
            }
#else
            __asm__ __volatile__(".set noreorder\n"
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
                "sqc2 vf14, 0x0(%1)\n"
                "sqc2 vf15, 0x10(%1)\n"
                "sqc2 vf16, 0x20(%1)\n"
                ".set reorder\n"
                : : "r"(buf + 0x30), "r"(m) : "memory");
#endif
        }
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(&mtx[3]);
            vu0_store(EE_ADDR(o0, 0x0), 0);
        }
#else
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&mtx[3]));
#endif
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(buf + 0x20);
            EeReg o1 = EE_REG(mtx);
            vu0_load(8, EE_ADDR(o0, 0x0));
            vu0_load(14, EE_ADDR(o1, 0x0));
            vu0_load(15, EE_ADDR(o1, 0x10));
            vu0_load(16, EE_ADDR(o1, 0x20));
            vu0_load(17, EE_ADDR(o1, 0x30));
            vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
            vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
            vu0_store(EE_ADDR(o0, 0x0), 10);
        }
#else
        __asm__ __volatile__(".set noreorder\n"
            "lqc2 vf8, 0x0(%0)\n"
            "lqc2 vf14, 0x0(%1)\n"
            "lqc2 vf15, 0x10(%1)\n"
            "lqc2 vf16, 0x20(%1)\n"
            "lqc2 vf17, 0x30(%1)\n"
            "vmulax.xyzw ACC, vf14, vf8x\n"
            "vmadday.xyzw ACC, vf15, vf8y\n"
            "vmaddaz.xyzw ACC, vf16, vf8z\n"
            "vmaddw.xyzw vf10, vf17, vf8w\n"
            "sqc2 vf10, 0x0(%0)\n"
            ".set reorder\n"
            : : "r"(buf + 0x20), "r"(mtx) : "memory");
#endif
        if (*(int *)(buf + 0x50) == 0) {
            float a;
            float b;
            float c;

            if (*(float *)(buf + 0x54) > 5.96902575f && *(float *)(buf + 0x58) == (a = 0.0f)) {
                b = 3.1415926f;
                c = *(float *)(buf + 0x44);
            } else {
                a = *(float *)(buf + 0x48) * *(float *)(buf + 0x58);
                c = *(float *)(buf + 0x44);
                b = 0.5f;
                b = *(float *)(buf + 0x54) * b;
            }
            setAttainRangeData(w, buf + 0x20, a, *(float *)(buf + 0x48), b, c);
        }
        e = aw->active;
    }
    if (e == 0)
        return;
    if (!(aw->cooldown <= 0.0f)) {
        if (*(int *)(e + 0x50) == 0)
            return;
        if (getWayFinish(w) == 0)
            return;
        e = aw->active;
    }
    if (CheckPositionInsideOfJudgeVolumeObject(buf, obj, getAttackMotion(obj, e), (void *)lay->worldPos) != 0 &&
        isAttackStateAllowed(obj, aw->active) != 0) {
        char *e3;

        current = aw->active;
        setCtrl(obj, current);
        if (dldResolve((unsigned int *)(aw->active + 0x40)) != 0) {
            e3 = aw->active;
            SCRSetCharacterObjPinAttackIKTargetInfo(obj, ((int *)dldResolve((unsigned int *)(e3 + 0x40)))[2],
                                                    (void *)lay->worldPos, e3 + 0x44, *(int *)(e3 + 0x48));
        }
    } else if (w->moveType == 1) {
        selectAttack(obj, arg);
    }
}

void updateAttackWork2(void *obj, void *arg)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    AttackWork *aw = (AttackWork *)(w->attack);
    float z = 0.0f;
    float t = aw->cooldown;
    char *p;
    int i;

    if (z < t) {
        float r = z;
        float d = t - gcGlobalVar.dt;

        aw->cooldown = d;
        if (!(d <= r))
            r = d;
        aw->cooldown = r;
    }
    if (*(unsigned int**)&w->mode == 0)
        return;
    if (dldResolveR(*(unsigned int**)&w->mode) == 0)
        return;
    if (aw->list == 0)
        return;
    if (equipmentInvisibilityCloak() != 0)
        return;
    p = aw->list;
    i = 0;
    while (dldResolve((unsigned int *)(p + 0x24)) != 0) {
        SetCharacterObjMotionShiftCallBackEntry(obj, i, dldResolve((unsigned int *)(p + 0x3C)), 0, setAttackCooldown,
                                                p);
        i++;
        p += 0x54;
    }
    if (0.0f < aw->cooldown)
        return;
    selectAttack(obj, arg);
}

static void selectAttack(void *obj, void *arg)
{
    int buf[24];
    ObjLayout *lay = GetLayoutClass(arg);
    AttackWork *work = (AttackWork *)(getSCRDataCtrlWork(obj)->attack);
    char *p = work->list;
    int *a;
    int *b;

    /* Try entries in order until a volume and its condition both pass. */
    while (dldResolve((unsigned int *)(p + 0x24)) != 0) {
        if (dldResolve((unsigned int *)(p + 0x24)) != 0 && execCondition(obj, p + 0x1C) != 0 &&
            isAttackModeAllowed(obj, (unsigned int *)(p + 0xC)) != 0 &&
            CheckPositionInsideOfJudgeVolumeObject(buf, obj, getAttackMotion(obj, p), (void *)lay->worldPos) != 0 &&
            isAttackStateAllowed(obj, p) != 0) {
            a = (int *)dldResolve((unsigned int *)(p + 0x34));
            b = (int *)dldResolve((unsigned int *)(p + 0x38));
            if (a != 0)
                CharaCtrlSetScriptCtrlStatus(obj, a[1]);
            if (b != 0)
                CharaCtrlSetScriptCtrlStatus(obj, b[1]);
            if (dldResolve((unsigned int *)(p + 0x40)) != 0)
                SCRSetCharacterObjPinAttackIKTargetInfo(obj, ((int *)dldResolve((unsigned int *)(p + 0x40)))[2],
                                                        (void *)lay->worldPos, p + 0x44, 0);
            return;
        }
        p += 0x54;
    }
}

static int isAttackModeAllowed(void *obj, unsigned int *h)
{
    char *cc = GetCharacterClass(obj);
    unsigned int *list = (unsigned int *)dldResolve(h);
    int *t;
    int n;
    int i;

    if (list == 0) {
        return 1;
    }
    t = dldPtr(h);
    n = (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
    for (i = 0; i < n; i++) {
        if (*(char **)(cc + 0x750) == dldResolve(list + i)) {
            return 1;
        }
    }
    return 0;
}

void createAttackWork(void *actor)
{
    AttackWork *w = (AttackWork *)(getSCRDataCtrlWork(actor)->attack);
    w->list = 0;
    w->cooldown = 0.0f;
    resetAttackWork(actor);
}

void resetAttackWork(void *obj)
{
    int i = 0;
    AttackWork *w = (AttackWork *)(getSCRDataCtrlWork(obj)->attack);
    int n = *(int *)(GetCharacterClass(obj)->callbacks);

    /* Load the callback count before clearing the mixed pointer and
       timer fields, as in the original word-wise reset. */
    ASM_BARRIER("" : "+r"(w) : "r"(n));
    w->active = 0;
    w->shifts = 0;
    w->motionTime = 0.0f;
    w->elapsed = 0.0f;
    for (; i < n; i++)
        SetCharacterObjMotionShiftCallBackEntry(obj, i, 0, 0, 0, 0);
}

void setAttackHeadDataFormNewMode(void *actor)
{
    AttackWork *dst = (AttackWork *)(getSCRDataCtrlWork(actor)->attack);
    char *p = dldResolve(*(unsigned int**)&getSCRDataCtrlWork(actor)->nextMode);

    dst->list = dldResolve((unsigned int *)(p + 0x10));
    dst->motionTime = 0.0f;
}

void setAttackHeadDataFormNowMode(void *actor)
{
    AttackWork *dst = (AttackWork *)(getSCRDataCtrlWork(actor)->attack);
    char *p = dldResolve(*(unsigned int**)&getSCRDataCtrlWork(actor)->mode);

    dst->list = dldResolve((unsigned int *)(p + 0x10));
    dst->motionTime = 0.0f;
}

static void attackMotionShifted(void *actor, void *a1, void *a2, char *src)
{
    AttackWork *work = (AttackWork *)(getSCRDataCtrlWork(actor)->attack);
    work->motionTime = 0.0f;
    work->shifts += 1;
    if (src != 0) {
        work->cooldown = *(float *)(src + 0x4C);
    }
}

static void attackMotionStarted(void *actor, void *a1, void *a2, char *src)
{
    AttackWork *work = (AttackWork *)(getSCRDataCtrlWork(actor)->attack);
    char *entry = work->active;
    int go;

    if (entry == 0)
        return;
    if (dldResolve((unsigned int *)(entry + 4)) == 0)
        return;
    go = 1;
    if (*(float *)(entry + 8) < 100.0f && *(float *)(entry + 8) < iosGetRandom() * 100.0f)
        go = 0;
    if (go)
        work->list = dldResolve((unsigned int *)(entry + 4));
}

static void setAttackCooldown(void *actor, void *a1, void *a2, char *src)
{
    AttackWork *work = (AttackWork *)(getSCRDataCtrlWork(actor)->attack);
    if (src != 0) {
        work->cooldown = *(float *)(src + 0x4C);
    }
}

static int isAttackStateAllowed(void *actor, char *s)
{
    char *w = getSCRDataCtrlWork(actor)->perception;
    if (s == 0) {
        return 0;
    }
    switch (*(int *)(s + 0x18)) {
    case 0:
        return 1;
    case 1:
        return *(int *)(w + 0x2C);
    case 2:
        return *(int *)(w + 0x30) | *(int *)(w + 0x34);
    }
    return 0;
}

static inline int hasSecondAttack(void *ctx, char *p)
{
    if (dldResolve((unsigned int *)(p + 0x28)) != 0 && dldResolve((unsigned int *)(p + 0x2C)) != 0 &&
        execCondition(ctx, (unsigned int *)(p + 0x2C)) != 0)
        return 1;
    return 0;
}

static unsigned int *getAttackMotion(void *ctx, char *p)
{
    unsigned int *h = (unsigned int *)(p + 0x28);
    if (hasSecondAttack(ctx, p) != 0)
        return h;
    return (unsigned int *)(p + 0x24);
}
