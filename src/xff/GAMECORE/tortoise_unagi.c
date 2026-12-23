#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* GAMECORE tortoise and unagi boss scripts Source group (nico_tortoiseBossStart .. SCRConditionUnagiCheckAttackLine), in Original address order. */

#include "port.h"
#include "script_ctrl_work.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/tortoise_unagi.h"
#ifdef TARGET_PC
#define nico_GetCharacterAttackedGPAttr(a0, a1) \
    ((long long (*)(int, long long))nico_GetCharacterAttackedGPAttr)(a0, a1)
#endif

#define FADE -0.05f

extern int ScriptAnimationObjDef_TTS_PLS_CHARGE;
extern int SkelFocusDef_BOSS_HEAD;
extern int *isysGroupForFirst(char *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern void isysRequestDeleteObj(void *);

static void kameFireShot(int obj, int unused, int node);
static void kameMain(KameWork *w);
static void checkPillarHit(void *obj, char *out);
static int kameShotColJudge(void *surface);
static void kameShotEndShiftCallBack(void);
static void unagiMain(UnagiAIWork *o);
static int func_000CBF88(void *actor, int select, unsigned int *h);
static void unagiCheckPartsLife(void *chr);
static int unagiRealColJudge(void *surface);
static void unagiDelete(PS2_VOID(void *self));

void nico_tortoiseBossStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4223);
    char *c;
    KameWork *w;
    int r;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign((char *)part, 0x41F0, 0x10);
    *(char **)(c + 0x1200) = w;
    r = SCRCharaInitBossWork((char *)part, th);
    *(int *)w = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, *(int *)(GetScriptClass(th) + 0x48));
    *(int *)&w->x41C0 = 0;
    w->x41C4 = 0;
    w->x41C8 = 0;
    *(int *)&w->x41CC = 0;
    w->x41D0 = 0;
    w->x41D4 = 0;
    w->x41D8 = 0;
    w->x41DC = 0;
    w->x41E0 = 0;
    SetScriptObjDeleteCallBackFunc(th, D_000CAA50, 0);
    isysJumpSubThread((void (*)(void))kameMain, w);
}

static inline void dirNormalize(void *out, void *a, void *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(6), VU0_XYZW, VF(4), VF(5));
        vu0_mul(&VF(5), VU0_XYZ, VF(6), VF(6));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        vu0_sqrtq(VF(5).f[0]);
        vu0_add(&VF(5), VU0_X, VF(0), vu0_qreg());
        vu0_divq(VF(0).f[3], VF(5).f[0]);
        vu0_sub(&VF(7), VU0_XYZW, VF(0), VF(0));
        vu0_mul(&VF(7), VU0_XYZ, VF(6), vu0_qreg());
        vu0_store(EE_ADDR(o0, 0x0), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "vsub.xyzw vf6, vf4, vf5\n"
                         "vmul.xyz vf5, vf6, vf6\n"
                         "vaddy.x vf5, vf5, vf5y\n"
                         "vaddz.x vf5, vf5, vf5z\n"
                         "vsqrt Q, vf5x\n"
                         "vwaitq\n"
                         "vaddq.x vf5, vf0, Q\n"
                         "vdiv Q, vf0w, vf5x\n"
                         "vsub.xyzw vf7, vf0, vf0\n"
                         "vwaitq\n"
                         "vmulq.xyz vf7, vf6, Q\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b));
#endif
}

static void kameFireShot(int obj, int unused, int node)
{
    union { Vec4 v; s128 q; } pos;
    Vec4 m[4];
    Vec4 dir;
    Vec4 np;
    Vec4 dz;
    KameWork *w;
    float r;

    w = GetSCRCharaAIWorkPtr(PS2_IMPLICIT(obj));
    memset(&pos, 0, 0x10);
    pos.v.w = 1.0f;
    switch (w->x41C4) {
    case 0:
        r = 3.5f;
        goto rnd;
    case 1:
        r = 2.5f;
        goto rnd;
    case 2:
        r = 1.5f;
    rnd:
        pos.v.x = iosGetRandom() * r;
        pos.v.z = iosGetRandom() * r;
        break;
    }
    if (w->x41C4 != 3) {
        float a = iosGetRandom() * 3.1415925026f;

        iosRotMatrixY(m, a + a);
        vu0_apply(&pos, m, &pos);
        vu0_sub4(&dir, (void *)((ObjLayout *)GetLayoutClass((void *)obj))->worldPos, *(void **)(w->x408C + 0x134));
        dir.y = 0.0f;
        vu0_unit3(&dir);
        vu0_scale4(&dir, &dir, 5.0f);
        vu0_add3(&dir, &dir, *(void **)(w->x408C + 0x134));
        vu0_add3(&pos, &pos, &dir);
        pos.v.w = 1.0f;
    } else {
        pos.q = *(s128 *)getSCRDataCtrlWork((void *)obj)->playerLayout->worldPos;
    }
    SCRGetCharNodePos(&np, (void *)obj, node);
    dirNormalize(&dz, &pos, &np);
    GetQuaternionByAxisDirZY(&dir, &dz, &dz);
    SCRSetupMissile1(obj, &np, &dir, 0);
}

void nico_kameBodyExpression(void *obj)
{
    ObjCharacter *c = GetCharacterClass(obj);
    int exp = *(int *)((char *)c + 0x338);
    int a0 = *(int *)((char *)c + 0x358);
    int a1 = *(int *)((char *)c + 0x2E8);
    float fr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_KAME_FRONT_RIGHT->bits >> 18) & 0xFFF);
    float fl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_KAME_FRONT_LEFT->bits >> 18) & 0xFFF);
    float rr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_KAME_REAR_RIGHT->bits >> 18) & 0xFFF);
    float rl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_KAME_REAR_LEFT->bits >> 18) & 0xFFF);
    float front = fl + fr;
    float rear = rl + rr;
    float roll = (fl + rl) - (fr + rr);

    _setRootXYZHPB(a0, a1, c->motionQuat, c->position, c->scale, roll * -0.19999999f,
                   (front * 0.5f + (rear + rear)) * 0.19999999f - 1.0f, (front - rear) * 0.19999999f, 0.0f,
                   front * 1.5999999046325684f - rear * 1.4f, -roll);
}

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        return *(char **)(module + 0x10) + index * *(int *)(*(char **)(module + 8) + 0xC);
    }
    return 0;
}

