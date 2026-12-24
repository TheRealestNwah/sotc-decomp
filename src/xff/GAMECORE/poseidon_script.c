#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The GAMECORE Poseidon script Source group (SCRGetPlayerTiredParam .. SCRFuncPoseidonModifyGP2AttainPos). */

#include "port.h"
#include "script_ctrl_work.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/poseidon_script.h"

extern ObjCharacter *GetCharacterClass(void *);
extern char *GetSCRCharaAIWorkPtr(void *);
extern void *memset(void *, int, unsigned int);
extern char *SkelFocusDef_BOSS_OPT_ATTACK;
extern void GetMotionNodeQuaternionPos(Vec4 *, Vec4 *, void *, int, int);
extern ObjLayout *GetLayoutClass(void *);
extern float iosGetRandom(void);
extern void iosRotMatrixY(Vec4 *, float);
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
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern float *getGoalPointDataByAreaIdx(char *, int, int);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern u_long128 *GetGeometryPointerSurfacePlane(void *);
extern float iosGetATan2fExact(float, float);
extern float adjustAnglePI(float);
extern void setAttainmentPosAndDirPos(char *, void *, void *);
extern char gcGlobalVar[];
extern char ZDirVector[];
extern int setAttainmentPosAndDirAndLock(void *, float *, float *);
#ifdef TARGET_PC
#define setAttainmentPosAndDirAndLock(...) (((void (*)())setAttainmentPosAndDirAndLock)(__VA_ARGS__), 0)
#endif
static const unsigned int RO_NoLimit = PS2_MIN_BITS;
extern void SCRGetCharNodePos(float *, void *, int);
extern void GetQuaternionByAxisDirZY(float *, float *, float *);
extern void SCRSetupMissile1(void *, float *, float *, int);
static inline void vecDirection(float *dst, float *a, float *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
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
                         : : "r"(dst), "r"(a), "r"(b));
#endif
}
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void updateScriptDataSystem(void *);
extern void scrRunM(int);
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern char D_0017AEC8[];
extern void bootTexAlphaAnim(void *, void *, float, float);
extern char D_0017AEE0[];
extern char D_0017AEF8[];
extern EE_LONG *GetCollisionDBAttributeAdr(void *);
#define NULL ((void *)0)
extern void *getRootPointDataByAreaIdx(void *, int, int);
extern unsigned char RO_0017F688[];

static void poseidonShootAt(void *obj, float *tgt, int node);
static void poseidonMain(int *boss);
static int poseidonWaterJudge(void *collision);

float SCRGetPlayerTiredParam(void *actor)
{
  char *character = GetCharacterClass(actor);
  float *velocity;
  if ((!character) || (!(*((int *) (character + 0x124)))))
  {
    return 0.0f;
  }
  velocity = (float *) ((*((char **) (character + 0x19C))) + 0x88);
  {
    float value0 = *velocity;
    if ((value0 < 0.0f) ? (value0 < (-10.0f)) : (value0 > 10.0f))
    {
      return 0.1f;
    }
  }
  {
    float value1 = *((float *) ((*((char **) (character + 0x19C))) + 0x88));
    if ((value1 < 0.0f) ? (value1 < (-3.0f)) : (value1 > 3.0f))
    {
      return 0.03f;
    }
  }
  {
    float value2 = *((float *) ((*((char **) (character + 0x19C))) + 0x88));
    if ((value2 < 0.0f) ? (value2 < (-1.0f)) : (1.0f < value2))
    {
      return 0.01f;
    }
  }
  return 0.0f;
}

static void poseidonShotShiftCallBack(void *obj)
{
    char *ai = GetSCRCharaAIWorkPtr(obj);
    Vec4 ofs;
    Vec4 pos;
    Vec4 quat;
    Vec4 rot[4];
    Vec4 npos;
    Vec4 *p;
    ObjLayout *lay;

    memset(&ofs, 0, 0x10);
    ofs.f[3] = 1.0f;
    GetMotionNodeQuaternionPos(&npos, &quat, obj, *(int *)(SkelFocusDef_BOSS_OPT_ATTACK + 8), 1);
    lay = GetLayoutClass(obj);
    p = &pos;
    vu0_sub4(p->f, lay->worldPos, *(float **)(*(char **)(ai + 0x408C) + 0x134));
    p->f[1] = 0.0f;
    vu0_unit3(p->f);
    vu0_scale4(p->f, p->f, 0.1f);
    vu0_add3(p->f, p->f, *(float **)(*(char **)(ai + 0x408C) + 0x134));
    ofs.f[2] = iosGetRandom() * 0.03f;
    iosRotMatrixY(rot, iosGetRandom() * 3.14159265f * 2.0f);
    vu0_apply(ofs.f, rot[0].f, ofs.f);
    vu0_add3(ofs.f, ofs.f, p->f);
    ((void (*)(void *, Vec4 *, char *))poseidonShootAt)(obj, &ofs, SkelFocusDef_BOSS_OPT_ATTACK);
}

