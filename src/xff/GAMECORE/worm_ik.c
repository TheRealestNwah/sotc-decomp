#include "gamecore/worm_ik.h"

/* Worm IK: a chain of 32 joints per worm that follows the head's trail or hangs by its own dynamics. */

static inline float distance(Vec4 *a, Vec4 *b)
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

static inline void scale(Vec4 *out, Vec4 *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(v), "r"(s), "r"(out) : "memory");
}

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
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
                         : : "r"(v), "r"(out) : "memory");
}

static inline float clamp01(float x)
{
    x = x <= 1.0f ? x : 1.0f;
    return 0.0f <= x ? x : 0.0f;
}

static inline void hermite(float *w, float u)
{
    float u2 = u * u;
    float u3 = u * u2;

    w[0] = u3 + u3 - u2 * 3.0f + 1.0f;
    w[1] = -(u3 + u3 - u2 * 3.0f);
    w[2] = u3 - (u2 + u2) + u;
    w[3] = u3 - u2;
}

static inline void vecSub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecAddXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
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

static inline float vecDot(void *a, void *b)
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

static inline void vecScale(void *dst, void *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline float distSq(void *a, void *b)
{
    float d;
    int prev;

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

static inline void vecNormalizeTo(float *dst, float *src)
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

static inline void quatPosToMatrix(float *out0, float *quat, float *pos)
{
    register float *out __asm__("$2") = out0;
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
                         : "+r"(out) : "r"(pos) : "memory");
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

static inline float lenSq(float *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void quatMul(float *out, float *a, float *b)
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
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecSub(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecMul(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatNormalize(void *q)
{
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

static inline float vecLength(void *v)
{
    float r;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
    return r;
}

static inline void axisZ(void *out, void *q)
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

static inline void axisY(void *out, void *q)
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
                         : : "r"(out), "r"(q) : "memory");
}

static inline float absf(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void slerpTo(Vec4 *dst0, Vec4 *q, float t)
{
    Vec4 c;
    register Vec4 *p __asm__("$6") = &c;
    Vec4 *dst = dst0;
    float r;
    float dv;

    c.q = dst->q;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(q), "r"(p) : "$2");
    *(volatile float *)&dv = r;
    if (*(volatile int *)&dv < 0) {
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(p), "r"(p), "r"(-1.0f) : "memory");
    }
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(dst), "r"(q), "r"(p), "f"(t) : "$8", "memory");
    quatNormalize(dst);
}

static inline void slerpTo2(Vec4 *dst0, Vec4 *q, float t)
{
    Vec4 c;
    register Vec4 *p __asm__("$5") = &c;
    register Vec4 *dst __asm__("$4");
    float r;
    float dv;

    dst = dst0;
    __asm__("" : "+r"(dst));
    c.q = dst->q;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(q), "r"(p) : "$2");
    *(volatile float *)&dv = r;
    if (*(volatile int *)&dv < 0) {
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(p), "r"(p), "r"(-1.0f) : "memory");
    }
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(dst), "r"(q), "r"(p), "f"(t) : "$8", "memory");
    quatNormalize(dst);
}

static inline void axisYFrom(Vec4 *out, Vec4 *quat)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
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
                         "sqc2 vf6, 0x0(%1)\n"
                         : : "r"(quat), "r"(out) : "memory");
}

/* Appends a node to a worm's trail, a ring of 32 nodes. A new trail is filled with the first node.
 * The Original computes the distance to the previous node without using it. */
static inline void pushTrail(Trail *t, Vec4 *pos, Vec4 *dir)
{
    int i, idx, prev;

    if (t->full != 0) {
        for (i = 0; i < 32; i++) {
            t->node[i].pos.q = pos->q;
            t->node[i].dir.q = dir->q;
            t->fresh[i] = 1;
        }
        t->full = 0;
    }
    prev = (t->idx + 31) % 32;
    distSq(&t->node[prev].pos, &t->node[t->idx].pos);
    idx = t->idx + 1;
    if (idx == 32)
        idx = 0;
    t->idx = idx;
    t->fresh[idx] = 0;
    (t->node + t->idx)->pos.q = pos->q;
    t->node[t->idx].dir.q = dir->q;
}

static inline void quatPosToMatrixGap(float *out, float *quat, float *pos)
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
    __asm__("");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos));
}

static inline void applyMatrix(void *out, float *mtx, float *v)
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
                         : : "r"(out), "r"(v), "r"(mtx) : "memory");
}

static inline WormWork *aiWork(int id)
{
    return (WormWork *)(((int)GetSCRCharaAIWorkPtr(id) + 0x41B3) & ~0xF);
}

static inline float vecLengthSqrt(void *v)
{
    float len;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(v) : "$2");
    return len;
}

static inline float vecDistance(void *a, void *b)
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

