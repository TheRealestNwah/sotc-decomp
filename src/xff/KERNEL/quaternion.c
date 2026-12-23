#include "kernel/quaternion.h"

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

static inline float sqrtf(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void scaleQ(float *o, float *v, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : "+r"(v) : "r"(o), "r"(k) : "memory");
}

static inline void scaleQ3(float *o, float *v, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(v), "r"(o), "r"(k) : "memory");
}

void GetDifferencialQuaternionWithNoRegularize(float *out, float *a, float *b, float *up)
{
    struct { Vec4 t0; Vec4 t1; } L;
    float d;
    float *t1, *p0, *p1;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    if (d >= 1.0f) {
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(out) : "memory");
        return;
    }
    t1 = L.t1;
    if (d <= -1.0f) {
        float w, s;
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(L.t0), "r"(up) : "memory");
        /* Keep the axis copy ahead of the half-angle square roots. */
        {
            register float *axis asm("$2") = L.t0;
            asm volatile("" : "+r"(axis) : "f"(0.0f));
            w = sqrtf(0.0f);
            s = sqrtf(1.0f);
            scaleQ(out, axis, s);
        }

        out[3] = w;
        return;
    }
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(L.t0), "r"(a), "r"(b) : "memory");
    p1 = t1;
    p0 = L.t0;

    if (d < 0.0f) {
        float m;
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vaddy.x vf7, vf7, vf7y\n"
                             "vaddz.x vf7, vf7, vf7z\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0\n"
                             : "=f"(m) : "r"(p0) : "$2");
        if (m == 0.0f) {
            register float w asm("$f1");
            register float s asm("$f0");
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "vmul.xyz vf7, vf5, vf5\n"
                                 "vmulax.w ACC, vf0, vf7x\n"
                                 "vmadday.w ACC, vf0, vf7y\n"
                                 "vmaddz.w vf7, vf0, vf7z\n"
                                 "vrsqrt Q, vf0w, vf7w\n"
                                 "vwaitq\n"
                                 "vmulq.xyz vf5, vf5, Q\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(p1), "r"(up) : "memory");
            {
                register float *axis asm("$2") = p1;
                asm volatile("" : "+r"(axis));
                w = sqrtf(0.0f);
                s = sqrtf(1.0f);
                /* This path keeps the scalar component in $f1. */
                asm("" : "+f"(w), "+f"(s));
                scaleQ(out, axis, s);
            }
            out[3] = w;
            return;
        }
    }
    {
        float p = d + 1.0f;
        float r, h;
        p = sqrtf(p);
        h = 0.70710677f;
        r = h / p;
        p1 = p0;
        scaleQ3(out, p1, r);
        out[3] = p * h;
    }
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(out) : "memory");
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
        s = sqrtf(tr + 1.0f);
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
        s = sqrtf((m[i][i] - (m[j][j] + m[k][k])) + 1.0f);
        q[i] = s * 0.5f;
        r = (s != 0.0f) ? 0.5f / s : 0.0f;
        q[3] = (m[j][k] - m[k][j]) * r;
        q[j] = (m[i][j] + m[j][i]) * r;
        q[k] = (m[i][k] + m[k][i]) * r;
    }
}

static inline void quatMul(float *q, float *r)
{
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
}

static inline void quatAxisZ(float *dst, float *q)
{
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
                         : : "r"(dst), "r"(q) : "memory");
}

static inline void quatAxisY(float *dst, float *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(dst), "r"(q) : "memory");
}