void nico_poseidonStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4213);
    char *c;
    int *w;
    int r;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (int *)_SCRMallocAlign(part, 0x41E0, 0x10);
    *(int **)(c + 0x1200) = w;
    r = SCRCharaInitBossWork(part, th);
    *w = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, *(int *)(GetScriptClass(th) + 0x48));
    w[0x41C8 / 4] = 0;
    w[0x41B0 / 4] = 0;
    w[0x41CC / 4] = 0;
    w[0x41B4 / 4] = 0;
    w[0x41BC / 4] = 0;
    w[0x41C0 / 4] = 0;
    w[0x41D0 / 4] = 0;
    w[0x41D4 / 4] = 0;
    w[0x41D8 / 4] = 0;
    w[0x41DC / 4] = 0;
    ((char *)GetCharacterClass(th))[0x538] = 1;
    isysJumpSubThread(poseidonMain, w);
}

void SCRFuncPoseidonParallelTrans(void *chara, int high, int low, float deg, float radius, float step)
{
    char col[0x50];
    VecQ from;
    VecQ to;
    VecQ v80;
    VecQ v90;
    Vec4_SCRFuncPoseidonParallelTrans mat[4];
    VecQ pos;
    VecQ dir;
    VecQ tgt;
    VecQ nrm;
    VecQ tmp;
    char *ai;
    SCRDataCtrlWork *scr;
    float *goal;
    float base;
    float ang;
    int st;

    ai = GetSCRCharaAIWorkPtr(chara);
    scr = getSCRDataCtrlWork(chara);
    goal = getGoalPointDataByAreaIdx(scr, *(int *)((char *)scr + 0x3C90), *(int *)((char *)scr + 0x3C8C));
    from.q = *(u_long128 *)GetLayoutClass(chara)->worldPos;
    if (high) {
        to.q = *(u_long128 *)scr->playerLayout->worldPos;
        from.f[1] = 19.0f;
        to.f[1] = 19.0f;
        if (low) {
            from.f[1] = 11.0f;
            to.f[1] = 11.0f;
        }
        if (ClipCollisionDirect(col, &from, &to, gcGlobalVar + 0x244) == 0) {
            *(int *)(ai + 0x41B0) = 1;
            return;
        }
        *(int *)(ai + 0x41B0) = 0;
    }
    if (goal == 0) {
        return;
    }
    vu0_sub4(&v80, (void *)GetLayoutClass(chara)->worldPos, goal);
    vu0_sub4(&v90, scr->playerLayout->worldPos, goal);
    v80.f[1] = 0.0f;
    v90.f[1] = 0.0f;
    vu0_normalize3(&v80, &v80);
    vu0_normalize3(&v90, &v90);
    base = iosGetATan2fExact(v80.f[0], v80.f[2]);
    ang = adjustAnglePI(iosGetATan2fExact(v90.f[0], v90.f[2]) - base);
    st = *(int *)(ai + 0x41C8);
    if (st == 0) {
        *(int *)(ai + 0x41C8) = 1;
        if (0.0f <= ang) {
            *(int *)(ai + 0x41C8) = 2;
            st = 2;
        } else {
            st = 1;
        }
    }
    if (st == 2) {
        ((void (*)(float *, float))iosRotMatrixY)(mat[0], deg * 0.017453293f);
    } else if (st == 1) {
        ((void (*)(float *, float))iosRotMatrixY)(mat[0], -(deg * 0.017453293f));
    } else {
        return;
    }
    v80.f[3] = 0.0f;
    vu0_apply(&pos, mat, &v80);
    vu0_scale3(&pos, &pos, radius);
    vu0_add3(&pos, &pos, goal);
    pos.f[3] = 1.0f;
    vu0_sub3(&dir, &pos, &from);
    dir.f[1] = 0.0f;
    vu0_normalize3(&dir, &dir);
    vu0_scale3(&dir, &dir, step);
    vu0_add3(&tgt, &pos, &dir);
    tgt.f[3] = 1.0f;
    if (ClipCollisionDirectCallBack(col, &from, &tgt, gcGlobalVar + 0x238, 0, 0, 0, poseidonWaterJudge, 0) != 0) {
        nrm.q = *GetGeometryPointerSurfacePlane(col);
        nrm.f[1] = 0.0f;
        vu0_normalize3(&nrm, &nrm);
        vu0_scale3(&nrm, &nrm, step);
        vu0_add3(&tmp, col + 0x40, &nrm);
        tmp.f[3] = 1.0f;
        vu0_sub3(&nrm, &tmp, goal);
        nrm.f[1] = 0.0f;
        vu0_normalize3(&nrm, &nrm);
        vu0_scale3(&nrm, &nrm, radius);
        vu0_add3(&pos, goal, &nrm);
        st = *(int *)(ai + 0x41C8);
        if (st == 1) {
            *(int *)(ai + 0x41C8) = 2;
        } else if (st == 2) {
            *(int *)(ai + 0x41C8) = 1;
        }
    }
    setAttainmentPosAndDirPos(scr, &pos, goal);
}

