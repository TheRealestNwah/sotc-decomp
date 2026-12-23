#include "kernel/sincos_pair.h"
#include "port.h"
#include "vu0.h"
#include "kernel/quaternion.h"
#ifdef TARGET_PC
#include "port.h"
#include "vu0_regs.h"
#include "vu0.h"
#endif

typedef float Vec4[4] __attribute__((aligned(16)));

extern Vec4 XUnitVector;
extern Vec4 YUnitVector;
extern Vec4 YUnitVectorInv;
extern Vec4 ZUnitVector;
/* A separate reference keeps ee-gcc from reusing the first Z address in the axis builders. */
extern Vec4 ZUnitVector2 __asm__("ZUnitVector");

extern int D_000409B0;
extern s128 B_00054800[];

extern float iosGetACosfExact(float);
extern float iosGetASinfExact(float);
extern float iosGetATan2fExact(float, float);
extern float iosGetTableCos(short);
extern float iosGetTableSin(short);
extern void iosGetArbitraryUpVectorElement(float *, float *);
extern void iosGetSinCosf(float *, float);
extern void iosGetStabXYVector(int *, int *);
extern void iosGetStabXZVector(int *, int *);
extern void iosGetStabYZVector(int *, int *);
extern void iosInverseMatrix(float *, float *);
extern void iosMulCurrentMatrixR(void *);
extern void iosTransposeMatrix(float *, float *);

static inline void scaleQ(float *o, float *v, float k)
{
#ifdef TARGET_PC
    vu0_scale4(o, v, k);
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : "+r"(v) : "r"(o), "r"(k) : "memory");
#endif
}

void GetDifferencialQuaternionWithNoRegularize(float *out, float *a, float *b, float *up)
{
    struct { Vec4 t0; Vec4 t1; } L;
    float d;
    float *t1, *p0, *p1;

    d = vu0_dot3(a, b);
    if (d >= 1.0f) {
        vu0_clear(out);
        return;
    }
    t1 = L.t1;
    if (d <= -1.0f) {
        float w, s;
        vu0_normalize3(L.t0, up);
        /* Keep the axis copy ahead of the half-angle square roots. */
        {
            register float *axis REGPIN("$2") = L.t0;
            ASM_BARRIER_VOLATILE("" : "+r"(axis) : "f"(0.0f));
            w = vu0_sqrt(0.0f);
            s = vu0_sqrt(1.0f);
            scaleQ(out, axis, s);
        }

        out[3] = w;
        return;
    }
    vu0_cross(L.t0, a, b);
    p1 = t1;
    p0 = L.t0;

    if (d < 0.0f) {
        float m;
        m = vu0_lengthSq3(p0);
        if (m == 0.0f) {
            register float w REGPIN("$f1");
            register float s REGPIN("$f0");
            vu0_normalize3(p1, up);
            {
                register float *axis REGPIN("$2") = p1;
                ASM_BARRIER_VOLATILE("" : "+r"(axis));
                w = vu0_sqrt(0.0f);
                s = vu0_sqrt(1.0f);
                /* This path keeps the scalar component in $f1. */
                ASM_BARRIER("" : "+f"(w), "+f"(s));
                scaleQ(out, axis, s);
            }
            out[3] = w;
            return;
        }
    }
    {
        float p = d + 1.0f;
        float r, h;
        p = vu0_sqrt(p);
        h = 0.70710677f;
        r = h / p;
        p1 = p0;
        vu0_scale3(out, p1, r);
        out[3] = p * h;
    }
    vu0_normalize4(out);
}

static int D_000409B8[3] = {1, 2, 0};

static void func_0000DD30(float *q, float m[4][4])
{
    float tr;
    float s;
    float r;
    int i;
    int j;
    int k;
    tr = (m[0][0] + m[1][1]) + m[2][2];
    if (tr > 0.0f) {
        s = vu0_sqrt(tr + 1.0f);
        q[3] = s * 0.5f;
        r = 0.5f / s;
        q[0] = (m[1][2] - m[2][1]) * r;
        q[1] = (m[2][0] - m[0][2]) * r;
        q[2] = (m[0][1] - m[1][0]) * r;
    } else {
        i = 0;
        if (m[0][0] < m[1][1]) {
            i = 1;
        }
        if (m[i][i] < m[2][2]) {
            i = 2;
        }
        j = D_000409B8[i];
        k = D_000409B8[j];
        s = vu0_sqrt((m[i][i] - (m[j][j] + m[k][k])) + 1.0f);
        q[i] = s * 0.5f;
        r = (s != 0.0f) ? 0.5f / s : 0.0f;
        q[3] = (m[j][k] - m[k][j]) * r;
        q[j] = (m[i][j] + m[j][i]) * r;
        q[k] = (m[i][k] + m[k][i]) * r;
    }
}

static inline void quatMul(float *q, float *r)
{
#ifdef TARGET_PC
    vu0_quatMul(q, q, r);
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(q), "r"(r) : "memory");
#endif
}