void SCRFuncKameRockLWSLoad(int obj, int limit, int base, int unused, int u1, int u2, unsigned int *ref,
                            float f12, float f13, float f14, float f15)
{
    char buf[0x40] __attribute__((aligned(16)));
    float hit[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    V4P centre;
    float p70[4] __attribute__((aligned(16)));
    float p80[4] __attribute__((aligned(16)));
    int req[16] __attribute__((aligned(16)));
    float sc[4] __attribute__((aligned(16)));
    float rv[4] __attribute__((aligned(16)));
    float m0[4] __attribute__((aligned(16)));
    V4P tp;
    V4P tt;
    KameWork *ai = GetSCRCharaAIWorkPtr(obj);
    SCRDataCtrlWork *work = getSCRDataCtrlWork((void *)obj);
    StageLayout *r = (StageLayout *)resourceData(ref);
    char *def;
    int tries = 0;
    int off, k, n, o, q;
    float base_f, t, one;

    *(I4P *)&centre = *(I4P *)RO_00180AC0;
    if (ai->x41C8 < limit && r) {
        def = resourceData(&r->object);
        if (def) {
            if (ColCont2_IsColStatus((getPlayerColCont2((void *)(int)work->player)), 0x1E00000, 0x200000)) {
                off = base + 1;
                *(s128 *)hit = *(s128 *)work->playerLayout->worldPos;
                *(s128 *)pos = *(s128 *)hit;
            } else {
                off = base + 5;
                *(s128 *)hit = *(s128 *)&centre;
                *(s128 *)pos = *(s128 *)hit;
            }
            while ((n = ai->x41C8) < limit) {
                base_f = (float)n * 3.5f;
                q = n % 4;
                switch (q) {
                case 0:
                    hit[0] = pos[0] - (base_f + (float)off) * iosGetRandom();
                    hit[2] = pos[2] - (base_f + (float)off) * iosGetRandom();
                    break;
                case 1:
                    hit[0] = pos[0] - (base_f + (float)off) * iosGetRandom();
                    hit[2] = pos[2] + (base_f + (float)off) * iosGetRandom();
                    break;
                case 2:
                    hit[0] = pos[0] + (base_f + (float)off) * iosGetRandom();
                    hit[2] = pos[2] - (base_f + (float)off) * iosGetRandom();
                    break;
                case 3:
                    hit[0] = pos[0] + (base_f + (float)off) * iosGetRandom();
                    hit[2] = pos[2] + (base_f + (float)off) * iosGetRandom();
                    break;
                }
                ((U4 *)p70)->q = *(s128 *)hit;
                ((U4 *)p80)->q = *(s128 *)hit;
                p70[1] = 70.0f;
                p80[1] = -30.0f;
                if (SCRGetCollision(buf, p70, p80, gcGlobalVar + 0x248)) {
                    one = 1.0f;
                    hit[1] = f12 + (pos[1] + f13 * iosGetRandom());
                    sc[0] = f14;
                    sc[1] = f14;
                    sc[2] = f14;
                    sc[3] = one;
                    tt.x = r->scale[0];
                    tt.y = r->scale[1];
                    tt.z = r->scale[2];
                    tt.w = one;
                    tp = tt;
                    rv[0] = -r->position[0];
                    rv[1] = r->position[1];
                    rv[2] = -r->position[2];
                    rv[3] = one;
                    GetQuaternionByDegEulerYXZ(m0, r->euler[0], -r->euler[1], r->euler[2]);
                    req[1] = (int)rv;
                    req[3] = (int)&tp;
                    req[0] = 0;
                    req[2] = (int)m0;
                    req[8] = 0;
                    req[4] = r->unk8;
                    req[5] = (int)resourceData(&r->resource);
                    ((U4 *)&req[4])->f[2] = ((U4 *)&r->unk40)->f[0];
                    req[7] = r->unk44;
                    req[9] = 0;
                    req[10] = 0;
                    req[11] = 1;
                    req[12] = r->unk14;
                    req[13] = 0;
                    req[14] = 0;
                    sc[0] += f15 * iosGetRandom();
                    sc[1] += f15 * iosGetRandom();
                    sc[2] += f15 * iosGetRandom();
                    req[1] = (int)hit;
                    req[3] = (int)sc;
                    req[0] = (int)ZeroPoint;
                    o = loadObj(def, req, rootPtn, gcGlobalVar + 0x280, 1, 4);
                    if (o) {
                        ai->x41C8 += 1;
                        isysAddGroupWithLinkParam(o, gcGlobalVar + 0x280 + 0x84, 0, 0);
                    }
                } else {
                    *(s128 *)hit = *(s128 *)&centre;
                    *(s128 *)pos = *(s128 *)hit;
                    if (++tries >= 11)
                        break;
                }
            }
        }
    }
}

static inline int *dldTable(int *h)
{
    int off = *h & 0x3FFFF;

    return off != 0 ? *(int **)((char *)h - off) : 0;
}

static inline int *dldObj(int *h)
{
    int *t = dldTable(h);

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (int *)t[4] : 0;
}

int SCRConditionKameBattleAreaEscape(void *a, int b, int c, int d, int e, int f, int g, int *h)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);
    int *o = dldObj(h);
    int ok;

    if (o != 0) {
        ok = 0;
        if (ColCont2_IsParentObj(getPlayerColCont2((void *)(int)w->player), o))
            ok = 1;
    } else {
        ok = dldTable(h) == 0;
    }
    if (ok) {
        if (ColCont2_IsColStatus(getPlayerColCont2((void *)(int)w->player), 0x3F800000000000LL, 0x1000000000000LL) == 0
            && ColCont2_IsColStatus(getPlayerColCont2((void *)(int)w->player), 0x3F800000000000LL, 0x1800000000000LL) == 0
            && ColCont2_IsColStatus(getPlayerColCont2((void *)(int)w->player), 0x3F800000000000LL, 0x2000000000000LL) == 0
            && ColCont2_IsColStatus(getPlayerColCont2((void *)(int)w->player), 0x3F800000000000LL, 0x2800000000000LL) == 0
            && ColCont2_IsColStatus(getPlayerColCont2((void *)(int)w->player), 0x3F800000000000LL, 0x3000000000000LL) == 0
            && ColCont2_IsColStatus(getPlayerColCont2((void *)(int)w->player), 0x3F800000000000LL, 0x3800000000000LL) == 0
            && ColCont2_IsColStatus(getPlayerColCont2((void *)(int)w->player), 0x3F800000000000LL, 0x4000000000000LL) == 0
            && ColCont2_IsColStatus(getPlayerColCont2((void *)(int)w->player), 0x3F800000000000LL, 0x4800000000000LL) == 0
            && ColCont2_IsColStatus(getPlayerColCont2((void *)(int)w->player), 0x3F800000000000LL, 0xA800000000000LL) == 0
            && ColCont2_IsColStatus(getPlayerColCont2((void *)(int)w->player), 0x3F800000000000LL, 0xB000000000000LL) == 0
            && ColCont2_IsColStatus(getPlayerColCont2((void *)(int)w->player), 0x1E00000LL, 0x200000LL) == 0)
            return 1;
        return 0;
    }
    return 0;
}

