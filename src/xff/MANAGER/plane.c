/* Planes (normal in xyz, distance in w): distances, fitting points, crossings, slopes and conversions. */
#include "port.h"
#include "vu0.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef float Vector[4] __attribute__((aligned(16)));

extern float YUnitVector[4];
extern s128 ZUnitVector;
extern void GetQuaternionByAxisDirZY(void *, float *, void *);
extern float iosGetACosfExact(float);

/* Distance of p from a plane with a unit normal. */
static inline float planeDistance(void *plane, void *p)
{
    float r;

#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(5, (char *)(plane));
        vu0_load(6, (char *)(p));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(5), 3));
        __builtin_memcpy(g2, &VF(6), 16);
        { int t_ = (int)(g2[0]);
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &t_, 4); r = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "vaddw.x vf6, vf6, vf5w\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(plane), "r"(p) : "$2");
#endif
    return r;
}

static inline void completePlaneD2(float *plane, const float *p)
{
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(plane));
        vu0_load(5, (char *)(p));
        vu0_mul(&VF(5), VU0_XYZ, VF(4), VF(5));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        vu0_sub(&VF(6), VU0_XYZW, VF(0), vu0_bc(VF(0), 3));
        vu0_sub(&VF(4), VU0_W, VF(6), vu0_bc(VF(5), 0));
        vu0_store((char *)(plane), 4);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf4, 0x0(%0)\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vmul.xyz vf5, vf4, vf5\n"
        "vaddy.x vf5, vf5, vf5y\n"
        "vaddz.x vf5, vf5, vf5z\n"
        "vsubw.xyzw vf6, vf0, vf0w\n"
        "vsubx.w vf4, vf6, vf5x\n"
        "sqc2 vf4, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(plane), "r"(p));
#endif
}

static inline void completePlaneD(float *plane, const float *p)
{
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(plane));
        vu0_load(5, (char *)(p));
        vu0_mul(&VF(5), VU0_XYZ, VF(4), VF(5));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        vu0_sub(&VF(6), VU0_XYZW, VF(0), vu0_bc(VF(0), 3));
        vu0_sub(&VF(4), VU0_W, VF(6), vu0_bc(VF(5), 0));
        vu0_store((char *)(plane), 4);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf4, 0x0(%0)\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vmul.xyz vf5, vf4, vf5\n"
        "vaddy.x vf5, vf5, vf5y\n"
        "vaddz.x vf5, vf5, vf5z\n"
        "vsubw.xyzw vf6, vf0, vf0w\n"
        "vsubx.w vf4, vf6, vf5x\n"
        "sqc2 vf4, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(plane), "r"(p) : "memory");
#endif
}

static inline void crossPositionOf3Plane(float *out, float *a, float *b, float *c)
{
    float A, B, C, D, E, F, ax, inv;

    A = b[1] * c[2] - c[1] * b[2];
    B = b[0] * c[2] - c[0] * b[2];
    C = b[0] * c[1] - c[0] * b[1];
    ax = a[0] * A;
    inv = 1.0f / (ax - a[1] * B + a[2] * C);
    D = b[3] * c[2] - c[3] * b[2];
    E = b[3] * c[1] - c[3] * b[1];
    F = b[0] * c[3] - c[0] * b[3];
    out[0] = (a[1] * D - a[3] * A - a[2] * E) * inv;
    out[1] = (a[3] * B - a[0] * D - a[2] * F) * inv;
    out[2] = (a[1] * F + a[0] * E - a[3] * C) * inv;
    out[3] = 1.0f;
}

/* Vertical plane through the line a-b: n = normalize(a x b), c = n x YUnitVector, out = normalize(c x n), or
 * normalize(n x a) when flag is 0 or c is degenerate. Completes the D terms of n (through p) and out (through
 * the inline 3-plane intersection of a, b, n). Returns 1 for a degenerate a x b, or when n is nearly
 * horizontal-normal (|n.y| < 0.01) with a.y, b.y >= 0 and dot(a, b) <= 0. The intersection computes its
 * determinant reciprocal right after a[0] * A, before the D, E, F terms. */