void GetEulerYXZFromQuaternion(float *out, float *q)
{
    struct { Vec4 a; Vec4 b; Vec4 c; Vec4 mat[4]; Vec4 r; Vec4 t0; Vec4 t1; Vec4 t2; } L;
    float *rp, *ax, *p1, *p2, *m2, *t0p;
    int changed;
    float zero;
    float x;
    float y;

    vu0_axisZ(L.a, q);
    ax = L.c;
    vu0_axisY(ax, q);
    iosGetStabXZVector((int *)L.b, (int *)L.a);
    zero = 0.0f;
    out[1] = iosGetATan2fExact(L.b[0], L.b[2]);
    x = -iosGetASinfExact(L.a[1]);
    y = out[1];
    out[0] = x;
    t0p = L.t0;
    rp = L.r;
    changed = 0;
    vu0_clear(rp);
    if (y != zero) {
        { short a0 = (short)(y * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(L.t0, -a0, YUnitVector); }
        quatMul(L.r, t0p);
        changed = 1;
    }
    if (x != zero) {
        p1 = L.t1;
        ASM_BARRIER("" : "+r"(p1));
        { short a1 = (short)(x * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(p1, -a1, XUnitVector); }
        p2 = L.t1;
        ASM_BARRIER("" : "+r"(p2));
        quatMul(L.r, p2);
        changed = 1;
    }
    if (changed) {
        vu0_normalize4(L.r);
    }
#ifdef TARGET_PC
    vu0_load(11, L.r);
    vu0_sub(&VF(5), VU0_X, VF(0), vu0_bc(VF(0), 3));
    vu0_mul(&VF(11), VU0_XYZ, VF(11), vu0_bc(VF(5), 0));
    vu0_store(L.r, 11);
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(L.r) : "memory");
#endif
    { register float *m1p REGPIN("$3");
    float *tt = L.mat[0]; ASM_BARRIER("" : "+r"(tt)); m1p = tt;
    ASM_BARRIER("" : "+r"(m1p));
    vu0_quatToRotation(m1p, L.r); }
    { register float *m3 REGPIN("$2") = L.mat[3];
    vu0_clear(m3); }
    { register float *m2p REGPIN("$3");
    float *t2 = L.mat[0]; ASM_BARRIER("" : "+r"(t2)); m2p = t2;
    ASM_BARRIER("" : "+r"(m2p)); m2 = m2p; }
#ifdef TARGET_PC
    vu0_apply(ax, m2, ax);
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%0)\n"
                         "lqc2 vf15, 0x10(%0)\n"
                         "lqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf17, 0x30(%0)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%1)\n"
                         : : "r"(m2), "r"(ax) : "memory");
#endif
    out[2] = -iosGetATan2fExact(L.c[0], L.c[1]);
    ((int *)out)[3] = 0;
}

void GetEulerZXYFromQuaternion(float *out, float *q)
{
    struct { Vec4 a; Vec4 b; Vec4 c; Vec4 mat[4]; Vec4 r; Vec4 t0; Vec4 t1; Vec4 t2; } L;
    float *rp, *ax, *p1, *p2, *m1, *m2, *t0p;
    int changed;
    float zero;
    float x;
    float y;

    vu0_axisY(L.a, q);
    ax = L.c;
    vu0_axisZ(ax, q);
    iosGetStabXYVector((int *)L.b, (int *)L.a);
    zero = 0.0f;
    out[2] = iosGetATan2fExact(-L.b[0], L.b[1]);
    y = iosGetASinfExact(L.a[2]);
    out[0] = y;
    x = out[2];
    t0p = L.t0;
    rp = L.r;
    changed = 0;
    vu0_clear(rp);
    if (x != zero) {
        { short a0 = (short)(x * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(L.t0, -a0, ZUnitVector); }
        quatMul(L.r, t0p);
        changed = 1;
    }
    if (y != zero) {
        p1 = L.t1;
        ASM_BARRIER("" : "+r"(p1));
        { short a1 = (short)(y * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(p1, -a1, XUnitVector); }
        p2 = L.t1;
        ASM_BARRIER("" : "+r"(p2));
        quatMul(L.r, p2);
        changed = 1;
    }
    if (changed) {
        vu0_normalize4(L.r);
    }
#ifdef TARGET_PC
    vu0_load(11, L.r);
    vu0_sub(&VF(5), VU0_X, VF(0), vu0_bc(VF(0), 3));
    vu0_mul(&VF(11), VU0_XYZ, VF(11), vu0_bc(VF(5), 0));
    vu0_store(L.r, 11);
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(L.r) : "memory");
#endif
    m1 = L.mat[0];
    ASM_BARRIER("" : "+r"(m1));
    vu0_quatToRotation(m1, L.r);
    vu0_clear(L.mat[3]);
    m2 = L.mat[0];
    ASM_BARRIER("" : "+r"(m2));
#ifdef TARGET_PC
    vu0_apply(ax, m2, ax);
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%0)\n"
                         "lqc2 vf15, 0x10(%0)\n"
                         "lqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf17, 0x30(%0)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%1)\n"
                         : : "r"(m2), "r"(ax) : "memory");
#endif
    out[1] = iosGetATan2fExact(L.c[0], L.c[2]);
    ((int *)out)[3] = 0;
}

