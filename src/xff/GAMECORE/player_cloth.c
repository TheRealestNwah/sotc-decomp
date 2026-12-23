/* The cloth dynamics of the player's mantle and fringe, and the demo cloth collision functions. */

#include "gamecore/player_operation.h"

#define ALIGNED __attribute__((aligned(16)))
/* The same block as mulMat4, as a macro, so a pinned pointer keeps its register. */
#define XFORM(dst_, vec_, mat_) \
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n" \
                         "lqc2 vf14, 0x0(%2)\n" \
                         "lqc2 vf15, 0x10(%2)\n" \
                         "lqc2 vf16, 0x20(%2)\n" \
                         "lqc2 vf17, 0x30(%2)\n" \
                         "vmulax.xyzw ACC, vf14, vf8x\n" \
                         "vmadday.xyzw ACC, vf15, vf8y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf8z\n" \
                         "vmaddw.xyzw vf10, vf17, vf8w\n" \
                         "sqc2 vf10, 0x0(%0)\n" \
                         : : "r"(dst_), "r"(vec_), "r"(mat_) : "memory")
/* Pushes the point p out of a cylinder of radius 0.2 around the z axis of world; local is p in its space. */
#define PUSH_OUT(world)                                              \
    {                                                                \
        float d = len2xy(&local);                                    \
                                                                     \
        if (d < 0.2f * 0.2f) {                                       \
            FVec4 *point;                                             \
                                                                     \
            scaleXY(&local, 0.2f / fsqrt(d));                        \
            mulMat4(p, &local, &(world));                            \
            point = p;                                               \
            clampLength(point, point, prev, length, limit);          \
        }                                                            \
    }
#define XFORM_V(dst, src, m)                                  \
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"             \
                         "lqc2 vf14, 0x0(%2)\n"            \
                         "lqc2 vf15, 0x10(%2)\n"           \
                         "lqc2 vf16, 0x20(%2)\n"           \
                         "lqc2 vf17, 0x30(%2)\n"           \
                         "vmulax.xyzw ACC, vf14, vf8x\n"   \
                         "vmadday.xyzw ACC, vf15, vf8y\n"  \
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"  \
                         "vmaddw.xyzw vf10, vf17, vf8w\n"  \
                         "sqc2 vf10, 0x0(%0)\n"            \
                         : : "r"(dst), "r"(src), "r"(m) : "memory")
#define INVERT(dst, src) \
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n" \
                         "vsubw.x vf25, vf0, vf0w\n" \
                         "vmulx.xyz vf28, vf24, vf25x\n" \
                         "vsub.w vf28, vf28, vf28\n" \
                         "lq $8, 0x0(%1)\n" \
                         "lq $9, 0x10(%1)\n" \
                         "lq $10, 0x20(%1)\n" \
                         "qmfc2.ni $11, vf0\n" \
                         "pextlw $12, $9, $8\n" \
                         "pextuw $13, $9, $8\n" \
                         "pextlw $14, $11, $10\n" \
                         "pextuw $15, $11, $10\n" \
                         "pcpyld $8, $14, $12\n" \
                         "pcpyud $9, $12, $14\n" \
                         "pcpyld $10, $15, $13\n" \
                         "pcpyud $11, $13, $15\n" \
                         "qmtc2.ni $8, vf24\n" \
                         "qmtc2.ni $9, vf25\n" \
                         "qmtc2.ni $10, vf26\n" \
                         "vmulax.xyzw ACC, vf24, vf28x\n" \
                         "vmadday.xyzw ACC, vf25, vf28y\n" \
                         "vmaddaz.xyzw ACC, vf26, vf28z\n" \
                         "vmaddw.xyzw vf29, vf0, vf28w\n" \
                         "vsub.w vf29, vf29, vf29\n" \
                         "vadd.w vf29, vf29, vf0\n" \
                         "sqc2 vf24, 0x0(%0)\n" \
                         "sqc2 vf25, 0x10(%0)\n" \
                         "sqc2 vf26, 0x20(%0)\n" \
                         "sqc2 vf29, 0x30(%0)\n" \
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory")

static void func_0007EF98(Cloth *cloth, char *layout, ClothParam *param);
static void func_000800B8(char *c, char *lc);
static void func_00080960(Chain *c, char *lay);
static int func_00080AF8(float *pos);
static int func_00080C98(float *pos, Collider *c);
static int func_00080E68(float *pos, Collider *c);
static int func_00081248(float *pos);
static int func_000813E8(Item *it);
static int func_00081450(float *p, int layout);
static int func_00081640(float *v);
static int func_00081670(void *out, int layout);
static int func_00081800(float *p, int layout);
static int func_00081B68(float *pos, void *obj);
static int func_00081E60(void *out, int layout);

static inline void quatToMatrix(void *m, void *q)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         :
                         : "r"(q), "r"(m));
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
                         : : "r"(out), "r"(quat) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}

static inline void mulMat4(void *dst, void *vec, void *mat)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(dst), "r"(vec), "r"(mat) : "memory");
}

static inline void matInverseAny(void *dst, void *src)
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