static inline void matFromQuat(float *mat, float *q)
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
                         : : "r"(mat), "r"(q) : "memory");
}
void GetEulerYXZFromQuaternion(float *out, float *q)
{
    struct { Vec4 a; Vec4 b; Vec4 c; Vec4 mat[4]; Vec4 r; Vec4 t0; Vec4 t1; Vec4 t2; } L;
    float *rp, *ax, *p1, *p2, *m2, *t0p;
    int changed;
    float zero;
    float x;
    float y;

    quatAxisZ(L.a, q);
    ax = L.c;
    quatAxisY(ax, q);
    iosGetStabXZVector((int *)L.b, (int *)L.a);
    zero = 0.0f;
    out[1] = iosGetATan2fExact(L.b[0], L.b[2]);
    x = -iosGetASinfExact(L.a[1]);
    y = out[1];
    out[0] = x;
    t0p = L.t0;
    rp = L.r;
    changed = 0;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(rp) : "memory");
    if (y != zero) {
        { short a0 = (short)(y * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(L.t0, -a0, YUnitVector); }
        quatMul(L.r, t0p);
        changed = 1;
    }
    if (x != zero) {
        p1 = L.t1;
        __asm__("" : "+r"(p1));
        { short a1 = (short)(x * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(p1, -a1, XUnitVector); }
        p2 = L.t1;
        __asm__("" : "+r"(p2));
        quatMul(L.r, p2);
        changed = 1;
    }
    if (changed) {
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(L.r) : "memory");
    }
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(L.r) : "memory");
    { register float *m1p asm("$3");
    float *tt = L.mat[0]; __asm__("" : "+r"(tt)); m1p = tt;
    __asm__("" : "+r"(m1p));
    matFromQuat(m1p, L.r); }
    { register float *m3 asm("$2") = L.mat[3];
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(m3) : "memory"); }
    { register float *m2p asm("$3");
    float *t2 = L.mat[0]; __asm__("" : "+r"(t2)); m2p = t2;
    __asm__("" : "+r"(m2p)); m2 = m2p; }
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

    quatAxisY(L.a, q);
    ax = L.c;
    quatAxisZ(ax, q);
    iosGetStabXYVector((int *)L.b, (int *)L.a);
    zero = 0.0f;
    out[2] = iosGetATan2fExact(-L.b[0], L.b[1]);
    y = iosGetASinfExact(L.a[2]);
    out[0] = y;
    x = out[2];
    t0p = L.t0;
    rp = L.r;
    changed = 0;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(rp) : "memory");
    if (x != zero) {
        { short a0 = (short)(x * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(L.t0, -a0, ZUnitVector); }
        quatMul(L.r, t0p);
        changed = 1;
    }
    if (y != zero) {
        p1 = L.t1;
        __asm__("" : "+r"(p1));
        { short a1 = (short)(y * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(p1, -a1, XUnitVector); }
        p2 = L.t1;
        __asm__("" : "+r"(p2));
        quatMul(L.r, p2);
        changed = 1;
    }
    if (changed) {
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(L.r) : "memory");
    }
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(L.r) : "memory");
    m1 = L.mat[0];
    __asm__("" : "+r"(m1));
    matFromQuat(m1, L.r);
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(L.mat[3]) : "memory");
    m2 = L.mat[0];
    __asm__("" : "+r"(m2));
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
    out[1] = iosGetATan2fExact(L.c[0], L.c[2]);
    ((int *)out)[3] = 0;
}

static inline void quatAxisX(float *dst, float *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubz.x vf6, vf7, vf7z\n"
                         "vaddx.y vf6, vf0, vf6x\n"
                         "vsuby.x vf6, vf0, vf5y\n"
                         "vsubz.x vf6, vf6, vf5z\n"
                         "vaddw.z vf6, vf8, vf8w\n"
                         "vsub.w vf6, vf6, vf6\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.x vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(dst), "r"(q) : "memory");
}