void GetEulerXYZFromQuaternion(float *out, float *q)
{
    struct { Vec4 a; Vec4 b; Vec4 c; Vec4 mat[4]; Vec4 r; Vec4 t0; Vec4 t1; Vec4 t2; } L;
    float *rp, *ax, *p1, *p2, *m1, *m2, *t0p;
    int changed;
    float zero;
    float x;
    float y;

    vu0_axisZ(L.a, q);
    ax = L.c;
    vu0_axisX(ax, q);
    iosGetStabYZVector((int *)L.b, (int *)L.a);
    zero = 0.0f;
    out[0] = -iosGetATan2fExact(L.b[1], L.b[2]);
    y = iosGetASinfExact(L.a[0]);
    out[1] = y;
    x = out[0];
    t0p = L.t0;
    rp = L.r;
    changed = 0;
    vu0_clear(rp);
    if (x != zero) {
        { short a0 = (short)(x * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(L.t0, -a0, XUnitVector); }
        quatMul(L.r, t0p);
        changed = 1;
    }
    if (y != zero) {
        p1 = L.t1;
        ASM_BARRIER("" : "+r"(p1));
        { short a1 = (short)(y * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(p1, -a1, YUnitVector); }
        p2 = L.t1;
        ASM_BARRIER("" : "+r"(p2));
        quatMul(L.r, p2);
        changed = 1;
    }
    if (changed) {
        vu0_normalize4(L.r);
    }
#ifdef TARGET_PC
    vu0_load(11, L.r);
    vu0_sub(&VF(5), VU0_X, VF(0), vu0_bc(VF(0), 3));
    vu0_mul(&VF(11), VU0_XYZ, VF(11), vu0_bc(VF(5), 0));
    vu0_store(L.r, 11);
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(L.r) : "memory");
#endif
    m1 = L.mat[0];
    ASM_BARRIER("" : "+r"(m1));
    vu0_quatToRotation(m1, L.r);
    vu0_clear(L.mat[3]);
    m2 = L.mat[0];
    ASM_BARRIER("" : "+r"(m2));
#ifdef TARGET_PC
    vu0_apply(ax, m2, ax);
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%0)\n"
                         "lqc2 vf15, 0x10(%0)\n"
                         "lqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf17, 0x30(%0)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%1)\n"
                         : : "r"(m2), "r"(ax) : "memory");
#endif
    out[2] = iosGetATan2fExact(L.c[1], L.c[0]);
    ((int *)out)[3] = 0;
}

int GetRotLimitationQuaternion(float *out_, float *q, float *lim)
{
    register float *out REGPIN("$16") = out_;
    struct { Vec4 e; Vec4 t0; Vec4 t1; Vec4 t2; } L;
    int changed = 0;
    int used;
    float *p0;
    float x, y, z, tx, ty, tz;

    GetEulerYXZFromQuaternion(L.e, q);
#define CLAMP(k) \
    if (L.e[k] < 0.0f ? lim[k] < -L.e[k] : lim[k] < L.e[k]) { \
        if (0.0f < L.e[k]) \
            L.e[k] = lim[k]; \
        else \
            L.e[k] = -lim[k]; \
        changed = 1; \
    }
    CLAMP(0)
    CLAMP(1)
    CLAMP(2)
    x = L.e[0];
    y = L.e[1];
    z = L.e[2];
    p0 = L.t0;
    used = 0;
    vu0_clear(out);
    if (y != 0.0f) {
        short a = (short)(y * 32768.0f / 3.14159274f);
        SetQuaternionByAxisRotateVWithNoRegularize(p0, -a, YUnitVector);
        quatMul(out, p0);
        used = 1;
    }
    if (x != 0.0f) {
        short a = (short)(x * 32768.0f / 3.14159274f);
        register float *axis REGPIN("$6") = XUnitVector;
        float *dst = L.t1;
        /* Keep the call destination separate from the subsequent multiply operand. */
        ASM_BARRIER("" : "+r"(dst) : "r"(axis));
        SetQuaternionByAxisRotateVWithNoRegularize(dst, -a, axis);
        quatMul(out, L.t1);
        used = 1;
    }
    if (z != 0.0f) {
        short a = (short)(z * 32768.0f / 3.14159274f);
        register float *axis REGPIN("$6") = ZUnitVector;
        float *dst = L.t2;
        ASM_BARRIER("" : "+r"(dst) : "r"(axis));
        SetQuaternionByAxisRotateVWithNoRegularize(dst, -a, axis);
        quatMul(out, L.t2);
        used = 1;
    }
    if (used) {
        vu0_normalize4(out);
    }
    return changed;
}

#undef CLAMP

static inline void fullMatFromQuat(float *mat_, float *q)
{
    register float *mat REGPIN("$2") = mat_;

#ifdef TARGET_PC
    vu0_quatToRotation(mat, q);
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
                         : "+r"(mat) : "r"(q) : "memory");
#endif
#ifdef TARGET_PC
    vu0_store((char *)mat + 0x30, 0);
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"((char *)mat + 0x30) : "memory");
#endif
}

