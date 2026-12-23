#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Edges and cliffs the player can catch when about to fall. */

#include "port.h"
#include "gc_global.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/player_operation.h"

#ifdef TARGET_PC
#define VSUB(out, a, b) \
    { EeReg o0 = EE_REG(a); \
        EeReg o1 = EE_REG(b); \
        EeReg o2 = EE_REG(out); \
        vu0_load(5, EE_ADDR(o0, 0x0)); \
        vu0_load(6, EE_ADDR(o1, 0x0)); \
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6)); \
        vu0_store(EE_ADDR(o2, 0x0), 5); }
#else
#define VSUB(out, a, b) \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" \
                         "lqc2 vf6, 0x0(%1)\n" \
                         "vsub.xyz vf5, vf5, vf6\n" \
                         "sqc2 vf5, 0x0(%2)\n" \
                         : : "r"(a), "r"(b), "r"(out) : "memory")
#endif
/* A macro, not an inline function: the register variables at the call site must reach the asm operands directly. */
#ifdef TARGET_PC
#define BARY(a, b, p, ps, pt) \
    { EeReg o0 = EE_REG(a); \
        EeReg o1 = EE_REG(b); \
        EeReg o2 = EE_REG(p); \
        EeReg o3 = EE_REG(ps); \
        EeReg o4 = EE_REG(pt); \
        EeReg r2 = {{0}}; \
        EeReg f2 = {{0}}; \
        EeReg f3 = {{0}}; \
        EeReg f0 = {{0}}; \
        EeReg f1 = {{0}}; \
        vu0_load(5, EE_ADDR(o0, 0x0)); \
        vu0_load(6, EE_ADDR(o1, 0x0)); \
        vu0_load(7, EE_ADDR(o2, 0x0)); \
        vu0_opmula(VF(5), VF(6)); \
        vu0_opmsub(&VF(8), VF(6), VF(5)); \
        vu0_sub(&VF(8), VU0_W, VF(8), VF(8)); \
        vu0_opmula(VF(8), VF(6)); \
        vu0_opmsub(&VF(9), VF(6), VF(8)); \
        vu0_sub(&VF(9), VU0_W, VF(9), VF(9)); \
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3)); \
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(7)); \
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0)); \
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1)); \
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2)); \
        r2 = vu0_qmfc2(10); \
        f2 = r2; \
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3)); \
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(5)); \
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0)); \
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1)); \
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2)); \
        r2 = vu0_qmfc2(10); \
        f3 = r2; \
        f0.f[0] = f2.f[0] / f3.f[0]; \
        vu0_opmula(VF(8), VF(5)); \
        vu0_opmsub(&VF(9), VF(5), VF(8)); \
        vu0_sub(&VF(9), VU0_W, VF(9), VF(9)); \
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3)); \
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(7)); \
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0)); \
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1)); \
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2)); \
        r2 = vu0_qmfc2(10); \
        f2 = r2; \
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3)); \
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(6)); \
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0)); \
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1)); \
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2)); \
        r2 = vu0_qmfc2(10); \
        f3 = r2; \
        f1.f[0] = f2.f[0] / f3.f[0]; \
        ee_store(EE_ADDR(o3, 0x0), f0, 4); \
        ee_store(EE_ADDR(o4, 0x0), f1, 4); }
#else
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
#endif

static int findNeighbourEdge(s128 *out, void *normal, void *a, void *b, void *surface);
static int findCrossedEdge(void *geom, Collision *col, Vec4 *a, Vec4 *b);