static void kameMain(KameWork *w)
{
    isysGetThisSubThread();

    while (1) {
        void *t = isysGetThisSubThread();

        SCRExecBossPreProcess(*(int *)w);
        CharaCtrlResetAllScriptCtrlStatus(t);
        updateScriptDataSystem(t);
        w->x41B8 = 0;
        isysGetThisSubThread();
        SCRExecBossPostProcess(*(int *)w);
        scrRunM(1);
    }
}

/* Unloads the objects of the group. */
static void T_000CAA50(void)
{
    int *g;
    int last = 0;

    for (g = isysGroupForFirst(gcGlobalVar + 0x304, 0); g != 0; g = isysGroupForNext(g, 0)) {
        last = *g;
        unloadObj(last);
    }
    if (last != 0)
        isysGroupForExit(last, 0);
}

void SCRTortoiseShoot(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_000CB500);
}

void SCRTortoisePulseCharge(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_000CB538);
}

void SCRTortoisePulseChargeStop(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_000CB598);
}

void SCRFuncTortoiseGeyserDamagedMain(void *a, int b, int c, int d, int e, int *h)
{
    KameWork *ai = GetSCRCharaAIWorkPtr(a);
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    int *g = (t != 0 && t != (int *)DldSysUndefSymbol) ? (int *)t[4] : 0;
    ai->x41B0 = 0;
    GetScriptAnimationSubObjectWithTypeFiltering(g[2], 2, checkPillarHit, ai);
}

int SCRConditionTortoiseGeyserDamaged(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41B0));
}

int SCRConditionTortoiseGeyserHitColAttr(void *actor, int a, int b, int c, EE_LONG mask, EE_LONG value)
{
    return value == (mask & *(EE_LONG *)(GetSCRCharaAIWorkPtr(actor) + 0x41B8));
}

void SCRFuncKameFallPatienceCunterInit(void *a, float base, float add)
{
    KameWork *ai = GetSCRCharaAIWorkPtr(a);

    ai->x41C0 = base;
    if (_gameFlagChk(0x117) || _gameFlagChk(0x118) || _gameFlagChk(0x119) || _gameFlagChk(0x11A))
        ai->x41C0 += add;
}

void SCRFuncKameFallPatienceCunterMain(void *actor) {
    float temp_f1;
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    temp_f1 = (*(float *)((char *)(temp_v0) + 0x41C0));
    if (temp_f1 > 0.0f) {
        (*(float *)((char *)(temp_v0) + 0x41C0)) = (float) (temp_f1 - (*(float *)(gcGlobalVar + 0x180)));
    }
}

void SCRFuncKameFallPatienceCunterEnd(void *actor)
{
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41C0)) = 0;
}

int SCRConditionKameFallPatienceCunterCheck(void *actor)
{
    KameWork *w = GetSCRCharaAIWorkPtr(actor);
    int r = 1;
    if (!(0.0f < w->x41C0))
        r = 0;
    return r;
}

void SCRFuncKameSetMissileRadius(void *actor, float r0, float r1, float r2, float r3)
{
    KameWork *work = GetSCRCharaAIWorkPtr(actor);

    if (r0 != 0.0f) {
        work->x41C4 = 0;
    } else if (r1 != 0.0f) {
        work->x41C4 = 1;
    } else if (r2 != 0.0f) {
        work->x41C4 = 2;
    } else if (r3 != 0.0f) {
        work->x41C4 = 3;
    }
}

void SCRFuncKameDemoFlagSet(void *actor)
{
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41D8)) = 1;
}

void SCRFuncKameDemoFlagReset(void *actor)
{
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41D8)) = 0;
}

void SCRFallRockDelete(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_000CB5B8);
}

void SCRFallRockSub(void *character)
{
    RequestCharacterMotionShiftFunc(character, (void (*)(void *))kameShotEndShiftCallBack);
}

