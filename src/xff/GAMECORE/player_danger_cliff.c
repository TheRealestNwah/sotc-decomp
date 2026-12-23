/* Edges and cliffs the player can catch when about to fall. */

#include "gamecore/player_operation.h"

#define VSUB(out, a, b) \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" \
                         "lqc2 vf6, 0x0(%1)\n" \
                         "vsub.xyz vf5, vf5, vf6\n" \
                         "sqc2 vf5, 0x0(%2)\n" \
                         : : "r"(a), "r"(b), "r"(out) : "memory")
/* A macro, not an inline function: the register variables at the call site must reach the asm operands directly. */
#define BARY(a, b, p, ps, pt) \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" \
                         "lqc2 vf6, 0x0(%1)\n" \
                         "lqc2 vf7, 0x0(%2)\n" \
                         "vopmula.xyz ACC, vf5, vf6\n" \
                         "vopmsub.xyz vf8, vf6, vf5\n" \
                         "vsub.w vf8, vf8, vf8\n" \
                         "vopmula.xyz ACC, vf8, vf6\n" \
                         "vopmsub.xyz vf9, vf6, vf8\n" \
                         "vsub.w vf9, vf9, vf9\n" \
                         "vaddw.x vf10, vf0, vf0w\n" \
                         "vmul.xyz vf11, vf9, vf7\n" \
                         "vaddax.x ACC, vf0, vf11x\n" \
                         "vmadday.x ACC, vf10, vf11y\n" \
                         "vmaddz.x vf10, vf10, vf11z\n" \
                         "qmfc2.ni $2, vf10\n" \
                         "mtc1 $2, $f2\n" \
                         "vaddw.x vf10, vf0, vf0w\n" \
                         "vmul.xyz vf11, vf9, vf5\n" \
                         "vaddax.x ACC, vf0, vf11x\n" \
                         "vmadday.x ACC, vf10, vf11y\n" \
                         "vmaddz.x vf10, vf10, vf11z\n" \
                         "qmfc2.ni $2, vf10\n" \
                         "mtc1 $2, $f3\n" \
                         "div.s $f0, $f2, $f3\n" \
                         "vopmula.xyz ACC, vf8, vf5\n" \
                         "vopmsub.xyz vf9, vf5, vf8\n" \
                         "vsub.w vf9, vf9, vf9\n" \
                         "vaddw.x vf10, vf0, vf0w\n" \
                         "vmul.xyz vf11, vf9, vf7\n" \
                         "vaddax.x ACC, vf0, vf11x\n" \
                         "vmadday.x ACC, vf10, vf11y\n" \
                         "vmaddz.x vf10, vf10, vf11z\n" \
                         "qmfc2.ni $2, vf10\n" \
                         "mtc1 $2, $f2\n" \
                         "vaddw.x vf10, vf0, vf0w\n" \
                         "vmul.xyz vf11, vf9, vf6\n" \
                         "vaddax.x ACC, vf0, vf11x\n" \
                         "vmadday.x ACC, vf10, vf11y\n" \
                         "vmaddz.x vf10, vf10, vf11z\n" \
                         "qmfc2.ni $2, vf10\n" \
                         "mtc1 $2, $f3\n" \
                         "div.s $f1, $f2, $f3\n" \
                         "swc1 $f0, 0x0(%3)\n" \
                         "swc1 $f1, 0x0(%4)\n" \
                         : : "r"(a), "r"(b), "r"(p), "r"(ps), "r"(pt) : "$2", "$f0", "$f1", "$f2", "$f3", "memory")

static int func_0007DCB8(s128 *out, void *normal, void *a, void *b, void *surface);
static int func_0007E608(void *geom, Collision *col, Vec4 *a, Vec4 *b);

static Vec4 D_0017AE90 = {f: {0.0f, 0.0f, 0.0f, 1.0f}};

