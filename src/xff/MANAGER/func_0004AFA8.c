#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    float x;
    float y;
    char *motion;
} Gaze;

typedef struct {
    int pad;
    int count;
} Node;

extern int GetMotionNodeIntFrameDirectResource(Vec4 *, char *, int, int);
extern float iosGetATan2fExact(float, float);
extern Vec4 IdentityQuaternion;

static inline void scale4(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in), "r"(s)
                         : "memory");
}

static inline void normalize4(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in)
                         : "memory");
}

static inline void quatMul(void *out, void *a, void *b)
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
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void conjugate(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline float dot4(Vec4 *a, Vec4 *b)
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
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

static inline void lerp4Out(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t), "r"(out)
                         : "$8", "memory");
}

static inline void quatInterp(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    Vec4 tmp;
    union {
        float f;
        int i;
    } d;

    Vec4 *tp = &tmp;

    tmp.q = b->q;
    d.f = dot4(a, tp);
    if (d.i < 0)
        scale4(&tmp, &tmp, -1.0f);
    lerp4Out(out, a, tp, t);
    normalize4(out, out);
}

/* Same as quatInterp, with the pointers copied in the Original's order. */
static inline void quatInterpTo(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    Vec4 tmp;
    union {
        float f;
        int i;
    } d;

    Vec4 *tp = &tmp;
    Vec4 *o = out;
    Vec4 *s = a;

    tmp.q = b->q;
    d.f = dot4(s, tp);
    if (d.i < 0)
        scale4(&tmp, &tmp, -1.0f);
    lerp4Out(o, s, tp, t);
    normalize4(o, o);
}

static inline float squareRoot(float v)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(v));
    return r;
}

#define CLAMP1(v) ((v) < -1.0f ? -1.0f : (1.0f < (v) ? 1.0f : (v)))

/* Adds a gaze motion to a pose. Frame 0 of the motion looks straight ahead, frames 1 to 8 look
 * around a circle, so the two frames next to the gaze direction are blended. */
static void func_0004AFA8(Vec4 *pose, Node *node, Gaze *gaze)
{
    int i = node->count;
    Vec4 *dst = pose + i - 1;
    char *motion = gaze->motion;
    float gy = gaze->y;
    float gx = gaze->x;
    float y = CLAMP1(gy);
    float x = CLAMP1(gx);
    float angle = iosGetATan2fExact(x, y);
    float r;
    float w;
    float t;
    float turn;
    float full;
    int index;
    int dir;
    int next;

    full = angle < 0.0f ? angle + 6.2831853f : angle + 0.0f;
    {
        register float len __asm__("$f0");

        len = squareRoot(y * y + x * x);
        turn = full * 8.0f / 6.2831853f;
        r = len;
        i--;
    }
    index = (int)turn;
    dir = index & 7;
    next = (index + 1) & 7;
    t = turn - (float)index;
    w = r;
    for (; i != -1; i--, dst--) {
        Vec4 rest;
        Vec4 a;
        Vec4 b;
        Vec4 inv;

        GetMotionNodeIntFrameDirectResource(&rest, motion, i, 0);
        GetMotionNodeIntFrameDirectResource(&a, motion, i, dir + 1);
        GetMotionNodeIntFrameDirectResource(&b, motion, i, next + 1);
        conjugate(&inv, &rest);
        quatMul(&a, &inv, &a);
        quatMul(&b, &inv, &b);
        quatInterp(&a, &a, &IdentityQuaternion, w);
        quatInterp(&b, &b, &IdentityQuaternion, r);
        {
            Vec4 q;

            quatInterpTo(&q, &b, &a, t);
            normalize4(&q, &q);
            quatMul(dst, dst, &q);
        }
    }
}