void GetEulerXYZFromQuaternion(float *out, float *q)
{
    struct { Vec4 a; Vec4 b; Vec4 c; Vec4 mat[4]; Vec4 r; Vec4 t0; Vec4 t1; Vec4 t2; } L;
    float *rp, *ax, *p1, *p2, *m1, *m2, *t0p;
    int changed;
    float zero;
    float x;
    float y;

    quatAxisZ(L.a, q);
    ax = L.c;
    quatAxisX(ax, q);
    iosGetStabYZVector((int *)L.b, (int *)L.a);
    zero = 0.0f;
    out[0] = -iosGetATan2fExact(L.b[1], L.b[2]);
    y = iosGetASinfExact(L.a[0]);
    out[1] = y;
    x = out[0];
    t0p = L.t0;
    rp = L.r;
    changed = 0;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(rp) : "memory");
    if (x != zero) {
        { short a0 = (short)(x * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(L.t0, -a0, XUnitVector); }
        quatMul(L.r, t0p);
        changed = 1;
    }
    if (y != zero) {
        p1 = L.t1;
        __asm__("" : "+r"(p1));
        { short a1 = (short)(y * 32768.0f / 3.14159274f); SetQuaternionByAxisRotateVWithNoRegularize(p1, -a1, YUnitVector); }
        p2 = L.t1;
        __asm__("" : "+r"(p2));
        quatMul(L.r, p2);
        changed = 1;
    }
    if (changed) {
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(L.r) : "memory");
    }
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(L.r) : "memory");
    m1 = L.mat[0];
    __asm__("" : "+r"(m1));
    matFromQuat(m1, L.r);
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(L.mat[3]) : "memory");
    m2 = L.mat[0];
    __asm__("" : "+r"(m2));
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
    out[2] = iosGetATan2fExact(L.c[1], L.c[0]);
    ((int *)out)[3] = 0;
}

int GetRotLimitationQuaternion(float *out_, float *q, float *lim)
{
    register float *out asm("$16") = out_;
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
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(out) : "memory");
    if (y != 0.0f) {
        short a = (short)(y * 32768.0f / 3.14159274f);
        SetQuaternionByAxisRotateVWithNoRegularize(p0, -a, YUnitVector);
        quatMul(out, p0);
        used = 1;
    }
    if (x != 0.0f) {
        short a = (short)(x * 32768.0f / 3.14159274f);
        register float *axis asm("$6") = XUnitVector;
        float *dst = L.t1;
        /* Keep the call destination separate from the subsequent multiply operand. */
        asm("" : "+r"(dst) : "r"(axis));
        SetQuaternionByAxisRotateVWithNoRegularize(dst, -a, axis);
        quatMul(out, L.t1);
        used = 1;
    }
    if (z != 0.0f) {
        short a = (short)(z * 32768.0f / 3.14159274f);
        register float *axis asm("$6") = ZUnitVector;
        float *dst = L.t2;
        asm("" : "+r"(dst) : "r"(axis));
        SetQuaternionByAxisRotateVWithNoRegularize(dst, -a, axis);
        quatMul(out, L.t2);
        used = 1;
    }
    if (used) {
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(out) : "memory");
    }
    return changed;
}

#undef CLAMP

static inline void fullMatFromQuat(float *mat_, float *q)
{
    register float *mat __asm__("$2") = mat_;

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
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"((char *)mat + 0x30) : "memory");
}

static inline void normalize3(float *dst, float *src)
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