int GetVirtualVerticalPlane(float *out, float *a, float *b, float *p, int flag)
{
    Vec4 n;
    float ay;
    Vec4 c;
    Vec4 x;
    int r;

    vu0_cross(n.f, a, b);
    if (vu0_lengthSq3(n.f) < 0.001f) {
        return 1;
    }
    vu0_normalize3(n.f, n.f);
    vu0_cross(c.f, n.f, YUnitVector);
    if (flag == 0 || vu0_lengthSq3(c.f) < 0.001f) {
        vu0_cross(out, n.f, a);
    } else {
        vu0_cross(out, c.f, n.f);
    }
    vu0_normalize3(out, out);
    completePlaneD(n.f, p);
    ay = a[1];
    crossPositionOf3Plane(x.f, a, b, n.f);
    completePlaneD2(out, x.f);
    r = 0;
    if (n.f[1] < 0.0f ? -0.01f < n.f[1] : n.f[1] < 0.01f) {
        if (0.0f <= ay && 0.0f <= b[1] && vu0_dot3(a, b) <= 0.0f) {
            r = 1;
        }
    }
    return r;
}

void GetPlaneGlobalYFittingPoint(Vec4 *out, float *n, Vec4 *p)
{
    out->q = p->q;
    out->f[1] = -(n[0] * p->f[0] + n[2] * p->f[2] + n[3]) / n[1];
}

float GetPointDistanceSquareFromUnnormalizedPlane(float *plane, float *p)
{
    float d;
    float l;

    d = planeDistance(plane, p);
    l = vu0_lengthSq3(plane);
    return d * d / l;
}

float GetPointDistanceFromPlane(float *plane, float *p)
{
    return planeDistance(plane, p);
}

void MultiMatrixByPlane(float *out, char *m, float *plane)
{
    float d;

    vu0_apply(out, m, plane);
    d = vu0_dot3(out, m + 0x30);
    out[3] = plane[3] - d;
}

void CompletePlaneD(void *a0, void *a1)
{
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(a0));
        vu0_load(5, (char *)(a1));
        vu0_mul(&VF(5), VU0_XYZ, VF(4), VF(5));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        vu0_sub(&VF(6), VU0_XYZW, VF(0), vu0_bc(VF(0), 3));
        vu0_sub(&VF(4), VU0_W, VF(6), vu0_bc(VF(5), 0));
        vu0_store((char *)(a0), 4);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf4, 0x0(%0)\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vmul.xyz vf5, vf4, vf5\n"
        "vaddy.x vf5, vf5, vf5y\n"
        "vaddz.x vf5, vf5, vf5z\n"
        "vsubw.xyzw vf6, vf0, vf0w\n"
        "vsubx.w vf4, vf6, vf5x\n"
        "sqc2 vf4, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(a0), "r"(a1) : "memory");
#endif
}

void GetSTPositionOfVectorPlane(float *s, float *t, float *a, float *b, float *p)
{
    float rs;
    float rt;

#ifdef TARGET_PC
    {
        int g2[4] = {0};
        float gf2;
        float gf3;
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_load(7, (char *)(p));
        vu0_opmula(VF(5), VF(6));
        vu0_opmsub(&VF(8), VF(6), VF(5));
        vu0_sub(&VF(8), VU0_W, VF(8), VF(8));
        vu0_opmula(VF(8), VF(6));
        vu0_opmsub(&VF(9), VF(6), VF(8));
        vu0_sub(&VF(9), VU0_W, VF(9), VF(9));
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(7));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf2, &t_, 4);
        }
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(5));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf3, &t_, 4);
        }
        rs = (gf2) / (gf3);
        vu0_opmula(VF(8), VF(5));
        vu0_opmsub(&VF(9), VF(5), VF(8));
        vu0_sub(&VF(9), VU0_W, VF(9), VF(9));
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(7));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf2, &t_, 4);
        }
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf3, &t_, 4);
        }
        rt = (gf2) / (gf3);
    }
