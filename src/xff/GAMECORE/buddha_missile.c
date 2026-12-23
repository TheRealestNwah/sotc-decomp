/* The GAMECORE Buddha missile Source group (nico_buddhaStart .. SCRFuncBuddhaMissileMain2): start-up and missiles. */

#include "gamecore/boss_ai_work.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/buddha_missile.h"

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
extern int getEditWorkInitData(int);
extern void SCRExecBossPreProcess(void *);
extern void SCRExecBossPostProcess(void *);
extern void updateScriptDataSystem(void *);
extern void updateAimIKWork(void *, void *);
extern void scrRunM(int);
static void func_0003F6C8(void **boss);

extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern void *GetSCRCharaAIWorkPtr(void *);
extern float RO_0017D12C;
extern int *DldSysUndefSymbol;
extern char gcGlobalVar[];
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern ObjLayout *GetLayoutClass(void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
void nico_buddhaStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4203);
    char *c;
    BuddhaWork *w;
    int r;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (BuddhaWork *)_SCRMallocAlign(part, sizeof(BuddhaWork), 0x10);
    *(BuddhaWork **)(c + 0x1200) = w;
    r = SCRCharaInitBossWork(part, th);
    w->boss = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    *(int *)&w->missileRange = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, *(int *)(GetScriptClass(th) + 0x48));
    w->missileTimer = 0.0f;
    w->burstWait = 0.0f;
    w->shotKind = 2;
    w->bursting = 0;
    w->shotCount = 0;
    w->aimHeight = 0.0f;
    isysJumpSubThread(func_0003F6C8, w);
}

static void func_0003F6C8(void **boss)
{
    void *self = isysGetThisSubThread();

    for (;;) {
        void *th = isysGetThisSubThread();

        SCRExecBossPreProcess(*boss);
        CharaCtrlResetAllScriptCtrlStatus(th);
        updateScriptDataSystem(th);
        updateAimIKWork(self, getSCRDataCtrlWork(self)->playerLayout->worldPos);
        isysGetThisSubThread();
        SCRExecBossPostProcess(*boss);
        scrRunM(1);
    }
}

static inline char *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}
extern float RO_0017D130;
extern int SkelFocusDef_BUDDHA_OPT_ATTACK;
extern void SCRGetCharNodePos(float *, void *, int);
extern void GetQuaternionByAxisDirZY(float *, float *, float *);
extern void SCRSetupMissile1(void *, float *, float *, int);
static inline void vecDirection(float *dst, float *a, float *b)
{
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
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static void func_0003FAD0(void *obj);

void SCRBuddhaShoot(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0003FAD0);
}

void SCRFuncBuddhaMissileInit(void *actor)
{
    ((BuddhaWork *)GetSCRCharaAIWorkPtr(actor))->missileTimer = (float) RO_0017D12C;
}

void SCRFuncBuddhaMissileMain(void *actor, int a1, int a2, int a3, int a4, int a5, int a6, int a7, unsigned int *h)
{
    BuddhaWork *ai = (BuddhaWork *)GetSCRCharaAIWorkPtr(actor);
    SCRDataCtrlWork *data = getSCRDataCtrlWork(actor);
    ObjLayout *layout = GetLayoutClass(actor);
    float d;
    float *tbl;
    char *e;

    d = vu0_distXZ(layout->worldPos, data->playerLayout->worldPos);
    tbl = ai->missileRange;
    if (tbl[0] <= d && d <= tbl[1]) {
        if (tbl[2] + (tbl[3] - tbl[2]) * ((d - tbl[0]) / (tbl[1] - tbl[0])) <= ai->missileTimer) {
            e = dldElem(h);
            if (e != 0)
                CharaCtrlSetScriptCtrlStatus(actor, *(int *)(e + 4));
            ai->missileTimer = 0;
            ai->shotKind = 2;
        }
    }
    ai->missileTimer += *(float *)(gcGlobalVar + 0x180);
}

void SCRFuncBuddhaMissileInit2(void *actor)
{
    BuddhaWork *w = (BuddhaWork *)GetSCRCharaAIWorkPtr(actor);
    float *speed = &w->missileTimer;
    float *src;

    w->bursting = 1;
    *speed = *(src = &RO_0017D130);
    w->burstWait = 0.0f;
    w->shotCount = 0;
}

void SCRFuncBuddhaMissileMain2(void *actor, int aim, int count, int a3, int a4, int a5, int a6, int a7, unsigned int *h,
                               float interval, float angle, float wait)
{
    BuddhaWork *ai = (BuddhaWork *)GetSCRCharaAIWorkPtr(actor);
    char *e;

    if (ai->bursting != 0) {
        if (ai->burstWait <= 0.0f) {
            e = dldElem(h);
            if (e != 0)
                CharaCtrlSetScriptCtrlStatus(actor, *(int *)(e + 4));
            if (aim == 0) {
                ai->shotKind = 2;
            } else {
                ai->aimHeight = angle;
                ai->shotKind = 3;
            }
            ai->burstWait = interval;
            if (++ai->shotCount >= count) {
                ai->missileTimer = 0.0f;
                ai->bursting = 0;
                ai->burstWait = 0.0f;
                ai->shotCount = 0;
            }
        }
        ai->burstWait -= *(float *)(gcGlobalVar + 0x180);
    } else {
        if (wait <= ai->missileTimer)
            ai->bursting = 1;
        ai->missileTimer += *(float *)(gcGlobalVar + 0x180);
    }
}

static void func_0003FAD0(void *obj)
{
    BuddhaWork *w = (BuddhaWork *)GetSCRCharaAIWorkPtr(obj);
    Vec4 q;
    Vec4 pos;
    Vec4 dir;
    VecQ tgt;

    SCRGetCharNodePos(pos, obj, SkelFocusDef_BUDDHA_OPT_ATTACK);
    if (w->shotKind == 2) {
        vecDirection(dir, w->script.playerLayout->worldPos, pos);
    } else {
        tgt.q = *(u_long128 *)w->script.playerLayout->worldPos;
        tgt.f[1] += w->aimHeight;
        vecDirection(dir, tgt.f, pos);
    }
    GetQuaternionByAxisDirZY(q, dir, dir);
    SCRSetupMissile1(obj, pos, q, w->shotKind);
}