static inline void scaleXYZ(float *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

void GetLimitationQuaternionWithBaseAxis(float *out, float *q, float *axis, float limit)
{
    struct { Vec4 mat[4]; Vec4 t; Vec4 diff; Vec4 up; Vec4 sc; Vec4 r; Vec4 neg; Vec4 sc2; } L;
    float a, tw;
    float *m, *tp, *upp, *dp, *dq, *p0, *p1, *p2;

    m = L.mat[0];
    fullMatFromQuat(m, q);
    tp = L.t;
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
                         : : "r"(axis), "r"(L.mat[0]), "r"(tp) : "memory");
    upp = L.up;
    iosGetArbitraryUpVectorElement(upp, axis);
    dp = L.diff;
    GetDifferencialQuaternionWithNoRegularize(dp, tp, axis, upp);
    dq = dp;
    a = iosGetACosfExact(L.diff[3]);
    tw = a + a;
    if (tw < 0.0f ? limit < -tw : limit < tw) {
        iosGetSinCosf(L.sc, (tw < 0.0f ? -limit : limit) * 0.5f);
        normalize3(out, dq);
        scaleXYZ(out, L.sc[1]);
        out[3] = L.sc[0];
    } else {
        *(s128 *)out = *(s128 *)L.diff;
    }
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(L.diff), "r"(L.neg) : "memory");
    p1 = L.r;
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
                         "sqc2 vf13, 0x0(%2)\n"
                         : : "r"(L.neg), "r"(q), "r"(p1) : "memory");
    p0 = p1;
    __asm__("" : "+r"(p0));
    p2 = p1;
    a = iosGetACosfExact(L.r[3]);
    tw = a + a;
    if (tw < 0.0f ? limit < -tw : limit < tw) {
        iosGetSinCosf(L.sc2, (tw < 0.0f ? -limit : limit) * 0.5f);
        normalize3(p0, p2);
        scaleXYZ(p0, L.sc2[1]);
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
}

void MultiCurrentQuaternionL(s128 *q)
{
    s128 *c = &B_00054800[D_000409B0];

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
}

void InvertCurrentQuaternion(void)
{
    s128 *c = &B_00054800[D_000409B0];

    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf11, 0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0(%0)\n"
                         ".set reorder\n"
                         : : "r"(c) : "memory");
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
    __asm__ __volatile__("lqc2 vf11, 0(%1)\n"
                         "lqc2 vf12, 0(%2)\n"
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
                         : : "r"(c), "r"(c), "r"(r) : "memory");
}

/* Rotates the current quaternion by -angle about the Y axis. */
void RotCurrentQuaternionY(short angle)
{
    float r[4] __attribute__((aligned(16)));
    s128 *c = &B_00054800[D_000409B0];

    SetQuaternionByAxisRotateVWithNoRegularize(r, -angle, YUnitVector);
    __asm__ __volatile__("lqc2 vf11, 0(%1)\n"
                         "lqc2 vf12, 0(%2)\n"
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
                         : : "r"(c), "r"(c), "r"(r) : "memory");
}

/* Rotates the current quaternion by -angle about the Z axis. */
void RotCurrentQuaternionZ(short angle)
{
    float r[4] __attribute__((aligned(16)));
    s128 *c = &B_00054800[D_000409B0];

    SetQuaternionByAxisRotateVWithNoRegularize(r, -angle, ZUnitVector);
    __asm__ __volatile__("lqc2 vf11, 0(%1)\n"
                         "lqc2 vf12, 0(%2)\n"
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
                         : : "r"(c), "r"(c), "r"(r) : "memory");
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
    __asm__ __volatile__(".set noreorder\n"
        "sqc2 vf0, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(B_00054800) : "memory");
}

void SetQuaternionByAxisRotate(void *q, short angle, float x, float y, float z)
{
    float v[4];
    s128 axis;

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 0.0f;
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         ".set reorder\n"
                         : : "r"(v), "r"(&axis) : "memory");
    SetQuaternionByAxisRotateVWithNoRegularize(q, angle, (float *)&axis);
}

static inline void scaleVec(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2 %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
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
    scaleVec(q, p, iosGetTableSin(h));
    q[3] = iosGetTableCos(h);
}

void SetQuaternionByAxisRotateV(void *q, short angle, float *axis)
{
    float n[4] __attribute__((aligned(16)));
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "vmul.xyz vf07, vf05, vf05\n"
                         "vmulax.w ACC, vf00, vf07x\n"
                         "vmadday.w ACC, vf00, vf07y\n"
                         "vmaddz.w vf07, vf00, vf07z\n"
                         "vrsqrt Q, vf00w, vf07w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf05, vf05, Q\n"
                         "sqc2 vf05, 0(%0)\n"
                         : : "r"(n), "r"(axis) : "memory");
    SetQuaternionByAxisRotateVWithNoRegularize(q, angle, n);
}

