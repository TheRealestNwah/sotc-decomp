#include "gamecore/gaze_ik.h"

/* Gaze IK (and the buries IK work setup): turns a creature's head towards a target. */

static int func_00127A48(int n, char *a);
static void func_00127AC8(float *__restrict out, void *base, float *q, int idx, char *w);

#define RAD 57.29578f

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) +
            ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline char *dldB(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) +
            ((*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline void quatYAxis(void *out, void *q)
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

static inline void quatZAxis(void *out, void *q)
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

static inline void quatMulIn(void *d, void *b)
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
                         : : "r"(d), "r"(b) : "memory");
}

static inline void normalize4(void *v)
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
                         : : "r"(v) : "memory");
}

static inline float vecLen(void *v)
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

static inline void vecScale(void *dst, void *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline void vecMulXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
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

static inline void vecSub(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float dot4p(void *a, void *b)
{
    float r;
    register int ri __asm__("$2");
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni %0, vf15\n"
                         : "=r"(ri) : "r"(a), "r"(b));
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(ri));
    return r;
}

static inline float dot4i(void *a, void *b)
{
    float r;
    int ri;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni %0, vf15\n"
                         : "=r"(ri) : "r"(a), "r"(b));
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(ri));
    return r;
}

static inline float dot4m(void *a, void *b)
{
    register float r __asm__("$f0");
    int ri;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni %0, vf15\n"
                         : "=r"(ri) : "r"(a), "r"(b));
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(ri));
    return r;
}

static inline void negate4(void *v)
{
    float m = -1.0f;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
}

static inline void lerp4(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void slerpL(void *out, void *a, void *b, float t, void *tmp)
{
    union { float f; int i; } d;
    Q(tmp) = Q(b);
    d.f = dot4m(a, tmp);
    if (d.i < 0)
        negate4(tmp);
    lerp4(out, a, tmp, t);
}

#define SLERPL2(out, a, b, t, tmp) do { void *o_ = (out); float t_ = (t); union { float f; int i; } d_; \
    Q(tmp) = Q(b); d_.f = dot4m(a, tmp); if (d_.i < 0) negate4(tmp); lerp4(o_, a, tmp, t_); } while (0)

static inline void normXYZ1(void *out)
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
                         : : "r"(out) : "memory");
}

static inline void vecScale1(void *dst, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(s) : "memory");
}

static inline void setIdentity(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

static inline void setIdentityNC(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v));
}

static inline void quatToMat3(Mat *m, void *q)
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
                         : : "r"(m), "r"(q) : "memory");
}

static inline void matInverse1(Mat *dst)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%0)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%0)\n"
                         "lq $9, 0x10(%0)\n"
                         "lq $10, 0x20(%0)\n"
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
                         : : "r"(dst) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void matApply(void *out, Mat *m, void *v)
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

static inline int parentN(int n, GazeIK *a)
{
    int i;
    int v = a->idx;

    for (i = 0; i != n; i++) {
        if (v < 0)
            return -2;
        if (v > 0 && (v & 0x10000))
            v = a->sk->opts[v & ~0x10000].parent;
        else
            v = a->sk->nodes[v].parent;
    }
    return v;
}

static inline void xchg(void *m, void *q)
{
    ExchangeLWQuaternion(m, q);
}

static inline float dot4(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void scale4(void *v, float m)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
}

static inline void slerpNorm(Vec4 *b, Vec4 *out, Vec4 *a, Vec4 *src, float t)
{
    float d;
    b->q = src->q;
    d = dot4(a, b);
    if (((union { float f; int i; })d).i < 0)
        scale4(b, -1.0f);
    lerp4(out, a, b, t);
    normalize4(out);
}

static inline void lerpNorm(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t), "r"(a), "r"(b) : "$8", "memory");
}

/* Places the node array after the header and clears each node. */
void initBuriesIKWork(void *obj, void *param, BuriesIKWork *w)
{
    int i = 0;

    w->nodes = (int)(w + 2);
    w->n = GetCharacterClassInitParamNbOptionNodes(param);
    for (; i < w->n; i++) {
        ((BuriesIKNode *)w->nodes)[i].a = 0;
        ((BuriesIKNode *)w->nodes)[i].b = 0;
        ((BuriesIKNode *)w->nodes)[i].c = 0;
    }
}