static Vec4 D_0017AE90 = {f: {0.0f, 0.0f, 0.0f, 1.0f}};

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
    vu0_sub3(e, vp[1], v0);
    vu0_cross(plane, e, YUnitVector);
    vu0_add3(e2, e, RO_0017E260);
    CompletePlaneD(plane, v0);
    if (GetPointDistanceFromPlane(plane, a) > 0.0f) {
        if (GetPlaneCrossPos(cross, plane, a, b)) {
            {
                register void *dp REGPIN("$5") = d;
                register float *ps REGPIN("$3");
                {
                    register void *cp REGPIN("$3") = cross;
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
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(q);
        EeReg o1 = EE_REG(t);
        EeReg o2 = EE_REG(v);
        vu0_load(8, EE_ADDR(o2, 0x0));
        vu0_load(18, EE_ADDR(o1, 0x0));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o0, 0x0));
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
    }
#else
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
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
#endif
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
                if (((int (*)(void *, void *, void *, void *, void *, float))findNeighbourEdge)(
                        out, normal, a, b, p, 0.0f))
                    return 1;
            }
        }
        p += 8;
    }
    }
    return 0;
}

static inline void normalize(Vec4 *out, Vec4 *v)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(out);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
        vu0_store(EE_ADDR(o1, 0x0), 5);
    }
#else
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
#endif
}

static inline float distXZ2(Vec4 *a, Vec4 *b)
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
        r2 = vu0_qmfc2(7);
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
#endif
    return d;
}

static inline void bary(Vec4 *a, Vec4 *b, Vec4 *p, float *s, float *t)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(a);
        EeReg o1 = EE_REG(b);
        EeReg o2 = EE_REG(p);
        EeReg o3 = EE_REG(s);
        EeReg o4 = EE_REG(t);
        EeReg r2 = {{0}};
        EeReg f2 = {{0}};
        EeReg f3 = {{0}};
        EeReg f0 = {{0}};
        EeReg f1 = {{0}};
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_load(7, EE_ADDR(o2, 0x0));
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
        r2 = vu0_qmfc2(10);
        f2 = r2;
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(5));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        r2 = vu0_qmfc2(10);
        f3 = r2;
        f0.f[0] = f2.f[0] / f3.f[0];
        vu0_opmula(VF(8), VF(5));
        vu0_opmsub(&VF(9), VF(5), VF(8));
        vu0_sub(&VF(9), VU0_W, VF(9), VF(9));
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(7));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        r2 = vu0_qmfc2(10);
        f2 = r2;
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        r2 = vu0_qmfc2(10);
        f3 = r2;
        f1.f[0] = f2.f[0] / f3.f[0];
        ee_store(EE_ADDR(o3, 0x0), f0, 4);
        ee_store(EE_ADDR(o4, 0x0), f1, 4);
    }
#else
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
#endif
}

