/* Script functions that set the attain position, run the path system and flee the player. */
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
        __asm__ __volatile__("sqc2 vf00, 0(%0)" : : "r"(&o) : "memory");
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

static inline void vecNormalize(void *v)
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

void SCRFuncSetAttainMyselfFrontPos(void *obj, float dist)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    char *l = GetLayoutClass(obj);
    VecS v;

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
    v.y = 0.0f;
    vecNormalize(&v);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&v), "r"(dist) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&v), "r"(&v), "r"(*(void **)(l + 0x134)) : "memory");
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

static inline void vecNormalizeA(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "memory");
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
                         : : "r"(out), "r"(quat));
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos));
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

static inline float vecDist(float *a, float *b)
{
    float len;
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
                         : "=f"(len) : "r"(a), "r"(b) : "$2");
    return len;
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

    if (vecDist(*(float **)(l + 0x134), *(float **)(t + 0x134)) <= dist) {
        quatPosToMatrix(m[0], *(float **)(l + 0x13C), *(float **)(l + 0x134));
        mp = m[0];
        matInverse(mp, mp);
        matApply(d.f, mp, *(float **)(t + 0x134));
        d.f[1] = 0;
        vecNormalizeA(d.f, d.f);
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