void GetLimitationQuaternionWithBaseAxis(float *out, float *q, float *axis, float limit)
{
    struct { Vec4 mat[4]; Vec4 t; Vec4 diff; Vec4 up; Vec4 sc; Vec4 r; Vec4 neg; Vec4 sc2; } L;
    float a, tw;
    float *m, *tp, *upp, *dp, *dq, *p0, *p1, *p2;

    m = L.mat[0];
    fullMatFromQuat(m, q);
    tp = L.t;
    vu0_apply(tp, L.mat[0], axis);
    upp = L.up;
    iosGetArbitraryUpVectorElement(upp, axis);
    dp = L.diff;
    GetDifferencialQuaternionWithNoRegularize(dp, tp, axis, upp);
    dq = dp;
    a = iosGetACosfExact(L.diff[3]);
    tw = a + a;
    if (tw < 0.0f ? limit < -tw : limit < tw) {
        iosGetSinCosf(L.sc, (tw < 0.0f ? -limit : limit) * 0.5f);
        vu0_normalize3(out, dq);
        vu0_mulBy3(out, L.sc[1]);
        out[3] = L.sc[0];
    } else {
        *(s128 *)out = *(s128 *)L.diff;
    }
    vu0_quatConj(L.neg, L.diff);
    p1 = L.r;
    vu0_quatMul(p1, L.neg, q);
    p0 = p1;
    ASM_BARRIER("" : "+r"(p0));
    p2 = p1;
    a = iosGetACosfExact(L.r[3]);
    tw = a + a;
    if (tw < 0.0f ? limit < -tw : limit < tw) {
        iosGetSinCosf(L.sc2, (tw < 0.0f ? -limit : limit) * 0.5f);
        vu0_normalize3(p0, p2);
        vu0_mulBy3(p0, L.sc2[1]);
        L.r[3] = L.sc2[0];
    }
    quatMul(out, p1);
}

s128 *GetCurrentQuaternion(void)
{
    return &B_00054800[D_000409B0];
}

void *GetLastQuaternion(void)
{
    return B_00054800 + D_000409B0 - 1;
}

void MultiCurrentQuaternion(s128 *q)
{
    s128 *c = &B_00054800[D_000409B0];

#ifdef TARGET_PC
    vu0_quatMul(c, c, q);
#else
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf11, 0(%0)\n"
                         "lqc2 vf12, 0(%1)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0(%0)\n"
                         ".set reorder\n"
                         : : "r"(c), "r"(q) : "memory");
#endif
}

void MultiCurrentQuaternionL(s128 *q)
{
    s128 *c = &B_00054800[D_000409B0];

#ifdef TARGET_PC
    vu0_quatMul(c, q, c);
#else
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf11, 0(%1)\n"
                         "lqc2 vf12, 0(%0)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0(%0)\n"
                         ".set reorder\n"
                         : : "r"(c), "r"(q) : "memory");
#endif
}

void InvertCurrentQuaternion(void)
{
    s128 *c = &B_00054800[D_000409B0];

#ifdef TARGET_PC
    vu0_load(11, c);
    vu0_sub(&VF(5), VU0_X, VF(0), vu0_bc(VF(0), 3));
    vu0_mul(&VF(11), VU0_XYZ, VF(11), vu0_bc(VF(5), 0));
    vu0_store(c, 11);
#else
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf11, 0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0(%0)\n"
                         ".set reorder\n"
                         : : "r"(c) : "memory");
#endif
}

void SetCurrentQuaternion(s128 *arg0)
{
    B_00054800[D_000409B0] = *arg0;
}

/* Rotates the current quaternion by -angle about the X axis. */
void RotCurrentQuaternionX(short angle)
{
    float r[4] __attribute__((aligned(16)));
    s128 *c = &B_00054800[D_000409B0];

    SetQuaternionByAxisRotateVWithNoRegularize(r, -angle, XUnitVector);
    vu0_quatMul(c, c, r);
}

/* Rotates the current quaternion by -angle about the Y axis. */
void RotCurrentQuaternionY(short angle)
{
    float r[4] __attribute__((aligned(16)));
    s128 *c = &B_00054800[D_000409B0];

    SetQuaternionByAxisRotateVWithNoRegularize(r, -angle, YUnitVector);
    vu0_quatMul(c, c, r);
}

/* Rotates the current quaternion by -angle about the Z axis. */
void RotCurrentQuaternionZ(short angle)
{
    float r[4] __attribute__((aligned(16)));
    s128 *c = &B_00054800[D_000409B0];

    SetQuaternionByAxisRotateVWithNoRegularize(r, -angle, ZUnitVector);
    vu0_quatMul(c, c, r);
}

void PushQuaternion(void)
{
    int *p = &D_000409B0;
    if (*p < 0)
        InitQuaternionDrive();
    if (++*p >= 0x40)
        *p = 0x3F;
    B_00054800[*p] = *(&B_00054800[*p] - 1);
}

void PushQuaternionWithNoCopy(void)
{
    if (D_000409B0 < 0) {
        InitQuaternionDrive();
    }
    D_000409B0++;
    if (D_000409B0 >= 0x40) {
        D_000409B0 = 0x3F;
    }
}

void PopQuaternion(void)
{
    int *p = &D_000409B0;
    int n = *p - 1;

    if (n < 0) {
        n = 0;
    }
    *p = n;
}

void InitQuaternionDrive(void)
{
    D_000409B0 = 0;
    vu0_clear(B_00054800);
}

void SetQuaternionByAxisRotate(void *q, short angle, float x, float y, float z)
{
    float v[4];
    s128 axis;

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 0.0f;
    vu0_normalize3(&axis, v);
    SetQuaternionByAxisRotateVWithNoRegularize(q, angle, (float *)&axis);
}