/* Position and rotation of the parent of the head's `id`th ancestor; 0 if the chain ends first. */
static int func_00125C38(float *out, float *out2, int id, char *w)
{
    float tmp[4] __attribute__((aligned(16)));
    int chr = *(int *)w;
    int s1 = func_00127A48(id, w);
    float *o = out;

    if (s1 == -1) {
        s1 = id - 1;
        if (func_00127A48(s1, w) < 0 || s1 < 0)
            return 0;
        *(s128 *)o = *(s128 *)(GetCharacterClass(chr) + 0x480);
        *(s128 *)out2 = **(s128 **)(GetLayoutClass(chr) + 0x134);
        return 1;
    }
    if (*(int *)(GetCharacterClass(chr) + 0x378) == s1) {
        quatMul(o, GetCharacterClass(chr) + 0x480, (char *)&((char (*)[64])*(char **)(*(char **)(w + 0x10) +
                8))[s1][0x20]);
        normalize4(o);
        func_00127AC8(out2, *(void **)(GetLayoutClass(chr) + 0x134), out, s1, w);
        return 1;
    }
    if (s1 < 0 || (s1 > 0 && (s1 & 0x10000)))
        return 0;
    {
        register int o4 __asm__("$3") = s1 << 4;
        register char *a __asm__("$2") = (char *)(o4 + *(int *)(w + 4));
        register char *b __asm__("$4");
        __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                             "vsubw.x vf5, vf0, vf0w\n"
                             "vmulx.xyz vf11, vf11, vf5x\n"
                             "sqc2 vf11, 0x0(%0)\n"
                             : : "r"(tmp), "r"(a) : "memory");
        b = *(char **)(w + 0xC);
        {
            register char *bb __asm__("$3") = (char *)(o4 + (int)b);
            b = bb;
        }
        quatMul(o, b, tmp);
        {
            register int o6 __asm__("$5") = s1 << 6;
            b = *(char **)(w + 0x10);
            {
                register char *cc __asm__("$2") = (char *)(o6 + *(int *)(b + 8));
                quatMul(o, o, cc + 0x20);
            }
            normalize4(o);
            b = *(char **)(w + 8);
            *(s128 *)out2 = *(s128 *)((o6 += (int)b) + 0x30);
        }
    }
    return 1;
}

/* Plays the gaze addition animation for a yaw and pitch, scaled by the layout's limits. */
static void func_00125EA8(char *chr, char *arg, int flag, float x, float y)
{
    char *w = *(char **)(chr + 0x110C);
    unsigned int *ch = (unsigned int *)dldResolve(*(unsigned int **)(arg + 0x18));
    float *info = (float *)dldB(ch);
    *(float *)(w + 0xB4) = x;
    *(float *)(w + 0xB8) = y;
    if (0.0f <= x) {
        x = x * RAD / info[4];
        if (1.0f < x) x = 1.0f;
    } else {
        x = x * RAD / info[3];
        if (x < -1.0f) x = -1.0f;
    }
    if (0.0f <= y) {
        y = y * RAD / info[1];
        if (1.0f < y) y = 1.0f;
    } else {
        y = y * RAD / info[2];
        if (y < -1.0f) y = -1.0f;
    }
    if (!flag) {
        x = -x;
        y = -y;
    }
    SetCharacterClassGazeAdditionChannelInfo(chr, ch, x, y);
}

/* Turns a creature's head towards its gaze target: walks the node chain to the head's parent, builds the target
 * rotation for the current mode, limits it to the layout's angles and blends the head towards it, or back to the
 * animation when there is no target. The extra asm operands and empty asm only fix gcc's register and instruction
 * order. */