void SCRSetCrackAnimTimer(void)
{
    int boss = ((int)SCRGetFirstObj(((unsigned char *)gcGlobalVar) + 0x2B8));
    KameWork *work;

    if (boss == 0) {
        return;
    }
    work = GetSCRCharaAIWorkPtr(boss);
    if ((*(EE_LONG *)(GetCharacterClass((void *)boss) + 0x690) & 0x01E00000) == 0x200000) {
        work->x41CC += 0.5f;
    } else {
        work->x41CC = 0.0f;
    }
    if (work->x41CC > 5.0f) {
        work->x41CC = 5.0f;
    }
}

int SCRConditionKameCrackAnimChack(void *actor)
{
    KameWork *w = GetSCRCharaAIWorkPtr(actor);
    int r = 1;
    if (!(0.0f < w->x41CC))
        r = 0;
    return r;
}

void SCRFuncKameCrackAnimMain(void *actor) {
    float temp_f1;
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    temp_f1 = (*(float *)((char *)(temp_v0) + 0x41CC));
    if (temp_f1 > 0.0f) {
        (*(float *)((char *)(temp_v0) + 0x41CC)) = (float) (temp_f1 - (*(float *)(gcGlobalVar + 0x180)));
    }
}

void SCRFuncKameSetTemporaryTarget(void *obj, float a, float b)
{
    struct { char buf[0x50]; Vec4 p50; Vec4 v60; Vec4 o70; Vec4 n80; } L;
    int retry = 0;
    Vec4 *pp50;
    Vec4 *pv60;
    Vec4 *pn80;
    Vec4 *po70;
    char *pb40;
    float one;
    KameWork *work;
    SCRDataCtrlWork *ctrl;

    work = GetSCRCharaAIWorkPtr(obj);
    ctrl = getSCRDataCtrlWork(obj);
    *(LL2 *)&L.p50 = *(LL2 *)RO_00180AD0;
    ASM_BARRIER_VOLATILE("" : : : "memory");
    *(s128 *)&L.v60 = *(s128 *)ctrl->playerLayout->worldPos;
    ASM_BARRIER_VOLATILE("" : : : "memory");
    if (ColCont2_IsColStatus(getPlayerColCont2(ctrl->player), 0xFE00LL << 38, 0xB000LL << 36) != 0) {
        L.p50.x = 818.0f;
        L.p50.y = 21.0f;
        L.p50.z = -1045.0f;
    }
    one = 1.0f;
    pp50 = &L.p50;
    do { } while (0);
    pv60 = &L.v60;
    pn80 = &L.n80;
    po70 = &L.o70;
    pb40 = L.buf + 0x40;
loop:
    if (ClipCollisionDirect(L.buf, pp50, pv60, gcGlobalVar + 0x238) != 0) {
        *(volatile s128 *)&L.n80 = *GetGeometryPointerSurfacePlane(L.buf);
        *(volatile float *)&L.n80.y = 0.0f;
        vu0_unit3(pn80);
        vu0_scale3(pn80, pn80, a);
        vu0_add3(po70, pb40, pn80);
        L.o70.w = one;
        setAttainmentPos(work->x010, po70);
        work->x41D4 = 1;
        return;
    }
    if (retry != 0) {
        work->x41D4 = 0;
        return;
    }
    vu0_sub3(pn80, pv60, pp50);
    L.n80.y = 0.0f;
    vu0_unit3(pn80);
    vu0_scale3(pn80, pn80, b);
    ((union { float f; s128 q; } *)&L.v60.y)->f = L.p50.y;
    *(s128 *)&L.p50 = *(s128 *)&L.v60;
    vu0_add3(pv60, pv60, pn80);
    L.v60.w = one;
    retry = 1;
    goto loop;
}

int SCRConditionKameNextTime(void *actor, int n)
{
    return (int)getSCRDataCtrlWork(actor)->modeTime % n < 1;
}

int SCRConditionKameWallCaseFlagChack(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41D4));
}

int SCRConditionKameMoveTimeChack(void *actor)
{
    KameWork *w = GetSCRCharaAIWorkPtr(actor);
    int r = 1;
    if (!(*(float *)&w->x41DC <= 0.0f))
        r = 0;
    return r;
}

void SCRFuncKameMoveTimeSet(void *actor, float fparg0)
{
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    if ((*(float *)((char *)(temp_v0) + 0x41DC)) <= 0.0f) {
        (*(float *)((char *)(temp_v0) + 0x41DC)) = fparg0;
    }
}

void SCRFuncKameMoveTimeReset(void *actor)
{
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41DC)) = 0;
}

void SCRFuncKameMoveTimeMain(void *actor) {
    float temp_f1;
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    temp_f1 = (*(float *)((char *)(temp_v0) + 0x41DC));
    if (temp_f1 >= 0.0f) {
        (*(float *)((char *)(temp_v0) + 0x41DC)) = (float) (temp_f1 - (*(float *)(gcGlobalVar + 0x180)));
    }
}

int SCRConditionKameNextAtkTime(void *actor)
{
    KameWork *w = GetSCRCharaAIWorkPtr(actor);
    int r = 1;
    if (!(*(float *)&w->x41E0 < 0.0f))
        r = 0;
    return r;
}

void SCRFuncKameNextAtkTimeInit(void *actor, float fparg0)
{
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    if ((*(float *)((char *)(temp_v0) + 0x41E0)) < 0.0f) {
        (*(float *)((char *)(temp_v0) + 0x41E0)) = fparg0;
    }
}

void SCRFuncKameNextAtkTimeMain(void *actor) {
    float temp_f1;
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    temp_f1 = (*(float *)((char *)(temp_v0) + 0x41E0));
    if (temp_f1 >= 0.0f) {
        (*(float *)((char *)(temp_v0) + 0x41E0)) = (float) (temp_f1 - (*(float *)(gcGlobalVar + 0x180)));
    }
}