void SetQuaternionByAxisRotateWithNoRegularize(float *q, int a, float x, float y, float z)
{
    float v[4] __attribute__((aligned(16)));
    float *p = v;
    int h = (short)a >> 1;
    v[0] = x;
    v[1] = y;
    v[2] = z;
    ((int *)v)[3] = 0;
    vu0_scale4(q, p, iosGetTableSin(h));
    q[3] = iosGetTableCos(h);
}

void SetQuaternionByAxisRotateV(void *q, short angle, float *axis)
{
    float n[4] __attribute__((aligned(16)));
    vu0_normalize3(n, axis);
    SetQuaternionByAxisRotateVWithNoRegularize(q, angle, n);
}

void SetQuaternionByAxisRotateVExact(void *q, float *axis, float angle)
{
    float n[4] __attribute__((aligned(16)));
    vu0_normalize3(n, axis);
    SetQuaternionByAxisRotateVWithNoRegularizeRadian(q, n, angle);
}

void SetQuaternionByAxisRotateVWithNoRegularize(float *q, short a, float *axis)
{
    short h = a >> 1;
    float s = iosGetTableSin(h);
    vu0_scale4(q, axis, s);
    q[3] = iosGetTableCos(h);
}

void DivQuaternion(float *out, float *a, float *b)
{
    float c[4] __attribute__((aligned(16)));
    vu0_quatConj(c, b);
    vu0_quatMul(out, c, a);
}

void GetInverseMatrixFromQuaternionPos(float *inverse, float *quat, float *pos)
{
    Quaternion matrix[4];
    float *out = matrix[0].f;
    vu0_quatToRotation(out, quat);
    vu0_setTrans(out, pos);
    iosInverseMatrix(inverse, matrix[0].f);
}

void MultiMatrixByQuaternion(float *quat)
{
    Quaternion matrix[4];
    float *out = matrix[0].f;
#ifdef TARGET_PC
    vu0_quatToRotation(out, quat);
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
        : : "r"(quat), "r"(out));
#endif
    out += 12;
    vu0_clear(out);
    iosMulCurrentMatrixR(matrix[0].f);
}

void GetMirrorQuaternion(Quaternion *out, Quaternion *in, unsigned int mode)
{
    out->q = in->q;
    switch (mode) {
    case 0: out->f[0] = -out->f[0]; break;
    case 1: out->f[1] = -out->f[1]; break;
    case 2: out->f[2] = -out->f[2]; break;
    case 4: out->f[0] = -out->f[0]; out->f[1] = -out->f[1]; break;
    case 3: out->f[0] = -out->f[0]; out->f[2] = -out->f[2]; break;
    case 5: out->f[1] = -out->f[1]; out->f[2] = -out->f[2]; break;
    case 6:
    default: out->f[0] = -out->f[0]; out->f[1] = -out->f[1]; out->f[2] = -out->f[2]; break;
    }
}

void RotQuaternionXExact(float *out, float *source, float angle)
{
    Quaternion rotation;
    float sc[SINCOS_PAIR];
    float *local = rotation.f;
    float *axis = XUnitVector;
    iosGetSinCosf(sc, -angle * 0.5f);
    vu0_scale4(local, axis, sc[1]);
    local[3] = sc[0];
    vu0_quatMul(out, source, rotation.f);
}

void RotQuaternionYExact(float *out, float *source, float angle)
{
    Quaternion rotation;
    float sc[SINCOS_PAIR];
    float *local = rotation.f;
    float *axis = YUnitVector;
    iosGetSinCosf(sc, -angle * 0.5f);
    vu0_scale4(local, axis, sc[1]);
    local[3] = sc[0];
    vu0_quatMul(out, source, rotation.f);
}

void RotQuaternionZExact(float *out, float *source, float angle)
{
    Quaternion rotation;
    float sc[SINCOS_PAIR];
    float *local = rotation.f;
    float *axis = ZUnitVector;
    iosGetSinCosf(sc, -angle * 0.5f);
    vu0_scale4(local, axis, sc[1]);
    local[3] = sc[0];
    vu0_quatMul(out, source, rotation.f);
}

void GetQuaternionFromMatrix(float *q, float *m)
{
    Vec4 t[4];

    iosTransposeMatrix(t[0], m);
    func_0000DD30(q, t);
}

void CopyMultiQuaternion(s128 *dst, s128 *src, int n)
{
    int i;
    for (i = 0; i < n; i++)
        dst[i] = src[i];
}

/* Each stack pointer goes through asm("" : "+r"(p)) and the ZUnitVector argument is pinned to $a2, so the argument setup matches the original order. */
void GetQuaternionByAxisDirZY(float *out, float *dir, float *v)
{
    struct { Vec4 mat[4]; Vec4 t; Vec4 neg; Vec4 rot; } L;
    short ang;
    float *m, *n, *r1, *r2;

    GetDifferencialQuaternionWithNoRegularize(out, dir, ZUnitVector, YUnitVector);
    n = L.neg;
    ASM_BARRIER("" : "+r"(n));
    vu0_quatConj(n, out);
    m = L.mat[0];
    ASM_BARRIER("" : "+r"(m));
    vu0_quatToRotation(m, n);
    vu0_clear((char *)m + 0x30);
    vu0_apply(L.t, L.mat, v);
    L.t[2] = 0;
    vu0_unit3(L.t);
    ang = (short)(iosGetATan2fExact(L.t[0], L.t[1]) * 32768.0f / 3.14159274f);
    {
        register float *zv REGPIN("$6") = ZUnitVector2;
        r1 = L.rot;
        ASM_BARRIER("" : "+r"(r1) : "r"(zv));
        SetQuaternionByAxisRotateVWithNoRegularize(r1, ang, zv);
    }
    r2 = L.rot;
    ASM_BARRIER("" : "+r"(r2));
#ifdef TARGET_PC
    vu0_quatMul(out, out, r2);
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(out), "r"(r2) : "memory");
#endif
}