static int poseidonSnapToGoalAngle(void *unused, float *lim)
{
    float v[4] __attribute__((aligned(16)));
    float m[16] __attribute__((aligned(16)));
    float p[4] __attribute__((aligned(16)));
    SCRDataCtrlWork *w = getSCRDataCtrlWork(unused);
    float *goal = ((float * (*)(void *, int, int))getGoalPointDataByAreaIdx)(w, *(int *)((char *)w + 0x3C90), *(int *)((char *)w + 0x3C8C));
    float cur, lo, hi, mid, h;
    int i, hit = 0;
    char *e8;

    vu0_sub4(v, (char *)w + 0x70, goal);
    v[1] = 0.0f;
    vu0_unit3(v);
    cur = iosGetATan2fExact(v[0], v[2]);
    e8 = (char *)lim + 8;
    for (i = 0; i < 3; i++) {
        float nl = *(const float *)&RO_NoLimit;
        register int off REGPIN("$3") = i * 8;
        float a;
        a = *(float *)(e8 + off);
        ASM_BARRIER("" : "+r"(off));
        if (a != nl) {
        lo = a * 0.017453293f;
        { register char *hp REGPIN("$2") = (char *)lim + off; hi = *(float *)(hp + 0xC) * 0.017453293f; }
        if (lo <= hi) {
            h = (hi - lo) * 0.5f; mid = lo + h;
            if (lo <= cur && cur <= mid) {
                cur = lo;
                hit = 1;
            } else if (mid <= cur && cur <= hi) {
                cur = hi;
                hit = 1;
            }
        } else {
            /* Both branches go through h, so the 2pi-span half lands in $f0 like the (hi - lo) one. */
            h = (6.28318548f - (lo - hi)) * 0.5f; mid = adjustAnglePI(lo + h);
            if (mid >= 0.0f) {
                if (lo <= cur) {
                    if (cur <= mid) cur = lo; else cur = hi;
                    hit = 1;
                } else if (cur <= hi) {
                    cur = hi;
                    hit = 1;
                }
            } else {
                if (lo <= cur) {
                    cur = lo;
                    hit = 1;
                } else if (cur <= hi) {
                    if (cur <= mid) cur = lo; else cur = hi;
                    hit = 1;
                }
            }
        }
        }
        if (hit)
            break;
    }
    ((void (*)(float *, float))iosRotMatrixY)(m, cur);
    vu0_apply(v, m, ZDirVector);
    vu0_scale3(p, v, *(float *)((char *)w + 0x3C84));
    vu0_add4(p, p, goal);
    vu0_scale3(v, v, -1.0f);
    return setAttainmentPosAndDirAndLock(w, p, v);
}

static void poseidonShootAt(void *obj, float *tgt, int node)
{
    Vec4_poseidonShootAt q;
    Vec4_poseidonShootAt pos;
    Vec4_poseidonShootAt dir;

    SCRGetCharNodePos(pos, obj, node);
    vecDirection(dir, tgt, pos);
    GetQuaternionByAxisDirZY(q, dir, dir);
    SCRSetupMissile1(obj, pos, q, 1);
}