static void checkPillarHit(void *obj, char *out)
{
    char buf[0x50];
    union { Vec4 v; u128 q; } u;
    ObjLayout *l = GetLayoutClass(obj);
    void *th;

    if (l->scale[0] == 0.0f || l->scale[1] == 0.0f || l->scale[2] == 0.0f) {
        return;
    }
    th = isysGetThisSubThread();
    vu0_axisZ(&u, (void *)l->worldQuat);
    u.q = *(u128 *)l->worldPos;
    u.v.y += 50.0f;
    if (ClipCollisionDirectCallBackOneObj(buf, (void *)l->worldPos, &u,
                                          *(void **)(GetCharacterClass(th) + 0x5B4), 0, 0, kameShotColJudge, 0)) {
        *(EE_LONG *)(out + 0x41B8) = nico_GetGeometryPointerAttr(buf);
        *(int *)(out + 0x41B0) = 1;
    }
}

static int kameShotColJudge(void *surface)
{
    return (*GetCollisionDBAttributeAdr(surface) & 0x3F0) == 0x160;
}

static void T_000CB500(int obj)
{
    KameWork *w = GetSCRCharaAIWorkPtr(PS2_IMPLICIT(obj));

    kameFireShot(obj, *(int *)(w->x408C + 0x134), SkelFocusDef_BOSS_HEAD);
}

static void T_000CB538(int obj)
{
    KameWork *w = GetSCRCharaAIWorkPtr(PS2_IMPLICIT(obj));
    int l = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_TTS_PLS_CHARGE, obj, SkelFocusDef_BOSS_HEAD);

    w->x41D0 = l;
    _SCRStartLWS(l, -1, 3, 0);
}

static void T_000CB598(PS2_VOID(void *self))
{
    isysRequestDeleteObj(*(void **)(GetSCRCharaAIWorkPtr(PS2_IMPLICIT(self)) + 0x41D0));
}

static int T_000CB5B8(void *obj)
{
    void *boss = SCRGetFirstObj(gcGlobalVar + 0x2B8);

    if (boss && *(int *)(GetSCRCharaAIWorkPtr(boss) + 0x41D8) == 0)
        isysRequestDeleteObj(obj);
}

static void kameShotEndShiftCallBack(void)
{
    void *obj = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    KameWork *work;

    if (obj != 0) {
        work = GetSCRCharaAIWorkPtr(obj);
        if (work->x41D8 == 0 && work->x41C8 > 0) {
            work->x41C8 -= 1;
        }
    }
}

static void unagiMain(UnagiAIWork *o)
{
  U pos;
  U c;
  U a;
  float b;
  int thr;
  char *base;
  int s6;
  int s0;
  int i;
  int n;
  int found;
  int type;
  int entry;
  char *anim;
  char *tbl;
  float (*new_var)[4];
  float ratio;
  float d;
  thr = ((int)isysGetThisSubThread());
  base = o->x004;
  for (;;)
  {
    s6 = 0;
    s0 = ((int)isysGetThisSubThread());
    SCRExecBossPreProcess(*((int *) o));
    CharaCtrlResetAllScriptCtrlStatus((void *)s0);
    updateScriptDataSystem((void *)s0);
    new_var = &c.f;
    do
    {
      if (s6 == 0)
      {
        s0 = *((int *) ((char *)&o->x5A80));
      }
      else
        if (s6 == 1)
      {
        s0 = *((int *) ((char *)&o->x5A84));
      }
      else
      {
        s0 = *((int *) ((char *)&o->x5A88));
      }
      if ((*((signed char *) (GetScriptAnimationClass(s0) + 0x364))) != 1)
      {
        anim = GetScriptAnimationClass(s0);
        tbl = *((char **) (anim + 0x328));
        n = *((int *) tbl);
        found = 0;
        for (i = 0; i < n; i++)
        {
          entry = *((int *) ((*((char **) (anim + 0x338))) + (i * 8)));
          if (entry != 0)
          {
            type = *((int *) ((*((char **) (tbl + 0x18))) + (i * 12)));
            switch (type)
            {
              case 3:

              case 10:

              case 13:

              case 0x2B:
                pos.q = *(*((s128 **) (GetLayoutClass((void *)entry) + 0x134)));
                found = 1;
                break;

            }

          }
          if (found)
          {
            break;
          }
        }

        a.q = pos.q;
        c.q = pos.q;
        if (GetWaterSurfacePositionY(&b, a.f, gcGlobalVar + 0x230, a.f[1] + 6.0f, a.f[1] - 6.0f))
        {
          c.f[1] = b;
          d = __builtin_fabsf(b - a.f[1]);
          if (6.0f < d)
          {
            ratio = 0.0f;
          }
          else
          {
            ratio = (6.0f - d) / 6.0f;
          }
        }
        else
        {
          ratio = 0.0f;
        }
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG((float)(ratio));
    o0.f[0] = __builtin_sqrtf(__builtin_fabsf(o0.f[0]));
    EE_OUT(ratio, o0);
}
#else
__asm__ volatile("sqrt.s %0, %0" : "+f"(ratio));
#endif
        setDischargeParam(((int *) (base + 0x5AA0))[s6], *new_var, 6.0f, ratio);
      }
      else
      {
        setDischargeParam(((int *) (base + 0x5AA0))[s6], pos.f, 0.0f, 0.0f);
      }
      s6++;
    }
    while (s6 < 3);
    if (GetDamageClass((void *)thr))
    {
      int g = nico_GetCharacterAttackedGPAttr(thr, 0x3F0);
      if (((g == 0x10) || (g == 0x30)) || (g == 0x40))
      {
        unagiCheckPartsLife((void *)thr);
      }
    }
    ((int)isysGetThisSubThread());
    SCRExecBossPostProcess(*((int *) o));
    scrRunM(1);
  }

}

