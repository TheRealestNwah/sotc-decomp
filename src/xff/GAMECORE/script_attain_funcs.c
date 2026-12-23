#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Script functions that set the attain position, run the path system and flee the player. */
#include "vu0.h"
#include "script_ctrl_work.h"
#include "common.h"

typedef union { s128 q; float f[4]; int i[4]; } Vec4;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) VecS;

typedef float VecA[4] __attribute__((aligned(16)));

typedef union {
    u_long128 q;
    VecA f;
} VecQ;

extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern void setAttainmentObj(char *, int);
extern void setAttainmentObjAndOffset(char *, int, Vec4 *);
extern void setAttainmentPos(void *, void *);
extern char *GetLayoutClass(void *);
extern int playerPlaneJudgeFunc();
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, int (*)(), int);
extern void setAttainmentPosAndLock(void *, VecS *);
extern void updateUserPathWorkEx(void *, void *, int);
extern int getPointPosFromEvent(char *, int, Vec4 *);
extern void getNearPointPosUserPathWork(char *, Vec4 *, int, int, int);
extern void resetPassageWork(void *work);
extern float iosGetATan2fExact(float, float);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern char *GetCharacterClass(void *);
extern float calcProgRotRatio(float, float, float, float, float);
extern void SCRCharaTurnDirectInput(void *, float);
extern char gcGlobalVar[];
extern int *ScriptCtrlDef_SCRStop;
extern int *ScriptCtrlDef_SCRGoR;
extern int *ScriptCtrlDef_SCRGoL;
extern int *ScriptCtrlDef_SCRLeoTorchBack;

void SCRFuncSetAttainPlayer(void *a, float y)
{
    Vec4 o;
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);
    if (y == 0.0f) {
        setAttainmentObj(w, (int)w->player);
    } else {
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(&o);
            vu0_store(EE_ADDR(o0, 0), 0);
        }
#else
        __asm__ __volatile__("sqc2 vf00, 0(%0)" : : "r"(&o) : "memory");
#endif
        o.f[1] = y;
        setAttainmentObjAndOffset(w, (int)w->player, &o);
    }
}

void SCRFuncSetAttainNowPlayerPos(void *actor, float y)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(actor);
    Vec4 t;
    t.q = ((Vec4 *)w->playerLayout->worldPos)->q;
    t.f[1] += y;
    setAttainmentPos(w, &t);
}

void SCRFuncSetAttainLostPlayerPos(void *actor, float y)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(actor);
    Vec4 t;
    t.q = ((Vec4 *)(w->perception))->q;
    t.f[1] += y;
    setAttainmentPos(w, &t);
}

void SCRFuncSetAttainLostPlayerPosGlobalY(void *actor, float y)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(actor);
    Vec4 t;
    t.q = ((Vec4 *)(w->perception))->q;
    t.f[1] = y;
    setAttainmentPos(w, &t);
}

void SCRFuncSetAttainMyselfPosAndGlobalY(void *a, float y)
{
    Vec4 p;
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);
    char *l = GetLayoutClass(a);
    p.q = (*(Vec4 **)(l + 0x134))->q;
    p.f[1] = y;
    setAttainmentPos(w, &p);
}

void SCRFuncSetAttainPlayerPosAndGlobalY(void *actor, float y)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(actor);
    Vec4 t;
    t.q = ((Vec4 *)w->playerLayout->worldPos)->q;
    t.f[1] = y;
    setAttainmentPos(w, &t);
}

void SCRFuncSetAttainPlayerGroundPos(void *obj, float h)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    Vec4 res[5];
    Vec4 to;

    to.q = *(s128 *)w->playerLayout->worldPos;
    to.f[1] = to.f[1] - h;
    if (ClipCollisionDirectCallBack(res, w->playerLayout->worldPos, &to, gcGlobalVar + 0x230, 0, 0, 0,
                                    playerPlaneJudgeFunc, 0)) {
        res[4].f[1] = res[4].f[1] + 1.5f;
        setAttainmentPos(w, &res[4]);
    } else {
        setAttainmentPos(w, w->playerLayout->worldPos);
    }
}