static inline void vecScaleIn(void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline int clipNotWater(void *from, void *to)
{
    char hit[0x50];
    return ClipCollisionDirectCallBack(hit, from, to, gcGlobalVar.col238, 0, 0, 0, coliJudgeNotWater, 0);
}

static inline void springStart(Spring *s, float y, float k, float v, float d, float g)
{
    if (k < 0.0f)
        k = 0.0f;
    s->f0 = y;
    s->f8 = 0.0f;
    s->fC = 0.0f;
    s->f14 = d;
    s->n18 = 6;
    s->f4 = v;
    s->f10 = v * g * k;
}

static inline void springBounce(Spring *s, float y, float k, float g)
{
    float dz = y - s->f0;
    float q;

    if (k < 0.0f)
        k = 0.0f;
    q = s->f14;
    s->f8 = 0.0f;
    s->fC = 0.0f;
    s->n18--;
    s->f14 = q * q;
    s->f10 = (s->f4 * g + dz) * q * k;
}

/* Samples a worm's trail, a ring of 32 nodes, ofs behind its head: walks back from the current node to
 * the segment that contains the distance, writes the position on the cubic Hermite curve between its
 * ends and the blended, normalised direction, and returns 1, or 0 past the end of the trail. */
static int func_00128510(Vec4 *pos, Vec4 *dir, Trail *t, Vec4 *from, float ofs)
{
    int idx = t->idx;
    int cur = t->cur;
    int i = (idx - cur + 32) % 32;
    float d = distance(&t->node[i].pos, from);
    float len = t->len;
    float rest = len - d;

    if (t->fresh[i] != 0)
        return 0;
    while (t->cur < 0x1F) {
        i = (idx - t->cur + 32) % 32;
        if (ofs < d) {
            float w[4] __attribute__((aligned(16)));
            Vec4 tmp;
            int j;
            float m = iosFloatModulo(rest + ofs, len);
            float seg = t->len;
            float u = m / seg;

            u = clamp01(u);
            hermite(w, u);
            j = (t->idx - t->cur + 0x41) % 32;
            scale(pos, &t->node[j].pos, w[0]);
            scale(&tmp, &t->node[i].pos, w[1]);
            addXYZ(pos, pos, &tmp);
            scale(&tmp, &t->node[j].tangent, w[2] * seg);
            addXYZ(pos, pos, &tmp);
            scale(&tmp, &t->node[i].tangent, w[3] * seg);
            addXYZ(pos, pos, &tmp);
            pos->f[3] = 1.0f;
            lerpXYZ(dir, &t->node[i].dir, &t->node[j].dir, u);
            normalize(dir, dir);
            return 1;
        }
        t->cur++;
        d += len;
    }
    return 0;
}

/* Recomputes each trail node's tangent from its two neighbours. */
static void func_001287F8(Trail *w)
{
    V4 a;
    V4 b;
    int i;

    for (i = 0; i < 32; i++) {
        int n = w->idx - i;
        int i1 = (n + 33) % 32;
        int i0 = (n + 32) % 32;
        int i2 = (n + 63) % 32;

        vecSub4(a, &w->node[i0].pos, &w->node[i1].pos);
        vecSub4(b, &w->node[i2].pos, &w->node[i0].pos);
        if (i == 0) {
            *(u_long128 *)a = *(u_long128 *)b;
        } else if (i == 31) {
            *(u_long128 *)b = *(u_long128 *)a;
        }
        vecAddXYZ(&w->node[i0].tangent, a, b);
        vecNormalize(&w->node[i0].tangent);
        vecNormalize(b);
        vecScale(&w->node[i0].tangent, &w->node[i0].tangent, 1.0f / vecDot(b, &w->node[i0].tangent));
    }
}

/* Records the head's pose in the trail, adding a node once it has moved far enough. */
static void func_001289B8(Trail *w, u_long128 *pos, u_long128 *dir)
{
    int i;
    float d;
    int prev;

    if (w->full) {
        for (i = 0; i < 32; i++) {
            *(u_long128 *)&w->node[i].pos = *pos;
            *(u_long128 *)&w->node[i].dir = *dir;
            w->fresh[i] = 1;
        }
        w->full = 0;
    }
    prev = (w->idx + 31) % 32;
    d = distSq(&w->node[prev], &w->node[w->idx]);
    if (w->len * w->len < d) {
        w->idx++;
        if (w->idx == 32) {
            w->idx = 0;
        }
        w->fresh[w->idx] = 0;
    }
    *(u_long128 *)&w->node[w->idx].pos = *pos;
    *(u_long128 *)&w->node[w->idx].dir = *dir;
    func_001287F8(w);
    w->cur = 1;
}

/* Clears a worm's work and derives its joint spacing from the model's bone lengths. */
void initWormIKWork(int obj, float k)
{
    char *w = (char *)(((int)GetSCRCharaAIWorkPtr(obj) + 0x41B3) & -16);
    char *chr = GetCharacterClass(obj);
    register char *s5 __asm__("$21") = *(char **)(chr + 0x358);
    float sum = 0.0f;
    int i = 0x1F, cnt;
    register int n __asm__("$3");
    register int m __asm__("$5");
    char *q, *z;
    char *p;

    memset(w, 0, 0x18D0);
    w[0x1298] = 0;
    z = w + 0xEA0;
    q = w;
    do {
        ReflectIK_initWormDynamics(q, &ZeroVector, &YUnitVector, &ZeroVector, k);
        q += 0x50;
        *z++ = 0;
    } while (--i >= 0);
    n = *(int *)(s5 + 4);
    *(int *)(w + 0x1294) = n;
    if (n > 0) {
    p = *(char **)(s5 + 8) + 0x10;
    m = n;
    cnt = m;
    do {
            float len;
            __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                                 "vmul.xyz vf7, vf7, vf7\n"
                                 "vmulax.w ACC, vf0, vf7x\n"
                                 "vmadday.w ACC, vf0, vf7y\n"
                                 "vmaddz.w vf7, vf0, vf7z\n"
                                 ".word 0x4BA703BD\n"
                                 "vwaitq\n"
                                 "cfc2.ni $2, $vi22\n"
                                 "mtc1 $2, %0\n"
                                 : "=f"(len) : "r"(p) : "$2");
            sum += len;
            p += 0x40;
    } while (--cnt != 0);
    } else {
        m = n;
        __asm__("");
    }
    { register int d __asm__("$2") = m - 1; sum = sum / (float)d; }
    w[0x129B] = 1;
    *(float *)(w + 0x1280) = 10.0f;
    *(float *)(w + 0x1284) = -7.3499999f;
    *(float *)(w + 0x1288) = 0.5f;
    *(float *)(w + 0x1290) = sum * 6.0f;
    {
        char *y = w + 0xF00;
        int j = 0x1F;
        do {
            *(int *)(y + 8) = 0;
            *(int *)(y + 0xC) = 0;
            *(int *)(y + 0x10) = 0;
            *(int *)(y + 0x14) = 0;
            y += 0x1C;
        } while (--j >= 0);
    }
    *(float *)(w + 0x128C) = 2.0f;
    {
        char *t = w + 0x12A0;
        float v = sum * *(float *)(chr + 0x90);
        t[0x60C] = 1;
        *(int *)(t + 0x604) = 0;
        *(int *)(t + 0x608) = 0;
        *(float *)(t + 0x600) = v;
    }
}