void SetQuaternionByAxisRotateVExact(void *q, float *axis, float angle)
{
    float n[4] __attribute__((aligned(16)));
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "vmul.xyz vf07, vf05, vf05\n"
                         "vmulax.w ACC, vf00, vf07x\n"
                         "vmadday.w ACC, vf00, vf07y\n"
                         "vmaddz.w vf07, vf00, vf07z\n"
                         "vrsqrt Q, vf00w, vf07w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf05, vf05, Q\n"
                         "sqc2 vf05, 0(%0)\n"
                         : : "r"(n), "r"(axis) : "memory");
    SetQuaternionByAxisRotateVWithNoRegularizeRadian(q, n, angle);
}

void SetQuaternionByAxisRotateVWithNoRegularize(float *q, short a, float *axis)
{
    short h = a >> 1;
    float s = iosGetTableSin(h);
    scaleVec(q, axis, s);
    q[3] = iosGetTableCos(h);
}

void DivQuaternion(float *out, float *a, float *b)
{
    float c[4] __attribute__((aligned(16)));
    __asm__ __volatile__("lqc2 vf11, 0(%1)\n"
                         "vsubw.x vf05, vf00, vf00w\n"
                         "vmulx.xyz vf11, vf11, vf05x\n"
                         "sqc2 vf11, 0(%0)\n"
                         : : "r"(c), "r"(b) : "memory");
    __asm__ __volatile__("lqc2 vf11, 0(%2)\n"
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
                         : : "r"(out), "r"(a), "r"(c) : "memory");
}

void GetInverseMatrixFromQuaternionPos(float *inverse, float *quat, float *pos)
{
    Quaternion matrix[4];
    float *out = matrix[0].f;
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
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
    iosInverseMatrix(inverse, matrix[0].f);
}

void MultiMatrixByQuaternion(float *quat)
{
    Quaternion matrix[4];
    float *out = matrix[0].f;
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
    out += 12;
    __asm__ __volatile__("sqc2 vf0, 0(%0)\n" : : "r"(out) : "memory");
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
    float sc[2];
    float *local = rotation.f;
    float *axis = XUnitVector;
    iosGetSinCosf(sc, -angle * 0.5f);
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "qmtc2 %2, vf06\n"
                         "vmulx.xyzw vf05, vf05, vf06x\n"
                         "sqc2 vf05, 0(%0)\n"
                         : : "r"(local), "r"(axis), "r"(sc[1]) : "memory");
    local[3] = sc[0];
    __asm__ __volatile__("lqc2 vf11, 0(%1)\n"
                         "lqc2 vf12, 0(%2)\n"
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
                         : : "r"(out), "r"(source), "r"(rotation.f) : "memory");
}

void RotQuaternionYExact(float *out, float *source, float angle)
{
    Quaternion rotation;
    float sc[2];
    float *local = rotation.f;
    float *axis = YUnitVector;
    iosGetSinCosf(sc, -angle * 0.5f);
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "qmtc2 %2, vf06\n"
                         "vmulx.xyzw vf05, vf05, vf06x\n"
                         "sqc2 vf05, 0(%0)\n"
                         : : "r"(local), "r"(axis), "r"(sc[1]) : "memory");
    local[3] = sc[0];
    __asm__ __volatile__("lqc2 vf11, 0(%1)\n"
                         "lqc2 vf12, 0(%2)\n"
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
                         : : "r"(out), "r"(source), "r"(rotation.f) : "memory");
}

