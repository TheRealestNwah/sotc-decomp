#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Aim IK and its work. */
#include "port.h"
#include "vu0.h"
#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4 __attribute__((aligned(16)));

typedef struct { char pad[0x38]; int id; int pad3C; } Node;

typedef struct { char pad[0x30]; int id; char pad34[0xC]; } Node2;

typedef struct {
    char pad0[8];
    Node *nodes;
    char pad0C[0x18];
    Node2 *tab;
} Skel;

typedef struct {
    int obj;
    Vec4 *q;
    int b8;
    int bC;
    Skel *sk;
    int idx;
    unsigned int *h;
    char pad1C[0xB4 - 0x1C];
    int b4;
    int b8b;
} AimIK;

typedef struct {
    float yaw;
    float pitch;
    float speed;
    float time;
    unsigned int node;
} AimPrm;

typedef struct {
    Vec4 pos;
    Vec4 q;
    int on;
    float rate;
    float time;
} AimWork;

typedef struct {
    s128 a;
    s128 b;
    int c;
    int d;
    float e;
} AimIKWork;

extern char *GetCharacterClass(int);
extern void GetMotionMatrixOfTargetFromRoot(int, int, void *, void *, int, int, int);
extern void GetMotionNodeQuaternionPos(void *, void *, int, int, int);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetQuaternionByEulerYXZ(void *, float, float, float);
extern void getTurnAndPitchFromDir(void *, float *, float *);
extern float adjustAngleForLimit(float, float);
extern float adjustAnglePI(float);
extern void ExchangeLWQuaternion(void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern void SetQuaternionByAxisRotateV(void *, short, void *);
extern float iosGetACosfExact(float);
extern float getRatioFromInterp(float, float);
extern int DldSysUndefSymbol;
extern Vec4 IdentityQuaternion;
extern Vec4 YUnitVector;
extern char gcGlobalVar[];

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

static inline void quatToMatrix(void *out_, void *quat)
{
    register void *out REGPIN("$3") = out_; /* pinned to match */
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
                         : : "r"(out), "r"(quat) : "memory");
#endif
}

static inline void matInverse(void *dst_, void *src)
{
    register void *dst = dst_;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(src);
        EeReg r8 = {{0}};
        EeReg r9 = {{0}};
        EeReg r10 = {{0}};
        EeReg r11 = {{0}};
        EeReg r12 = {{0}};
        EeReg r13 = {{0}};
        EeReg r14 = {{0}};
        EeReg r15 = {{0}};
        vu0_load(24, EE_ADDR(o1, 0x30));
        vu0_sub(&VF(25), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(28), VU0_XYZ, VF(24), vu0_bc(VF(25), 0));
        vu0_sub(&VF(28), VU0_W, VF(28), VF(28));
        ee_load(&r8, EE_ADDR(o1, 0x0), 16);
        ee_load(&r9, EE_ADDR(o1, 0x10), 16);
        ee_load(&r10, EE_ADDR(o1, 0x20), 16);
        r11 = vu0_qmfc2(0);
        r12 = ee_pextlw(r9, r8);
        r13 = ee_pextuw(r9, r8);
        r14 = ee_pextlw(r11, r10);
        r15 = ee_pextuw(r11, r10);
        r8 = ee_pcpyld(r14, r12);
        r9 = ee_pcpyud(r12, r14);
        r10 = ee_pcpyld(r15, r13);
        r11 = ee_pcpyud(r13, r15);
        vu0_qmtc2(24, r8);
        vu0_qmtc2(25, r9);
        vu0_qmtc2(26, r10);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(24), vu0_bc(VF(28), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(25), vu0_bc(VF(28), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(28), 2));
        vu0_madd(&VF(29), VU0_XYZW, VF(0), vu0_bc(VF(28), 3));
        vu0_sub(&VF(29), VU0_W, VF(29), VF(29));
        vu0_add(&VF(29), VU0_W, VF(29), VF(0));
        vu0_store(EE_ADDR(o0, 0x0), 24);
        vu0_store(EE_ADDR(o0, 0x10), 25);
        vu0_store(EE_ADDR(o0, 0x20), 26);
        vu0_store(EE_ADDR(o0, 0x30), 29);
    }
#else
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

static inline void slerpQb(Vec4 *out, Vec4 *a, Vec4 *b, Vec4 *src, float t)
{
    float d;
    b->q = src->q;
    d = vu0_dot4(a, b);
    if (((union { float f; int i; })d).i < 0)
        vu0_mulBy4(b, -1.0f);
    vu0_lerp4(out, a, b, t);
    vu0_normalize4(out);
}

static inline int isActive(char *cc)
{
    char *p;
    int i;

    p = *(char **)(cc + 0x30C);
    if ((*(unsigned int *)(*(char **)(cc + 0x1C0) + 0x68) >> 1) & 1)
        return 1;
    for (i = 0; i < *(int *)(cc + 0x3FC); i++, p += 0x80) {
        char *o = *(char **)(p + 4);
        if (o != 0 && *(int *)(p + 0x44) != -2 && ((*(unsigned int *)(o + 0x68) >> 1) & 1))
            return 1;
    }
    return 0;
}