/* Points a joint from a towards b, keeping the bone's length, and limits its turn. */
static void func_00128D00(void *out, WormCtrl *n, void *a, void *b, void *q, void *v, void *opt, float deg)
{
    V4 d;
    V4 t;
    V4 m[4];
    V4 inv[4];
    V4 dir;
    V4 dq;
    V4 tgt;
    V4 rq;
    V4 lq;
    int id;
    char *lay;
    char *p10;
    int idx;
    float s;
    int sz;

    id = n->id;
    GetMotionMatrixOfTargetFromParent(n->mtx, n->xC, n->motion, n->rot, n->xB4, n->xB8, n->idx);
    vecSub(d, b, a);
    p10 = (char *)n->motion;
    idx = n->idx;
    sz = 0x10;
    lay = GetLayoutClass(id);
    vecMul(t, (float *)(*(char **)(p10 + 8) + idx * 0x40 + sz), (float *)(lay + 0x90));
    s = fsqrt(lenSq(t) / lenSq(d));
    vecScale(d, d, s);
    vecAddXYZ(out, a, d);
    quatPosToMatrix((float *)m, q, out);
    matInverse((float *)inv, (float *)m);
    matApply(dir, (float *)inv, v);
    vecNormalizeTo(dir, dir);
    vecScale(dir, dir, -1.0f);
    {
        float *dst = dq;
        float *z = ZUnitVector.f;
        float *up = z;
        __asm__("" : "+r"(up) : "r"(z), "r"(dst) : "$5");
        GetDifferencialQuaternionWithNoRegularize(dst, dir, z, up);
    }
    if (opt != 0) {
        matApply(tgt, (float *)inv, opt);
        GetQuaternionByAxisDirZY(rq, dir, tgt);
        DivQuaternion(lq, rq, dq);
        GetLimitationQuaternion(lq, lq, 0.26179937f);
        quatMul((float *)(char *)&((s128 *)(char *)n->rot)[n->idx], dq, lq);
    } else {
        GetLimitationQuaternion(dq, dq, 2.0f * (deg * 0.0174532924f));
        do {
            *(s128 *)(char *)&((s128 *)(char *)n->rot)[n->idx] = *(s128 *)dq;
            __asm__ __volatile__("" : : : "memory");
        } while (0);
    }
    GetMotionMatrixOfTargetFromParent(n->mtx, n->xC, n->motion, n->rot, n->xB4, n->xB8, n->idx);
}

/* Head of a worm: turns the current node's rotation from its X or Y axis, then builds the head's target
 * matrices. The two slerps differ only in pinned registers, so gcc keeps both copies; they share
 * quatNormalize because gcc merges asm tails only when they come from the same source line. */
