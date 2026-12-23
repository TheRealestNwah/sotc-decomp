#include "port.h"
#include "vu0.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef int s128 __attribute__((mode(TI)));
static inline float tensionDir(float *out, float *a, float *b)
{
    float r;
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(8), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(8), VF(8));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[0]);
        vu0_store((char *)(out), 8);
        __builtin_memcpy(g2, &vu0_q, 4);
        { int t_ = (int)(g2[0]);
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &t_, 4); r = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\nlqc2 vf6, 0x0(%2)\nvsub.xyzw vf8, vf5, vf6\nvmul.xyz vf7, vf8, vf8\n"
                         "vaddy.x vf7, vf7, vf7y\nvaddz.x vf7, vf7, vf7z\nvrsqrt Q, vf0w, vf7x\nsqc2 vf8, 0x0(%3)\n"
                         "vwaitq\ncfc2.ni $2, $22\nmtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b), "r"(out) : "$2", "memory");
#endif
    return r;
}
static inline void pullTo(float *out, float *anchor, float *dir, float k)
{
    union { float f; int i; } ku; register int kp REGPIN("$8");
#ifdef TARGET_PC
    {
        vu0_load(7, (char *)(anchor));
        vu0_load(5, (char *)(dir));
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\nlqc2 vf5, 0x0(%1)\n" : : "r"(anchor), "r"(dir) : "memory");
#endif
    ku.f = k; kp = ku.i;
#ifdef TARGET_PC
    {
        { __typeof__((kp) + 0) t_ = (kp); VF(6) = vu0_bits(&t_, sizeof(t_)); }
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_add(&VF(7), VU0_XYZ, VF(7), VF(5));
        vu0_store((char *)(out), 7);
    }
#else
    __asm__ __volatile__("qmtc2.ni %0, vf6\nvmulx.xyz vf5, vf5, vf6x\nvadd.xyz vf7, vf7, vf5\nsqc2 vf7, 0x0(%1)\n"
                         : : "r"(kp), "r"(out), "r"(dir) : "$2", "memory");
#endif
}
void clothmath_doubleTensionMove(s128 *p, float *q, float *anchor, float maxSq, float k, float lim)
{
    struct { s128 sp0; float d1[4]; float d2[4]; float d3[4]; float d4[4]; } L;
    float len;
    float *s1 = (float *)&L.sp0;
    len = tensionDir(L.d1, (float *)p, anchor);
    if (len < lim) {
        pullTo(s1, anchor, L.d1, k * len);
    } else {
        L.sp0 = *p;
    }
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(5, (char *)(q));
        vu0_load(6, (char *)(&L.sp0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(L.d2), 5);
        vu0_load(7, (char *)(L.d2));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        __builtin_memcpy(g2, &VF(7), 16);
        { int t_ = (int)(g2[0]);
        { __typeof__((len) + 0) d_; __builtin_memcpy(&d_, &t_, 4); len = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\nlqc2 vf6, 0x0(%2)\nvsub.xyz vf5, vf5, vf6\nsqc2 vf5, 0x0(%3)\n"
                         "lqc2 vf7, 0x0(%3)\nvmul.xyz vf7, vf7, vf7\nvaddy.x vf7, vf7, vf7y\nvaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\nmtc1 $2, %0\n"
                         : "=f"(len) : "r"(q), "r"(&L.sp0), "r"(L.d2) : "$2", "memory");
#endif
    if (maxSq < len) {
        float *s2;
        float r = vu0_sqrt(len);
        float one = 1.0f;
        float u = one - (r - k) / r;
        float t = one - u * u;
#ifdef TARGET_PC
        {
            vu0_load(5, (char *)(L.d2));
            { __typeof__((t) + 0) t_ = (t); VF(6) = vu0_bits(&t_, sizeof(t_)); }
            vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
            vu0_store((char *)(L.d3), 5);
            vu0_load(5, (char *)(&L.sp0));
            vu0_load(6, (char *)(L.d3));
            vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store((char *)(&L.sp0), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\nqmtc2.ni %1, vf6\nvmulx.xyzw vf5, vf5, vf6x\nsqc2 vf5, 0x0(%2)\n"
                             "lqc2 vf5, 0x0(%3)\nlqc2 vf6, 0x0(%2)\nvadd.xyz vf5, vf5, vf6\nsqc2 vf5, 0x0(%3)\n"
                             : : "r"(L.d2), "r"(t), "r"(L.d3), "r"(&L.sp0) : "memory");
#endif
        s2 = (float *)&L.sp0;
        len = tensionDir(L.d4, (float *)&L.sp0, anchor);
        if (len < lim) {
            pullTo(s2, anchor, L.d4, k * len);
        }
    }
    *p = L.sp0;
}
