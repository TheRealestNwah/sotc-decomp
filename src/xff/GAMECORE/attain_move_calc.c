/* Moving toward an attain position: the inverse point, the rotation, the next motion ratio and the position. */
#include "common.h"
typedef float Vec4[4] __attribute__((aligned(16)));

typedef struct { short x, y; int pad; } Area;

typedef union { s128 q; float f[4]; } VecQ;

extern char *getPointDataByAreaIdx(char *, int, int);
extern unsigned short *getConnectLineArrayByAreaIdx(char *, int, int);
extern char *getLineDataByAreaIdx(char *, int, int);
extern void *getPathColiGroup(char *);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern float getRatioFromInterp(float, float);
extern int GetMotionResourceFrames(char *);
extern void PredictMotionGeometryPotentialWithScaleElem(float *, float *, void *, char *, float, float);
extern void GetZDirFromQuaternion(float *, float *);
extern float iosGetATan2fExact(float, float);
extern char *GetCharacterClass(void *);
extern char IdentityQuaternion[];

static inline void vecSubXYZW(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vecDot(float *a, float *b)
{
    float dot;
    float result;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(a), "r"(b) : "$2");
    return dot;
}

static inline void vecNormalize(float *dst, float *src)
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

int getAttainInversePos(char *w, float *p, unsigned max, u_long128 *out)
{
    Vec4 d0;
    Vec4 d1;
    char clip[0x50] __attribute__((aligned(16)));
    unsigned cnt = 0;
    int found = 0;
    unsigned i;
    unsigned *cp = (unsigned *)(w + 0x434);
    Area *a = (Area *)(w + 0x438);

    vecSubXYZW(d0, p, (float *)w);
    d0[1] = 0;
    vecNormalize(d0, d0);
    for (i = 0; i < *cp; i++) {
        char *pt = getPointDataByAreaIdx(w, a[i].x, a[i].y);
        unsigned short *ln = getConnectLineArrayByAreaIdx(w, a[i].x, a[i].y);
        int ok = 0;
        unsigned j;

        for (j = 0; j < *(unsigned *)(pt + 0x10); j++) {
            if (!(*(int *)(getLineDataByAreaIdx(w, *ln++, a[i].y) + 8) & 4)) {
                ok = 1;
                break;
            }
        }
        if (ok && (*(int *)(pt + 0x18) & 1)) {
            vecSubXYZW(d1, (float *)pt, (float *)w);
            d1[1] = 0;
            vecNormalize(d1, d1);
            if (vecDot(d0, d1) < 0.0f) {
                cnt++;
                if (!ClipCollisionDirect(clip, w, pt, getPathColiGroup(w))) {
                    found = 1;
                    *out = *(u_long128 *)pt;
                }
                if (!(cnt < max))
                    return found;
            }
        }
    }
    return 0;
}

static inline float dot4(VecQ *a, VecQ *b)
{
    register float r __asm__("$f1"); /* pinned to match */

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

static inline void lerpNorm(VecQ *out, VecQ *a, VecQ *b, float t)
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

static inline void quatMul(VecQ *out, VecQ *b)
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

static inline void negf(VecQ *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline void slerp(VecQ *b, VecQ *out, VecQ *a, float t)
{
    float d;
    *(volatile float *)&d = dot4(a, b);
    if (*(volatile int *)&d < 0)
        negf(b, -1.0f);
    lerpNorm(out, a, b, t);
}

static inline void slerpTo(VecQ *dst0, VecQ *q, float t)
{
    VecQ c;
    VecQ *p = &c;
    VecQ *dst = dst0;
    float dv;
    p->q = dst->q;
    *(volatile float *)&dv = dot4(q, p);
    if (*(volatile int *)&dv < 0)
        scale4(&c, &c, -1.0f);
    lerpNorm(dst, q, p, t);
}

void calcMoveQuaternion(VecQ *out, VecQ *cur, VecQ *tgt, float rate)
{
    VecQ v;
    VecQ r;
    VecQ tmp;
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

static inline void vecNormalizeSelf(float *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "vmul.xyz vf7, vf5, vf5
"
                         "vmulax.w ACC, vf0, vf7x
"
                         "vmadday.w ACC, vf0, vf7y
"
                         "vmaddz.w vf7, vf0, vf7z
"
                         "vrsqrt Q, vf0w, vf7w
"
                         "vwaitq
"
                         "vmulq.xyz vf5, vf5, Q
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(v) : "memory");
}

static inline float motYaw(void *a0, char *mot, float s)
{
    float p[4] __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));

    PredictMotionGeometryPotentialWithScaleElem(q, p, a0, mot, 0.0f, s);
    GetZDirFromQuaternion(d, q);
    d[1] = 0.0f;
    vecNormalizeSelf(d);
    return -iosGetATan2fExact(d[0], d[2]);
}

float calcNextMotRatio(void *a0, char **m, float cur, float k)
{
    char *mot = m[0];
    float a;
    float r;
    float res;

    GetMotionResourceFrames(mot + 0x50);
    a = motYaw(a0, mot, -1.0f);
    r = motYaw(a0, m[0], *(float *)(m + 3)) * k;
    if (__builtin_fabsf(a) > 0.0001f) {
        if ((cur >= 0.0f && a < 0.0f) || (cur < 0.0f && a >= 0.0f)) {
            if (__builtin_fabsf(cur) >= 150.0f * 0.017453293f)
                res = 1.0f;
            else
                res = __builtin_fabsf(r / a);
        } else {
            res = __builtin_fabsf((cur + r) / a);
        }
        if (!(res > 1.0f))
            return res;
    }
    return 1.0f;
}

void calcAttainPosForDirExec(void *obj, char *w, float *target, float *out)
{
    char *c = GetCharacterClass(obj);
    char *r = w + 0x3E0;
    float d[4] __attribute__((aligned(16)));
    float len;

    len = *(float *)(r + 0x8);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(target), "r"(*(void **)(c + 0x134)) : "memory");
    d[1] = 0.0f;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d) : "memory");
    len = len + (*(float *)(r + 0x10) + *(float *)(r + 0x14)) * 0.5f;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(len) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(d), "r"(*(void **)(c + 0x134)) : "memory");
    out[1] = out[1] + *(float *)(r + 0x4);
    out[3] = 1.0f;
}