/* Matched (272 words). The discharge loop counts up with indexed stores (objs[i]); gcc reverses it and builds the pointer and countdown after the hoisted constants, which is where the Original has them. */
void nico_unagiBossStart(void)
{
    int req[16];
    int s2 = ((int)isysGetThisSubThread());
    char *s0, *s1, *s3, *w;
    int i, a;
    int *objs;

    s0 = (char *)iosCreatePartition(rootPtn, SCRGetSizeOfBossWork((void *)s2) + 0x5B73);
    *(char **)(GetScriptCharacterClass((void *)s2) + 0x11FC) = s0;
    CharaCtrlResetCtrlStatus((void *)s2);
    CharaCtrlResetAllScriptCtrlStatus((void *)s2);
    s1 = GetScriptCharacterClass((void *)s2);
    s3 = _SCRMallocAlign(s0, 0x5B40, 0x10);
    *(char **)(s1 + 0x1200) = s3;
    w = s3 + 0x3D20;
    *(int *)s3 = SCRCharaInitBossWork(s0, (void *)s2);
    SetScriptCharacterObjReleaseCallBackFunc((void *)s2, SCRReleaseBossWork, *(int *)s3);
    CharaCtrlResetCtrlStatus((void *)s2);
    initScriptDataSystem((void *)s2, *(int *)(GetScriptClass((void *)s2) + 0x48));
    setRotColCheckWormCtrlWork(w, 1);
    setObstacleWormCtrlWork(w, 1);
    setTypeWormCtrlWork(w, 2);
    setRealColJudgeFunc(s3 + 0x10, (void *)unagiRealColJudge);
    getWormIKWork(s2);
    *(int *)(s3 + 0x5ACC) = 0;
    *(int *)(s3 + 0x5A8C) = 0;
    *(int *)(s3 + 0x5A90) = 0;
    *(int *)(s3 + 0x5A94) = 0;
    if (getBossPartsLifeRatio((void *)s2, 0x10) == 0.0f)
        *(int *)(s3 + 0x5A8C) = 1;
    if (getBossPartsLifeRatio((void *)s2, 0x30) == 0.0f)
        *(int *)(s3 + 0x5A90) = 1;
    if (getBossPartsLifeRatio((void *)s2, 0x40) == 0.0f)
        *(int *)(s3 + 0x5A94) = 1;
    a = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_EEL_THUNDER_A, s2, SkelFocusDef_WORM_HEAD2);
    *(int *)(s3 + 0x5A80) = a;
    if (*(int *)(s3 + 0x5A8C))
        _SCRStartLWS(a, -1, 1, 0);
    else
        _SCRStartLWS(a, -1, 5, 0);
    a = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_EEL_THUNDER_B, s2, SkelFocusDef_WORM_KUBI4);
    *(int *)(s3 + 0x5A84) = a;
    if (*(int *)(s3 + 0x5A90))
        _SCRStartLWS(a, -1, 1, 0);
    else
        _SCRStartLWS(a, -1, 5, 0);
    a = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_EEL_THUNDER_C, s2, SkelFocusDef_WORM_MUNE4);
    *(int *)(s3 + 0x5A88) = a;
    if (*(int *)(s3 + 0x5A94))
        _SCRStartLWS(a, -1, 1, 0);
    else
        _SCRStartLWS(a, -1, 5, 0);
    *(int *)(s3 + 0x5A98) = 0;
    *(int *)(s3 + 0x5A9C) = 0;
    *(int *)(s3 + 0x5AA0) = 0;
    bootTexAlphaAnim((void *)s2, D_0017B288, 1.0f, 0.0f);
    bootTexAlphaAnim((void *)s2, D_0017B2A0, 1.0f, 0.0f);
    bootTexAlphaAnim((void *)s2, D_0017B2B8, 1.0f, 0.0f);
    bootTexAlphaAnim((void *)s2, D_0017B2D0, 1.0f, 0.0f);
    bootTexAlphaAnim((void *)s2, D_0017B2E8, 1.0f, 0.0f);
    bootTexAlphaAnim((void *)s2, D_0017B300, 1.0f, 0.0f);
    scrRun();
    unagiCheckPartsLife((void *)s2);
    objs = (int *)(s3 + 0x5AA4);
    for (i = 0; i < 3; i++) {
        req[0] = (int)ZeroPoint;
        req[1] = (int)ZeroPoint;
        req[2] = (int)IdentityQuaternion;
        req[3] = 0;
        req[8] = 0;
        req[4] = 0;
        req[5] = 0;
        req[6] = 0;
        req[7] = 1;
        req[9] = 0;
        req[10] = 0;
        req[11] = 1;
        req[12] = 0;
        req[13] = 0;
        req[14] = 0;
        objs[i] = loadObj((char *)GameObject_EEL_DISCHARGE, req, rootPtn, gcGlobalVar + 0x280, 0, 4);
        setDischargeParam(objs[i], (void *)((ObjLayout *)GetLayoutClass((void *)s2))->worldPos, 0.0f, 0.0f);
    }
    SetScriptObjDeleteCallBackFunc((void *)s2, (void (*)(void))unagiDelete, 0);
    isysJumpSubThread((void (*)(void))unagiMain, s3);
}