void nico_gazeHeadIK4(GazeIK *w)
{
    V4 up;
    V4 pos;
    V4 q20;
    V4 q30;
    V4 q40;
    V4 q50;
    V4 q60;
    V4 y70;
    V4 y80;
    V4 q90;
    V4 vA0;
    V4 qB0;
    V4 pC0;
    V4 vD0;
    V4 vE0;
    V4 vF0;
    union {
        Mat m;
        struct {
            Vec4 a;
            Vec4 b;
            Vec4 c;
        } v;
    } u;
    float turn;
    float pitch;
    float turn2;
    float pitch2;
    int obj;
    char *ch;
    float *info;
    float *lim;
    char *chr;
    char *lay;
    int flag;
    int upright;
    int allOk;
    int idx;
    int base;
    GazeWork *g;
    char *p;
    Vec4 *q590;
    int n;
    float t;
    float *cur;

    obj = w->obj;
    ch = dldResolve(w->h);
    info = (float *)dldResolve((unsigned int *)(ch + 8));
    {
        unsigned int *h_ = (unsigned int *)ch;
        unsigned int v_ = *h_;
        int off_ = v_ & 0x3FFFF;
        char *t_ = off_ != 0 ? *(char **)((char *)h_ - off_) : 0;
        if (t_ != 0 && t_ != (char *)DldSysUndefSymbol)
            lim = (float *)(*(char **)(t_ + 0x10) + ((v_ >> 18) & 0xFFF) * *(int *)(*(char **)(t_ + 8) + 0xC));
        else
            lim = 0;
    }
    flag = 0;
    chr = GetCharacterClass(obj);
    lay = GetLayoutClass(obj);
    g = *(GazeWork **)(chr + 0x110C);
    idx = w->idx;
    base = idx & ~0x10000;
    {
        int i;
        char *p = *(char **)(chr + 0x30C);

        if (!(*(int *)(*(char **)(chr + 0x1C0) + 0x68) & 1)) {
            allOk = 0;
        } else {
            for (i = 0; i < *(int *)(chr + 0x3FC); i++, p += 0x80) {
                char *o = *(char **)(p + 4);
                if (o != 0 && *(int *)(p + 0x44) != -2 && !(*(int *)(o + 0x68) & 1)) {
                    allOk = 0;
                    goto done;
                }
            }
            allOk = 1;
        }
    done:;
    }
    if (g == 0 || idx < 0 || base < 0)
        return;
    if (g->info != 0)
        info = g->info;
    {
        Vec4 *root = (Vec4 *)(chr + 0x480);
        GetMotionMatrix(w->arg8, w->argC, (int)w->sk, w->arg4, w->argB4, w->argB8);
        quatYAxis(y70, root);
        quatYAxis(y80, *(Vec4 **)(lay + 0x13C));
        GetDifferencialQuaternionWithNoRegularize(q60, y80, y70, &ZUnitVector);
        quatMul(q60, q60, root);
        normalize4(q60);
        ExchangeLWQuaternion(q60, q60);
    }
    q590 = (Vec4 *)(chr + 0x590);
    quatYAxis(up, q590);
    cur = q50;
    if (!func_00125C38(q50, pos, *(int *)(ch + 4), (char *)w))
        return;
    for (n = *(int *)(ch + 4) - 1; n >= 0; n--) {
        int node = parentN(n, w);
        Vec4 *q;
        if (node < 0)
            return;
        {
            int obj_ = w->obj;
            float *b_;
            float *v_;

            xchg(q90, q50);
            b_ = pos;
            v_ = vA0;
            quatZAxis(v_, q90);
            if (node > 0 && (node & 0x10000)) {
                Q(vA0) = Q(pos);
            } else {
                vecScale(v_, v_, vecLen((Vec4 *)((node << 6) + (int)w->sk->nodes + 0x10)));
                vecMulXYZ(v_, v_, GetLayoutClass(obj_) + 0x90);
                vecAddXYZ(v_, v_, b_);
            }
            Q(pos) = Q(vA0);
            pos[3] = 1.0f;
        }
        if (node > 0 && (node & 0x10000)) {
            GetCharacterClassOptionNodeLocalQuaternionPos(qB0, pC0, chr, node & 0xFFFEFFFF, 1);
            quatMul(q50, q50, qB0);
        } else {
            quatMul(q50, q50, (Vec4 *)((node << 6) + (int)w->sk->nodes + 0x20));
        }
        normalize4(cur);
    }

    if (g->fB0 != 0) {
        ExchangeLWQuaternion(q90, GetCharacterClass(obj) + 0x480);
        quatYAxis(up, q90);
        if (g->f94 == 0)
            g->f98 = 1.0f;
        if (g->f98 > 0.0f)
            g->f98 = g->f98 - GC_DT / info[3];
        g->f98 = (g->f98 >= 0.0f) ? g->f98 : 0.0f;
        if (g->f98 > 0.0f) {
            quatZAxis(vA0, &g->qA0);
            GetQuaternionByAxisDirZYExact(&g->qA0, vA0, up);
            quatZAxis(vA0, q90);
            GetQuaternionByAxisDirZYExact(q90, vA0, up);
            slerpL(q50, &g->qA0, q90, g->f98, vD0);
            normalize4(q50);
            quatZAxis(vE0, q50);
            GetQuaternionByAxisDirZYExact(q50, vE0, up);
        } else {
            Q(q50) = Q(q90);
        }
        g->f94 = 1;
    } else {
        if (g->f94 != 0)
            g->f98 = 1.0f;
        if (g->f98 > 0.0f)
            g->f98 = g->f98 - GC_DT / info[3];
        g->f98 = (g->f98 >= 0.0f) ? g->f98 : 0.0f;
        if (g->f98 > 0.0f) {
            quatZAxis(vD0, &g->qA0);
            GetQuaternionByAxisDirZYExact(&g->qA0, vD0, up);
            quatZAxis(vD0, q50);
            GetQuaternionByAxisDirZYExact(q50, vD0, up);
            SLERPL2(q50, &g->qA0, q50, g->f98, vE0);
            normalize4(q50);
        }
        g->f94 = 0;
        quatZAxis(vE0, q50);
        GetQuaternionByAxisDirZYExact(q50, vE0, up);
    }
    g->qA0.q = Q(q50);

    ExchangeLWQuaternion(q40, q590);
    quatZAxis(vE0, q40);
    GetQuaternionByAxisDirZYExact(q40, vE0, up);
    {
        char *l = lay;
        Mat *um;
        Vec4 *q;
        __asm__ __volatile__("" : "+r"(l));
        um = &u.m;
        __asm__ __volatile__("" : "+r"(um));
        q = *(Vec4 **)(l + 0x13C);
        __asm__ __volatile__("" : "+r"(q));
        quatToMat3(um, q);
        __asm__ __volatile__("");
        setIdentityNC(&u.m.r[3]);
    }
    matInverse1(&u.m);
    matApply(vF0, &u.m, up);
    {
        float z;
        upright = 1;
        __asm__("mtc1 $0, %0" : "=f"(z) : "r"(upright));
        if (!(z <= vF0[1]))
            upright = 0;
    }
    quatZAxis(vE0, &g->q10);
    GetQuaternionByAxisDirZYExact(&g->q10, vE0, up);

    if (g->enable != 0) {
        float zero;
        if (allOk != 0) {
          float f70 = g->f70;
          __asm__ __volatile__("mtc1 $0, %0" : "=f"(zero));
          if (f70 == zero) {
            if (g->mode == 1) {
                vecScale(vF0, &g->dir50, -1.0f);
                vF0[3] = 1.0f;
                GetQuaternionByAxisDirZYExact(q20, vF0, up);
                g->timer = zero;
                flag = 1;
            } else if (g->mode == 2) {
                g->timer = zero;
                flag = 1;
                ((Vec4 *)(q20))->q = ((Vec4 *)(q50))->q;
            } else {
                vecSub(&u.m.r[0], &g->pos, pos);
                normXYZ1(&u.m.r[0]);
                vecScale(&u.m.r[0], &u.m.r[0], -1.0f);
                GetQuaternionByAxisDirZYExact(q20, &u.m.r[0], up);
                if (__builtin_fabsf(GetTurnYAngleFromGlobalDir(q60, &u.m.r[0])) <= g->yawLimit) {
                    g->timer = zero;
                    flag = 1;
                } else if (g->active != 0) {
                    g->timer += GC_DT;
                    if (!(info[4] <= g->timer))
                        flag = 1;
                } else {
                    g->timer = zero;
                }
            }
          } else {
            g->timer = 0.0f;
          }
        } else {
            g->timer = 0.0f;
        }
    } else {
        g->timer = 0.0f;
    }

    if (flag != 0 && g->f70 == 0.0f) {
        float rate;
        float c;
        float d;

        DivQuaternion(q30, &g->q10, q50);
        normalize4(q30);
        adjustQuaternionYXZForLimit2(q30, q30, lim[3] * D2R * 1.01f, lim[4] * D2R * 1.01f, lim[1] * D2R * 1.01f,
                                     lim[2] * D2R * 1.01f);
        quatMul(&g->q10, q50, q30);
        normalize4(&g->q10);
        DivQuaternion(q30, q20, q50);
        normalize4(q30);
        adjustQuaternionYXZForLimit2(q30, q30, lim[3] * D2R * g->s34, lim[4] * D2R * g->s34, lim[1] * D2R * g->s38,
                                     lim[2] * D2R * g->s3C);
        quatMul(q20, q50, q30);
        normalize4(q20);
        {
            char *G = gcGlobalVar;

            rate = getRatioFromInterp(info[0], *(float *)(G + 0x190));
        }
        c = iosGetCosf(info[2] * D2R);
        DivQuaternion(vF0, q20, &g->q10);
        normalize4(vF0);
        ((void (*)(void *, float, void *))SetQuaternionByAxisRotateVExact)(vF0,
            adjustAnglePI(iosGetACosfExact(vF0[3]) * 2.0f), vF0);
        normalize4(vF0);
        d = dot4i(&IdentityQuaternion, vF0);
        if (d < c || g->moving != 0) {
            calcMoveQuaternion(&u.m.r[0], &IdentityQuaternion, &g->q20, info[0]);
            normalize4(&u.m.r[0]);
            if (dot4p(&u.m.r[0], vF0) >= 0.9993908f) {
                setIdentity(vF0);
                g->moving = 0;
            } else {
                if (dot4p(&IdentityQuaternion, vF0) > dot4p(&IdentityQuaternion, &u.m.r[0])) {
                    setIdentity(vF0);
                } else if (d < iosGetCosf(info[1] * D2R * chkTime2Int * 2.0f)) {
                    GetAdjustQuaternion(vF0, vF0, info[1] * D2R);
                } else {
                    GetLimitationQuaternion(vF0, vF0, info[1] * D2R);
                }
                g->moving = 1;
            }
        } else {
            setIdentity(vF0);
            g->moving = 0;
        }
        {
            void *from = vF0;
            void *to = &u.m.r[0];
            void *out = &g->q20;
            float d;

            Q(&u.m.r[0]) = Q(&g->q20);
            d = dot4(from, &u.m.r[0]);
            if (((union { float f; int i; })d).i < 0)
                scale4(&u.m.r[0], -1.0f);
            lerpNorm(out, from, to, rate);
        }
        normalize4(&g->q20);
        __asm__ volatile("");
        {
            char *G = gcGlobalVar;

            slerpNorm((Vec4 *)&u.v.b, (Vec4 *)&u.m.r[0], (Vec4 *)&g->q20, (Vec4 *)&IdentityQuaternion, *(float *)(G +
                      0x190));
        }
        quatMulIn(&g->q10, &u.m.r[0]);
        normalize4(&g->q10);
        DivQuaternion(&g->q80, &g->q10, q50);
        normalize4(&g->q80);
        quatZAxis(&u.v.b, &g->q80);
        getTurnAndPitchFromDir(&u.v.b, &turn, &pitch);
        func_00125EA8(chr, (char *)w, upright, turn, pitch);
        g->active = 1;
    } else {
        setIdentity(&g->q20);
        g->moving = 0;
        if (allOk) {
            DivQuaternion(q30, q40, q50);
            normalize4(q30);
            adjustQuaternionYXZForLimit2(q30, q30, lim[3] * D2R * g->s34, lim[4] * D2R * g->s34, lim[1] * D2R *
                                         g->s38, lim[2] * D2R * g->s3C);
            quatMul(q20, q50, q30);
            normalize4(q20);
        } else {
            setIdentity(q30);
            Q(q20) = Q(q50);
        }
        if (g->active != 0 || g->prevAll != allOk) {
            float a = iosGetACosfExact(dot4(q30, &g->q80));
            g->f70 = 1.0f;
            g->f74 = __builtin_fabsf(a) / (info[1] * D2R);
            if (g->f74 < info[3])
                g->f74 = info[3];
        }
        if (g->f70 > 0.0f) {
            if (g->f74 > 0.0f)
                g->f70 = g->f70 - GC_DT / g->f74;
            else
                g->f70 = 0.0f;
            {
                float f = g->f70;

                if (!(0.0f <= f))
                    f = 0.0f;
                g->f70 = f;
            }
        }
        if (g->f70 > 0.0f) {
            {
                void *out = &g->q80;
                void *from = &g->q80;
                float t = g->f70;
                union { float f; int i; } d;

                Q(&u.v.c) = Q(q30);
                d.f = dot4m(from, &u.v.c);
                if (d.i < 0)
                    negate4(&u.v.c);
                lerp4(out, from, &u.v.c, t);
            }
            normalize4(&g->q80);
            quatMul(&g->q10, q50, &g->q80);
            normalize4(&g->q10);
        } else {
            g->q80.q = Q(q30);
            g->q10.q = Q(q20);
        }
    set:
        quatZAxis(&u.v.c, &g->q80);
        getTurnAndPitchFromDir(&u.v.c, &turn2, &pitch2);
        func_00125EA8(chr, (char *)w, upright, turn2, pitch2);
        g->active = 0;
    }
    g->prevAll = allOk;
}