#else
    __asm__ __volatile__("lqc2 vf05, 0x0(%2)\n"
                         "lqc2 vf06, 0x0(%3)\n"
                         "lqc2 vf07, 0x0(%4)\n"
                         "vopmula.xyz ACC, vf05, vf06\n"
                         "vopmsub.xyz vf08, vf06, vf05\n"
                         "vsub.w vf08, vf08, vf08\n"
                         "vopmula.xyz ACC, vf08, vf06\n"
                         "vopmsub.xyz vf09, vf06, vf08\n"
                         "vsub.w vf09, vf09, vf09\n"
                         "vaddw.x vf10, vf00, vf00w\n"
                         "vmul.xyz vf11, vf09, vf07\n"
                         "vaddax.x ACC, vf00, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2 $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf00, vf00w\n"
                         "vmul.xyz vf11, vf09, vf05\n"
                         "vaddax.x ACC, vf00, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2 $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s %0, $f2, $f3\n"
                         "vopmula.xyz ACC, vf08, vf05\n"
                         "vopmsub.xyz vf09, vf05, vf08\n"
                         "vsub.w vf09, vf09, vf09\n"
                         "vaddw.x vf10, vf00, vf00w\n"
                         "vmul.xyz vf11, vf09, vf07\n"
                         "vaddax.x ACC, vf00, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2 $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf00, vf00w\n"
                         "vmul.xyz vf11, vf09, vf06\n"
                         "vaddax.x ACC, vf00, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2 $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s %1, $f2, $f3\n"
                         : "=f"(rs), "=f"(rt) : "r"(a), "r"(b), "r"(p) : "$2", "$f2", "$f3");
#endif
    *s = rs;
    *t = rt;
}

/* The height of a plane at the x and z of p. */
float GetYHeightOfPlaneXZProjection(float *plane, float *p)
{
    return -(plane[0] * p[0] + plane[2] * p[2] + plane[3]) / plane[1];
}

float GetYDifferenceOfPlaneXZProjection(float *plane, float *p)
{
    return -(plane[0] * p[0] + plane[2] * p[2] + plane[3]) / plane[1] - p[1];
}

void GetPlaneFittingDiffVector(float *out, float *plane, float *p)
{
    float d;

#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(plane));
        vu0_load(6, (char *)(p));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(5), 3));
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &VF(6), sizeof(d)); d = d_; }
    }
#else
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "lqc2 vf06, 0(%2)\n"
                         "vaddw.x vf07, vf00, vf00w\n"
                         "vmul.xyz vf06, vf05, vf06\n"
                         "vaddax.x ACC, vf00, vf06x\n"
                         "vmadday.x ACC, vf07, vf06y\n"
                         "vmaddz.x vf06, vf07, vf06z\n"
                         "vaddw.x vf06, vf06, vf05w\n"
                         "qmfc2 %0, vf06\n"
                         : "=r"(d) : "r"(plane), "r"(p));
#endif
    d = -d;
    vu0_scale3(out, plane, d);
    out[3] = 0.0f;
}

void GetPlaneFittingPoint(float *out, float *plane, float *p)
{
    Vec4 t;
    float *tp = t.f;
    float d;

    d = planeDistance(plane, p);
    vu0_scale3(tp, plane, -d);
    t.f[3] = 0.0f;
    vu0_add3(out, p, &t);
}

void GetPlaneFittingPointForUnnormalizedPlane(float *out, float *plane, float *p)
{
    Vec4 t;
    float d;
    float l;

    d = planeDistance(plane, p);
    l = vu0_lengthSq3(plane);
    vu0_scale3(&t, plane, -(d / l));
    vu0_add3(out, p, &t);
}

float GetPlaneSlopeDegree(float *normal)
{
    float y = normal[1];

    if (y >= 1.0f) {
        return 0.0f;
    }
    if (y <= -1.0f) {
        return 180.0f;
    }
    return iosGetACosfExact(y) * 57.29578f;
}