void SCRFuncUnagiThunder(void *obj, float limit)
{
    UnagiAIWork *w = GetSCRCharaAIWorkPtr(obj);
    float pos[4];

    if (((void *)GetDamageClass(obj)) != 0) {
        if (getBossPartsLifeRatio(obj, 0x10) == 0.0f)
            w->x5A8C = 1;
        if (getBossPartsLifeRatio(obj, 0x30) == 0.0f)
            w->x5A90 = 1;
        if (getBossPartsLifeRatio(obj, 0x40) == 0.0f)
            w->x5A94 = 1;
    }
    SCRGetCharNodePos((void *)pos, obj, SkelFocusDef_WORM_HEAD2);
    if (limit < pos[1] || w->x5A8C != 0) {
        if (GetScriptAnimationClass(w->x5A80)[0x364] != 1)
            _SCRStartLWS(w->x5A80, -1, 1, 0);
    } else {
        if (GetScriptAnimationClass(w->x5A80)[0x364] != 5)
            _SCRStartLWS(w->x5A80, -1, 5, 0);
    }
    SCRGetCharNodePos((void *)pos, obj, SkelFocusDef_WORM_KUBI4);
    if (limit < pos[1] || w->x5A90 != 0) {
        if (GetScriptAnimationClass(w->x5A84)[0x364] != 1)
            _SCRStartLWS(w->x5A84, -1, 1, 0);
    } else {
        if (GetScriptAnimationClass(w->x5A84)[0x364] != 5)
            _SCRStartLWS(w->x5A84, -1, 5, 0);
    }
    SCRGetCharNodePos((void *)pos, obj, SkelFocusDef_WORM_MUNE4);
    if (limit < pos[1] || w->x5A94 != 0) {
        if (GetScriptAnimationClass(w->x5A88)[0x364] != 1)
            _SCRStartLWS(w->x5A88, -1, 1, 0);
    } else {
        if (GetScriptAnimationClass(w->x5A88)[0x364] != 5)
            _SCRStartLWS(w->x5A88, -1, 5, 0);
    }
}

static inline float distanceXZ(void *a, void *b)
{
    float d;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_X | VU0_Z, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[0]);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
#endif
    return d;
}

static inline char *dldTarget(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)(*(int *)&DldSysUndefSymbol)) ? *(char **)(t + 0x10) : 0;
}

static int func_000CBF88(void *actor, int select, unsigned int *h)
{
    Vec4 dir;
    union { PtList l; s128 q[5]; } ptsU;
#define pts ptsU.l
    Vec4 m[4];
    Vec4 d;
    Vec4 f;
    long long col;
    int n0;
    int n1;
    UnagiAIWork *ai;
    SCRDataCtrlWork *ctl;
    ObjLayout *lay;
    char *s;
    int i;

    ai = GetSCRCharaAIWorkPtr(actor);
    ctl = getSCRDataCtrlWork(actor);
    lay = GetLayoutClass(actor);
    iosRotMatrixY(m, (float)*(unsigned int *)&ai->x5ACC * 0.19634954f);
    vu0_apply(&dir, m, &ZDirVector);
    /* Through a union with an int member, so the store may alias the 0x407C load below and stays ahead of it. */
    ((QI *)(ai->x5B20))->q = *(s128 *)&dir;
    ptsU.q[2] = *(s128 *)ctl->playerLayout->worldPos;
    pts.p[2].y = 22.5f;
    vu0_scale4(&pts.p[0], &dir, -ai->x5AB0);
    vu0_add3(&pts.p[0], &pts.p[0], &pts.p[2]);
    pts.p[0].y = ai->x5AB8;
    pts.p[0].w = 1.0f;
    vu0_scale4(&pts.p[1], &dir, -ai->x5AB4);
    vu0_add3(&pts.p[1], &pts.p[1], &pts.p[2]);
    pts.p[1].y = ai->x5ABC;
    pts.p[1].w = 1.0f;
    vu0_scale4(&pts.p[3], &dir, ai->x5AC4);
    vu0_add3(&pts.p[3], &pts.p[3], &pts.p[2]);
    pts.p[3].y = ai->x5AC0;
    pts.p[3].w = 1.0f;
    vu0_scale4(&pts.p[4], &dir, ai->x5AC8);
    vu0_add3(&pts.p[4], &pts.p[4], &pts.p[2]);
    pts.p[4].y = ai->x5ABC;
    pts.p[4].w = 1.0f;
    if (select != 0) {
        *(PtList *)((char *)ai + 0x5AD0) = pts;
        vu0_sub4(&d, &pts.p[0], (void *)lay->worldPos);
        d.y = 0.0f;
        vu0_unit3(&d);
        if (vu0_dot3(&dir, &d) < -0.93969262f)
            return 0;
        vu0_axisZ(&f, (void *)lay->worldQuat);
        f.y = 0.0f;
        vu0_unit3(&f);
        if (distanceXZ(&pts.p[0], (void *)lay->worldPos) < 20.0f) {
            if (vu0_dot3(&dir, &f) < -0.93969262f)
                return 0;
            if (vu0_dot3(&d, &f) < -0.93969262f)
                return 0;
        }
    }
    s = dldTarget(h);
    i = 0;
    if (s != 0 && *(void **)(s + 8) != 0 && CheckCollisionInsideOfSurfaceXZ(&col, *(void **)(s + 8), &pts) != 0)
        return 0;
    for (i = 0; i < 4; i++) {
        if (widePathCollisionDirect(ai->x010, &pts.p[i], &pts.p[i + 1], ai->x3C4C, ai->x3C50, 1, 1) != 0)
            return 0;
    }
    execPointListSort(ctl, (char *)ctl + 0x2038, &pts);
    if (getNearPoint(ctl, 0, &n0, &n1, (char *)ctl + 0x2038, &pts, 1, 1) == 0)
        return 0;
    if (select != 0)
        return 1;
    *(PtList *)((char *)ai + 0x5AD0) = pts;
    return 1;
}

