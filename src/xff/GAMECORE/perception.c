#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "script_ctrl_work.h"
#include "object_class.h"
#include "vu0_ext.h"
#include "common.h"
#include "gamecore/perception.h"

extern struct { char pad[0x190]; float dt; } gcGlobalVar;
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern ObjLayout *GetLayoutClass(void *);
extern int getSoundBowPos(PercWork *, void *);
static inline float distXZ(void *a, void *b)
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
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
#endif
    return d;
}
static inline float distXYZ(void *a, void *b)
{
    float len;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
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
                         : "=f"(len) : "r"(a), "r"(b) : "$2", "memory");
#endif
    return len;
}
#define DT (gcGlobalVar.dt)
/* PercRes and the target layout's position pointer share unions with floats so
 * their loads stay after the preceding float stores, as in the Original. */
union PU { PercVec4 *p; float f; };
/* prm is pinned to s4 and the first quatPosToMatrix call goes through a copy
 * that pins its quat/pos pointers to v1/a1, as in the Original. */
typedef float Vec4_perceptionExec[4] __attribute__((aligned(16)));
typedef union {
    u_long128 q;
    Vec4_perceptionExec f;
} VecQ;

/* quatPosToMatrix with its input pointers pinned to v1/a1. */
static inline void quatPosToMatrixP(float *out, float *quat, float *pos)
{
    register float *q_ REGPIN("$3") = quat;
    register float *p_ REGPIN("$5") = pos;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(q_);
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
                         : : "r"(out), "r"(q_) );
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(p_);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(p_) : "memory");
#endif
}
extern ObjCharacter *GetCharacterClass(void *);
extern void GetMotionNodeQuaternionPos(void *, void *, void *, int, int);
extern int SCRGetCollisionCallBack(void *, void *, void *, void *, int (*)(), int);
extern float iosGetATan2fExact(float, float);
extern float ZeroPoint[];
extern void *SCRGetFirstObj(void *);
extern void scrRun(void);
union PerceptionVector {
    s128 q;
    float f[4];
    int words[4];
    void *pointers[4];
};
extern int _omakeSelectFlagChk(int);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *surface);

static int sightSurfaceJudge(void *surface);

void updatePerceptionWork(void *obj)
{
    PercRes res;
    PercWork *w;
    PercParam *p;
    ObjLayout *lay;
    char *t;

    w = (PercWork *)(getSCRDataCtrlWork(obj)->perception);
    p = w->param;
    lay = GetLayoutClass(obj);
    t = w->targetLay;
    w->distXZ = distXZ(*(void **)(t + 0x134), (void *)lay->worldPos);
    w->dist = distXYZ(*(void **)(t + 0x134), (void *)lay->worldPos);
    if (w->param == 0) {
        w->lost = 0;
        return;
    }
    ((void (*)(void *, PercWork *, PercRes *, void *))perceptionExec)(obj, w, &res, *(void **)(t + 0x134));
    w->res = res;
    if (((int (*)(PS2_VOID()))equipmentInvisibilityCloak)(PS2_IMPLICIT(0, 0, 0, 0)) != 0) {
        w->lostTime = w->lostTime <= 0.0f ? 0.0f : w->lostTime;
    } else {
        if (w->hTime < -p->h)
            w->hTime = -p->h;
        if (w->vTime < -p->v)
            w->vTime = -p->v;
        if (w->lostTime < -p->lost)
            w->lostTime = -p->lost;
    }
    if (res.i.a == 0 && res.i.b == 0) {
        if (getSoundBowPos(w, (void *)lay->worldPos)) {
            w->bowTime = p->bow;
            w->lostTime = 0.0f <= w->lostTime ? 0.0f : w->lostTime;
        } else {
            w->bowTime -= DT;
            w->bowTime = w->bowTime <= 0.0f ? 0.0f : w->bowTime;
            if (w->bowTime <= 0.0f)
                w->pos.q = w->last.q;
        }
        w->lostTime += DT;
        if (0.0f < w->lostTime) {
            w->hTime = -p->h;
            w->vTime = -p->v;
        }
    } else {
        if (res.i.a)
            w->hTime += DT;
        if (res.i.b)
            w->vTime += DT;
        if (0.0f < w->hTime || 0.0f < w->vTime) {
            w->lostTime = -p->lost;
            w->pos.q = ((union PU *)(w->targetLay + 0x134))->p->q;
            w->last.q = ((union PU *)(w->targetLay + 0x134))->p->q;
            if (w->vTime <= 0.0f)
                w->vTime = 0.0f;
            else if (w->hTime <= 0.0f)
                w->hTime = 0.0f;
        }
    }
    if (w->lostTime <= 0.0f) {
        w->bowTime = 0.0f;
        w->lost = 1;
    } else {
        w->lost = 0;
    }
}