static inline float getPlaneAngle(float *normal)
{
    float y = normal[1];

    if (y >= 1.0f)
        return 0.0f;
    if (y <= -1.0f)
        return 180.0f;
    return iosGetACosfExact(y) * 57.29578f;
}

void GetPlaneTopDir(s128 *out, float *normal)
{
    Vec4 side;

    if (getPlaneAngle(normal) != 0.0f) {
        vu0_cross(side.f, normal, YUnitVector);
        vu0_cross(out, side.f, normal);
        vu0_normalize3(out, out);
    } else {
        *out = ZUnitVector;
    }
}

void GetPlaneFittingVector(void *dst, void *p, void *n)
{
    float d;

#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(p));
        vu0_load(6, (char *)(n));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &VF(6), sizeof(d)); d = d_; }
    }
#else
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni %0, vf6\n"
                         ".set reorder\n"
                         : "=r"(d) : "r"(p), "r"(n));
#endif
    d = -d;
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        { float t_ = (d);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(30) = vu0_bits(g8, 16);
        vu0_load(29, (char *)(p));
        vu0_mul(&VF(31), VU0_XYZW, VF(29), vu0_bc(VF(30), 0));
        vu0_load(29, (char *)(n));
        vu0_move(&VF(30), VU0_XYZW, VF(31));
        vu0_move(&VF(31), VU0_XYZW, VF(29));
        vu0_add(&VF(31), VU0_XYZ, VF(29), VF(30));
        vu0_store((char *)(dst), 31);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf30\n"
                         "lqc2 vf29, 0x0(%1)\n"
                         "vmulx.xyzw vf31, vf29, vf30x\n"
                         "lqc2 vf29, 0x0(%2)\n"
                         "vmove.xyzw vf30, vf31\n"
                         "vmove.xyzw vf31, vf29\n"
                         "vadd.xyz vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)\n"
                         ".set reorder\n"
                         : : "r"(dst), "r"(p), "r"(n), "f"(d) : "$8", "memory");
#endif
}

void GetPlaneZTopYPlaneCoordQuaternion(void *q, void *plane)
{
    float dir[4] __attribute__((aligned(16)));

    GetPlaneTopDir(dir, plane);
    GetQuaternionByAxisDirZY(q, dir, plane);
}

void GetPlaneReflectionVector(float *out, float *n, float *v)
{
    Vec4 t;
    float d;

    d = vu0_dot3(n, v);
    vu0_scale4(&t, n, -d);
    vu0_add3(out, v, &t);
    vu0_add3(out, out, &t);
}

void GetNormalPlane(Vec4 *out, const Vec4 *vector)
{
    vu0_scale4(out, vector, 1.0f / vu0_length3(vector));
}

#ifdef TARGET_PC
#define vecLerp(dst, a, b, t) \
    do { \
        int g8[4] = {0}; \
        { float t_ = (t); \
        __builtin_memcpy(g8, &t_, 4); \
        } \
        VF(7) = vu0_bits(g8, 16); \
        vu0_load(5, (char *)(a)); \
        vu0_load(6, (char *)(b)); \
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0)); \
        vu0_mul(&vu0_acc, VU0_XYZ, VF(5), vu0_bc(VF(7), 0)); \
        vu0_madd(&VF(5), VU0_XYZ, VF(6), vu0_bc(VF(8), 3)); \
        vu0_store((char *)(dst), 5); \
    } while (0)
#else
#define vecLerp(dst, a, b, t) \
    __asm__ __volatile__("mfc1 $8, %3\n" \
                         "qmtc2.ni $8, vf7\n" \
                         "lqc2 vf5, 0x0(%1)\n" \
                         "lqc2 vf6, 0x0(%2)\n" \
                         "vsubx.w vf8, vf0, vf7x\n" \
                         "vmulax.xyz ACC, vf5, vf7x\n" \
                         "vmaddw.xyz vf5, vf6, vf8w\n" \
                         "sqc2 vf5, 0x0(%0)\n" \
                         : : "r"(dst), "r"(a), "r"(b), "f"(t) : "$8", "memory")