void nico_aimIK(AimIK *ik)
{
    Vec4 pad0[1];
    Vec4 q0, pos0, pos1, q1, qa, dir, dirZ, qe, qz, v;
    Vec4 inv[4];
    Vec4 m[4];
    Vec4 up, qb, qc, qd, qr, tmp;
    float yaw, pitch;
    AimPrm *prm;
    AimWork *w;
    char *tgt;
    char *cc;
    int obj;

    obj = ik->obj;
    prm = (AimPrm *)dldResolve(ik->h);
    cc = GetCharacterClass(obj);
    w = *(AimWork **)(GetCharacterClass(obj) + 0x1110);
    tgt = dldResolve(&prm->node);
    if (isActive(cc)) {
        GetMotionMatrixOfTargetFromRoot(ik->b8, ik->bC, ik->sk, ik->q, ik->b4, ik->b8b, ik->sk->nodes[ik->idx].id);
        GetMotionMatrixOfTargetFromRoot(ik->b8, ik->bC, ik->sk, ik->q, ik->b4, ik->b8b,
                ik->sk->tab[*(unsigned int *)(tgt + 8) & 0xFFFEFFFF].id);
        GetMotionNodeQuaternionPos(&q0, &pos0, obj, ik->sk->nodes[ik->idx].id, 1);
        GetMotionNodeQuaternionPos(&q1, &pos1, obj, *(int *)(tgt + 8), 1);
        vu0_axisZ(&dirZ, &q1);
        vu0_sub4(&dir, &w->pos, &pos1);
        vu0_normalize3(&dir, &dir);
        dir.f[3] = 1.0f;
        GetQuaternionByAxisDirZY(&qz, &dirZ, &YUnitVector);
        quatToMatrix(m, &qz);
        { void *pm = &m[3]; 
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(pm);
            vu0_store(EE_ADDR(o0, 0x0), 0);
        }
#else
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(pm));
#endif
 }
        {
            Vec4 *ip = inv;

            matInverse(ip, m);
            vu0_apply(&v, ip, &dir);
        }
        getTurnAndPitchFromDir(&v, &yaw, &pitch);
        yaw = adjustAngleForLimit(yaw, prm->yaw * 0.0174532925f);
        pitch = adjustAngleForLimit(pitch, prm->pitch * 0.0174532925f);
        GetQuaternionByEulerYXZ(&qe, pitch, yaw, 0.0f);
        vu0_axisZ(&v, &qe);
        vu0_apply(&dir, m, &v);
        ExchangeLWQuaternion(&q0, &q0);
        ExchangeLWQuaternion(&q1, &q1);
        vu0_axisY(&up, &q1);
        vu0_mulBy3(&dirZ, -1.0f);
        vu0_mulBy3(&dir, -1.0f);
        GetQuaternionByAxisDirZY(&qb, &dirZ, &up);
        GetQuaternionByAxisDirZY(&qc, &dir, &up);
        DivQuaternion(&qa, &qc, &qb);
        vu0_normalize4(&qa);
        DivQuaternion(&qd, &q1, &q0);
        vu0_quatMul(&qa, &qd, &qa);
        quatConj(&qd);
        vu0_quatMul(&qa, &qa, &qd);
        vu0_normalize4(&qa);
        DivQuaternion(&qr, &qa, &w->q);
        vu0_normalize4(&qr);
        SetQuaternionByAxisRotateV(&qr,
                (short)(int)(adjustAnglePI(2.0f * iosGetACosfExact(qr.f[3])) * 32768.0f / 3.1415926f), &qr);
        vu0_normalize4(&qr);
        {
            float r = getRatioFromInterp(2.0f * iosGetACosfExact(qr.f[3]) / (prm->speed * 0.0174532925f),
                    *(float *)(gcGlobalVar + 0x190));
            float h = 0.5f;
            if (r > h)
                r = h;
            slerpQ(&tmp, &w->q, &qa, &w->q, r);
        }
        vu0_quatMul(&ik->q[ik->idx], &w->q, &ik->q[ik->idx]);
        vu0_normalize4(&ik->q[ik->idx]);
        w->on = 1;
        return;
    }
    if (w->on != 0) {
        w->rate = 1.0f;
        w->time = prm->time;
    }
    if (w->rate > 0.0f) {
        register float tm REGPIN("$f2") = w->time; /* pinned to match */
        if (tm > 0.0f)
            w->rate = w->rate - *(float *)(gcGlobalVar + 0x190) / tm;
        else
            w->rate = 0.0f;
        {
            float r2 = w->rate;
            float t;

            if (!(r2 >= 0.0f))
                r2 = 0.0f;
            w->rate = r2;
            t = r2;
            ASM_BARRIER("" : : "f"(r2));
            if (t > 0.0f) {
                *(s128 *)&tmp = IdentityQuaternion.q;
                slerpQb(&w->q, &w->q, &tmp, &tmp, t);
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

void updateAimIKWork(void *a, s128 *v)
{
    **(s128 **)(GetCharacterClass(a) + 0x1110) = *v;
}

int getAimIKWork(void *actor)
{
    return (*(int *)((char *)(GetCharacterClass(actor)) + 0x1110));
}

int getSizeAimIKWork(void)
{
    return 0x30;
}

void initAimIKWork(void *x, void *y, AimIKWork *w)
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