static inline void add3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float fsqrt(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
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

static inline int ok(float *s, float *t)
{
    float m = -0.00002f;
    return *s > m && *t > m && *s + *t - 1.0f < 0.00002f;
}

static inline float len2xy(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

static inline void scaleXY(void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "mfc1 $8, %1\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xy vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "f"(s) : "$8", "memory");
}

static inline void placementMatrixAny(void *m, void *q, void *position)
{
    quatToMatrix(m, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(position)
                         : "memory");
}

static inline void crossV(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalize3InPlace(void *v)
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

static inline float distXYZ(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void sub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float inverseLength(void *delta, void *a, void *b)
{
    float r;
    int bits;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf8, vf5, vf6\n"
                         "vmul.xyz vf7, vf8, vf8\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vrsqrt Q, vf0w, vf7x\n"
                         "sqc2 vf8, 0x0(%3)\n"
                         "vwaitq\n"
                         "cfc2.ni %0, $vi22\n"
                         : "=r"(bits) : "r"(a), "r"(b), "r"(delta) : "memory");
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(bits));
    return r;
}

static inline void addScaled(void *out, void *base, void *delta, float s)
{
    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "vadd.xyz vf7, vf7, vf5\n"
                         "sqc2 vf7, 0x0(%3)\n"
                         : : "r"(base), "r"(delta), "f"(s), "r"(out) : "$8", "memory");
}

/* Pulls a cloth point back to its rest distance from the previous one when it has stretched. */
static inline void clampLength(FVec4 *out, FVec4 *p, FVec4 *prev, float length, float limit)
{
    FVec4 delta ALIGNED;
    float q = inverseLength(&delta, p, prev);

    if (q < limit)
        addScaled(out, prev, &delta, length * q);
}

static inline float rsqrtDist(float *dst, float *a, float *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vsub.xyzw vf8, vf5, vf6\n"
                         "vmul.xyz vf7, vf8, vf8\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vrsqrt Q, vf0w, vf7x\n"
                         "sqc2 vf8, 0x0(%1)\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(dst), "r"(a), "r"(b) : "$2", "memory");
    return r;
}

static inline void pushOut(float *p0, float *p1, float *d, float s)
{
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "vadd.xyz vf7, vf7, vf5\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(p0), "r"(p1), "r"(d), "f"(s) : "$8", "memory");
}

static inline void execMantleCloth(char *cloth, char *lay, float x, float y, int arg, float f8, float fC,
                                   float f0, float f4, short s10, short s12, short s14, ClothParam *param)
{
    param->f0 = f0;
    param->s10 = s10;
    param->f4 = f4;
    param->f8 = f8;
    param->fC = fC;
    param->s12 = s12;
    param->s14 = s14;
    getClothDynamics(cloth, lay, x, y, arg, func_0007EF98, param);
}

static inline float diffRsqrt(float *out, float *a, float *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vsub.xyzw vf8, vf5, vf6\n"
                         "vmul.xyz vf7, vf8, vf8\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vrsqrt Q, vf0w, vf7x\n"
                         "sqc2 vf8, 0x0(%1)\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(out), "r"(a), "r"(b) : "$2", "memory");
    return r;
}

static inline void addScaledFloat(float *out, float *base, float *v, float s)
{
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2 $8, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "vadd.xyz vf7, vf7, vf5\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(base), "r"(v), "f"(s) : "$8", "memory");
}

static inline void matApplyFloat(float *out, float *m, float *v)
{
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
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline float lenSqXY(float *v)
{
    float r;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2 $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
    return r;
}

static inline void scaleXYFloat(float *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "mfc1 $8, %1\n"
                         "qmtc2 $8, vf6\n"
                         "vmulx.xy vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "f"(s) : "$8", "memory");
}

static inline void matInverseFloat(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2 $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2 $8, vf24\n"
                         "qmtc2 $9, vf25\n"
                         "qmtc2 $10, vf26\n"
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

static inline float fsqrtc(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x) : "$f12");
    return r;
}

static inline float sqrtF(float x)
{
    __asm__ __volatile__("sqrt.s %0, %0" : "+f"(x));
    return x;
}

/* Mantle cloth callback: keeps neighbouring points together, then pushes them out of the cylinders around the
   player's two legs and the one between them. */
static void func_0007EF98(Cloth *cloth, char *layout, ClothParam *param)
{
    {
        ClothDesc *desc = cloth->desc;
        ClothRow *rows = cloth->rows;
        int n = desc->rows;
        int last = desc->cols - 1;
        int i;

        for (i = 1; i < n; i++) {
            int j = i - 1;
            int k = n - 1 - i;
            FVec4 *prev = rows[j].points + 1;
            FVec4 *cur = rows[i].points + 1;
            FVec4 *prev2 = rows[n - i].points + 1;
            FVec4 *cur2 = rows[k].points + 1;
            float *up = *(float **)((char *)desc->lengths + j * 0x24);
            float *down = *(float **)((char *)desc->lengths + k * 0x24);
            float length = up[0], length2 = down[0];
            float limit = up[1], limit2 = down[1];
            int c = last;

            while (--c != -1) {
                FVec4 *point = cur;
                FVec4 *point2 = cur2;

                clampLength(point, point, prev, length, limit);
                /* These two weigh the point pointers and the loop counter as the Original does. */
                __asm__("" : : "r"(cur));
                __asm__("" : : "r"(cur));
                clampLength(point2, point2, prev2, length2, limit2);
                prev++;
                cur++;
                prev2++;
                cur2++;
            }
        }
    }
    {
        FVec4 posB ALIGNED;
        FVec4 posA ALIGNED;
        FMatrix mid ALIGNED;
        FMatrix invMid ALIGNED;
        FMatrix a ALIGNED;
        FMatrix b ALIGNED;
        float dist;
        float w, heightA, heightB;
        void (*callback)(FVec4 *, int, FVec4 *);
        int arg;

        dist = 0.0f;
        w = param->s10 * 0.2f;
        heightA = param->f8;
        heightB = param->fC;
        iosTransMatrixF(&a, *(char **)(layout + 0x158) + 0x280, dist, dist, param->f0);
        iosTransMatrixF(&b, *(char **)(layout + 0x158), dist, dist, param->f4);
        iosMulRotMatrixXInt16(&a, &a, param->s12);
        iosMulRotMatrixXInt16(&b, &b, param->s14);
        D_0017AEB0.f[1] = heightA;
        mulMat4(&posA, &D_0017AEB0, &a);
        D_0017AEB0.f[1] = heightB;
        mulMat4(&posB, &D_0017AEB0, &b);
        {
            FMatrix inv ALIGNED;
            FVec4 local ALIGNED;
            FVec4 dir ALIGNED, axis ALIGNED, sideB ALIGNED, sideA ALIGNED, quat ALIGNED;

            { matInverseAny(&inv, &a); }
            { mulMat4(&local, &posB, &inv); }
            if (!(local.f[2] < dist)) {
                mulMat4(&sideB, &XUnitVectorInv, &b);
                mulMat4(&sideA, &XUnitVector, &a);
                add3(&sideB, &sideB, &sideA);
                sub3(&dir, &posA, &posB);
                crossV(&axis, &sideB, &dir);
                crossV(&dir, &sideB, &axis);
                normalize3InPlace(&dir);
                normalize3InPlace(&axis);
                dist = distXYZ(&posB, &posA);
                GetQuaternionByAxisDirZY(&quat, &dir, &axis);
                placementMatrixAny(&mid, &quat, &posA);
                D_0017AEB0.f[1] = -w;
                mulMat4(&mid.row[3], &D_0017AEB0, &mid);
            }
        }
        {
            FVec4 offsetA ALIGNED, offsetB ALIGNED;
            FMatrix invA ALIGNED, invB ALIGNED;

            offsetA.f[0] = 0.0f;
            offsetA.f[1] = -(w - heightA);
            offsetA.f[2] = 0.0f;
            offsetA.f[3] = 1.0f;
            mulMat4(&a.row[3], &offsetA, &a);
            {
                float drop = w - heightB;
                FVec4 *end = &b.row[3];
                FVec4 *offset;

                offsetB.f[3] = 1.0f;
                __asm__("");
                offsetB.f[0] = 0.0f;
                offset = &offsetB;
                __asm__("" : "+f"(drop) : "m"(offsetB.f[0]), "r"(offset), "r"(cloth));
                offsetB.f[2] = 0.0f;
                offsetB.f[1] = -drop;
                XFORM(end, offset, &b);
            }
            matInverseAny(&invA, &a);
            matInverseAny(&invB, &b);
            matInverseAny(&invMid, &mid);
            callback = 0;
            arg = 0;
            if (D_0017AEA0 != 0 && param->s10 > 0) {
                callback = (void (*)(FVec4 *, int, FVec4 *))D_0017AEA0;
                arg = D_0017AEA4;
            }
            if (D_0017AEA8 != 0 && param->s10 < 0) {
                callback = (void (*)(FVec4 *, int, FVec4 *))D_0017AEA8;
                arg = D_0017AEAC;
            }
            if (callback != 0) {
                ClothDesc *desc = cloth->desc;
                ClothRow *row = cloth->rows;
                int r = desc->rows;
                int cols = desc->cols;
                ClothLength *lengths = desc->lengths;
                float length = lengths->length;
                float limit = lengths->limit;

                while (--r != -1) {
                    FVec4 *prev = row->points;
                    int c = cols - 1;

                    while (--c != -1) {
                        FVec4 *p = prev + 1;

                        clampLength(p, p, prev, length, limit);
                        {
                            FVec4 local ALIGNED;

                            mulMat4(&local, p, &invA);
                            if (local.f[2] < 0.0f || dist == 0.0f) {
                                PUSH_OUT(a)
                                mulMat4(&local, p, &invB);
                                if (local.f[2] < 0.0f || dist == 0.0f) {
                                    PUSH_OUT(b)
                                }
                            } else {
                                mulMat4(&local, p, &invB);
                                if (local.f[2] < 0.0f) {
                                    PUSH_OUT(b)
                                } else {
                                    mulMat4(&local, p, &invMid);
                                    PUSH_OUT(mid)
                                }
                            }
                        }
                        callback(p, arg, prev);
                        prev = p;
                    }
                    row++;
                }
            } else {
                ClothDesc *desc = cloth->desc;
                ClothRow *row = cloth->rows;
                register int r __asm__("$13") = desc->rows;
                int cols = desc->cols;
                ClothLength *lengths = desc->lengths;
                float length = lengths->length;
                float limit = lengths->limit;

                while (--r != -1) {
                    FVec4 *prev = row->points;
                    int c = cols - 1;

                    while (--c != -1) {
                        FVec4 *p = prev + 1;

                        clampLength(p, p, prev, length, limit);
                        {
                            FVec4 local ALIGNED;

                            mulMat4(&local, p, &invA);
                            if (local.f[2] < 0.0f || dist == 0.0f) {
                                PUSH_OUT(a)
                                mulMat4(&local, p, &invB);
                                if (local.f[2] < 0.0f || dist == 0.0f) {
                                    PUSH_OUT(b)
                                }
                            } else {
                                mulMat4(&local, p, &invB);
                                if (local.f[2] < 0.0f) {
                                    PUSH_OUT(b)
                                } else {
                                    mulMat4(&local, p, &invMid);
                                    PUSH_OUT(mid)
                                }
                            }
                        }
                        prev = p;
                    }
                    row++;
                }
            }
        }
    }
}

/* Cloth callback: keeps the chain's segments at length and out of the body. */
static void func_000800B8(char *c, char *lc)
{
    float tmp[4] __attribute__((aligned(16)));
    float tmp2[4] __attribute__((aligned(16)));
    float tmp3[4] __attribute__((aligned(16)));
    int ok = 0;
    char *cb = *(char **)c;
    char *ca = *(char **)(c + 0xC);
    char *lim = *(char **)(cb + 0x28);
    char *s1 = *(char **)(ca + 0x10);
    char *s0 = s1 + 0x10;
    float k = *(float *)(lim + 4);
    float lo = *(float *)(lim + 8);
    float r;
    float d;

    r = rsqrtDist(tmp, (float *)s0, (float *)s1);
    if (r < lo)
        pushOut((float *)s0, (float *)s1, tmp, k * r);
    XFORM_V(tmp2, s0, *(char **)(lc + 0x164));
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(tmp2) : "$2");
    if (d < 0.0224999972f) {
        register float sq __asm__("$f0");
        __asm__ __volatile__("sqrt.s %0, %1" : "=f"(sq) : "f"(d));
        d = 0.15f / sq;
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "mfc1 $8, %0\n"
                             "qmtc2.ni $8, vf6\n"
                             "vmulx.xy vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             : : "f"(d), "r"(tmp2) : "$8", "memory");
        XFORM_V(s0, tmp2, *(char **)(lc + 0x158));
        ok = 1;
    }
    ok |= ((int (*)(void *, int, void *))D_0017AEC0)(s0, D_0017AEC4, s1);
    if (ok != 0) {
        r = rsqrtDist(tmp3, (float *)s0, (float *)s1);
        if (r < lo)
            pushOut((float *)s0, (float *)s1, tmp3, k * r);
    }
}