#endif

static inline float absf(float x)
{
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

static inline void project(float *out, float *plane, float *p)
{
    Vector tmp;
    float *t = tmp;

    vu0_scale3(t, plane, -planeDistance(plane, p));
    t[3] = 0.0f;
    vu0_add3(out, p, tmp);
}

/* Crossing point of the segment p0-p1 with a plane (VU0). Returns 1 with the lerp point when the endpoints lie
 * on opposite sides, else 0 with the nearer endpoint projected onto the plane. vecLerp is a macro, so its asm
 * takes out directly (an inline function's parameter copy puts it in $a0 instead of $t1); p1 is pinned to $a2
 * and p to $v1 as in the Original. Listing p twice in the dot asm puts p0/p1 in the Original's registers. */
int GetPlaneCrossPos(float *out, float *plane, float *p0, float *p1_)
{
    register float *p1 REGPIN("$6") = p1_;
    register float *p REGPIN("$3");
    float d0 = planeDistance(plane, p0);
    float d1 = planeDistance(plane, p1);

    if (d0 * d1 < 0.0f && d1 - d0 != 0.0f) {
        vecLerp(out, p0, p1, d1 / (d1 - d0));
        return 1;
    }
    p = p0;
    if (!(absf(d0) < (d1 < 0.0f ? -d1 : d1))) {
        p = p1;
    }
    project(out, plane, p);
    return 0;
}

int GetCrossPositionPlaneLine(float *out, float *plane, float *p0, float *p1)
{
    float d[4] __attribute__((aligned(16)));
    float den;
    float t;

    vu0_sub3(d, p1, p0);
    den = vu0_dot3(d, plane);
    if (den < 0.0f ? -0.0001f < den : den < 0.0001f)
        return 0;
    t = -(vu0_dot3(p0, plane) + plane[3]) / den;
    if (t < 0.0f)
        return 0;
    if (1.0f < t)
        return 0;
    vu0_lerp3(out, p1, p0, t);
    return 1;
}

int IsOppositePlaneLine(float *plane, float *a, float *b)
{
    Vec4 d;
    float r;

    vu0_sub3(&d, b, a);
    r = vu0_dot3(plane, &d);
    if (r < 0.0f)
        return 1;
    return 0;
}

void GetPlaneFrom3Position(float *out, float *a, float *b, float *c)
{
    float d1[4] __attribute__((aligned(16)));
    float d2[4] __attribute__((aligned(16)));
    float w;

#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(b));
        vu0_load(6, (char *)(a));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(d1), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d1), "r"(b), "r"(a) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(c));
        vu0_load(6, (char *)(a));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(d2), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d2), "r"(c), "r"(a) : "$2", "memory");
#endif
    vu0_cross(out, d1, d2);
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(out));
        vu0_load(6, (char *)(a));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        { __typeof__((w) + 0) d_; __builtin_memcpy(&d_, &VF(6), sizeof(w)); w = d_; }
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2 %0, vf6\n"
                         : "=r"(w) : "r"(out), "r"(a) : "memory");
#endif
    out[3] = -w;
}

void GetCrossPositionOf3Plane(float *out, float *a, float *b, float *c)
{
    float A, B, C, D, E, F, ax, inv;

    A = b[1] * c[2] - c[1] * b[2];
    B = b[0] * c[2] - c[0] * b[2];
    C = b[0] * c[1] - c[0] * b[1];
    ax = a[0] * A;
    D = b[3] * c[2] - c[3] * b[2];
    E = b[3] * c[1] - c[3] * b[1];
    F = b[0] * c[3] - c[0] * b[3];
    inv = 1.0f / (ax - a[1] * B + a[2] * C);
    out[0] = (a[1] * D - a[3] * A - a[2] * E) * inv;
    out[1] = (a[3] * B - a[0] * D - a[2] * F) * inv;
    out[2] = (a[1] * F + a[0] * E - a[3] * C) * inv;
    out[3] = 1.0f;
}
