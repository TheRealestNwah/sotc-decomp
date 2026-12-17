/* Path-follow state init (sibling of func_00046F48 and func_00047278): scales the heading by the speed ratio o+0x354 / o+0x350, draws two random unit vectors (a with y cleared, b scaled by 0.2), sets w+0x60 = o+0xE0 + b and the follow vector w+0x40 = w+0x60 - o+0xB0 (y cleared, normalised, blended 0.8/0.2 with a), rescales it by 2/|v|, clears w+0x70, refreshes A0/A4 and calls AI_GetAccelC/A/B3XYZ. The blend factor's bits are pinned to $t0 and the 0.1 store to $f1. */
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef union {
    float f[4];
    s128 q;
} Vec4F;
typedef struct { char pad[0x190]; float dt; } GcGlobal;

extern GcGlobal gcGlobalVar;
extern Vec4 ZUnitVectorInv;
extern Vec4 ZeroVector;
extern char *GetLayoutClass(int);
extern void AI_GetAccelA3XYZ(void *, void *, void *, void *, void *, void *, float);
extern void AI_GetAccelB3XYZ(void *, void *, void *, void *, void *, void *, float);
extern void AI_GetAccelC3XYZ(void *, void *, void *, void *, void *, void *, float);

#define F(p, o) (*(float *)((char *)(p) + (o)))

static inline void rotate(void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(q) : "memory");
}

static inline void rotate_nm(void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(q) );
}

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalize(void *v)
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

static inline void vsub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vlen(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2", "memory");
    return d;
}

static inline void vscale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

extern float AI_GetTimeFromAccelC3(float, float, float, float);

static inline void norm2(void *out, void *v)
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
                         : : "r"(out), "r"(v) : "memory");
}

static inline float vdot(void *a, void *b)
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
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}


static inline float getTime(void *p1, void *p0, void *v0, void *v1, float acc)
{
    Vec4 n1;
    Vec4 n2;
    Vec4 tmp;
    float len;
    float a;
    float b;

    vsub4(&tmp, p1, p0);
    len = vlen(&tmp);
    normalize(&tmp);
    norm2(&n1, v0);
    norm2(&n2, v1);
    a = vlen(v0) * vdot(&n1, &tmp);
    b = vlen(v1) * vdot(&n2, &tmp);
    return AI_GetTimeFromAccelC3(a, b, len, acc);
}

#define VADD3(out, a, b) __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n" \
                         "lqc2 vf6, 0x0(%2)\n" \
                         "vadd.xyz vf5, vf5, vf6\n" \
                         "sqc2 vf5, 0x0(%0)\n" \
                         : : "r"(out), "r"(a), "r"(b) : "memory")

extern void iosGetDRandomVector(void *);

static inline void vadd4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vsub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vblend(void *out, void *b, int k)
{
    __asm__ __volatile__("qmtc2.ni %2, vf7\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(b), "r"(k) : "memory");
}

static inline void vzero(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

static void func_00045F40(char *o, char *w)
{
    Vec4 a;
    Vec4 b;
    float two;
    float t;

    two = 2.0f;
    vscale4(w + 0x30, w + 0x90, F(o, 0x354) / F(o, 0x350));
    *(s128 *)(w + 0x50) = *(s128 *)(w + 0x80);
    iosGetDRandomVector(&a);
    iosGetDRandomVector(&b);
    a.f[1] = 0.0f;
    normalize(&a);
    normalize(&b);
    vscale4(&b, &b, 0.19999999f);
    vadd4(w + 0x60, o + 0xE0, &b);
    vsub3(w + 0x40, w + 0x60, o + 0xB0);
    F(w, 0x44) = 0.0f;
    normalize(w + 0x40);
    {
    register int sb __asm__("$8");
    float k = 0.79999997f;
    __asm__("mfc1 %0, %1" : "=r"(sb) : "f"(k));
    vblend(w + 0x40, &a, sb);
    }
    { register float c __asm__("$f1") = 0.1f; F(w, 0x44) = c; }
    vscale4(w + 0x40, w + 0x40, two / vlen(w + 0x40));
    vzero(w + 0x70);
    t = F(o, 0x44);
    F(w, 0xA0) = t;
    F(w, 0xA4) = gcGlobalVar.dt * F(o, 0x350);
    if (t < gcGlobalVar.dt * F(o, 0x350))
        F(w, 0xA0) = gcGlobalVar.dt * F(o, 0x350);
    {
    register char *a5 __asm__("$9") = w + 0x70;
    AI_GetAccelC3XYZ(w + 0x20, w + 0x30, w + 0x40, w + 0x50, w + 0x60, a5, F(w, 0xA0));
    }
    AI_GetAccelA3XYZ(w, w + 0x30, w + 0x50, w + 0x60, w + 0x70, w + 0x20, F(w, 0xA0));
    AI_GetAccelB3XYZ(w + 0x10, w + 0x30, w + 0x40, w + 0x50, w + 0x60, w + 0x20, F(w, 0xA0));
}