void nico_calcWormGenealogicalNodeHeadBase(WormCtrl *m)
{
    Vec4 dir;
    int id = m->id;
    WormWork *wk = (WormWork *)(((int)GetSCRCharaAIWorkPtr(id) + 0x41B3) & ~0xF);

    D_0017B8C8 = 0;
    wk->node[0].position.q = *(s128 *)(m->mtx[m->idx] + 0x30);
    if (wk->unk1298 != 0) {
        vecSub(&dir, &wk->node[D_0017B8C8].position, &wk->node[D_0017B8C8 + 1].position);
        vecNormalize(&dir);
        if (0.0f <= wk->bankInterpSec) {
            Vec4 fwd;
            register int *n __asm__("$20");
            char *lay = GetLayoutClass(id);
            float t = wk->bankInterpSec;
            float len = vecLength(lay + 0x30);
            float ratio = vecLength(m->motion->mtx[m->idx] + 0x10) * *(float *)(lay + 0x98) / len;

            if (!(0.0f < len))
                ratio = t * 10.0f;
            n = &D_0017B8C8;
            axisZ(&fwd, &wk->rot[*n]);
            if (t < ratio)
                t = ratio;
            if (wk->attainX != 0) {
                Vec4 q;

                t = getRatioFromInterp(t, gcGlobalVar.f190);
                GetQuaternionByAxisDirZX(&q, &fwd, &wk->attainVector);
                slerpTo(&wk->rot[*n], &q, t);
            } else if (0.98f < absf(vecDot(&fwd, &YUnitVector))) {
                Vec4 e;

                GetEulerYXZFromQuaternion(&e, &wk->rot[*n]);
                e.f[2] = getValueInterp(e.f[2], 0.0f, t, gcGlobalVar.f190);
                GetQuaternionByEulerYXZ(&wk->rot[*n], e.f[0], e.f[1], e.f[2]);
            } else {
                Vec4 q;

                t = getRatioFromInterp(t, gcGlobalVar.f190);
                GetQuaternionByAxisDirZY(&q, &fwd, &YUnitVector);
                {
                    register char *b __asm__("$2") = (char *)((D_0017B8C8 << 4) + (int)wk);

                    slerpTo2((Vec4 *)(b + 0xA20), &q, t);
                }
            }
        }
        axisY(&B_001A5B50, &wk->rot[D_0017B8C8]);
        GetQuaternionByAxisDirZY(&m->rot[m->idx], &dir, &B_001A5B50);
        wk->attainX = 0;
    } else {
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&wk->attainVector) : "memory");
        wk->attainX = 0;
    }
    {
        int *n = &D_0017B8C8;

        __asm__("" : : "r"(n));
        wk->rot[*n].q = m->rot[m->idx].q;
        quatNormalize(&wk->rot[*n]);
    }
    GetMotionMatrixOfTargetFromRoot(m->mtx, m->xC, m->motion, m->rot, m->xB4, m->xB8, m->idx);
}

/* Restarts a worm's trail from the poses of its 32 IK joints, the last joint first. */
void nico_restartWormGenealogicalNodeFromOtherIK(WormCtrl *ctrl)
{
    char *w = (char *)(((int)GetSCRCharaAIWorkPtr(ctrl->id) + 0x41B3) & ~0xF);
    Vec4 dir;
    int i;

    for (i = 0; i < 32; i++) {
        axisYFrom(&dir, (Vec4 *)(w + (32 - i) * 0x10 + 0xA20));
        pushTrail((Trail *)(w + 0x12A0), (Vec4 *)(w + (32 - i) * 0x50 + 0x10), &dir);
    }
    *(signed char *)(w + 0x1298) = 1;
}

/* The float goes third here, which sets up the arguments in the Original's order. */
typedef int (*TrailSample)(void *, void *, float, void *, void *);
/* func_00128D00 with its turn limit first, for the same reason. */
typedef void (*NodeFallback)(float, void *, void *, void *, void *, void *, void *, void *);