void GetQuaternionByAxisDirZYExact(float *out, float *dir, float *v)
{
    struct { Vec4 mat[4]; Vec4 t; Vec4 neg; Vec4 rot; Vec4 sc; } L;
    float *m, *n, *r2;
    register float *zp REGPIN("$18");
    register float *r1 REGPIN("$17");

    GetDifferencialQuaternionWithNoRegularize(out, dir, ZUnitVector2, YUnitVector);
    vu0_normalize4(out);
    n = L.neg;
    ASM_BARRIER("" : "+r"(n));
    vu0_quatConj(n, out);
    m = L.mat[0];
    ASM_BARRIER("" : "+r"(m));
    vu0_quatToRotation(m, n);
    vu0_clear((char *)m + 0x30);
    vu0_apply(L.t, L.mat, v);
    L.t[2] = 0;
    vu0_unit3(L.t);
    zp = ZUnitVector;
    {
        float a = iosGetATan2fExact(L.t[0], L.t[1]);
        r1 = L.rot;
        iosGetSinCosf(L.sc, a * 0.5f);
    }
#ifdef TARGET_PC
    vu0_scale4(r1, zp, L.sc[1]);
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(zp), "r"(L.sc[1]), "r"(r1) : "memory");
#endif
    L.rot[3] = L.sc[0];
#ifdef TARGET_PC
    vu0_quatMul(out, out, r1);
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(out), "r"(r1) : "memory");
#endif
    vu0_normalize4(out);
}

/* Each stack pointer goes through asm("" : "+r"(p)) and the ZUnitVector argument is pinned to $a2, so the argument setup matches the original order. */
void GetQuaternionByAxisDirZX(float *out, float *dir, float *v)
{
    struct { Vec4 mat[4]; Vec4 t; Vec4 neg; Vec4 rot; } L;
    short ang;
    float *m, *n, *r1, *r2;

    GetDifferencialQuaternionWithNoRegularize(out, dir, ZUnitVector, XUnitVector);
    n = L.neg;
    ASM_BARRIER("" : "+r"(n));
    vu0_quatConj(n, out);
    m = L.mat[0];
    ASM_BARRIER("" : "+r"(m));
    vu0_quatToRotation(m, n);
    vu0_clear((char *)m + 0x30);
    vu0_apply(L.t, L.mat, v);
    L.t[2] = 0;
    vu0_unit3(L.t);
    ang = (short)(iosGetATan2fExact(L.t[1], L.t[0]) * 32768.0f / 3.14159274f);
    {
        register float *zv REGPIN("$6") = ZUnitVector2;
        r1 = L.rot;
        ASM_BARRIER("" : "+r"(r1) : "r"(zv));
        SetQuaternionByAxisRotateVWithNoRegularize(r1, -ang, zv);
    }
    r2 = L.rot;
    ASM_BARRIER("" : "+r"(r2));
#ifdef TARGET_PC
    vu0_quatMul(out, out, r2);
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(out), "r"(r2) : "memory");
#endif
}