void RotQuaternionZExact(float *out, float *source, float angle)
{
    Quaternion rotation;
    float sc[2];
    float *local = rotation.f;
    float *axis = ZUnitVector;
    iosGetSinCosf(sc, -angle * 0.5f);
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "qmtc2 %2, vf06\n"
                         "vmulx.xyzw vf05, vf05, vf06x\n"
                         "sqc2 vf05, 0(%0)\n"
                         : : "r"(local), "r"(axis), "r"(sc[1]) : "memory");
    local[3] = sc[0];
    __asm__ __volatile__("lqc2 vf11, 0(%1)\n"
                         "lqc2 vf12, 0(%2)\n"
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
                         : : "r"(out), "r"(source), "r"(rotation.f) : "memory");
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
    __asm__("" : "+r"(n));
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(n), "r"(out) : "memory");
    m = L.mat[0];
    __asm__("" : "+r"(m));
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
                         : : "r"(m), "r"(n) : "memory");
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"((char *)m + 0x30) : "memory");
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(L.t), "r"(L.mat), "r"(v) : "memory");
    L.t[2] = 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.t) : "memory");
    ang = (short)(iosGetATan2fExact(L.t[0], L.t[1]) * 32768.0f / 3.14159274f);
    {
        register float *zv __asm__("$6") = ZUnitVector2;
        r1 = L.rot;
        __asm__("" : "+r"(r1) : "r"(zv));
        SetQuaternionByAxisRotateVWithNoRegularize(r1, ang, zv);
    }
    r2 = L.rot;
    __asm__("" : "+r"(r2));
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
}

void GetQuaternionByAxisDirZYExact(float *out, float *dir, float *v)
{
    struct { Vec4 mat[4]; Vec4 t; Vec4 neg; Vec4 rot; Vec4 sc; } L;
    float *m, *n, *r2;
    register float *zp __asm__("$18");
    register float *r1 __asm__("$17");

    GetDifferencialQuaternionWithNoRegularize(out, dir, ZUnitVector2, YUnitVector);
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(out) : "memory");
    n = L.neg;
    __asm__("" : "+r"(n));
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(n), "r"(out) : "memory");
    m = L.mat[0];
    __asm__("" : "+r"(m));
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
                         : : "r"(m), "r"(n) : "memory");
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"((char *)m + 0x30) : "memory");
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(L.t), "r"(L.mat), "r"(v) : "memory");
    L.t[2] = 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.t) : "memory");
    zp = ZUnitVector;
    {
        float a = iosGetATan2fExact(L.t[0], L.t[1]);
        r1 = L.rot;
        iosGetSinCosf(L.sc, a * 0.5f);
    }
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(zp), "r"(L.sc[1]), "r"(r1) : "memory");
    L.rot[3] = L.sc[0];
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
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

/* Each stack pointer goes through asm("" : "+r"(p)) and the ZUnitVector argument is pinned to $a2, so the argument setup matches the original order. */
void GetQuaternionByAxisDirZX(float *out, float *dir, float *v)
{
    struct { Vec4 mat[4]; Vec4 t; Vec4 neg; Vec4 rot; } L;
    short ang;
    float *m, *n, *r1, *r2;

    GetDifferencialQuaternionWithNoRegularize(out, dir, ZUnitVector, XUnitVector);
    n = L.neg;
    __asm__("" : "+r"(n));
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(n), "r"(out) : "memory");
    m = L.mat[0];
    __asm__("" : "+r"(m));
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
                         : : "r"(m), "r"(n) : "memory");
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"((char *)m + 0x30) : "memory");
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(L.t), "r"(L.mat), "r"(v) : "memory");
    L.t[2] = 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.t) : "memory");
    ang = (short)(iosGetATan2fExact(L.t[1], L.t[0]) * 32768.0f / 3.14159274f);
    {
        register float *zv __asm__("$6") = ZUnitVector2;
        r1 = L.rot;
        __asm__("" : "+r"(r1) : "r"(zv));
        SetQuaternionByAxisRotateVWithNoRegularize(r1, -ang, zv);
    }
    r2 = L.rot;
    __asm__("" : "+r"(r2));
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
}