/* A following joint of a worm: placed on the head's trail, else moved by its own dynamics. */
void nico_calcWormGenealogicalNodeNextBase(WormCtrl *ctrl)
{
    char *m = (char *)ctrl;
    char sp[0x20] __attribute__((aligned(16)));
    int s2 = *(int *)m;
    char *wk = (char *)(((int)GetSCRCharaAIWorkPtr(s2) + 0x41B3) & ~0xF);
    char *lay;
    float len;

    if (*(signed char *)(wk + 0x1298) != 0) {
        register char *b10 __asm__("$2") = *(char **)(m + 0x10);
        register int ix __asm__("$3") = *(int *)(m + 0x14);
        register char *src __asm__("$3");
        src = (char *)((ix << 6) + (int)*(char **)(b10 + 8)) + 0x10;
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             ".word 0x4BA703BD\n"
                             "vwaitq\n"
                             "cfc2.ni $2, $vi22\n"
                             "mtc1 $2, %0\n"
                             : "=f"(len) : "r"(src) : "$2");
        lay = GetLayoutClass(s2);
        if (((TrailSample)func_00128510)(sp, sp + 0x10, len * *(float *)(lay + 0x98), wk + 0x12A0, wk +
                D_0017B8C8 * 0x50 + 0x10)) {
            ((NodeFallback)func_00128D00)(180.0f, (wk + D_0017B8C8 * 0x50) + 0x10, ctrl, (wk +
                    D_0017B8C8 * 0x50) - 0x40,
                          (char *)&((char (*)[0x40])*(char **)(m + 8))[*(int *)(m + 0x14)] + 0x30,
                          wk + D_0017B8C8 * 0x10 + 0xA10, sp, sp + 0x10);
        } else {
            { register char *e __asm__("$9") = wk + D_0017B8C8 * 0x50;
            ((NodeFallback)func_00128D00)(*(float *)(e + 0x40), e + 0x10, ctrl, e - 0x40,
                          (char *)&((char (*)[0x40])*(char **)(m + 8))[*(int *)(m + 0x14)] + 0x30,
                          wk + D_0017B8C8 * 0x10 + 0xA10, e + 0x60, 0); }
        }
        quatMul(wk + D_0017B8C8 * 0x10 + 0xA20, wk + D_0017B8C8 * 0x10 + 0xA10, (char *)&((s128 *)*(char **)(m +
                4))[*(int *)(m + 0x14)]);
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"( (char *)(D_0017B8C8 * 0x10 + (int)wk) + 0xA20 ) : "memory");
    } else {
        *(s128 *)(wk + D_0017B8C8 * 0x50 + 0x10) = *(s128 *)((char *)&((char (*)[0x40])*(char **)(m +
                8))[*(int *)(m + 0x14)] + 0x30);
        __asm__ __volatile__("" ::: "memory");
        { register char *sp2 __asm__("$3") = (char *)((*(int *)(m + 0x14) << 4) + (int)*(char **)(m + 0xC));
          *(s128 *)(wk + D_0017B8C8 * 0x10 + 0xA20) = *(s128 *)sp2; }
    }
}

/* Head of a worm that follows: records its trail, or restarts it from the model's pose. */
void nico_calcWormGenealogicalNodeHead(WormCtrl *arg)
{
    register int scratch asm("$10");
    WormWork *w;
    int i;

    w = (WormWork *)(((int)GetSCRCharaAIWorkPtr(arg->id) + 0x41B3) & ~0xF);

    /* Reserve t2 across the test on the call path. That makes ee-gcc
       annul the counter address load in the delay slot on that path.
       The empty constraints emit no code and no C value depends on t2. */
    __asm__ __volatile__("" : "=r"(scratch) : "r"(arg));
    if (w->unk1298 != 0) {
        __asm__ __volatile__("" : : "r"(scratch));
        nico_calcWormGenealogicalNodeHeadBase(arg);
        func_001289B8(&w->trail, &w->node[1].position, &B_001A5B50);
    } else {
        D_0017B8C8 = 0;
        w->node[0].position.q = *(s128 *)((char *)arg->mtx + arg->idx * 0x40 + 0x30);
        w->rot[D_0017B8C8].q = *(s128 *)((char *)arg->xC + arg->idx * 0x10);
    }

    if (w->unk129B != 0) {
        WormNode *n;
        Spring *s;
        int j;

        i = D_0017B8C8;
        n = (WormNode *)(i * sizeof(WormNode) + (int)w);

        n->velocity.q = ZeroVector.q;
        w->lastPos[i].q = n->position.q;
        w->a[i] = 0;
        w->b[i] = 0;
        w->c[i] = 0;
        s = w->seg;
        for (j = 0x1F; j >= 0; j--) {
            *(int *)&s->f8 = 0;
            *(int *)&s->fC = 0;
            *(int *)&s->f10 = 0;
            *(int *)&s->f14 = 0;
            s++;
        }
        w->unk1299 = 0;
    }
    D_0017B8C8++;
}

/* Tail of a worm. The empty asm between the two matrix asm statements fills an issue slot,
 * which orders the address setup after them as in the Original. */
void nico_calcWormGenealogicalNodeTailBase(WormCtrl *ctrl)
{
    char *m = (char *)ctrl;
    int id = *(int *)m;
    WormWork *wk = aiWork(id);
    char *lay = GetLayoutClass(id);
    WormWork *wk2;

    {
        float mtx[16] __attribute__((aligned(16)));
        F4 v = { 0.0f, 0.0f, -1.0f, 1.0f };
        WormWork *p = wk;

        quatPosToMatrixGap(mtx, (float *)&p->rot[D_0017B8C8], (float *)&p->node[D_0017B8C8].position);
        applyMatrix(&p->node[D_0017B8C8 + 1].position, mtx, (float *)&v);
    }
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(D_0017B8C8 * 0x10 + (int)wk + 0xA30) : "memory");
    wk2 = aiWork(*(int *)m);
    nico_calcWormGenealogicalNodeNextBase(ctrl);
    if (wk2->unk129B != 0) {
        int i = D_0017B8C8;
        WormNode *n = (WormNode *)(i * (int)sizeof(WormNode) + (int)wk2);

        n->velocity.q = ZeroVector.q;
        wk2->lastPos[i].q = n->position.q;
        wk2->a[i] = 0;
        wk2->b[i] = 0;
        wk2->c[i] = 0;
    }
    D_0017B8C8++;
    if (wk->unk1298 == 0) {
        float dir[4] __attribute__((aligned(16)));

        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "sqc2 vf7, 0x0(%0)\n"
                             : : "r"(dir), "r"(&wk->node[0].position), "r"(&wk->node[1].position) : "memory");
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(dir) : "memory");
        dir[3] = 1.0f;
        GetQuaternionByAxisDirZY(*(void **)(lay + 0x13C), dir, &YUnitVector);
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
                         : : "r"(*(void **)(lay + 0x13C)) : "memory");
}

