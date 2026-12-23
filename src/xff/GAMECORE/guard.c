#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Shaman's guards: the guard A, B and D scripts, which follow the shaman,
 * face Dormin while he casts, and fire the guard B bowgun. */

#include "port.h"
#include "script_ctrl_def.h"
#include "game_object.h"
#include "motion_class.h"
#include "gc_global.h"
#include "object_class.h"
#include "script_class.h"
#include "vu0.h"
#include "gamecore/guard.h"
#include "gamecore/guard_work.h"

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(quat);
        EeReg o2 = EE_REG(pos);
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
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
        vu0_load(4, EE_ADDR(o2, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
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
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(quat), "r"(pos) : "memory");
#endif
}

extern char rootPtn[];
extern GameObject *GameObject_SHAMAN_P;
extern GameObject *GameObject_DORMIN_P;
extern int MotionKind_SHAMAN_WALK;
extern int MotionKind_SHAMAN_RUN;
extern int MotionKind_SHAMAN_SPELL_START;
extern int MotionKind_SHAMAN_SPELL_LOOP;
extern int MotionKind_SHAMAN_SPELL_END;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRAccel;
extern int ScriptCtrlDef_SCRGuardADamageFront;
extern int ScriptCtrlDef_SCRGuardADamageBack;
extern int ScriptCtrlDef_SCRGuardAssume;
extern int ScriptCtrlDef_SCRGuardBDamageFront;
extern int ScriptCtrlDef_SCRGuardBDamageBack;
extern int ScriptCtrlDef_SCRGuardDDamageFront;
extern int ScriptCtrlDef_SCRGuardDDamageBack;

extern void *isysGetThisSubThread(void);
extern void isysJumpSubThread(void (*)(void), void *);
extern int iosCreatePartition(void *, int);
extern ObjLayout *GetLayoutClass(void *);
extern ObjCharacter *GetCharacterClass(void *);
extern MotionState *GetAnimationClass(void *);
extern ScriptClass *GetScriptClass(void *);
extern ScriptCharacter *GetScriptCharacterClass(void *);
extern char *GetSCRCharaAIWorkPtr(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void *memset(void *, int, unsigned int);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void createUserPathWork(void *, void *, int, float, float);
extern void updateUserPathWork(void *, void *);
extern void deleteUserPathWork(char *);
extern void setAttainRangeData(void *, void *, float, float, float, float);
extern void setCreateTempAttain(void *, int);
extern void setAttainModePathWork(void *, int);
extern void setFollowModePathWork(void *, int);
extern void setUserPathMode(void *, int);
extern void setAttainmentPos(void *, float *);
extern int getWayFinish(void *);
extern void createHumanCtrlWork(void *, char *, unsigned int *, void *);
extern void updateHumanCtrlWork(void *, void *, void *);
extern void setDashHumanCtrlWork(void *, int);
extern void _setExecBaseMoveWork(void *, int);
extern void setExecGazeIKWork(void *, int);
extern void setGoingAngleGazeIKWork(void *, float);
extern void updateGazeIKWork(void *, void *);
extern void SetScriptObjDeleteCallBackFunc(void *, void (*)(void), void *);
extern void iosRotMatrixY(float *, float);
extern float iosGetATan2fExact(float, float);
extern float calcProgRotRatio(float, float, float, float, float);
extern void SCRCharaTurnDirectInput(void *, float);
extern void guardDamageMain(void *obj, int front, int back);
extern void scrRunM(int);
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));

static void guardAMain(GuardWork *w);
static void guardADelete(void *obj);
static void guardSideInit(GuardSideWork *ai);
static void guardSideDelete(void *obj);
/* In func_00056740.c and T_00056860.c: func_00056740 calls guardMainCommon
 * by name, which a merged file can't reproduce. */
extern void func_00056740(void);
extern void T_00056860(void *character);