/* Runs the cloth dynamics for the player's mantle. The first two cloths each get their own parameter block. The
   helper's parameter and store orders give the Original's constant order (f8 and fC first, s10 stored right after
   f0). Two blocks, so that each call keeps its own stack slot. The empty asm keeps i++ from counting as a dependent
   of the s10 store, which would otherwise schedule that store before f0. */
void nico_execPlayerMantle(void *obj, int arg, float x, float y)
{
    char *lay = GetLayoutClass(obj);
    char *t = *(char **)(lay + 0x178);
    char *cloth = *(char **)t;
    int n = *(short *)(t + 4);
    char *cc;
    int i;
    ClothParam first;
    ClothParam second;

    if (*(void **)(lay + 0x194) != 0 && (cc = GetCharacterClass(*(void **)(lay + 0x194))) != 0 &&
        *(int *)(cc + 0x1070) != 1) {
        D_0017AEA0 = D_0017AEA8 = 0;
    }
    for (i = 0; i < n; i++, cloth += 0x90) {
        if (i == 0) {
            execMantleCloth(cloth, lay, x, y, arg, -0.08f, -0.1f, -0.03f, -0.05f, -1, 0, -0x1000, &first);
        } else if (i == 1) {
            execMantleCloth(cloth, lay, x, y, arg, 0.14f, 0.12f, 0.0f, -0.05f, 1, -0x800, 0xC00, &second);
            __asm__("");
        }
    }
}

