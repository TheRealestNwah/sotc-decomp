#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* A 90-frame history of an object's velocity and position, with the weighted average velocity. */
#include "gc_global.h"
#include "object_class.h"

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    s128 a[90];
    s128 b[90];
    s128 sum;
    /* A union, so the weight store doesn't let gcc reuse the loaded count. */
    union {
        float f;
        int i;
    } w[90];
    int count;
} MvHist;

extern ObjLayout *GetLayoutClass(void *);

static inline void zero(void *v)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg zero = {{0}};
        ee_store(EE_ADDR(o0, 0), zero, 16);
    }
#else
    __asm__ __volatile__("sq $0, 0(%0)" : : "r"(v) : "memory");
#endif
}

void MVHIST_Init(MvHist *h)
{
    s128 *a;
    s128 *b;
    int *c;
    int i;

    c = &h->w[0].i;
    b = h->b;
    a = h->a;
    for (i = 0; i < 90; i++) {
        zero(a);
        zero(b);
        *c = 0;
        b++;
        a++;
        c++;
    }
    h->count = 0;
}

static inline void vecScaleXYZ(void *dst, void *src, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(src);
        EeReg o2 = EE_REG((float)(s));
        EeReg r8 = {{0}};
        vu0_load(4, EE_ADDR(o1, 0x0));
        r8 = o2;
        vu0_qmtc2(5, r8);
        vu0_mul(&VF(6), VU0_XYZ, VF(4), vu0_bc(VF(5), 0));
        vu0_move(&VF(6), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf5\n"
                         "vmulx.xyz vf6, vf4, vf5x\n"
                         "vmove.w vf6, vf0\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "f"(s) : "$8", "memory");
#endif
}

static inline void vecScaleXYZW(void *dst, void *src, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(src);
        EeReg o2 = EE_REG((float)(s));
        EeReg r8 = {{0}};
        vu0_load(4, EE_ADDR(o1, 0x0));
        r8 = o2;
        vu0_qmtc2(5, r8);
        vu0_mul(&VF(6), VU0_XYZW, VF(4), vu0_bc(VF(5), 0));
        vu0_move(&VF(6), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf5\n"
                         "vmulx.xyzw vf6, vf4, vf5x\n"
                         "vmove.w vf6, vf0\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "f"(s) : "$8", "memory");
#endif
}

static inline void copy(void *dst, void *src)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(src);
        EeReg r8 = {{0}};
        ee_load(&r8, EE_ADDR(o1, 0x0), 16);
        ee_store(EE_ADDR(o0, 0x0), r8, 16);
    }
#else
    __asm__ __volatile__("lq $8, 0x0(%1)\n"
                         "sq $8, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "memory");
#endif
}

static inline void vecAdd(void *dst, void *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(b);
        vu0_load(4, EE_ADDR(o0, 0x0));
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_add(&VF(6), VU0_XYZW, VF(4), VF(5));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vadd.xyzw vf6, vf4, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(dst), "r"(b) : "memory");
#endif
}

void MVHIST_Update(MvHist *h, void *obj)
{
    ObjLayout *layout = GetLayoutClass(obj);
    float total = 0.0f;
    s128 *sum = &h->sum;
    int i;
    int n;

    zero(sum);
    h->w[h->count].f = gcGlobalVar.gameDelta;
    n = h->count;
    vecScaleXYZ(&h->a[n], layout->vel, h->w[n].f);
    copy(&h->b[n], layout->worldPos);
#ifdef TARGET_PC
    {
        vu0_sub(&VF(6), VU0_XYZW, VF(0), VF(0));
    }
#else
    __asm__ __volatile__("vsub.xyzw vf6, vf0, vf0\n");
#endif
    for (i = 0; i < 90; i++) {
        vecAdd(&h->sum, &h->a[i]);
        total += h->w[i].f;
    }
    vecScaleXYZW(sum, sum, 1.0f / total);
    h->count = n + 1;
    if (n + 1 >= 90)
        h->count = 0;
}