/* A joint falling under its own dynamics: gravity, water surface, collision and bouncing. */
static void func_00129E10(void *node, WormCtrl *arg, int id, char *w, WormNode *e, char *fp, int flag)
{
    V4 p10;
    V4 p20;
    V4 p30;
    char *sp;
    Spring *s;
    int r;
    unsigned int was;
    float dt;

    *(s128 *)p30 = *(s128 *)&e[D_0017B8C8 + 1].position.f[0];
    sp = w + 0xF00;
    s = (Spring *)sp + D_0017B8C8;
    dt = gcGlobalVar.f190;
    p30[1] += 100.0f;
    r = clipNotWater(p30, &e[D_0017B8C8 + 1].position.f[0]);
    was = ((char *)(D_0017B8C8 + (int)w))[0xEA0];
    if (w[0x1299] == 0) {
        float hi = e[D_0017B8C8 + 1].position.f[1];
        float lo = e[D_0017B8C8].position.f[1];
        float d = hi - lo;
        float lim = gcGlobalVar.f190 * 9.8f;
        if (d < 0.0f ? lim < -d : lim < d) {
            if (d < 0.0f)
                d = -lim;
            else
                d = lim;
            d = hi - d;
        } else
            d = lo;
        e[D_0017B8C8 + 1].position.f[1] = d;
    } else if (r == 0) {
        if (was == 0) {
            e[D_0017B8C8 + 1].position.f[1] += *(float *)(sp + 0x384) * dt;
        } else {
            goto block;
        }
    }
    if (((char *)(D_0017B8C8 + (int)w))[0xEA0] != 0) {
        float g, a, v;
    block:
        g = gcGlobalVar.f190;
        a = *(float *)(sp + 0x384) * g;
        v = a;
        if (r != 0) {
            v = 0.0f;
            s->f10 = 0.0f;
            s->fC = 0.0f;
        }
        if (s->n18 <= 0) {
            s->f10 = 0.0f;
            s->f8 = 0.0f;
            s->fC = a * s->f14;
        } else {
            float n = s->f10 * g + v;
            s->fC *= g;
            s->f8 *= g;
            s->f10 = n;
            if (n < a)
                s->f10 = a;
            s->f10 *= 0.98999995f;
        }
        if (r == 0)
            e[D_0017B8C8 + 1].position.f[1] += s->fC;
    }
    {
        V4 diff;
        char *p10;
        int idx;
        char *lay;
        float l1, l2, lim;
        vecSub4(diff, &e[D_0017B8C8 + 1].position.f[0], &e[D_0017B8C8].position.f[0]);
        p10 = (char *)arg->motion;
        idx = arg->idx;
        lay = GetLayoutClass(id);
        vecMul(p30, *(char **)(p10 + 8) + idx * 0x40 + 0x10, lay + 0x90);
        l1 = vecLengthSqrt(p30);
        l2 = vecLengthSqrt(diff);
        lim = l1 + (l2 - l1) * 0.149999992f;
        if (l2 < lim) {
            vecScaleIn(diff, l2 / lim);
            vecAddXYZ(&e[D_0017B8C8 + 1].position.f[0], &e[D_0017B8C8].position.f[0], diff);
        }
    }
    *(s128 *)p10 = *(s128 *)&e[D_0017B8C8 + 1].position.f[0];
    *(s128 *)p20 = *(s128 *)(w + D_0017B8C8 * 0x10 + 0xC30);
    if (D_0017B8C8 % 6 == 0)
        charrootdyn_getCollisionDB(fp + 0xE20, *(char **)(fp + 0xE38) + *(short *)(fp + 0x370) * 4, id,
                &e[D_0017B8C8].position.f[0],
                                   w + D_0017B8C8 * 0x10 + 0xC20, *(float *)(w + 0x1290), *(int *)(fp + 0x1C0));
    if (clipNotWater(p20, p10) != 0) {
        ((char *)(D_0017B8C8 + (int)w))[0xEA0] = 1;
        w[0x1299] = 1;
    } else if (r != 0) {
        ((char *)(D_0017B8C8 + (int)w))[0xEA0] = 1;
        w[0x1299] = 1;
        ((char *)(D_0017B8C8 + (int)w))[0xEE0] = 1;
    }
    if (((char *)(D_0017B8C8 + (int)w))[0xEA0] != 0) {
        float f10;
        float m;
        if (r == 0) {
            char slide[0x80];
            if (SlideCollisionFinder4DCB(slide, p20, p10, fp + 0xE20, 0, coliJudgeNotWater, 0, 0.02f, 0.01f) != 0) {
                s128 q = *(s128 *)slide;

                ((char *)(D_0017B8C8 + (int)w))[0xEC0] = 1;
                *(s128 *)&e[D_0017B8C8 + 1].position.f[0] = q;
                ((WormWork *)w)->f[D_0017B8C8] *= 0.75f;
                if (was == 0) {
                    springStart(s, e[D_0017B8C8 + 1].position.f[1], *(float *)(slide + 0x14), *(float *)(sp + 0x380),
                            *(float *)(sp + 0x388), gcGlobalVar.f190);
                    *(float *)(w + D_0017B8C8 * 4 + 0xE20) = 0.95f;
                } else {
                    springBounce(s, e[D_0017B8C8 + 1].position.f[1], *(float *)(slide + 0x14), gcGlobalVar.f190);
                }
            } else {
                ((char *)(D_0017B8C8 + (int)w))[0xEC0] = 0;
            }
            if (vecDistance(&e[D_0017B8C8 + 1].position.f[0], w + D_0017B8C8 * 0x10 +
                    0xC30) * gcGlobalVar.f194 < 0.39999998f)
                ((char *)(D_0017B8C8 + (int)w))[0xEE0] = 1;
            else
                ((char *)(D_0017B8C8 + (int)w))[0xEE0] = 0;
        }
        f10 = s->f10;
        m = (s->fC + f10) * gcGlobalVar.f194;
        s->f10 = f10 * gcGlobalVar.f194;
        s->fC = m;
        s->f8 = m;
    }
    *(s128 *)(w + D_0017B8C8 * 0x10 + 0xC30) = *(s128 *)&e[D_0017B8C8 + 1].position.f[0];
}

