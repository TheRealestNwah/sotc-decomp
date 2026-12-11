typedef int s128 __attribute__((mode(TI)));

extern void DeleteTwoWayLink(void *);
extern void *GetLayoutClass(int);
extern void AddTwoWayLinkNext(void *, void *);

#define SCALE_VEC(VP)                                                        \
    {                                                                        \
        float l2, d, sc;                                                     \
        int iv;                                                              \
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"                           \
                             "vmul.xyz vf7, vf7, vf7\n"                      \
                             "vaddy.x vf7, vf7, vf7y\n"                      \
                             "vaddz.x vf7, vf7, vf7z\n"                      \
                             "qmfc2.ni $2, vf7\n"                            \
                             "mtc1 $2, %0\n"                                 \
                             : "=f"(l2) : "r"(VP) : "$2", "memory");         \
        d = l2 - 1.0f;                                                       \
        sc = f;                                                              \
        if (d < 0.0f ? !(d > -0.01f) : !(d < 0.01f))                         \
            sc = f * (1.0f / SQRT(l2));                                      \
        iv = *(int *)&sc;                                                    \
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"                           \
                             "qmtc2.ni %1, vf6\n"                            \
                             "vmulx.xyz vf5, vf5, vf6x\n"                    \
                             "sqc2 vf5, 0x0(%2)\n"                           \
                             : : "r"(VP), "r"(iv), "r"(tmp) : "memory");     \
    }

static inline float SQRT(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

void charrootdyn_setkeepcolhitstatus(char *self, int *a1, float *a2, float *a3, char *obj, float f)
{
    float tmp[4];
    char *link;
    int *dst;
    int *src;

    if (*(int *)(self + 0xFF0) != 0) {
        link = self + 0x1010;
        __asm__("" :: "r"(link));
        *(int *)(self + 0xFF0) = 0;
        DeleteTwoWayLink(link);
        *(int *)(self + 0xFF4) = 0;
    } else {
        link = self + 0x1010;
        __asm__("" :: "r"(link));
        *(int *)(self + 0xFF4) = 0;
    }
    *(int *)(self + 0xFF4) = *(int *)(obj + 0x30);
    if (*(int *)(obj + 0x30) != 0) {
        void *lc = GetLayoutClass(*(int *)(obj + 0x20));
        AddTwoWayLinkNext((char *)lc + 0x118, link);
        { register int one __asm__("$3") = 1; *(int *)(self + 0xFF0) = one; }
        {
            int *s_ = (int *)(obj + 0x20);
            int *d_ = (int *)(self + 0xFF8);
            d_[0] = s_[0];
            d_[1] = s_[1];
        }
        SCALE_VEC(obj + 0x10)
    } else {
        void *lc = GetLayoutClass(a1[0]);
        AddTwoWayLinkNext((char *)lc + 0x118, link);
        { register int one __asm__("$3") = 1; *(int *)(self + 0xFF0) = one; }
        {
            int *d_ = (int *)(self + 0xFF8);
            d_[0] = a1[0];
            d_[1] = a1[1];
        }
        SCALE_VEC(a3)
    }
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :  : "r"(a2), "r"(tmp), "r"(self + 0x1000) : "memory");
}
