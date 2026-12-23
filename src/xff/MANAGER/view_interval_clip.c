/* Runs a character less often the smaller it is on the screen. */
#include "vu0.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef float Vector[4] __attribute__((aligned(16)));

extern int DldSysUndefSymbol;
extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern void *iosgluGetCameraContext(void);
extern float GetScreenRadius(void *, void *, float);

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;

    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != (char *)DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        char *definition = *(char **)(module + 8);
        char *data = *(char **)(module + 0x10);
        return data + index * *(int *)(definition + 0xC);
    }
    return 0;
}

static inline void vecSub(float *out, float *a, float *b)
{
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(a));
        vu0_load(5, (char *)(b));
        vu0_sub(&VF(6), VU0_XYZW, VF(4), VF(5));
        vu0_store((char *)(out), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "vsub.xyzw vf6, vf4, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
#endif
}

static inline float lengthSq(float *a)
{
    float r;
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(4, (char *)(a));
        vu0_mul(&VF(5), VU0_XYZ, VF(4), VF(4));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        __builtin_memcpy(g2, &VF(5), 16);
        { int t_ = (int)(g2[0]);
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &t_, 4); r = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)
"
                         "vmul.xyz vf5, vf4, vf4
"
                         "vaddy.x vf5, vf5, vf5y
"
                         "vaddz.x vf5, vf5, vf5z
"
                         "qmfc2.ni $2, vf5
"
                         "mtc1 $2, %0
"
                         : "=f"(r) : "r"(a) : "$2");
#endif
    return r;
}

/* The Original separates div.s and sqrt.s with three nops (shared FDIV unit). */
static inline float fsqrt(float x)
{
    float r;
#ifdef TARGET_PC
    {
        r = __builtin_sqrtf(__builtin_fabsf(x));
    }
#else
    __asm__ __volatile__("nop\n"
                         "nop\n"
                         "nop\n"
                         "sqrt.s %0, %1"
                         : "=f"(r) : "f"(x));
#endif
    return r;
}

static inline float dot(float *a, float *b)
{
    float r;
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(4, (char *)(a));
        vu0_load(5, (char *)(b));
        vu0_mul(&VF(5), VU0_XYZ, VF(4), VF(5));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        __builtin_memcpy(g2, &VF(5), 16);
        { int t_ = (int)(g2[0]);
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &t_, 4); r = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "vmul.xyz vf5, vf4, vf5\n"
                         "vaddy.x vf5, vf5, vf5y\n"
                         "vaddz.x vf5, vf5, vf5z\n"
                         "qmfc2.ni $2, vf5\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
#endif
    return r;
}

#define CLIP_ACC(c) (*(float *)((c) + 0x1164))
#define CLIP_LAST(c) (*(float *)((c) + 0x1168))
#define CLIP_VAL(c) (*(float *)((c) + 0x116C))

float ViewIntervalClip(void *actor, void *target, float time)
{
    char *c = GetCharacterClass(actor);
    char *data;
    float limit;
    float acc;

    if (CLIP_VAL(c) == -1.0f) {
        acc = CLIP_ACC(c) + (time - CLIP_LAST(c));
        CLIP_LAST(c) = time;
        *(int *)(c + 0x1164) = 0;
        CLIP_VAL(c) = acc;
        return acc;
    }
    if (CLIP_LAST(c) < time) {
        limit = 0.0f;
        data = resourceData((unsigned int *)(*(char **)(c + 0x1140) + 0x12C));
        if (data != 0) {
            char *a = GetLayoutClass(actor);
            char *b = GetLayoutClass(target);
            Vector dir;
            Vector diff;
            float d;
            float proj;
            float r;

            vecSub(diff, *(float **)(a + 0x134), *(float **)(b + 0x134));
            vu0_axisZ(dir, *(float **)(b + 0x13C));
            d = dot(dir, diff);
            r = fsqrt(d / lengthSq(diff));
            if (d < 0.0f) {
                proj = -r;
            } else {
                proj = r;
            }
            r = GetScreenRadius(iosgluGetCameraContext(), *(float **)(a + 0x134), 1.0f);
            if (r <= *(float *)(data + 4) || proj < 0.0f) {
                limit = *(float *)(data + 0xC);
            } else if (*(float *)(data + 8) <= r) {
                limit = 0.0f;
            } else {
                limit = *(float *)(data + 0xC) * (*(float *)(data + 8) - r) / (*(float *)(data + 8) - *(float *)(data + 4));
            }
        }
        CLIP_ACC(c) += time - CLIP_LAST(c);
        CLIP_LAST(c) = time;
        acc = CLIP_ACC(c);
        if (limit <= acc) {
            CLIP_VAL(c) = acc;
            *(int *)(c + 0x1164) = 0;
        } else {
            *(int *)(c + 0x116C) = 0;
        }
    }
    return CLIP_VAL(c);
}

void InitViewIntervalClip(char *c)
{
    *(int *)(c + 0x1164) = 0;
    *(float *)(c + 0x1168) = -0.0333333313465118408203125f;
    *(int *)(c + 0x116C) = 0;
}

void FlushRequestViewIntervalClip(void *actor)
{
    CLIP_VAL(GetCharacterClass(actor)) = -1.0f;
}