static void poseidonMain(int *boss)
{
    isysGetThisSubThread();
    for (;;) {
        void *th = isysGetThisSubThread();

        SCRExecBossPreProcess(*boss);
        CharaCtrlResetAllScriptCtrlStatus(th);
        updateScriptDataSystem(th);
        isysGetThisSubThread();
        SCRExecBossPostProcess(*boss);
        scrRunM(1);
    }
}

void SCRPoseidonShoot(void *character)
{
    RequestCharacterMotionShiftFunc(character, &poseidonShotShiftCallBack);
}

void nico_poseidonToothFTexAnimStrat(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017AEC8, 1.0f, 0.05f);
}

void nico_poseidonToothFTexAnimEnd(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017AEC8, 0.0f, -0.05f);
}

void nico_poseidonToothRTexAnimStrat(void)
{
    void *t = isysGetThisSubThread();
    ((void (*)(void *, int *, float, float))bootTexAlphaAnim)(t, D_0017AEE0, 1.0f, 0.05f);
    ((void (*)(void *, int *, float, float))bootTexAlphaAnim)(t, D_0017AEC8, 0.0f, -0.05f);
}

void nico_poseidonToothRTexAnimEnd(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017AEE0, 0.0f, -0.05f);
}

void nico_poseidonToothLTexAnimStrat(void)
{
    void *t = isysGetThisSubThread();
    ((void (*)(void *, int *, float, float))bootTexAlphaAnim)(t, D_0017AEF8, 1.0f, 0.05f);
    ((void (*)(void *, int *, float, float))bootTexAlphaAnim)(t, D_0017AEC8, 0.0f, -0.05f);
}

void nico_poseidonToothLTexAnimEnd(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017AEF8, 0.0f, -0.05f);
}

void nico_poseidonToothTexAnimInit(void)
{
    void *th = isysGetThisSubThread();

    bootTexAlphaAnim(th, D_0017AEE0, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017AEF8, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017AEC8, 0.0f, -0.05f);
}

static int poseidonWaterJudge(void *collision)
{
    return (*GetCollisionDBAttributeAdr(collision) & 0xF80000000) == 0x780000000;
}

int SCRConditoinPoseidonPlayerRayChack(void *actor, int interval)
{
    SCRDataCtrlWork *work = getSCRDataCtrlWork(actor);
    char hit[0x50];

    if ((int)work->modeTime % interval > 0)
        return 0;
    return ((int (*)(void *, float *, float *, void *))ClipCollisionDirect)(hit, GetLayoutClass(actor)->worldPos,
                               work->playerLayout->worldPos, gcGlobalVar + 0x244) == 0;
}

void SCRFuncPoseidonModifyGP2AttainPos(void *arg0) {
    void *var_s0;
    int temp_v1;
    int var_s1;
    void *temp_s2;
    void *temp_s4;
    SCRDataCtrlWork *temp_v0;

    temp_s4 = GetSCRCharaAIWorkPtr(arg0);
    temp_v0 = getSCRDataCtrlWork(arg0);
    temp_s2 = getRootPointDataByAreaIdx(temp_v0, (*(int *)((char *)(temp_v0) + 0x3C88)), (*(int *)((char *)(temp_v0) + 0x3C8C)));
    if ((temp_v0->modeShifted) != 0) {
        (*(int *)((char *)(temp_s4) + 0x41B4)) = 1;
    } else if (temp_s2 != NULL) {
        if ((*(int *)((char *)(temp_s4) + 0x41B4)) != 0) {
            var_s1 = 4;
            var_s0 = RO_0017F688;
            do {
                temp_v1 = (*(int *)((char *)(temp_s2) + 0x10));
                if (temp_v1 != (*(int *)((char *)(var_s0) + 0))) {
                    if (temp_v1 == (*(int *)((char *)(var_s0) + 4))) {
                        goto block_9;
                    }
                } else {
block_9:
                    ((void (*)(void *, void *))poseidonSnapToGoalAngle)(arg0, var_s0);
                }
                var_s1 -= 1;
                var_s0 += 0x20;
            } while (var_s1 >= 0);
        }
        (*(int *)((char *)(temp_s4) + 0x41B4)) = 0;
    }
}
