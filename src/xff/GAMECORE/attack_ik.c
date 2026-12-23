#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Attack IK (waist and optional bone) and its work. */
#include "port.h"
#include "vu0.h"
#include "common.h"
#define q0 (*q0_)
#define dir (*dir_)
#define qz (*qz_)
#define cpos (*pos_)
#define qs (*qs_)
#define ql (*ql_)
#define p0 (*p0_)
#define p1 (*p1_)
#define hit (*hit_)
#define lpos (*lpos_)
#define lq (*lq_)
#define tmp (*tmp_)
#define d2 (*d2_)
#define qd (*qd_)

typedef union {
    s128 q;
    float f[4];
} Vec4 __attribute__((aligned(16)));

typedef struct { char pad[0x38]; int id; int pad3C; } Node;

typedef struct { Vec4 m[3]; Vec4 pos; } Mtx;

typedef struct { char pad0[8]; Node *nodes; } Skel;

typedef struct {
    int obj;
    Vec4 *q;
    Mtx *mtx;
    int bC;
    Skel *sk;
    int idx;
    unsigned int *h;
} WaistIK;

typedef struct {
    float yaw;
    float pitch;
    float speed;
    float time;
    unsigned int node;
} WaistPrm;

typedef struct {
    Vec4 pos;
    Vec4 q;
    int on;
    float rate;
    float time;
} WaistWork;

typedef struct {
    char pad[0x40];
    Vec4 pos;
} Hit;

typedef struct {
    s128 a;
    s128 b;
    int c;
    int d;
    float e;
} AimIKWork;

extern char *GetCharacterClass(int);
extern char *GetLayoutClass(int);
extern void iosJumpRecoverPoint(void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern void adjustQuaternionYXZForLimit(void *, void *, float, float);
extern void GetStabYRotQuaternion(void *, void *);
extern void GetCharacterClassOptionNodeLocalQuaternionPos(void *, void *, void *, unsigned int, int);
extern void ExchangeLWQuaternion(void *, void *);
extern void StabilizeToYRotQuaternion(void *);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern float getRatioFromInterp(float, float);
extern void GetMotionNodeQuaternionPos(void *, void *, int, int, int);
extern int DldSysUndefSymbol;
extern Vec4 IdentityQuaternion;
extern Vec4 YUnitVector;
extern char gcGlobalVar[];
extern char B_001A5B30[];
extern char RO_00181718[];

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = (off != 0) ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline void quatConj(void *v)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        vu0_load(11, EE_ADDR(o0, 0x0));
        vu0_sub(&VF(5), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(11), vu0_bc(VF(5), 0));
        vu0_store(EE_ADDR(o0, 0x0), 11);
    }
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(v) : "memory");
#endif
}

static inline void quatRotate(void *out, void *v, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(v);
        EeReg o2 = EE_REG(q);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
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
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(q));
#endif
}

static inline void slerpQ(Vec4 *b, Vec4 *out, Vec4 *a, Vec4 *src, float t)
{
    float d;
    b->q = src->q;
    d = vu0_dot4(a, b);
    if (((union { float f; int i; })d).i < 0)
        vu0_mulBy4(b, -1.0f);
    vu0_lerp4(out, a, b, t);
    vu0_normalize4(out);
}

static inline void slerpQd(Vec4 *out, Vec4 *a, Vec4 *b, Vec4 *src, float t)
{
    float d;
    b->q = src->q;
    d = vu0_dot4(a, b);
    if (((union { float f; int i; })d).i < 0)
        vu0_mulBy4(b, -1.0f);
    vu0_lerp4(out, a, b, t);
    vu0_normalize4(out);
}