/* Sets the limit ratios; a change restarts the blend. */
void setRatioGazeIKWork(char *p, float x, float y, float z)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        if (w->s34 != x || w->s38 != y || w->s3C != z) {
            w->f70 = 1.0f;
        }
        w->s34 = x;
        w->s38 = y;
        w->s3C = z;
    }
}

/* Sets the yaw limit. */
void setGoingAngleGazeIKWork(char *p, float a)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->yawLimit = a;
    }
}

/* Sets the gaze direction. */
void setGazeDirGazeIKWork(char *p, s128 *v)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->dir50.q = *v;
    }
}

/* Overrides the layout's gaze parameters. */
void setSubParamGazeIKWork(char *p, float *info)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->info = info;
    }
}

/* Sets the gaze mode. */
void setGazeModeGazeIKWork(char *p, int a)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->mode = a;
    }
}

/* Turns the root rotation override on or off. */
void setExecRootQuatGazeIKWork(char *p, int a)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->fB0 = a;
    }
}

/* Turns the gaze on or off. */
void setExecGazeIKWork(char *p, int a)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->enable = a;
    }
}

/* Sets the gaze target position. */
void updateGazeIKWork(char *p, s128 *target)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w) {
        w->pos.q = *target;
        w->pos.f[3] = 1.0f;
    }
}