void guardMainCommon(void *obj, int *flag, void *path, void *hc, char *ctrl, float yaw, float scale)
{
    void *sh = GameObject_SHAMAN_P->obj;
    ObjLayout *ls = GetLayoutClass(sh);
    ObjLayout *ld = GetLayoutClass(GameObject_DORMIN_P->obj);
    ObjLayout *lo = GetLayoutClass(obj);
    VecQ d;
    Vec4 rm[4];
    Vec4 m[4];
    VecQ r;
    float a;
    float t;
    MotionDef *an;

    GetCharacterClass(obj)->motionSpeed = 1.0f;
    if (MotionKind_SHAMAN_WALK == (int)GetAnimationClass(sh)->motion ||
        MotionKind_SHAMAN_RUN == (int)GetAnimationClass(sh)->motion) {
        if (vu0_distXZ(ls->worldPos, lo->worldPos) < 3.0f)
            GetCharacterClass(obj)->motionSpeed = 0.7f;
        setAttainModePathWork(path, 1);
    } else {
        setAttainModePathWork(path, 0);
    }
    if (vu0_distXZ(lo->worldPos, ls->worldPos) > 5.0f)
        setDashHumanCtrlWork(hc, 1);
    else
        setDashHumanCtrlWork(hc, 0);
    vu0_sub4(d.f, ld->worldPos, ls->worldPos);
    d.f[1] = 0;
    vu0_normalize3(d.f, d.f);
    d.f[3] = 1.0f;
    iosRotMatrixY(rm[0], yaw);
    vu0_apply(d.f, rm[0], d.f);
    vu0_scale3(d.f, d.f, scale);
    vu0_add4(d.f, d.f, ls->worldPos);
    d.f[3] = 1.0f;
    setAttainmentPos(path, d.f);
    if (MotionKind_SHAMAN_SPELL_START == (int)GetAnimationClass(sh)->motion ||
        MotionKind_SHAMAN_SPELL_LOOP == (int)GetAnimationClass(sh)->motion ||
        MotionKind_SHAMAN_SPELL_END == (int)GetAnimationClass(sh)->motion) {
        if (*flag == 0)
            *flag = getWayFinish(path);
        if (*flag != 0) {
        {
            register float *po REGPIN("$4") = m[0];
            register float *pq REGPIN("$2") = lo->worldQuat;
            register float *pp REGPIN("$5") = lo->worldPos;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(po);
        EeReg o1 = EE_REG(pq);
        EeReg o2 = EE_REG(pp);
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
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
        vu0_load(4, EE_ADDR(o2, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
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
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(po), "r"(pq), "r"(pp));
#endif
        }
        {
            register float *pi REGPIN("$3") = m[0];

    vu0_invert(pi, pi);
            vu0_apply(r.f, pi, ld->worldPos);
        }
        r.f[1] = 0;
        vu0_normalize3(r.f, r.f);
        a = iosGetATan2fExact(r.f[0], r.f[2]);
        if (__builtin_fabsf(a) < 0.087266462f) {
            if (ctrl != 0)
                CharaCtrlSetScriptCtrlStatus(obj, *(int *)(ctrl + 4));
        } else {
            an = GetAnimationClass(obj)->motion;
            t = calcProgRotRatio(a, an->turnSpeed * 0.017453293f, gcGlobalVar.animeDelta,
                                 GetCharacterClass(obj)->turnRate * 0.017453293f, an->turnTime);
            if (a > 0.0f) {
                CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRGoR->status);
                SCRCharaTurnDirectInput(obj, t);
            } else if (a < 0.0f) {
                CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRGoL->status);
                SCRCharaTurnDirectInput(obj, -t);
            }
            CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRAccel->status);
        }
        _setExecBaseMoveWork(hc, 0);
        } else {
            _setExecBaseMoveWork(hc, 1);
        }
    } else {
        _setExecBaseMoveWork(hc, 1);
        *flag = 0;
    }
}

void nico_guardAStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x3CE3);
    ScriptCharacter *c;
    GuardWork *w;
    char *pw;
    char *hc;
    float v[4];

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (GuardWork *)_SCRMallocAlign(part, sizeof(GuardWork), 0x10);
    c->work = w;
    hc = w->human;
    pw = w->path;
    CharaCtrlResetCtrlStatus(th);
    createUserPathWork(th, pw, 0, 5.0f, 10.0f);
    memset(v, 0, 0x10);
    v[3] = 1.0f;
    setAttainRangeData(pw, v, 0.0f, 0.5f, 3.1415926f, 10.0f);
    setCreateTempAttain(pw, 0);
    createHumanCtrlWork(th, hc, (unsigned int *)GetScriptClass(th)->controlData, pw);
    setAttainModePathWork(pw, 0);
    setFollowModePathWork(pw, 1);
    _setExecBaseMoveWork(hc, 1);
    setUserPathMode(pw, 0);
    setExecGazeIKWork(GetCharacterClass(th), 1);
    setGoingAngleGazeIKWork(GetCharacterClass(th), 80.0f);
    SetScriptObjDeleteCallBackFunc(th, (void (*)(void))guardADelete, 0);
    isysJumpSubThread((void (*)(void))guardAMain, w);
}