static inline int inside(float *s, float *t)
{
    float m = -0.00002f;

    ASM_BARRIER_VOLATILE("" : : : "memory");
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
    vu0_sub3(&e, vp[1], &v0);
    vu0_cross(&plane, &e, &(*(Vec4 *)YUnitVector));
    vu0_add3(&e2, &e, &(*(Vec4 *)RO_0017E260));
    CompletePlaneD(&plane, &v0);
    if (GetPointDistanceFromPlane(&plane, b) > 0.0f) {
        if (GetPlaneCrossPos(&cross, &plane, b, last) || (a != 0 && GetPlaneCrossPos(&cross, &plane, b, a))) {
            int r;

            vu0_sub3(&d, &cross, &v0);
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

/* Looks for an edge of the neighbouring surfaces crossed between two points. */
static int findNeighbourEdge(s128 *out, void *normal, void *a, void *b, void *surface)
{
    int next[6];
    int *item = next;
    int i;

    if (GetCollisionDBNext3Direct(next, surface)) {
        for (i = 0; i < 3; i++, item += 2) {
            if (item[0] == 0)
                continue;
            if ((*GetCollisionDBAttributeAdr(item) & (0xF800ULL << 20)) == (0xA800ULL << 20))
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
    register char *chr REGPIN("$19");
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
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerHellDanger->status);
    m = *(int *)(((ObjCharacter *)chr)->anim);
    if (m != 0 && (m == PHMotionKind_PLAYER_RUN || m == PHMotionKind_PLAYER_RUN_WITH_SWORD))
        f = 0.855f;
    else
        f = 0.25f;
    off = &D_0017AE90;
    off->f[2] = f;
    transformPoint(&end, ((ObjCharacter *)chr)->worldQuat, ((ObjCharacter *)chr)->worldPos, off);
    col = (int *)(((ObjCharacter *)chr)->finder);
    if (detect(col, &hit, &normal, work + 0x50, &end))
        kind = 1;
    else
        kind = detect(col, &hit, &normal, work + 0x50, ((ObjCharacter *)chr)->worldPos) << 1;
    if (kind == 0)
        return;
    /* Permuter find: the redundant branch shifts register allocation. */
    vu0_scale3(&neg, &normal, -1.0f);
    if (kind == 2) {
        d = GetTurnYAngleFromGlobalDir(((ObjCharacter *)chr)->worldQuat, &neg);
        r = &rq;
        a = (int)(d * 32768.0f / 180.0f);
        q = (void *)((ObjCharacter *)chr)->worldQuat;
        {
            register void *yv REGPIN("$6") = &(*(Vec4 *)YUnitVector);
            void *pd = &dir;
            ASM_BARRIER("" : "+r"(pd) : "r"(yv));
            SetQuaternionByAxisRotateVWithNoRegularize(pd, -a, yv);
        }
        vu0_quatMul(r, q, &dir);
        SetLayoutClassRootQuaternion(chr, r);
        GetPlaneFittingPoint(&hit, &normal, ((ObjCharacter *)chr)->worldPos);
        vu0_scale3(&tmp, &normal, D_0017AE90.f[2]);
        vu0_add3(&hit, &hit, &tmp);
    } else {
        vu0_axisZ(&dir, ((ObjCharacter *)chr)->worldQuat);
        d = vu0_dot3(&neg, &dir);
        if (d < 0.0f ? -0.4f < d : d < 0.4f) {
            vu0_scale3(&tmp, &normal, 0.1f);
            vu0_add3(&hit, &hit, &tmp);
        }
        vu0_sub4(&tmp, &end, ((ObjCharacter *)chr)->worldPos);
        vu0_sub3(&hit, &hit, &tmp);
    }
    cp.q = hit.q;
    tmp.q = hit.q;
    cp.f[1] = cp.f[1] - 1.0f;
    if (ClipCollisionFinder(clip, &tmp, &cp, col)) {
        *(s128 *)(work + 0x60) = neg.q;
        CopyGeometryPointer(work + 0x70, clip);
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerHellDanger->status);
    }
}

/* Looks for a grabbable or climbable edge crossed by the way from last to b: tests the three edges of each such
   surface, checks that nothing blocks either side of the edge, and stores the edge and the position
   along it in geom. */
static int findCrossedEdge(void *geom, Collision *col, Vec4 *a, Vec4 *b)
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
            ASM_BARRIER("" : : "r"(n));
            if (p->id != 0) {
                unsigned EE_LONG attr = *GetCollisionDBAttributeAdr(p);
                unsigned EE_LONG m1 = attr & (0xF800ULL << 20);
                unsigned EE_LONG m2 = attr & (0xFE00ULL << 38);

                if (m1 == (0xA000ULL << 20) || m2 == (0x8C00ULL << 38)) {
                    e = edge;
                    GetCollisionDBLastPointOnCurrentPlane(&last, p, a);
                    GetCollisionDBEdgeInfo(edge, p);
                    for (i = 0; i < 3; i++, e++) {
                        ASM_BARRIER("" : : "r"(e));
                        if (e->valid != 0 && hitFaceEdge(vp, p, i, &hit, &last, a, b) != 0) {
                            Vec4 other;
                            Vec4 dir;
                            Vec4 r0;
                            Vec4 r1;
                            Vec4 r2;
                            char clip[0x50] __attribute__((aligned(16)));
                            Vec4 *p0 = vp[0];
                            Vec4 *p1 = vp[1];
                            float f = 1.0f - vu0_sqrt(distXZ2(&hit, p0) / distXZ2(p1, p0));

                            if (GetCollisionEdgePointerOtherSideCollisionEdge(&other, e)) {
                                Vec4 *plane = GetCollisionDBPlane(p);
                                Vec4 *side = GetCollisionDBPlane(&other);

                                vu0_sub3(&dir, p1, p0);
                                normalize(&dir, &dir);
                                vu0_lerp3(&hit, p0, p1, f);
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
    (*(s128 *)((char *)(arg1) + 0x50)) = (s128) *((s128 *)((ObjLayout *)GetLayoutClass(arg0))->worldPos);
    CharaCtrlResetScriptCtrlStatus(arg0, ScriptCtrlDef_SCRPlayerFallDanger->status);
    CharaCtrlResetScriptCtrlStatus(arg0, ScriptCtrlDef_SCRPlayerHellDanger->status);
}

/* Resets the cliff avoidance work. */
void player_resetAvoidDangerCliffWork(int arg0, void *arg1)
{
    (*(int *)((char *)(arg1) + 0)) = 0;
    CopyGeometryPointer(arg1 + 0x10, InitialGeometryPointer);
    CopyGeometryPointer(arg1 + 0x70, InitialGeometryPointer);
    (*(s128 *)((char *)(arg1) + 0x50)) = (s128) *((s128 *)((ObjLayout *)GetLayoutClass(arg0))->worldPos);
    CharaCtrlResetScriptCtrlStatus(arg0, ScriptCtrlDef_SCRPlayerFallDanger->status);
    CharaCtrlResetScriptCtrlStatus(arg0, ScriptCtrlDef_SCRPlayerHellDanger->status);
}

/* Looks for a cliff edge to hang from and sets the control status. */
void player_CliffDetect(void *arg0, int arg1)
{
    ObjCharacter *temp_s0;

    temp_s0 = GetCharacterClass(arg0);
    CharaCtrlResetScriptCtrlStatus(arg0, ScriptCtrlDef_SCRPlayerFallDanger->status);
    if (findCrossedEdge(arg1 + 0x10, temp_s0->finder, (int)temp_s0->lastWorldPos,
                        (int)temp_s0->worldPos) != 0) {
        CharaCtrlSetScriptCtrlStatus(arg0, ScriptCtrlDef_SCRPlayerFallDanger->status);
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
    ((ClimbInfo *)((ObjCharacter *)c)->edgeInfo)->edge = 1;
    CopyGeometryPointer(((ClimbInfo *)((ObjCharacter *)c)->edgeInfo)->edgePoint, g);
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
    ((ClimbInfo *)((ObjCharacter *)c)->edgeInfo)->edge = 1;
    CopyGeometryPointer(((ClimbInfo *)((ObjCharacter *)c)->edgeInfo)->edgePoint, gp);
}

/* Parents the layout object to the point in the cliff work. */
int player_setHellDangerPoint(int a, int b, int c, int d)
{
    return ParentLayoutObj(a, b + 112, c, d);
}

/* Per-frame cliff avoidance: the hell danger check, then the fall danger edge. */
void player_AvoidDangerCliff(void *chara, int work)
{
    ObjCharacter *cls;
    s128 *pos;
    s128 *last;

    player_HellDangerDetect(chara, work);
    cls = GetCharacterClass(chara);
    CharaCtrlResetScriptCtrlStatus(chara, ScriptCtrlDef_SCRPlayerFallDanger->status);
    if (findCrossedEdge(work + 0x10, cls->finder, (int)cls->lastWorldPos, (int)cls->worldPos) != 0) {
        CharaCtrlSetScriptCtrlStatus(chara, ScriptCtrlDef_SCRPlayerFallDanger->status);
    }
    pos = (s128 *)((ObjLayout *)GetLayoutClass(chara))->worldPos;
    last = (s128 *)(work + 0x50);
    if (0.009999997913837433f < vu0_distSq((float *)last, (float *)pos)) {
        *last = *pos;
    }
}