void nico_attackIK_waist(WaistIK *ik)
{
    Vec4 pad0[1];
    Vec4 q0_[1];
    Vec4 dir_[1];
    Vec4 qz_[1];
    Vec4 pos_[1];
    Vec4 qs_[1];
    Vec4 ql_[1];
    Vec4 p0_[1];
    Vec4 p1_[1];
    Hit hit_[1];
    Vec4 lpos_[1];
    Vec4 lq_[1];
    Vec4 tmp_[1];
    Vec4 d2_[1];
    Vec4 qd_[1];
    char *cc;
    char **m;
    WaistPrm *prm;
    WaistWork *w;
    unsigned int f;
    int b1, b2;
    int obj;
    float r;

    obj = ik->obj;
    prm = (WaistPrm *)dldResolve(ik->h);
    cc = GetCharacterClass(obj);
    m = (char **)(cc + 0x1C0);
    w = *(WaistWork **)(GetCharacterClass(obj) + 0x1110);
    b1 = ((struct { unsigned a:1, b1:1, b2:1; } *)(*m + 0x68))->b1;
    b2 = ((struct { unsigned a:1, b1:1, b2:1; } *)(*m + 0x68))->b2;
    if (ik->sk->nodes[ik->idx].id != -1)
        iosJumpRecoverPoint(RO_00181718);
    if (b1) {
        if (!b2) {
            vu0_sub4(&dir, &w->pos, &ik->mtx[ik->idx].pos);
            dir.f[1] = 0.0f;
            vu0_normalize3(&dir, &dir);
            GetQuaternionByAxisDirZY(&qz, &dir, &YUnitVector);
            DivQuaternion(&q0, &qz, B_001A5B30);
            adjustQuaternionYXZForLimit(&q0, &q0, prm->yaw * 0.0174532924f, prm->pitch * 0.0174532924f);
            vu0_normalize4(&q0);
        } else {
            GetStabYRotQuaternion(&q0, &w->q);
        }
        if (dldResolve(&prm->node) != 0) {
            GetCharacterClassOptionNodeLocalQuaternionPos(&lq, &lpos, cc,
                    *(unsigned int *)(dldResolve(&prm->node) + 8) & 0xFFFEFFFF, 1);
            ExchangeLWQuaternion(&ql, *(void **)(GetLayoutClass(obj) + 0x13C));
            vu0_quatMul(&qs, &w->q, &ql);
            StabilizeToYRotQuaternion(&qs);
            ExchangeLWQuaternion(&qs, &qs);
            quatRotate(&cpos, &lpos, &qs);
            vu0_add3(&cpos, &cpos, *(void **)(GetLayoutClass(obj) + 0x134));
            vu0_scale3(&p0, &YUnitVector, 10.0f);
            vu0_scale3(&p1, &YUnitVector, -10.0f);
            vu0_add3(&p0, &p0, &cpos);
            vu0_add3(&p1, &p1, &cpos);
            p0.f[3] = 1.0f;
            p1.f[3] = 1.0f;
            if (ClipCollisionDirect(&hit, &p0, &p1, gcGlobalVar + 0x238)) {
                vu0_sub4(&tmp, &cpos, &ik->mtx[ik->idx].pos);
                vu0_sub4(&d2, &hit.pos, &ik->mtx[ik->idx].pos);
                vu0_normalize3(&tmp, &tmp);
                vu0_normalize3(&d2, &d2);
                tmp.f[3] = 1.0f;
                d2.f[3] = 1.0f;
                GetDifferencialQuaternionWithNoRegularize(&qd, &d2, &tmp, &YUnitVector);
                vu0_normalize4(&qd);
                vu0_quatMul(&q0, &qd, &q0);
                vu0_normalize4(&q0);
            }
        }
        r = getRatioFromInterp(prm->speed, *(float *)(gcGlobalVar + 0x190));
        slerpQ(&tmp, &w->q, &q0, &w->q, r);
        vu0_quatMul(&ik->q[ik->idx], &w->q, &ik->q[ik->idx]);
        vu0_normalize4(&ik->q[ik->idx]);
        w->on = 1;
        return;
    }
    if (w->on) {
        w->rate = 1.0f;
        w->time = prm->time;
    }
    if (w->rate > 0.0f) {
        register float tm REGPIN("$f2") = w->time; /* pinned to match */
        if (tm > 0.0f)
            w->rate -= *(float *)(gcGlobalVar + 0x190) / tm;
        else
            w->rate = 0.0f;
        {
            float r = w->rate;
            float t;

            if (!(r >= 0.0f))
                r = 0.0f;
            w->rate = r;
            t = r;
            ASM_BARRIER("" : : "f"(r));
            if (t > 0.0f) {
                tmp.q = IdentityQuaternion.q;
                slerpQd(&w->q, &w->q, &tmp, &tmp, t);
                vu0_quatMul(&ik->q[ik->idx], &w->q, &ik->q[ik->idx]);
                vu0_normalize4(&ik->q[ik->idx]);
                w->on = 0;
                return;
            }
        }
    }
    vu0_clear(&w->q);
    w->on = 0;
}

void updateAttackWaistIKWork(void *a, s128 *v)
{
    **(s128 **)(GetCharacterClass(a) + 0x1110) = *v;
}

int getSizeAttackIKWork(void)
{
    return 0x30;
}

void initAttackWaistIKWork(void *x, void *y, AimIKWork *w)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&w->a);
        vu0_store(EE_ADDR(o0, 0x0), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&w->a) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&w->b);
        vu0_store(EE_ADDR(o0, 0x0), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&w->b) : "memory");
#endif
    w->c = 0;
    w->d = 0;
    w->e = 1.0f;
}

void nico_attackIK_optBone(int *p)
{
    int buf[4] __attribute__((aligned(16)));
    GetMotionNodeQuaternionPos(B_001A5B30, buf, p[0], p[5], 0);
}