int perceptionExec(void *obj, char *w, int *res, float *target)
{
    VecQ pos;
    VecQ quat;
    Vec4_perceptionExec inv1[4];
    Vec4_perceptionExec m1[4];
    VecQ d;
    Vec4_perceptionExec inv2[4];
    Vec4_perceptionExec m2[4];
    VecQ lp;
    VecQ dir;
    char out[0x40];
    ObjCharacter *ch = GetCharacterClass(obj);
    ObjLayout *lay = GetLayoutClass(obj);
    register float *prm REGPIN("$20") = *(float **)(w + 0x40);
    char *bone;
    float v;

    res[1] = 0;
    res[0] = 0;
    if (((int (*)(PS2_VOID()))equipmentInvisibilityCloak)(PS2_IMPLICIT(0, 0, 0, 0)) != 0)
        return 0;
    bone = *(char **)(w + 0x44);
    if (bone != 0) {
        GetMotionNodeQuaternionPos(&quat, &pos, obj, *(int *)(bone + 8), 1);
    } else {
        quat.q = *(u_long128 *)ch->motionQuat;
        pos.q = *(u_long128 *)lay->worldPos;
    }
    quatPosToMatrixP(m1[0], (float *)(ch->motionQuat), pos.f);
    vu0_invert(inv1[0], m1[0]);
    vu0_apply(d.f, inv1[0], target);
    if (vu0_distXZb(ZeroPoint, d.f) <= prm[0] && __builtin_fabsf(d.f[1]) <= prm[1])
        res[1] = 1;
    vu0_quatPosMatrix(m2[0], quat.f, pos.f);
    vu0_invert(inv2[0], m2[0]);
    vu0_apply(lp.f, inv2[0], target);
    dir.q = lp.q;
    dir.f[1] = 0;
    vu0_normalize3(dir.f, dir.f);
    ((float *)res)[2] = iosGetATan2fExact(dir.f[0], dir.f[2]);
    dir.q = lp.q;
    dir.f[0] = 0;
    vu0_normalize3(dir.f, dir.f);
    ((float *)res)[3] = iosGetATan2fExact(dir.f[1], dir.f[2]);
    if (__builtin_fabsf(((float *)res)[2] * 57.29578f) <= prm[3]) {
        v = ((float *)res)[3] * 57.29578f;
        if (v <= prm[4] && prm[5] <= v && vu0_length3b(lp.f) <= prm[2]
            && SCRGetCollisionCallBack(out, pos.f, target, (char *)&gcGlobalVar + 0x250, sightSurfaceJudge, 0) == 0)
            res[0] = 1;
    }
    if (res[1] != 0 || res[0] != 0)
        return 1;
    return 0;
}

void createPerceptionWork(void *a, int b)
{
    char *w = getSCRDataCtrlWork(a)->perception;
    while ((*(void **)(w + 0x48) = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0)) == 0)
        scrRun();
    *(char **)(w + 0x4C) = GetLayoutClass(*(void **)(w + 0x48));
    vu0_clear(w);
    vu0_clear(w + 0x10);
    *(int *)(w + 0x44) = b;
    *(int *)(w + 0x40) = 0;
}

void setPerceptionParam(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x40)) = arg1;
}

int perceptionExec2(void *obj, char *w, void *target)
{
    PercVec4 pos;
    PercVec4 quat;
    ObjCharacter *ch = GetCharacterClass(obj);
    ObjLayout *lc = GetLayoutClass(obj);
    char *bone;

    if (((int (*)(PS2_VOID()))equipmentInvisibilityCloak)(PS2_IMPLICIT(0, 0, 0, 0)) != 0)
        return 0;
    bone = *(char **)(w + 0x44);
    if (bone != 0) {
        GetMotionNodeQuaternionPos(&quat, &pos, obj, *(int *)(bone + 8), 1);
    } else {
        quat.q = *(s128 *)ch->motionQuat;
        pos.q = *(s128 *)lc->worldPos;
    }
    {
        char out[0x40];

        return SCRGetCollisionCallBack(out, &pos, target, (char *)&gcGlobalVar + 0x250, sightSurfaceJudge, 0) == 0;
    }
}

void forceSetPerceptionWork(void *arg0, void *work)
{
    void *context = *(void **)((char *)work + 0x40);

    if (context != 0) {
        void *actor = *(void **)((char *)work + 0x4C);
        float negative;

        ((volatile union PerceptionVector *)work)->q = (*(union PerceptionVector **)((char *)actor + 0x134))->q;
        ((volatile union PerceptionVector *)((char *)work + 0x10))->q = (*(union PerceptionVector **)((char *)actor + 0x134))->q;
        negative = -*(volatile float *)((char *)context + 0x18);
        *(volatile int *)((char *)work + 0x20) = 0;
        *(volatile int *)((char *)work + 0x24) = 0;
        *(volatile float *)((char *)work + 0x28) = negative;
    }
}

void forceRenewLastPosPerceptionWork(void *unused, PerceptionWork *work)
{
    PerceptionObj *obj = work->obj;

    work->last[0] = *obj->pos.pos;
    work->last[1] = *obj->pos.pos;
}

int equipmentInvisibilityCloak(int a, int b, int c, int d)
{
    return _omakeSelectFlagChk(7);
}

static int sightSurfaceJudge(void *surface)
{
    unsigned EE_LONG attribute;
    unsigned EE_LONG kind, mode, flags;

    attribute = *GetCollisionDBAttributeAdr(surface);
    flags = attribute & (0xF800ULL << 20);
    kind = attribute & 0x7C000000;
    mode = attribute & (0xF000ULL << 30);
    if (flags == (0x8000ULL << 18) || flags == (0xB800ULL << 20) || flags == (0xC000ULL << 18) || flags == (0xA000ULL << 19) ||
        flags == (0xA000ULL << 18) || kind == 0x04000000 || kind == 0x64000000 || kind == 0x68000000 ||
        kind == 0x6C000000)
        return 0;
    if (kind == 0x24000000 || flags == (0xE000ULL << 18) || mode == (0x8000ULL << 28))
        return 0;
    return 1;
}