void SetQuaternionByCosineAxisRotateVWithNoRegularize(float *q, float *axis, float c)
{
    float w = sqrtf((c + 1.0f) * 0.5f);
    float s = sqrtf((1.0f - c) * 0.5f);

    __asm__ __volatile__("mfc1 $2, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(q), "r"(axis), "f"(s) : "$2", "memory");
    q[3] = w;
}

void SetQuaternionByAxisRotateVWithNoRegularizeRadian(float *q, float *axis, float a)
{
    float sc[2];
    iosGetSinCosf(sc, a * 0.5f);
    scaleVec(q, axis, sc[1]);
    q[3] = sc[0];
}

static inline void quatFromCosineAxis(float *q, float *axis, float c)
{
    float w = sqrtf((c + 1.0f) * 0.5f);
    float s = sqrtf((1.0f - c) * 0.5f);
    scaleVec(q, axis, s);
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

    __asm__ __volatile__("" : : "r"(out));

    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(axis), "r"(q) : "memory");
    GetDifferencialQuaternionWithNoRegularize(diff, YUnitVector, axis, ZUnitVector);
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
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
                         : : "r"(out), "r"(diff), "r"(q) : "memory");
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

void StabilizeToYRotQuaternion(float *q)
{
    Vec4 diff;
    Vec4 axis;

    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(axis), "r"(q) : "memory");
    GetDifferencialQuaternionWithNoRegularize(diff, YUnitVector, axis, ZUnitVector);
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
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
                         : : "r"(q), "r"(diff), "r"(q) : "memory");
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(q) : "memory");
}

void GetQuaternionByEulerYXZ(float *q, float x, float y, float z)
{
    Vec4 t[3];
    short sy;
    short sx;
    short sz;
    int changed = 0;

    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
    if (y != 0.0f) {
        {
            float *a = t[0];
            sy = (short)(y * 32768.0f / 3.14159274f);
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sy, YUnitVector);
            __asm__("" : "+r"(a));
        }
        quatMul(q, t[0]);
        changed = 1;
    }
    if (x != 0.0f) {
        {
            float *a = t[1];
            sx = (short)(x * 32768.0f / 3.14159274f);
            __asm__("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sx, XUnitVector);
        }
        quatMul(q, t[1]);
        changed = 1;
    }
    if (z != 0.0f) {
        {
            float *a = t[2];
            sz = (short)(z * 32768.0f / 3.14159274f);
            __asm__("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sz, ZUnitVector);
        }
        quatMul(q, t[2]);
        changed = 1;
    }
    if (changed) {
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(q) : "memory");
    }
}

static inline void rotAxis(float *q, float angle, float *axis, float *rot, float *sc)
{
    iosGetSinCosf(sc, -angle * 0.5f);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(axis), "r"(sc[1]), "r"(rot) : "memory");
    rot[3] = sc[0];
    quatMul(q, rot);
}

static inline void rotAxis0(float *q, float angle, float *axis, float *rot, float *sc)
{
    iosGetSinCosf(sc, -angle * 0.5f);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(axis), "r"(sc[1]), "r"(rot) : "memory");
    rot[3] = sc[0];
    quatMul(q, (float *)((char *)sc - 0x10));
}

void GetQuaternionByEulerYXZExact(float *q, float x, float y, float z)
{
    struct { Quaternion r0; float s0[4] __attribute__((aligned(16))); Quaternion r1; float s1[4] __attribute__((aligned(16))); Quaternion r2; float s2[4] __attribute__((aligned(16))); } B;
    int changed = 0;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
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
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(q) : "memory");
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

    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
    if (z != 0.0f) {
        {
            float *a = t[0];
            sz = (short)(z * 32768.0f / 3.14159274f);
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sz, ZUnitVector);
            __asm__("" : "+r"(a));
        }
        quatMul(q, t[0]);
        changed = 1;
    }
    if (x != 0.0f) {
        {
            float *a = t[1];
            sx = (short)(x * 32768.0f / 3.14159274f);
            __asm__("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sx, XUnitVector);
        }
        quatMul(q, t[1]);
        changed = 1;
    }
    if (y != 0.0f) {
        {
            float *a = t[2];
            sy = (short)(y * 32768.0f / 3.14159274f);
            __asm__("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sy, YUnitVector);
        }
        quatMul(q, t[2]);
        changed = 1;
    }
    if (changed) {
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(q) : "memory");
    }
}

