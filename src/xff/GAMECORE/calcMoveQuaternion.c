/* Two slerps: the current rotation toward identity by c = 1/15 clamped, then toward the target
   by ratio. dot4 is func_001010F8's form (qmfc2/mtc1 inside the asm, $2 clobber); lerpNorm is
   two asm statements (lerp into out, then normalize out), so out is referenced twice. The first
   half negates through a one-pointer helper with a float -1 (sharing the constant with the
   second half's scale4); the second half is a slerpTo whose temp goes through a pointer for
   dot4/lerpNorm but &c for the negate, and whose dst is a local copy of the parameter made
   after that pointer, which gives the Original's register numbering and copy order. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern char IdentityQuaternion[];
extern float getRatioFromInterp(float, float);

static inline float dot4(Vec4 *a, Vec4 *b)
{
    register float r __asm__("$f1");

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

static inline void lerpNorm(Vec4 *out, Vec4 *a, Vec4 *b, float t)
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

static inline void quatMul(Vec4 *out, Vec4 *b)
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
                         : : "r"(out), "r"(b) : "memory");
}

static inline void scale4(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void negf(Vec4 *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline void slerp(Vec4 *b, Vec4 *out, Vec4 *a, float t)
{
    float d;
    *(volatile float *)&d = dot4(a, b);
    if (*(volatile int *)&d < 0)
        negf(b, -1.0f);
    lerpNorm(out, a, b, t);
}

static inline void slerpTo(Vec4 *dst0, Vec4 *q, float t)
{
    Vec4 c;
    Vec4 *p = &c;
    Vec4 *dst = dst0;
    float dv;
    p->q = dst->q;
    *(volatile float *)&dv = dot4(q, p);
    if (*(volatile int *)&dv < 0)
        scale4(&c, &c, -1.0f);
    lerpNorm(dst, q, p, t);
}

void calcMoveQuaternion(Vec4 *out, Vec4 *cur, Vec4 *tgt, float rate)
{
    Vec4 v;
    Vec4 r;
    Vec4 tmp;
    float ratio;
    float c;

    ratio = getRatioFromInterp(rate, 0.06666667f);
    v.q = tgt->q;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(out) : "memory");
    if (rate >= (c = 0.06666667f) && dot4(cur, &v) < 0.9993908f) {
        do {
            tmp.q = *(s128 *)IdentityQuaternion;
            slerp(&tmp, &r, &v, c);
            quatMul(out, &r);
            slerpTo(&v, cur, ratio);
        } while (dot4(cur, &v) < 0.9993908f);
    }
}