void SetQuaternionByCosineAxisRotateVWithNoRegularize(float *q, float *axis, float c)
{
    float w = vu0_sqrt((c + 1.0f) * 0.5f);
    float s = vu0_sqrt((1.0f - c) * 0.5f);

#ifdef TARGET_PC
    vu0_scale4(q, axis, s);
#else
    __asm__ __volatile__("mfc1 $2, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(q), "r"(axis), "f"(s) : "$2", "memory");
#endif
    q[3] = w;
}

void SetQuaternionByAxisRotateVWithNoRegularizeRadian(float *q, float *axis, float a)
{
    float sc[SINCOS_PAIR];
    iosGetSinCosf(sc, a * 0.5f);
    vu0_scale4(q, axis, sc[1]);
    q[3] = sc[0];
}

static inline void quatFromCosineAxis(float *q, float *axis, float c)
{
    float w = vu0_sqrt((c + 1.0f) * 0.5f);
    float s = vu0_sqrt((1.0f - c) * 0.5f);
    vu0_scale4(q, axis, s);
    q[3] = w;
}

void GetYRotQuaternionFromDir(float *q, float *dir)
{
    float *axis;
    if (dir[0] < 0.0f) axis = YUnitVector;
    else axis = YUnitVectorInv;
    quatFromCosineAxis(q, axis, dir[2]);
}

void GetStabYRotQuaternion(float *out, float *q)
{
    Vec4 diff;
    Vec4 axis;

    ASM_BARRIER_VOLATILE("" : : "r"(out));

    vu0_axisY(axis, q);
    GetDifferencialQuaternionWithNoRegularize(diff, YUnitVector, axis, ZUnitVector);
    vu0_quatMul(out, diff, q);
    vu0_normalize4(out);
}

void StabilizeToYRotQuaternion(float *q)
{
    Vec4 diff;
    Vec4 axis;

    vu0_axisY(axis, q);
    GetDifferencialQuaternionWithNoRegularize(diff, YUnitVector, axis, ZUnitVector);
    vu0_quatMul(q, diff, q);
    vu0_normalize4(q);
}

void GetQuaternionByEulerYXZ(float *q, float x, float y, float z)
{
    Vec4 t[3];
    short sy;
    short sx;
    short sz;
    int changed = 0;

    vu0_clear(q);
    if (y != 0.0f) {
        {
            float *a = t[0];
            sy = (short)(y * 32768.0f / 3.14159274f);
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sy, YUnitVector);
            ASM_BARRIER("" : "+r"(a));
        }
        quatMul(q, t[0]);
        changed = 1;
    }
    if (x != 0.0f) {
        {
            float *a = t[1];
            sx = (short)(x * 32768.0f / 3.14159274f);
            ASM_BARRIER("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sx, XUnitVector);
        }
        quatMul(q, t[1]);
        changed = 1;
    }
    if (z != 0.0f) {
        {
            float *a = t[2];
            sz = (short)(z * 32768.0f / 3.14159274f);
            ASM_BARRIER("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sz, ZUnitVector);
        }
        quatMul(q, t[2]);
        changed = 1;
    }
    if (changed) {
        vu0_normalize4(q);
    }
}

static inline void rotAxis(float *q, float angle, float *axis, float *rot, float *sc)
{
    iosGetSinCosf(sc, -angle * 0.5f);
    vu0_scale4(rot, axis, sc[1]);
    rot[3] = sc[0];
    quatMul(q, rot);
}

static inline void rotAxis0(float *q, float angle, float *axis, float *rot, float *sc)
{
    iosGetSinCosf(sc, -angle * 0.5f);
    vu0_scale4(rot, axis, sc[1]);
    rot[3] = sc[0];
    quatMul(q, (float *)((char *)sc - 0x10));
}

void GetQuaternionByEulerYXZExact(float *q, float x, float y, float z)
{
    struct { Quaternion r0; float s0[4] __attribute__((aligned(16))); Quaternion r1; float s1[4] __attribute__((aligned(16))); Quaternion r2; float s2[4] __attribute__((aligned(16))); } B;
    int changed = 0;
    vu0_clear(q);
    if (y != 0.0f) {
        rotAxis0(q, y, YUnitVector, B.r0.f, B.s0);
        changed = 1;
    }
    if (x != 0.0f) {
        rotAxis(q, x, XUnitVector, B.r1.f, B.s1);
        changed = 1;
    }
    if (z != 0.0f) {
        rotAxis(q, z, ZUnitVector, B.r2.f, B.s2);
        changed = 1;
    }
    if (changed) {
        vu0_normalize4(q);
    }
}

void GetEulerYXZFromQuaternionZHalfPI(float *euler, void *quat)
{
    float z;

    GetEulerYXZFromQuaternion(euler, quat);
    z = euler[2];
    if (z < 0.0f) {
        if (!(z < -1.5707963f)) {
            return;
        }
    } else if (!(1.5707963f < z)) {
        return;
    }
    if (euler[1] < 0.0f) {
        euler[1] = euler[1] + 3.1415926f;
    } else {
        euler[1] = euler[1] - 3.1415926f;
    }
    if (0.0f < euler[0]) {
        euler[0] = 3.1415926f - euler[0];
    } else {
        euler[0] = -3.1415926f - euler[0];
    }
    if (0.0f < z) {
        euler[2] = z - 3.1415926f;
    } else {
        euler[2] = z + 3.1415926f;
    }
}

void GetQuaternionByEulerZXY(float *q, float x, float y, float z)
{
    Vec4 t[3];
    short sz;
    short sx;
    short sy;
    int changed = 0;

    vu0_clear(q);
    if (z != 0.0f) {
        {
            float *a = t[0];
            sz = (short)(z * 32768.0f / 3.14159274f);
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sz, ZUnitVector);
            ASM_BARRIER("" : "+r"(a));
        }
        quatMul(q, t[0]);
        changed = 1;
    }
    if (x != 0.0f) {
        {
            float *a = t[1];
            sx = (short)(x * 32768.0f / 3.14159274f);
            ASM_BARRIER("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sx, XUnitVector);
        }
        quatMul(q, t[1]);
        changed = 1;
    }
    if (y != 0.0f) {
        {
            float *a = t[2];
            sy = (short)(y * 32768.0f / 3.14159274f);
            ASM_BARRIER("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sy, YUnitVector);
        }
        quatMul(q, t[2]);
        changed = 1;
    }
    if (changed) {
        vu0_normalize4(q);
    }
}

void GetQuaternionByEulerZXYExact(float *q, float x, float y, float z)
{
    struct { Quaternion r0; float s0[4] __attribute__((aligned(16))); Quaternion r1; float s1[4] __attribute__((aligned(16))); Quaternion r2; float s2[4] __attribute__((aligned(16))); } B;
    int changed = 0;
    vu0_clear(q);
    if (z != 0.0f) {
        rotAxis0(q, z, ZUnitVector, B.r0.f, B.s0);
        changed = 1;
    }
    if (x != 0.0f) {
        rotAxis(q, x, XUnitVector, B.r1.f, B.s1);
        changed = 1;
    }
    if (y != 0.0f) {
        rotAxis(q, y, YUnitVector, B.r2.f, B.s2);
        changed = 1;
    }
    if (changed) {
        vu0_normalize4(q);
    }
}

void GetQuaternionByEulerXYZ(float *q, float x, float y, float z)
{
    Vec4 t[3];
    short sy;
    short sx;
    int changed = 0;
    short sz;

    vu0_clear(q);
    if (x != 0.0f) {
        {
            float *a = t[0];
            sx = (short)(x * 32768.0f / 3.14159274f);
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sx, XUnitVector);
            ASM_BARRIER("" : "+r"(a));
        }
        quatMul(q, t[0]);
        changed = 1;
    }
    if (y != 0.0f) {
        {
            float *a = t[1];
            sy = (short)(y * 32768.0f / 3.14159274f);
            ASM_BARRIER("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sy, YUnitVector);
        }
        quatMul(q, t[1]);
        changed = 1;
    }
    if (z != 0.0f) {
        {
            float *a = t[2];
            sz = (short)(z * 32768.0f / 3.14159274f);
            ASM_BARRIER("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sz, ZUnitVector);
        }
        quatMul(q, t[2]);
        changed = 1;
    }
    if (changed) {
        vu0_normalize4(q);
    }
}

void GetQuaternionByEulerXYZExact(float *q, float x, float y, float z)
{
    struct { Quaternion r0; float s0[4] __attribute__((aligned(16))); Quaternion r1; float s1[4] __attribute__((aligned(16))); Quaternion r2; float s2[4] __attribute__((aligned(16))); } B;
    int changed = 0;
    vu0_clear(q);
    if (x != 0.0f) {
        rotAxis0(q, x, XUnitVector, B.r0.f, B.s0);
        changed = 1;
    }
    if (y != 0.0f) {
        rotAxis(q, y, YUnitVector, B.r1.f, B.s1);
        changed = 1;
    }
    if (z != 0.0f) {
        rotAxis(q, z, ZUnitVector, B.r2.f, B.s2);
        changed = 1;
    }
    if (changed) {
        vu0_normalize4(q);
    }
}

int GetLimitationQuaternion(float *out, float *q, float limit)
{
    float sc[SINCOS_PAIR] __attribute__((aligned(16)));
    float a = iosGetACosfExact(q[3]);
    float t = a + a;
    int r = 0;

    if (t < 0.0f) {
        if (!(limit < -t))
            goto copy;
    } else {
        if (!(limit < t))
            goto copy;
    }
    iosGetSinCosf(sc, (t < 0.0f ? -limit : limit) * 0.5f);
    vu0_normalize3(out, q);
    vu0_mulBy3(out, sc[1]);
    out[3] = sc[0];
    return 1;
copy:
    *(s128 *)out = *(s128 *)q;
    return r;
}

void GetZDirFromQuaternion(float *dir, float *quat)
{
    Quaternion matrix[4];
    float *out = matrix[0].f;
#ifdef TARGET_PC
    vu0_quatToRotation(out, quat);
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
        : : "r"(quat), "r"(out));
#endif
    out += 12;
    vu0_clear(out);
    dir[0] = matrix[2].f[0];
    dir[1] = matrix[2].f[1];
    dir[2] = matrix[2].f[2];
    dir[3] = 0.0f;
}

void GetQuaternionByDegEulerYXZ(float *q, float x, float y, float z)
{
    Vec4 t[3];
    short sy;
    short sx;
    short sz;
    int changed = 0;

    vu0_clear(q);
    if (y != 0.0f) {
        {
            float *a = t[0];
            sy = (short)(y * 32768.0f / 180.0f);
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sy, YUnitVector);
            ASM_BARRIER("" : "+r"(a));
        }
        quatMul(q, t[0]);
        changed = 1;
    }
    if (x != 0.0f) {
        {
            float *a = t[1];
            sx = (short)(x * 32768.0f / 180.0f);
            ASM_BARRIER("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sx, XUnitVector);
        }
        quatMul(q, t[1]);
        changed = 1;
    }
    if (z != 0.0f) {
        {
            float *a = t[2];
            sz = (short)(z * 32768.0f / 180.0f);
            ASM_BARRIER("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sz, ZUnitVector);
        }
        quatMul(q, t[2]);
        changed = 1;
    }
    if (changed) {
        vu0_normalize4(q);
    }
}

float GetQuaternionAxisRotInfo(float *axis, float *q)
{
    if (vu0_lengthSq3(q) == 0.0f) {
        *(s128 *)axis = *(s128 *)ZUnitVector;
        return 0.0f;
    }
    vu0_normalize3(axis, q);
    return iosGetACosfExact(q[3]) * 2.0f;
}

void SetQuaternionByCosineAxisRotateV(float *q, float *axis, float c)
{
    Vec4 n;

    vu0_normalize3(n, axis);
    quatFromCosineAxis(q, n, c);
}