void GetQuaternionByEulerZXYExact(float *q, float x, float y, float z)
{
    struct { Quaternion r0; float s0[4] __attribute__((aligned(16))); Quaternion r1; float s1[4] __attribute__((aligned(16))); Quaternion r2; float s2[4] __attribute__((aligned(16))); } B;
    int changed = 0;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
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
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(q) : "memory");
    }
}

void GetQuaternionByEulerXYZ(float *q, float x, float y, float z)
{
    Vec4 t[3];
    short sy;
    short sx;
    int changed = 0;
    short sz;

    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
    if (x != 0.0f) {
        {
            float *a = t[0];
            sx = (short)(x * 32768.0f / 3.14159274f);
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sx, XUnitVector);
            __asm__("" : "+r"(a));
        }
        quatMul(q, t[0]);
        changed = 1;
    }
    if (y != 0.0f) {
        {
            float *a = t[1];
            sy = (short)(y * 32768.0f / 3.14159274f);
            __asm__("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sy, YUnitVector);
        }
        quatMul(q, t[1]);
        changed = 1;
    }
    if (z != 0.0f) {
        {
            float *a = t[2];
            sz = (short)(z * 32768.0f / 3.14159274f);
            __asm__("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sz, ZUnitVector);
        }
        quatMul(q, t[2]);
        changed = 1;
    }
    if (changed) {
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(q) : "memory");
    }
}

void GetQuaternionByEulerXYZExact(float *q, float x, float y, float z)
{
    struct { Quaternion r0; float s0[4] __attribute__((aligned(16))); Quaternion r1; float s1[4] __attribute__((aligned(16))); Quaternion r2; float s2[4] __attribute__((aligned(16))); } B;
    int changed = 0;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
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
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(q) : "memory");
    }
}

int GetLimitationQuaternion(float *out, float *q, float limit)
{
    float sc[2] __attribute__((aligned(16)));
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
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(q), "r"(out) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(sc[1]) : "memory");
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
    out += 12;
    __asm__ __volatile__("sqc2 vf0, 0(%0)\n" : : "r"(out) : "memory");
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

    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
    if (y != 0.0f) {
        {
            float *a = t[0];
            sy = (short)(y * 32768.0f / 180.0f);
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sy, YUnitVector);
            __asm__("" : "+r"(a));
        }
        quatMul(q, t[0]);
        changed = 1;
    }
    if (x != 0.0f) {
        {
            float *a = t[1];
            sx = (short)(x * 32768.0f / 180.0f);
            __asm__("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sx, XUnitVector);
        }
        quatMul(q, t[1]);
        changed = 1;
    }
    if (z != 0.0f) {
        {
            float *a = t[2];
            sz = (short)(z * 32768.0f / 180.0f);
            __asm__("" : "+r"(a));
            SetQuaternionByAxisRotateVWithNoRegularize(a, -sz, ZUnitVector);
        }
        quatMul(q, t[2]);
        changed = 1;
    }
    if (changed) {
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(q) : "memory");
    }
}

static inline float squareLength(void *v)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
    return r;
}

float GetQuaternionAxisRotInfo(float *axis, float *q)
{
    if (squareLength(q) == 0.0f) {
        *(s128 *)axis = *(s128 *)ZUnitVector;
        return 0.0f;
    }
    normalize3(axis, q);
    return iosGetACosfExact(q[3]) * 2.0f;
}

void SetQuaternionByCosineAxisRotateV(float *q, float *axis, float c)
{
    Vec4 n;

    normalize3(n, axis);
    quatFromCosineAxis(q, n, c);
}