static void unagiCheckPartsLife(void *chr)
{
    UnagiAIWork *w = GetSCRCharaAIWorkPtr(chr);
    float r;

    if (w->x5A98 == 0) {
        r = getBossPartsLifeRatio(chr, 0x10);
        if (r == 0.0f) {
            w->x5A98 = 1;
        } else {
            r = r * 0.5f + 0.5f;
        }
        if ((*(TexAnim *)D_0017B288).cur != r) bootTexAlphaAnim(chr, &(*(TexAnim *)D_0017B288), r, FADE);
        if ((*(TexAnim *)D_0017B2A0).cur != r) bootTexAlphaAnim(chr, &(*(TexAnim *)D_0017B2A0), r, FADE);
    }
    if (w->x5A9C == 0) {
        r = getBossPartsLifeRatio(chr, 0x30);
        if (r == 0.0f) {
            w->x5A9C = 1;
        } else {
            r = r * 0.5f + 0.5f;
        }
        if ((*(TexAnim *)D_0017B2B8).cur != r) bootTexAlphaAnim(chr, &(*(TexAnim *)D_0017B2B8), r, FADE);
        if ((*(TexAnim *)D_0017B2D0).cur != r) bootTexAlphaAnim(chr, &(*(TexAnim *)D_0017B2D0), r, FADE);
    }
    if (w->x5AA0 == 0) {
        r = getBossPartsLifeRatio(chr, 0x40);
        if (r == 0.0f) {
            w->x5AA0 = 1;
        } else {
            r = r * 0.5f + 0.5f;
        }
        if ((*(TexAnim *)D_0017B2E8).cur != r) bootTexAlphaAnim(chr, &(*(TexAnim *)D_0017B2E8), r, FADE);
        if ((*(TexAnim *)D_0017B300).cur != r) bootTexAlphaAnim(chr, &(*(TexAnim *)D_0017B300), r, FADE);
    }
}

void nico_eelAllTexEnd(void)
{
    void *th = isysGetThisSubThread();

    bootTexAlphaAnim(th, D_0017B288, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017B2A0, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017B2B8, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017B2D0, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017B2E8, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017B300, 0.0f, -0.05f);
}

static int unagiRealColJudge(void *surface)
{
    return (*GetCollisionDBAttributeAdr(surface) & 0x7C000000) != 0x30000000;
}

static void unagiDelete(PS2_VOID(void *self))
{
    int *obj = (int *)(GetSCRCharaAIWorkPtr(PS2_IMPLICIT(self)) + 0x5AA4);
    int i;

    for (i = 2; i >= 0; i--) {
        dischargeTerm(*obj);
        unloadObj(*obj++);
    }
}

void SCRFuncUnagiSetSelfColiForPath(void *a)
{
    UnagiAIWork *w = GetSCRCharaAIWorkPtr(a);
    setSelfColAndNearMinDist(w->x010, *(int *)(GetCharacterClass(a) + 0x5B4), 30.0f);
    setPassageWideRayPathWork(w->x010, 1);
    setReductionCosUserPathWork(w->x010, 2.0943951f);
    setObstacleWormCtrlWork(w->x3D20, 1);
}

void SCRFuncUnagiResetSelfColiForPath(void *a)
{
    UnagiAIWork *w = GetSCRCharaAIWorkPtr(a);
    setSelfColAndNearMinDist(w->x010, 0, RO_00180B68);
    setPassageWideRayPathWork(w->x010, 0);
    setReductionCosUserPathWork(w->x010, 3.1415926f);
    setObstacleWormCtrlWork(w->x3D20, 0);
}

void SCRFuncUnagiSetPlayerGazePos(void *actor)
{
    GAMEUTIL_set_custom_boss_interest_position((s128 *)((char *)GetSCRCharaAIWorkPtr(actor) + 0x5AF0));
    GAMEUTIL_set_auto_get_flag_boss_interest_position(0);
}

void SCRFuncUnagiSetAttackParam0(void *actor, float a, float b, float c, float d)
{
    UnagiWork *w = ((UnagiWork *)GetSCRCharaAIWorkPtr(actor));

    w->unk5AB0 = a;
    w->unk5AB4 = b;
    w->unk5AB8 = c;
    w->unk5ABC = d;
}

void SCRFuncUnagiSetAttackParam1(void *actor, float a, float b, float c)
{
    UnagiWork_t81 *w = ((UnagiWork_t81 *)GetSCRCharaAIWorkPtr(actor));

    w->unk5AC4 = a;
    w->unk5AC8 = b;
    w->unk5AC0 = c;
}

int SCRConditionUnagiSelectAttackLine(void *actor, int a, int b, int c, int d, int e, int f, int g)
{
    UnagiAIWork *w = GetSCRCharaAIWorkPtr(actor);
    w->x5ACC = (w->x5ACC + 1) & 0x1F;
    return T_000CBF88(actor, 1, g);
}

int SCRConditionUnagiDamageCheck(void *arg0, int arg1) {
    void *temp_v1;

    temp_v1 = GetSCRCharaAIWorkPtr(arg0);
    switch (arg1) {                                 /* irregular */
    case 1:
        return (*(int *)((char *)(temp_v1) + 0x5A90));
    case 0:
        return (*(int *)((char *)(temp_v1) + 0x5A8C));
    case 2:
        return (*(int *)((char *)(temp_v1) + 0x5A94));
    default:
        return 0;
    }
}

int SCRConditionUnagiCheckAttackLine(void *actor, int a, int b, int c,
    int d, int e, int f, int g)
{
    UnagiAIWork *ai = GetSCRCharaAIWorkPtr(actor);
    SCRDataCtrlWork *control = getSCRDataCtrlWork(actor);
    char *layout;
    float distance;
    if (T_000CBF88(actor, 0, g) == 0) {
            layout = (char *)control->playerLayout;
        distance = vu0_distXZ((float *)(ai->x5AF0), *(float **)(layout + 0x134));
        if (distance < 7.0f) return 1;
        return 0;
    }
    return 1;
}