/* Runs the cloth dynamics for the player's fringe. */
void nico_execPlayerFringe(void *obj, int arg, float x, float y)
{
    char *lay = GetLayoutClass(obj);
    char *t = *(char **)(lay + 0x178);
    char *p = *(char **)t;
    int n = *(short *)(t + 4);
    char *cc = GetCharacterClass(obj);
    int i;

    if (cc != 0 && *(int *)(cc + 0x1070) != 1)
        D_0017AEC0 = (void *)(D_0017AEC4 = 0);
    if (D_0017AEC0 != 0) {
        for (i = 0; i < n; i++) {
            getClothDynamics(p, lay, x, y, arg, func_000800B8, 0);
            p += 0x90;
        }
    } else {
        for (i = 0; i < n; i++) {
            getClothDynamics(p, lay, x, y, arg, func_00080960, 0);
            p += 0x90;
        }
    }
}

/* Demo cloth collision: selects func_00080AF8. */
void nico_setPlayerDemoAdditionClothCollisionFloorTable1(void)
{
    D_0017AEA0 = &func_00080AF8;
    D_0017AEA4 = 0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = &func_00080AF8;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects func_00080C98. */
void nico_setPlayerDemoAdditionClothCollisionRightArm(int arg0)
{
    *(int *)B_0018B740 = arg0;
    *(float *)(B_0018B740 + 4) = 0.1f;
    D_0017AEA0 = &func_00080C98;
    D_0017AEA4 = &B_0018B740;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects func_00080E68. */
void nico_setPlayerDemoAdditionClothCollisionRightHandAndSwordDeep(int arg0)
{
    *(int *)B_0018B740 = arg0;
    *(float *)(B_0018B740 + 4) = 0.07f;
    D_0017AEA0 = &func_00080E68;
    D_0017AEA4 = &B_0018B740;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects func_00080E68. */
void nico_setPlayerDemoAdditionClothCollisionRightHandAndSword(int arg0)
{
    *(int *)B_0018B740 = arg0;
    *(float *)(B_0018B740 + 4) = 0.03f;
    D_0017AEA0 = &func_00080E68;
    D_0017AEA4 = &B_0018B740;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects func_00081248. */
void nico_setPlayerDemoAdditionClothCollisionFloorTable(void)
{
    D_0017AEA0 = &func_00081248;
    D_0017AEA4 = 0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = &func_00081248;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects func_000813E8. */
void nico_setPlayerDemoAdditionClothCollisionHomeBaseFloor(void)
{
    D_0017AEA0 = &func_000813E8;
    D_0017AEA4 = 0;
    D_0017AEA8 = &func_000813E8;
    D_0017AEAC = 0;
    D_0017AEC0 = &func_000813E8;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects func_00081450. */
void nico_setPlayerDemoAdditionClothCollisionRightFootAndHomeBaseFloor(int arg0)
{
    D_0017AEA0 = &func_00081450;
    D_0017AEA4 = arg0;
    D_0017AEA8 = &func_000813E8;
    D_0017AEAC = 0;
    D_0017AEC0 = &func_000813E8;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects func_00081640. */
void nico_setPlayerDemoAdditionClothCollisionEvisFloor(void)
{
    D_0017AEA0 = &func_00081640;
    D_0017AEA4 = 0;
    D_0017AEA8 = &func_00081640;
    D_0017AEAC = 0;
    D_0017AEC0 = &func_00081640;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects func_00081670. */
void nico_setPlayerDemoAdditionClothCollisionRightHand(int arg0)
{
    D_0017AEA0 = &func_00081670;
    D_0017AEA4 = arg0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects func_00081800. */
void nico_setPlayerDemoAdditionClothCollisionRightHandY(int arg0)
{
    D_0017AEA0 = &func_00081800;
    D_0017AEA4 = arg0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects func_00081B68. */
void nico_setPlayerDemoAdditionClothCollisionHand(int arg0)
{
    D_0017AEA0 = &func_00081B68;
    D_0017AEA4 = arg0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects func_00081E60. */
void nico_setPlayerDemoAdditionClothCollisionLeftHandY(int arg0)
{
    D_0017AEA0 = &func_00081E60;
    D_0017AEA4 = arg0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Removes the demo cloth collision functions. */
void nico_resetPlayerDemoAdditionClothCollision(void)
{
    D_0017AEA0 = D_0017AEA8 = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Cloth callback: keeps the chain at length and out of the head. */
static void func_00080960(Chain *c, char *lay)
{
    Quad t[3];
    float *p0, *p1;
    float limit, scale, d, inv;
    ChainParam *prm;

    prm = c->def->param;
    p0 = c->node->pos[0];
    p1 = c->node->pos[1];
    scale = prm->scale;
    limit = prm->limit;
    inv = diffRsqrt(t[0], p1, p0);
    if (inv < limit)
        addScaledFloat(p1, p0, t[0], scale * inv);
    matApplyFloat(t[1], *(float **)(lay + 0x164), p1);
    d = lenSqXY(t[1]);
    if (d < 0.15f * 0.15f) {
        scaleXYFloat(t[1], 0.15f / fsqrt(d));
        matApplyFloat(p1, *(float **)(lay + 0x158), t[1]);
        inv = diffRsqrt(t[2], p1, p0);
        if (inv < limit)
            addScaledFloat(p1, p0, t[2], scale * inv);
    }
}

/* Demo cloth collision: the floor table. */
static int func_00080AF8(float *pos)
{
    Quad inv[4];
    Quad m[4];
    Quad local;
    float d;
    int ret;

    iosTransMatrixF(m, UnitMatrix, -300.0f, 11.3f, -277.25f);
    iosMulRotMatrixYInt16(m, m, 0x4000);
    ret = 0;
    matInverseFloat(inv[0], m[0]);
    matApplyFloat(local, inv[0], pos);
    d = lenSqXY(local);
    if (d < 0.3f * 0.3f) {
        scaleXYFloat(local, 0.3f / fsqrt(d));
        matApplyFloat(pos, m[0], local);
        ret = 1;
    }
    return ret;
}

/* Demo cloth collision: the right arm. */
static int func_00080C98(float *pos, Collider *c)
{
    Quad inv[4];
    Quad m[4];
    Quad local;
    float d, r, top;
    char *lay;
    int ret;

    ret = 0;
    top = 0.3f;
    lay = GetLayoutClass(c->obj);
    iosMulRotMatrixZInt16(m, *(char **)(lay + 0x158) + 0x5C0, -0x2000);
    iosMulRotMatrixXInt16(m, m, 0xE38);
    iosTransMatrixF(m, m, 0.0f, top, 0.0f);
    matInverseFloat(inv[0], m[0]);
    matApplyFloat(local, inv[0], pos);
    if (local[2] < top) {
        d = lenSqXY(local);
        r = c->radius + top;
        if (d < r * r) {
            scaleXYFloat(local, r / fsqrt(d));
            matApplyFloat(pos, m[0], local);
            ret = 1;
        }
    }
    return ret;
}

/* Demo cloth collision: the right hand and sword. */
static int func_00080E68(float *pos, Collider *c)
{
    Quad inv[4];
    Quad m[4];
    Quad local;
    Quad inv2[4];
    Quad m2[4];
    Quad npos;
    Quad local2;
    float d, r, top;
    char *lay;
    int ret;

    ret = 0;
    top = 0.3f;
    lay = GetLayoutClass(c->obj);
    iosMulRotMatrixZInt16(m, *(char **)(lay + 0x158) + 0x5C0, -0x2000);
    iosMulRotMatrixXInt16(m, m, 0xE38);
    iosTransMatrixF(m, m, 0.0f, top, 0.0f);
    matInverseFloat(inv[0], m[0]);
    matApplyFloat(local, inv[0], pos);
    if (local[2] < top) {
        d = lenSqXY(local);
        r = c->radius + top;
        if (d < r * r) {
            scaleXYFloat(local, r / fsqrtc(d));
            matApplyFloat(pos, m[0], local);
            ret = 1;
        }
    }
    GetMotionNodeQuaternionPos(local, npos, c->obj, 0x10000, 1);
    { float *mp = m2[0]; __asm__("" : "=r"(mp) : "0"(mp)); quatPosToMatrix(mp, local, npos); }
    {
        Quad *pm = m2;
        int a2 = 0x238E;
        __asm__ __volatile__("" : "+r"(a2) : "r"(pm));
        top = 0.0f;
        iosMulRotMatrixZInt16(pm, pm, a2);
    }
    r = 0.3f;
    iosTransMatrixF(m2, m2, top, r, top);
    matInverseFloat(inv2[0], m2[0]);
    matApplyFloat(local2, inv2[0], pos);
    if (top < local2[2]) {
        d = lenSqXY(local2);
        if (d < 0.31f * 0.31f) {
            scaleXYFloat(local2, 0.31f / fsqrt(d));
            matApplyFloat(pos, m2[0], local2);
            ret |= 1;
        }
    }
    return ret;
}

/* Demo cloth collision: the second floor table. */
static int func_00081248(float *pos)
{
    Quad inv[4];
    Quad m[4];
    Quad local;
    float d;
    int ret;

    iosTransMatrixF(m, UnitMatrix, -300.0f, 11.2f, -277.37f);
    iosMulRotMatrixYInt16(m, m, 0x4000);
    ret = 0;
    matInverseFloat(inv[0], m[0]);
    matApplyFloat(local, inv[0], pos);
    d = lenSqXY(local);
    if (d < 0.2f * 0.2f) {
        scaleXYFloat(local, 0.2f / fsqrt(d));
        matApplyFloat(pos, m[0], local);
        ret = 1;
    }
    return ret;
}

/* Demo cloth collision: the home base floor. */
static int func_000813E8(Item *it)
{
    int r = 0;

    if (it->val < 9.01) {
        it->val = 9.01f;
        r = 1;
    }
    return r;
}

/* Demo cloth collision: the right foot. */
static int func_00081450(float *p, int layout)
{
    register double k __asm__("$5");
    float *q;
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    char *lc = GetLayoutClass(layout);
    int ok = 0;
    int ok2;
    float d;
    register float sq __asm__("$f0");
    register long dp __asm__("$4");

    XFORM_V(v, p, *(char **)(lc + 0x164) + 0x180);
    if (v[2] < 0.0f && v[0] > -0.07f) {
        v[0] = -0.07f;
        __asm__ __volatile__("" : : : "memory");
        XFORM_V(p, v, *(char **)(lc + 0x158) + 0x180);
        ok = 1;
    }
    q = w;
    XFORM_V(q, p, *(char **)(lc + 0x164) + 0x140);
    if (0.0f > w[2]) {
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xy vf7, vf7, vf7\n"
                             "vaddy.x vf7, vf7, vf7y\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0\n"
                             : "=f"(d) : "r"(q) : "$2");
        if (d < 0.0048999987f) {
            __asm__ __volatile__("sqrt.s %0, %1" : "=f"(sq) : "f"(d));
            d = 0.07f / sq;
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "mfc1 $8, %0\n"
                                 "qmtc2.ni $8, vf6\n"
                                 "vmulx.xy vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%1)\n"
                                 : : "f"(d), "r"(q) : "$8", "memory");
            XFORM_V(p, q, *(char **)(lc + 0x158) + 0x140);
            ok |= 1;
        }
    }
    ok2 = 0;
    dp = fptodp(p[1]);
    k = 9.01;
    __asm__ __volatile__("" : "+r"(dp));
    if (dpcmp(dp, k) < 0) {
        p[1] = 9.01f;
        ok2 = 1;
    }
    return ok | ok2;
}

/* Demo cloth collision: the Evis floor. */
static int func_00081640(float *v)
{
    int ret;

    ret = 0;
    if (v[1] < -10.82f) {
        v[1] = -10.82f;
        ret = 1;
    }
    return ret;
}

/* Demo cloth collision: the right hand. */
static int func_00081670(void *out, int layout)
{
    char inv[0x40] __attribute__((aligned(16)));
    char mtx0[0x40] __attribute__((aligned(16)));
    char res[0x10] __attribute__((aligned(16)));
    register char *mtx __asm__("$17");
    register int ok __asm__("$18");
    float d2;
    float scale;

    register int t0 __asm__("$8"), t1 __asm__("$9"), t2 __asm__("$10"), t3 __asm__("$11"), t4 __asm__("$12"),
        t5 __asm__("$13"), t6 __asm__("$14"), t7 __asm__("$15");

    {
        char *lc = GetLayoutClass(layout);
        ok = 0;
        mtx = mtx0;
        iosTransMatrixF(mtx, *(int *)(lc + 0x158) + 0x600, 0.15f, 0.0f, 0.0f);
    }
    __asm__ __volatile__("lqc2 vf24, 0x30(%8)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq %0, 0x0(%8)\n"
                         "lq %1, 0x10(%8)\n"
                         "lq %2, 0x20(%8)\n"
                         "qmfc2.ni %3, vf0\n"
                         "pextlw %4, %1, %0\n"
                         "pextuw %5, %1, %0\n"
                         "pextlw %6, %3, %2\n"
                         "pextuw %7, %3, %2\n"
                         "pcpyld %0, %6, %4\n"
                         "pcpyud %1, %4, %6\n"
                         "pcpyld %2, %7, %5\n"
                         "pcpyud %3, %5, %7\n"
                         "qmtc2.ni %0, vf24\n"
                         "qmtc2.ni %1, vf25\n"
                         "qmtc2.ni %2, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%9)\n"
                         "sqc2 vf25, 0x10(%9)\n"
                         "sqc2 vf26, 0x20(%9)\n"
                         "sqc2 vf29, 0x30(%9)\n"
                         : "=&r"(t0), "=&r"(t1), "=&r"(t2), "=&r"(t3), "=&r"(t4), "=&r"(t5), "=&r"(t6), "=&r"(t7)
                         : "r"(mtx), "r"(inv) : "memory");
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%3)\n"
                         "lqc2 vf7, 0x0(%3)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d2) : "r"(out), "r"(inv), "r"(res) : "$2", "memory");
    if (d2 < 0.03239999f) {
        scale = 0.17999998f / sqrtF(d2);
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "mfc1 %0, %4\n"
                             "qmtc2.ni %0, vf6\n"
                             "vmulx.xy vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf8, 0x0(%1)\n"
                             "lqc2 vf14, 0x0(%2)\n"
                             "lqc2 vf15, 0x10(%2)\n"
                             "lqc2 vf16, 0x20(%2)\n"
                             "lqc2 vf17, 0x30(%2)\n"
                             "vmulax.xyzw ACC, vf14, vf8x\n"
                             "vmadday.xyzw ACC, vf15, vf8y\n"
                             "vmaddaz.xyzw ACC, vf16, vf8z\n"
                             "vmaddw.xyzw vf10, vf17, vf8w\n"
                             "sqc2 vf10, 0x0(%3)\n"
                             : "=&r"(t0) : "r"(res), "r"(mtx), "r"(out), "f"(scale) : "memory");
        ok = 1;
    }
    return ok;
}

/* Demo cloth collision: the right hand, Y variant. */
static int func_00081800(float *p, int layout)
{
    register double k __asm__("$5");
    float *q;
    float inv[16] __attribute__((aligned(16)));
    float m[16] __attribute__((aligned(16)));
    float u[4] __attribute__((aligned(16)));
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    char *lc;
    int ok3 = 0;
    int ok;
    int ok2;
    float d;
    register float sq __asm__("$f0");
    register float sq1 __asm__("$f1");
    register float e __asm__("$f0");
    register long dp __asm__("$4");

    iosTransMatrixF(m, *(char **)(GetLayoutClass(layout) + 0x158) + 0x600, 0.0f, 0.15f, 0.0f);
    INVERT(inv, m);
    q = u;
    XFORM_V(q, p, inv);
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(q) : "$2");
    if (d < 0.032399989664554596f) {
        __asm__ __volatile__("sqrt.s %0, %1" : "=f"(sq1) : "f"(d));
        e = 0.17999997735023499f / sq1;
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "mfc1 $8, %0\n"
                             "qmtc2.ni $8, vf6\n"
                             "vmulx.xy vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             : : "f"(e), "r"(q) : "$8", "memory");
        XFORM_V(p, q, m);
        ok3 = 1;
    }
    ok = 0;
    lc = GetLayoutClass(layout);
    XFORM_V(v, p, *(char **)(lc + 0x164) + 0x180);
    if (v[2] < 0.0f && v[0] > -0.07f) {
        v[0] = -0.07f;
        __asm__ __volatile__("" : : : "memory");
        XFORM_V(p, v, *(char **)(lc + 0x158) + 0x180);
        ok = 1;
    }
    q = w;
    XFORM_V(q, p, *(char **)(lc + 0x164) + 0x140);
    if (0.0f > w[2]) {
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xy vf7, vf7, vf7\n"
                             "vaddy.x vf7, vf7, vf7y\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0\n"
                             : "=f"(d) : "r"(q) : "$2");
        if (d < 0.0048999987f) {
            __asm__ __volatile__("sqrt.s %0, %1" : "=f"(sq) : "f"(d));
            d = 0.07f / sq;
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "mfc1 $8, %0\n"
                                 "qmtc2.ni $8, vf6\n"
                                 "vmulx.xy vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%1)\n"
                                 : : "f"(d), "r"(q) : "$8", "memory");
            XFORM_V(p, q, *(char **)(lc + 0x158) + 0x140);
            ok |= 1;
        }
    }
    ok2 = 0;
    dp = fptodp(p[1]);
    k = 9.01;
    __asm__ __volatile__("" : "+r"(dp));
    if (dpcmp(dp, k) < 0) {
        p[1] = 9.01f;
        ok2 = 1;
    }
    ok |= ok2;
    return ok3 | ok;
}

/* Demo cloth collision: the hand. */
static int func_00081B68(float *pos, void *obj)
{
    Quad inv[4];
    Quad m[4];
    Quad local;
    float d;
    char *lay;
    int ret;

    ret = 0;
    lay = GetLayoutClass(obj);
    iosTransMatrixF(m, (Quad *)(*(char **)(lay + 0x158) + 0x600), 0.15f, 0.0f, 0.0f);
    matInverseFloat(inv[0], m[0]);
    matApplyFloat(local, inv[0], pos);
    d = lenSqXY(local);
    if (d < (0.15f * 1.2f) * (0.15f * 1.2f)) {
        scaleXYFloat(local, (0.15f * 1.2f) / fsqrt(d));
        matApplyFloat(pos, m[0], local);
        ret = 1;
    }
    iosTransMatrixF(m, (Quad *)(*(char **)(lay + 0x158) + 0x400), -0.15f, 0.0f, 0.0f);
    matInverseFloat(inv[0], m[0]);
    matApplyFloat(local, inv[0], pos);
    d = lenSqXY(local);
    if (d < (0.15f * 1.2f) * (0.15f * 1.2f)) {
        scaleXYFloat(local, (0.15f * 1.2f) / fsqrt(d));
        matApplyFloat(pos, m[0], local);
        ret |= 1;
    }
    return ret;
}

/* Demo cloth collision: the left hand, Y variant. */
static int func_00081E60(void *out, int layout)
{
    char inv[0x40] __attribute__((aligned(16)));
    char mtx0[0x40] __attribute__((aligned(16)));
    char res[0x10] __attribute__((aligned(16)));
    register char *mtx __asm__("$17");
    register int ok __asm__("$18");
    float d2;
    float scale;

    register int t0 __asm__("$8"), t1 __asm__("$9"), t2 __asm__("$10"), t3 __asm__("$11"), t4 __asm__("$12"),
        t5 __asm__("$13"), t6 __asm__("$14"), t7 __asm__("$15");

    {
        char *lc = GetLayoutClass(layout);
        ok = 0;
        mtx = mtx0;
        iosTransMatrixF(mtx, *(int *)(lc + 0x158) + 0x400, -0.15f, 0.0f, 0.0f);
    }
    __asm__ __volatile__("lqc2 vf24, 0x30(%8)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq %0, 0x0(%8)\n"
                         "lq %1, 0x10(%8)\n"
                         "lq %2, 0x20(%8)\n"
                         "qmfc2.ni %3, vf0\n"
                         "pextlw %4, %1, %0\n"
                         "pextuw %5, %1, %0\n"
                         "pextlw %6, %3, %2\n"
                         "pextuw %7, %3, %2\n"
                         "pcpyld %0, %6, %4\n"
                         "pcpyud %1, %4, %6\n"
                         "pcpyld %2, %7, %5\n"
                         "pcpyud %3, %5, %7\n"
                         "qmtc2.ni %0, vf24\n"
                         "qmtc2.ni %1, vf25\n"
                         "qmtc2.ni %2, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%9)\n"
                         "sqc2 vf25, 0x10(%9)\n"
                         "sqc2 vf26, 0x20(%9)\n"
                         "sqc2 vf29, 0x30(%9)\n"
                         : "=&r"(t0), "=&r"(t1), "=&r"(t2), "=&r"(t3), "=&r"(t4), "=&r"(t5), "=&r"(t6), "=&r"(t7)
                         : "r"(mtx), "r"(inv) : "memory");
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%3)\n"
                         "lqc2 vf7, 0x0(%3)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d2) : "r"(out), "r"(inv), "r"(res) : "$2", "memory");
    if (d2 < 0.039999995f) {
        scale = 0.17999998f / sqrtF(d2);
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "mfc1 %0, %4\n"
                             "qmtc2.ni %0, vf6\n"
                             "vmulx.xy vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf8, 0x0(%1)\n"
                             "lqc2 vf14, 0x0(%2)\n"
                             "lqc2 vf15, 0x10(%2)\n"
                             "lqc2 vf16, 0x20(%2)\n"
                             "lqc2 vf17, 0x30(%2)\n"
                             "vmulax.xyzw ACC, vf14, vf8x\n"
                             "vmadday.xyzw ACC, vf15, vf8y\n"
                             "vmaddaz.xyzw ACC, vf16, vf8z\n"
                             "vmaddw.xyzw vf10, vf17, vf8w\n"
                             "sqc2 vf10, 0x0(%3)\n"
                             : "=&r"(t0) : "r"(res), "r"(mtx), "r"(out), "f"(scale) : "memory");
        ok = 1;
    }
    return ok;
}