static inline void quatMul(void *d, void *a, void *b)
{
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
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vsub(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void vadd(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void vcross(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline int ok(float *s, float *t)
{
    float m = -0.00002f;
    return *s > m && *t > m && *s + *t - 1.0f < 0.00002f;
}

static inline int hitEdge(void *surface, int index, s128 *out, void *normal, void *a, void *b)
{
    s128 *vp[2];
    Vec v0;
    Vec e;
    Vec e2;
    Vec plane;
    Vec cross;
    Vec d;
    float s, t;
    int r;

    GetCollisionDBEdgeVertexPoint(vp, surface, index);
    *(s128 *)v0 = *vp[0];
    vsub(e, vp[1], v0);
    vcross(plane, e, YUnitVector);
    vadd(e2, e, RO_0017E260);
    CompletePlaneD(plane, v0);
    if (GetPointDistanceFromPlane(plane, a) > 0.0f) {
        if (GetPlaneCrossPos(cross, plane, a, b)) {
            {
                register void *dp __asm__("$5") = d;
                register float *ps __asm__("$3");
                {
                    register void *cp __asm__("$3") = cross;
                    VSUB(dp, cp, v0);
                }
                ps = &s;
                BARY(e, e2, dp, ps, &t);
                r = ok(&s, &t);
                if (!r) {
                    BARY(e2, RO_0017E260, dp, ps, &t);
                    r = ok(&s, &t);
                }
            }
            if (r) {
                *out = *(s128 *)cross;
                if (normal)
                    GetNormalPlane(normal, plane);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

static inline void transformPoint(void *out, void *q, void *t, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf18, 0x0(%1)\n"
                         "vmove.w vf18, vf0\n"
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
                         : : "r"(q), "r"(t), "r"(v));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

static inline void vscale(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vsub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vsub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatDir(void *out, void *q)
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
                         : : "r"(out), "r"(q) : "memory");
}

static inline float dot3(void *a, void *b)
{
    float d;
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
    return d;
}

static inline int detect(int *col, void *out, void *normal, void *a, void *b)
{
    int n;
    char *p;

    n = col[0];
    if (col[1] < n)
        n = col[1];
    if (n != 0) {
    p = (char *)col[3];
    while (n-- != 0) {
        if (*(int *)p != 0) {
            if ((*GetCollisionDBAttributeAdr(p) & 0xF80000000ULL) == 0xA80000000ULL) {
                if (((int (*)(void *, void *, void *, void *, void *, float))func_0007DCB8)(out, normal, a, b, p, 0.0f))
                    return 1;
            }
        }
        p += 8;
    }
    }
    return 0;
}

static inline void subXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void crossXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void normalize(Vec4 *out, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(v), "r"(out), "r"(out) : "memory");
}

static inline void lerpXYZ(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         : : "r"(a), "r"(b), "f"(t), "r"(out) : "$8", "memory");
}

static inline float distXZ2(Vec4 *a, Vec4 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline float squareRoot(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void bary(Vec4 *a, Vec4 *b, Vec4 *p, float *s, float *t)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "lqc2 vf7, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf8, vf6, vf5\n"
                         "vsub.w vf8, vf8, vf8\n"
                         "vopmula.xyz ACC, vf8, vf6\n"
                         "vopmsub.xyz vf9, vf6, vf8\n"
                         "vsub.w vf9, vf9, vf9\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf7\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf5\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s $f0, $f2, $f3\n"
                         "vopmula.xyz ACC, vf8, vf5\n"
                         "vopmsub.xyz vf9, vf5, vf8\n"
                         "vsub.w vf9, vf9, vf9\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf7\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf6\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s $f1, $f2, $f3\n"
                         "swc1 $f0, 0x0(%3)\n"
                         "swc1 $f1, 0x0(%4)\n"
                         :
                         : "r"(a), "r"(b), "r"(p), "r"(s), "r"(t), "r"(s), "r"(t), "r"(s)
                         : "$f0", "$f1", "$f2", "$f3", "memory");
}

static inline int inside(float *s, float *t)
{
    float m = -0.00002f;

    __asm__ __volatile__("" : : : "memory");
    return *s > m && *t > m && *s + *t - 1.0f < 0.00002f;
}

static inline int hitFaceEdge(Vec4 **vp, FaceSurface *p, int i, Vec4 *hit, Vec4 *last, Vec4 *a, Vec4 *b)
{
    Vec4 v0;
    Vec4 e;
    Vec4 e2;
    Vec4 plane;
    Vec4 cross;
    Vec4 d;
    float s;
    float t;

    GetCollisionDBEdgeVertexPoint(vp, p, i);
    v0.q = vp[0]->q;
    subXYZ(&e, vp[1], &v0);
    crossXYZ(&plane, &e, &(*(Vec4 *)YUnitVector));
    addXYZ(&e2, &e, &(*(Vec4 *)RO_0017E260));
    CompletePlaneD(&plane, &v0);
    if (GetPointDistanceFromPlane(&plane, b) > 0.0f) {
        if (GetPlaneCrossPos(&cross, &plane, b, last) || (a != 0 && GetPlaneCrossPos(&cross, &plane, b, a))) {
            int r;

            subXYZ(&d, &cross, &v0);
            bary(&e, &e2, &d, &s, &t);
            r = inside(&s, &t);
            if (!r) {
                bary(&e2, &(*(Vec4 *)RO_0017E260), &d, &s, &t);
                r = inside(&s, &t);
            }
            if (r) {
                hit->q = cross.q;
                return 1;
            }
        }
    }
    return 0;
}

static inline float distanceSquare(float *a, float *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

/* Looks for an edge of the neighbouring surfaces crossed between two points. */
static int func_0007DCB8(s128 *out, void *normal, void *a, void *b, void *surface)
{
    int next[6];
    int *item = next;
    int i;

    if (GetCollisionDBNext3Direct(next, surface)) {
        for (i = 0; i < 3; i++, item += 2) {
            if (item[0] == 0)
                continue;
            if ((*GetCollisionDBAttributeAdr(item) & (0xF800UL << 20)) == (0xA800UL << 20))
                continue;
            if (!(GetCollisionDBPlane(item)[1] >= 0.0f))
                continue;
            if (hitEdge(surface, i, out, normal, a, b))
                return 1;
        }
    }
    return 0;
}

/* Looks for an edge to catch when the player is about to fall to death. */
void player_HellDangerDetect(int obj, char *work)
{
    Vec4 hit;
    Vec4 normal;
    Vec4 end;
    Vec4 neg;
    Vec4 rq;
    Vec4 dir;
    Vec4 tmp;
    Vec4 cp;
    char clip[0x50];
    register char *chr asm("$19");
    int *col;
    int m;
    int kind;
    float d;
    void *q;
    short a;
    Vec4 *r;
    float f;
    Vec4 *off;

    chr = GetCharacterClass(obj);
    CharaCtrlResetScriptCtrlStatus(obj, *(int *)(((char *)ScriptCtrlDef_SCRPlayerHellDanger) + 4));
    m = *(int *)(chr + 0x1C0);
    if (m != 0 && (m == PHMotionKind_PLAYER_RUN || m == PHMotionKind_PLAYER_RUN_WITH_SWORD))
        f = 0.855f;
    else
        f = 0.25f;
    off = &D_0017AE90;
    off->f[2] = f;
    transformPoint(&end, *(void **)(chr + 0x13C), *(void **)(chr + 0x134), off);
    col = (int *)(chr + 0xE20);
    if (detect(col, &hit, &normal, work + 0x50, &end))
        kind = 1;
    else
        kind = detect(col, &hit, &normal, work + 0x50, *(void **)(chr + 0x134)) << 1;
    if (kind == 0)
        return;
    /* Permuter find: the redundant branch shifts register allocation. */
    vscale(&neg, &normal, -1.0f);
    if (kind == 2) {
        d = GetTurnYAngleFromGlobalDir(*(void **)(chr + 0x13C), &neg);
        r = &rq;
        a = (int)(d * 32768.0f / 180.0f);
        q = *(void **)(chr + 0x13C);
        {
            register void *yv asm("$6") = &(*(Vec4 *)YUnitVector);
            void *pd = &dir;
            __asm__("" : "+r"(pd) : "r"(yv));
            SetQuaternionByAxisRotateVWithNoRegularize(pd, -a, yv);
        }
        quatMul(r, q, &dir);
        SetLayoutClassRootQuaternion(chr, r);
        GetPlaneFittingPoint(&hit, &normal, *(void **)(chr + 0x134));
        vscale(&tmp, &normal, D_0017AE90.f[2]);
        vadd3(&hit, &hit, &tmp);
    } else {
        quatDir(&dir, *(void **)(chr + 0x13C));
        d = dot3(&neg, &dir);
        if (d < 0.0f ? -0.4f < d : d < 0.4f) {
            vscale(&tmp, &normal, 0.1f);
            vadd3(&hit, &hit, &tmp);
        }
        vsub4(&tmp, &end, *(void **)(chr + 0x134));
        vsub3(&hit, &hit, &tmp);
    }
    cp.q = hit.q;
    tmp.q = hit.q;
    cp.f[1] = cp.f[1] - 1.0f;
    if (ClipCollisionFinder(clip, &tmp, &cp, col)) {
        *(s128 *)(work + 0x60) = neg.q;
        CopyGeometryPointer(work + 0x70, clip);
        CharaCtrlSetScriptCtrlStatus(obj, *(int *)(((char *)ScriptCtrlDef_SCRPlayerHellDanger) + 4));
    }
}

/* Looks for a grabbable or climbable edge crossed by the way from last to b: tests the three edges of each such
   surface, checks that nothing blocks either side of the edge, and stores the edge and the position
   along it in geom. */
static int func_0007E608(void *geom, Collision *col, Vec4 *a, Vec4 *b)
{
    Edge edge[3];
    Vec4 last;
    Vec4 hit;
    Vec4 *vp[2];
    int n = col->count;
    FaceSurface *p;
    Edge *e;
    int i;

    if (col->max < n)
        n = col->max;
    if (n != 0) {
        for (p = col->surface; n-- != 0; p++) {
            /* The empty asm rank n and e for the saved registers, like the repeated operands above. */
            __asm__("" : : "r"(n));
            if (p->id != 0) {
                unsigned long attr = *GetCollisionDBAttributeAdr(p);
                unsigned long m1 = attr & (0xF800UL << 20);
                unsigned long m2 = attr & (0xFE00UL << 38);

                if (m1 == (0xA000UL << 20) || m2 == (0x8C00UL << 38)) {
                    e = edge;
                    GetCollisionDBLastPointOnCurrentPlane(&last, p, a);
                    GetCollisionDBEdgeInfo(edge, p);
                    for (i = 0; i < 3; i++, e++) {
                        __asm__("" : : "r"(e));
                        if (e->valid != 0 && hitFaceEdge(vp, p, i, &hit, &last, a, b) != 0) {
                            Vec4 other;
                            Vec4 dir;
                            Vec4 r0;
                            Vec4 r1;
                            Vec4 r2;
                            char clip[0x50] __attribute__((aligned(16)));
                            Vec4 *p0 = vp[0];
                            Vec4 *p1 = vp[1];
                            float f = 1.0f - squareRoot(distXZ2(&hit, p0) / distXZ2(p1, p0));

                            if (GetCollisionEdgePointerOtherSideCollisionEdge(&other, e)) {
                                Vec4 *plane = GetCollisionDBPlane(p);
                                Vec4 *side = GetCollisionDBPlane(&other);

                                subXYZ(&dir, p1, p0);
                                normalize(&dir, &dir);
                                lerpXYZ(&hit, p0, p1, f);
                                charrootdyn_getEdgeEffectivityCheckRayPosition(&r0, &r1, &r2, plane, side, &hit, &dir,
                                                                               0.1f);
                                if (ClipCollisionFinder(clip, &r1, &r0, col))
                                    continue;
                                if (ClipCollisionFinder(clip, &r0, &r2, col))
                                    continue;
                            }
                            MakeGeometryPointerCollisionEdgeInfo(geom, e, 0, f);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

/* Clears the cliff avoidance work and its control status. */
void player_initAvoidDangerCliffWork(int arg0, void *arg1)
{
    (*(int *)((char *)(arg1) + 0)) = 0;
    CopyGeometryPointer(arg1 + 0x10, InitialGeometryPointer);
    CopyGeometryPointer(arg1 + 0x70, InitialGeometryPointer);
    (*(s128 *)((char *)(arg1) + 0x50)) = (s128) *(*(s128 **)((char *)(GetLayoutClass(arg0)) + 0x134));
    CharaCtrlResetScriptCtrlStatus(arg0, (*(int *)((char *)(ScriptCtrlDef_SCRPlayerFallDanger) + 4)));
    CharaCtrlResetScriptCtrlStatus(arg0, (*(int *)((char *)(ScriptCtrlDef_SCRPlayerHellDanger) + 4)));
}

/* Resets the cliff avoidance work. */
void player_resetAvoidDangerCliffWork(int arg0, void *arg1)
{
    (*(int *)((char *)(arg1) + 0)) = 0;
    CopyGeometryPointer(arg1 + 0x10, InitialGeometryPointer);
    CopyGeometryPointer(arg1 + 0x70, InitialGeometryPointer);
    (*(s128 *)((char *)(arg1) + 0x50)) = (s128) *(*(s128 **)((char *)(GetLayoutClass(arg0)) + 0x134));
    CharaCtrlResetScriptCtrlStatus(arg0, (*(int *)((char *)(ScriptCtrlDef_SCRPlayerFallDanger) + 4)));
    CharaCtrlResetScriptCtrlStatus(arg0, (*(int *)((char *)(ScriptCtrlDef_SCRPlayerHellDanger) + 4)));
}

/* Looks for a cliff edge to hang from and sets the control status. */
void player_CliffDetect(void *arg0, int arg1)
{
    void *temp_s0;

    temp_s0 = GetCharacterClass(arg0);
    CharaCtrlResetScriptCtrlStatus(arg0, (*(int *)((char *)(ScriptCtrlDef_SCRPlayerFallDanger) + 4)));
    if (func_0007E608(arg1 + 0x10, temp_s0 + 0xE20, (*(int *)((char *)(temp_s0) + 0x138)),
                      (*(int *)((char *)(temp_s0) + 0x134))) != 0) {
        CharaCtrlSetScriptCtrlStatus(arg0, (*(int *)((char *)(ScriptCtrlDef_SCRPlayerFallDanger) + 4)));
    }
}

/* Puts the player's collision work onto the found edge. */
void player_setDangerEdgePoint(void *a, char *b)
{
    char *g = b + 0x10;
    char *c = GetCharacterClass(a);
    charrootdyn_setVColFindFlag(c, g, 0.0f);
    charrootdyn_resetVColEdgeFindFlag(c);
    AddTwoWayLinkNext(GetLayoutClass(GetGeometryPointerObject(g)) + 0x118, c + 0xF60);
    *(int *)(c + 0xE70) = 1;
    CopyGeometryPointer(c + 0xE90, g);
}

/* The same, on the plane on the other side of the edge. */
void player_setDangerEdgeOtherSidePlanePoint(void *obj, char *edge)
{
    char *gp = edge + 0x10;
    char *c;

    ExchangeGeometryPointerCollisionEdgeOtherSideInfo(gp, gp);
    c = GetCharacterClass(obj);
    charrootdyn_setVColFindFlag(c, gp, 0.0f);
    charrootdyn_resetVColEdgeFindFlag(c);
    AddTwoWayLinkNext(GetLayoutClass(GetGeometryPointerObject(gp)) + 0x118, c + 0xF60);
    *(int *)(c + 0xE70) = 1;
    CopyGeometryPointer(c + 0xE90, gp);
}

/* Parents the layout object to the point in the cliff work. */
int player_setHellDangerPoint(int a, int b, int c, int d)
{
    return ParentLayoutObj(a, b + 112, c, d);
}

/* Per-frame cliff avoidance: the hell danger check, then the fall danger edge. */
void player_AvoidDangerCliff(void *chara, int work)
{
    char *cls;
    s128 *pos;
    s128 *last;

    player_HellDangerDetect(chara, work);
    cls = GetCharacterClass(chara);
    CharaCtrlResetScriptCtrlStatus(chara, *(int *)((char *)ScriptCtrlDef_SCRPlayerFallDanger + 4));
    if (func_0007E608(work + 0x10, cls + 0xE20, *(int *)(cls + 0x138), *(int *)(cls + 0x134)) != 0) {
        CharaCtrlSetScriptCtrlStatus(chara, *(int *)((char *)ScriptCtrlDef_SCRPlayerFallDanger + 4));
    }
    pos = *(s128 **)(GetLayoutClass(chara) + 0x134);
    last = (s128 *)(work + 0x50);
    if (0.009999997913837433f < distanceSquare((float *)last, (float *)pos)) {
        *last = *pos;
    }
}