/* Head of a falling worm. The register pins reproduce the Original's argument and address setup, and
 * pinning the tail counter keeps the two D_0017B8C8 increments from being cross-jumped. */
void nico_calcWormGenealogicalNodeDownHead(WormCtrl *ctrl)
{
    char *m = (char *)ctrl;
    char sp[0x20] __attribute__((aligned(16)));
    int s2 = *(int *)m;
    char *wk = (char *)(((int)GetSCRCharaAIWorkPtr(s2) + 0x41B3) & ~0xF);
    char *cc;
    char *e;
    int idx;

    *(char *)(wk + 0x129B) = 1;
    D_0017B8C8 = 0;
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
                         : : "r"(sp), "r"(wk + 0xA20) : "memory");
    if (*(signed char *)(wk + 0x129A) == 0) {
        {
        register char * pa1 __asm__("$5");
        register int pa2 __asm__("$6");
        register char * pa3 __asm__("$7");
        register char * pt0 __asm__("$8");
        cc = GetCharacterClass(s2);
        {
        register int i0 __asm__("$2") = D_0017B8C8;
        register char *e0 __asm__("$4");
        pa1 = m; pa2 = s2;
        e0 = wk + i0 * 0x50;
        *(s128 *)(wk + i0 * 0x10 + 0xC20) = *(s128 *)(e0 + 0x10);
        e = e0;
        }
        pa3 = wk; pt0 = wk;
        *(s128 *)(wk + D_0017B8C8 * 0x50 + 0x10) = *(s128 *)((char *)((*(int *)(m + 0x14) << 6) + *(int *)(m + 8)) +
                0x30);
        func_00129E10(e + 0x70, (WormCtrl *)pa1, pa2, pa3, (WormNode *)pt0, cc, 1);
        }
        idx = D_0017B8C8;
        e = (char *)(idx * 0x50 + (int)wk);
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(sp + 0x10), "r"(e + 0x10), "r"(e + 0x60) : "memory");
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(sp + 0x10) : "memory");
        GetQuaternionByAxisDirZY((char *)*(int *)(m + 4) + *(int *)(m + 0x14) * 0x10, sp + 0x10, sp);
        GetMotionMatrix(*(int *)(m + 8), *(int *)(m + 0xC), *(int *)(m + 0x10), *(int *)(m + 4), *(int *)(m + 0xB4),
                *(int *)(m + 0xB8));
        { int dd = D_0017B8C8; register int o2 __asm__("$2") = *(int *)(m + 0x14);
        o2 = o2 * 0x10;
        o2 = o2 + *(int *)(m + 4);
        *(s128 *)(wk + dd * 0x10 + 0xA20) = *(s128 *)o2; }
        { register int i2 __asm__("$2") = D_0017B8C8;
        i2 = i2 * 0x10;
        e = (char *)(i2 + (int)wk) + 0xA20; }
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(e) : "memory");
        { register int n __asm__("$3") = D_0017B8C8; D_0017B8CC = 0; D_0017B8C8 = n + 1; }
        return;
    }
    nico_calcWormGenealogicalNodeHeadBase(ctrl);
    D_0017B8C8 += 1;
}