void SCRFuncSetAttainMyselfFrontPos(void *obj, float dist)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    char *l = GetLayoutClass(obj);
    VecS v;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&v);
        EeReg o1 = EE_REG(*(void **)(l + 0x13C));
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
        vu0_sub(&VF(6), VU0_Z, VF(0), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_Z, VF(6), vu0_bc(VF(5), 1));
        vu0_add(&VF(6), VU0_Y, VF(7), vu0_bc(VF(7), 3));
        vu0_sub(&VF(6), VU0_X, VF(8), vu0_bc(VF(8), 1));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_Z, VF(6), vu0_bc(VF(0), 3));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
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
                         : : "r"(&v), "r"(*(void **)(l + 0x13C)) : "memory");
#endif
    v.y = 0.0f;
    vu0_unit3(&v);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&v);
        EeReg o1 = EE_REG(dist);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_qmtc2(6, o1);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&v), "r"(dist) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&v);
        EeReg o1 = EE_REG(&v);
        EeReg o2 = EE_REG(*(void **)(l + 0x134));
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&v), "r"(&v), "r"(*(void **)(l + 0x134)) : "memory");
#endif
    v.w = 1.0f;
    setAttainmentPosAndLock(w, &v);
}

void SCRFuncUpdatePathSystem(void *actor)
{
    SCRDataCtrlWork *work;

    work = getSCRDataCtrlWork(actor);
    updateUserPathWorkEx(actor, work, (int)work->player);
}

void SCRFuncSetAttainPointPosForLanding(void *a, int ev)
{
    Vec4 p;
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);
    int m = w->moveType;
    if (m == 2 || m == 4) {
        if (getPointPosFromEvent(w, ev, &p))
            setAttainmentPos(w, &p);
    }
}

void SCRFuncSetAttainNearPlayerPoint(void *a, float dy)
{
    Vec4 p;
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);
    p.q = ((Vec4 *)w->playerLayout->worldPos)->q;
    getNearPointPosUserPathWork(w, &p, (int)w->playerLayout->worldPos, 1, -1);
    p.f[1] += dy;
    setAttainmentPos(w, &p);
}

void SCRFuncSetAttainNearMyselfPoint(void *a, float dy)
{
    Vec4 p;
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);
    p.q = (*(Vec4 **)(GetLayoutClass(a) + 0x134))->q;
    getNearPointPosUserPathWork(w, &p, *(int *)(GetLayoutClass(a) + 0x134), 1, -1);
    p.f[1] += dy;
    setAttainmentPos(w, &p);
}

void SCRFuncResetPathSystem(void *actor)
{
    resetPassageWork(getSCRDataCtrlWork(actor));
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(quat);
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
                         : : "r"(out), "r"(quat));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(pos);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos));
#endif
}

void SCRFuncRegressFromPlayer(void *obj, float dist)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    char *l = GetLayoutClass(obj);
    char *cc = GetCharacterClass(obj);
    char *t = (char *)w->playerLayout;
    char *p = *(char **)(cc + 0x1C0);
    VecQ d;
    VecA m[4];
    float *mp;
    float a;
    float r;

    if (vu0_dist3(*(float **)(l + 0x134), *(float **)(t + 0x134)) <= dist) {
        quatPosToMatrix(m[0], *(float **)(l + 0x13C), *(float **)(l + 0x134));
        mp = m[0];
        vu0_invert(mp, mp);
        vu0_apply(d.f, mp, *(float **)(t + 0x134));
        d.f[1] = 0;
        vu0_normalize3(d.f, d.f);
        a = iosGetATan2fExact(d.f[0], d.f[2]);
        r = calcProgRotRatio(a, (float)*(int *)(p + 0x74) * 0.017453294f, *(float *)(gcGlobalVar + 0x190),
                             *(float *)(cc + 0x72C) * 0.017453294f, *(float *)(p + 0x78));
        if (r != 0.0f) {
            if (a > 0.05235987901687622f) {
                CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRGoR[1]);
                SCRCharaTurnDirectInput(obj, r);
            } else if (a < -0.05235987901687622f) {
                CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRGoL[1]);
                SCRCharaTurnDirectInput(obj, -r);
            }
        }
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRLeoTorchBack[1]);
    } else {
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRStop[1]);
    }
}