static int func_00127A48(int n, char *a)
{
    int i;
    int v = *(int *)(a + 0x14);

    for (i = 0; i != n; i++) {
        if (v < 0)
            return -2;
        if (v > 0 && (v & 0x10000))
            v = *(int *)(*(char **)(*(char **)(a + 0x10) + 0x24) + (v & ~0x10000) * 64 + 0x30);
        else
            v = *(int *)(*(char **)(*(char **)(a + 0x10) + 0x8) + v * 64 + 0x38);
    }
    return v;
}

/* __restrict on out lets the epilogue's first ld move above the final w store, as in the Original. */
static void func_00127AC8(float *__restrict out, void *base, float *q, int idx, char *w)
{
    float m[4] __attribute__((aligned(16)));
    float v[4] __attribute__((aligned(16)));
    int obj = *(int *)w;

    ExchangeLWQuaternion(m, q);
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
                         : : "r"(v), "r"(m) : "memory");
    if (idx > 0 && (idx & 0x10000)) {
        *(s128 *)v = *(s128 *)base;
    } else {
        vecScale(v, v, vecLen((float *)((idx << 6) + *(int *)(*(char **)(w + 0x10) + 8) + 0x10)));
        vecMulXYZ(v, v, (float *)(GetLayoutClass(obj) + 0x90));
        vecAddXYZ(v, v, base);
    }
    *(s128 *)out = *(s128 *)v;
    out[3] = 1.0f;
}