/* A following joint of a falling worm. */
void nico_calcWormGenealogicalNodeDownNext(WormCtrl *arg)
{
    int obj;
    char *w;
    char *cls;
    WormNode *n;
    Vec4 *p;

    obj = arg->id;
    w = (char *)(((int)GetSCRCharaAIWorkPtr(obj) + 0x41B3) & ~0xF);
    cls = GetCharacterClass(obj);
    p = &((WormNode *)w)[D_0017B8C8 + 1].velocity;
    if (w[0x129A] == 0) {
        func_00129E10(p, arg, obj, w, (WormNode *)w, cls, 0);
        n = (WormNode *)w + D_0017B8C8;
        func_00128D00(&n->position, arg, &n[-1].position, (char *)arg->mtx + arg->idx * 64 + 0x30,
                      (s128 *)(w + 0xA10) + D_0017B8C8, &n[1].position, 0, n->parameter);
        quatMul((float *)((s128 *)(w + 0xA20) + D_0017B8C8), (float *)((s128 *)(w + 0xA10) + D_0017B8C8),
                (float *)(arg->rot + arg->idx));
        quatNormalize((s128 *)(w + 0xA20) + D_0017B8C8);
        D_0017B8C8++;
    } else {
        nico_calcWormGenealogicalNodeNextBase(arg);
        D_0017B8C8++;
    }
}

/* The worm work inside a character's AI work, 16-byte aligned. */
void *getWormIKWork(int actor)
{
    return (void *)(((int)GetSCRCharaAIWorkPtr(actor) + 0x41B3) & ~0xF);
}

/* Gravity and bounce of the falling joints. */
void setWormIKBoundDynamics(WormWork *w, float f1, float f2, float f3)
{
    w->bounceRate = f1;
    w->gravity = f2;
    w->bounceRatio = f3;
}

/* Sets the turn limit of all 32 joints. */
void setWormIKNodeLimit(char *w, float limit)
{
    int i;
    char *p = w + 0x9F0;

    for (i = 31; i >= 0; i--) {
        *(float *)p = limit;
        p -= 0x50;
    }
}

/* Sets how long the head takes to bank. */
void setWormIKBankInterpSec(WormWork *w, float sec)
{
    w->bankInterpSec = sec;
}

/* Makes the head bank towards a fixed X vector. */
void setWormIKAttainXVector(WormWork *w, Vec4 *v)
{
    w->attainX = 1;
    w->attainVector.q = v->q;
}

/* Collision filter: every surface but water. */
int coliJudgeNotWater(void *collision)
{
    return (*GetCollisionDBAttributeAdr(collision) & 0x7C00) != 0x4400;
}

/* Makes the next head update restart from the model's pose. */
void nico_restartWormGenealogicalNodeFromDemo(WormCtrl *ctrl)
{
    (*(signed char *)((char *)((((int)GetSCRCharaAIWorkPtr(ctrl->id) + 0x41B3) & ~0xF)) + 0x1298)) = 0;
}

/* A following joint, saving its start state on the first frame. */
void nico_calcWormGenealogicalNodeNext(WormCtrl *arg)
{
    WormWork *w;
    int i;

    w = (WormWork *)(((int)GetSCRCharaAIWorkPtr(arg->id) + 0x41B3) & ~0xF);
    nico_calcWormGenealogicalNodeNextBase(arg);
    if (w->unk129B != 0) {
        WormNode *n;

        i = D_0017B8C8;
        n = (WormNode *)(i * 0x50 + (int)w);

        n->velocity.q = ZeroVector.q;
        w->lastPos[i].q = n->position.q;
        w->a[i] = 0;
        w->b[i] = 0;
        w->c[i] = 0;
    }
    D_0017B8C8++;
}

/* The last joint; on the first frame also records the joint count. */
void nico_calcWormGenealogicalNodeTail(WormCtrl *a)
{
    WormWork *w = (WormWork *)(((int)GetSCRCharaAIWorkPtr(a->id) + 0x41B3) & ~0xF);
    signed char flag = w->unk129B;

    nico_calcWormGenealogicalNodeTailBase(a);
    w->unk129B = 0;
    if (flag != 0) {
        int i = D_0017B8C8;
        int c;
        WormNode *n = (WormNode *)(i * 0x50 + (int)w);
        n->velocity.q = ZeroVector.q;
        w->lastPos[i].q = n->position.q;
        w->a[i] = 0;
        w->b[i] = 0;
        w->c[i] = 0;
        w->unk1298 = 1;
        c = D_0017B8C8;
        w->unk129A = 0;
        w->count = c;
    }
}

/* The last joint of a falling worm; flags the worm once every joint has settled. */
void nico_calcWormGenealogicalNodeDownTail(WormCtrl *a)
{
    char *w = (char *)(((int)GetSCRCharaAIWorkPtr(a->id) + 0x41B3) & ~0xF);
    int ok;
    int i;

    nico_calcWormGenealogicalNodeTailBase(a);
    ok = 1;
    for (i = 1; i < *(int *)(w + 0x1294) - 2; i++) {
        if (((signed char *)(w + 0xEE0))[i] == 0)
            ok = 0;
    }
    if (ok)
        w[0x129A] = 1;
}

/* Passes its argument straight on. */
void nico_calcWormGenealogicalNodeDownNextLast(WormCtrl *arg)
{
    nico_calcWormGenealogicalNodeDownNext(arg);
}