static void guardAMain(GuardWork *w)
{
    void *th = isysGetThisSubThread();
    char *hc = w->human;
    char *pw = w->path;
    int state = 0;

    while (1) {
        void *t = isysGetThisSubThread();
        void *obj = GameObject_DORMIN_P->obj;
        CharaCtrlResetAllScriptCtrlStatus(t);
        updateUserPathWork(t, w->path);
        updateHumanCtrlWork(t, hc, w->path);
        updateGazeIKWork(GetCharacterClass(t), (void *)GetLayoutClass(obj)->worldPos);
        guardDamageMain(th, ScriptCtrlDef_SCRGuardADamageFront, ScriptCtrlDef_SCRGuardADamageBack);
        if (GameObject_SHAMAN_P->obj != 0 && GameObject_DORMIN_P->obj != 0)
            guardMainCommon(th, &state, pw, hc, (char *)ScriptCtrlDef_SCRGuardAssume, 0.0f, 1.5f);
        isysGetThisSubThread();
        scrRunM(1);
    }
}

static void guardADelete(void *obj)
{
    deleteUserPathWork(((GuardWork *)GetSCRCharaAIWorkPtr(obj))->path);
}

static void guardSideInit(GuardSideWork *ai)
{
    float range[4];
    void *thread;
    char *human = ai->human;
    char *path = ai->path;

    thread = isysGetThisSubThread();

    createUserPathWork(thread, path, 0, 5.0f, 10.0f);
    memset(range, 0, sizeof(range));
    range[3] = 1.0f;
    setAttainRangeData(path, range, 0.0f, 1.0f, 3.1415926f, 10.0f);
    setCreateTempAttain(path, 0);
    createHumanCtrlWork(thread, human, (unsigned int *)GetScriptClass(thread)->controlData, path);
    setAttainModePathWork(path, 0);
    setFollowModePathWork(path, 1);
    _setExecBaseMoveWork(human, 1);
    setUserPathMode(path, 0);
    setExecGazeIKWork(GetCharacterClass(thread), 1);
    setGoingAngleGazeIKWork(GetCharacterClass(thread), 80.0f);
    SetScriptObjDeleteCallBackFunc(thread, (void (*)(void))guardSideDelete, 0);
}

static void guardSideDelete(void *obj)
{
    deleteUserPathWork(((GuardWork *)GetSCRCharaAIWorkPtr(obj))->path);
}

void nico_guardBStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x3CF3);
    ScriptCharacter *c;
    GuardSideWork *w;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (GuardSideWork *)_SCRMallocAlign(part, sizeof(GuardSideWork), 0x10);
    c->work = w;
    CharaCtrlResetCtrlStatus(th);
    guardSideInit(w);
    w->yaw = 1.0471975803375244f;
    w->damageFront = ScriptCtrlDef_SCRGuardBDamageFront;
    w->damageBack = ScriptCtrlDef_SCRGuardBDamageBack;
    scrRunM(1);
    isysJumpSubThread(func_00056740, w);
}

void nico_guardDStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x3CF3);
    ScriptCharacter *c;
    GuardSideWork *w;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (GuardSideWork *)_SCRMallocAlign(part, sizeof(GuardSideWork), 0x10);
    c->work = w;
    CharaCtrlResetCtrlStatus(th);
    guardSideInit(w);
    w->yaw = -1.0471975803375244f;
    w->damageFront = ScriptCtrlDef_SCRGuardDDamageFront;
    w->damageBack = ScriptCtrlDef_SCRGuardDDamageBack;
    scrRunM(1);
    isysJumpSubThread(func_00056740, w);
}

void SCRGuardArrowShoot(void *character)
{
    RequestCharacterMotionShiftFunc(character, T_00056860);
}
