typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct { char pad[0x190]; float dt; } GcGlobal;

extern GcGlobal gcGlobalVar;
extern Vec4 ZUnitVector;
extern Vec4 YUnitVector;
extern Vec4 YUnitVectorInv;
extern char *GetLayoutClass(int);
extern void AI_GetAccelA3XYZ(void *, void *, void *, void *, void *, void *, float);
extern void AI_GetAccelB3XYZ(void *, void *, void *, void *, void *, void *, float);
extern void AI_GetAccelC3XYZ(void *, void *, void *, void *, void *, void *, float);

extern float AI_GetTimeFromAccelC3(float, float, float, float);
extern int AI_GetSideSignalFromDirLev(void *, void *);
extern void AI_GetNegaVector(void *, void *);

#define F(p, o) (*(float *)((char *)(p) + (o)))

static inline void rotateTo(void *out, void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         : : "r"(out), "r"(v), "r"(q));
}

static inline void vsub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vadd4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vsub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vcross(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void lerp(void *out, void *a, void *b, float t)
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

static inline float getTime(void *p0, void *v0, void *p1, void *v1, float acc)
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

/* Starts a path that swings past the target at o+0x180: turns away from it to the side it isn't on, steps the position, sets
 * the start and end speeds, and gets the travel time and accelerations. A sibling of func_00046AD0. */
static void func_00046580(char *o, char *w)
{
    Vec4 pos;
    Vec4 dir;
    Vec4 step;
    Vec4 vel;
    Vec4 side;
    Vec4 to;
    char *lc;
    Vec4 *pd = &dir;
    float dist = 2.0f;
    float d;
    float t;
    float lim;

    lc = GetLayoutClass(*(int *)(o + 8));
    pos.q = **(s128 **)(lc + 0x134);
    {
        Vec4 *z = &ZUnitVector;

        __asm__("" : "+r"(z));
        rotateTo(pd, z, *(void **)(lc + 0x13C));
    }
    normalize(&dir);
    vsub3(&to, o + 0x180, &pos);
    normalize(&to);
    if ((float)AI_GetSideSignalFromDirLev(&dir, &to) > 0.0f)
        vcross(&side, &YUnitVectorInv, &dir);
    else
        vcross(&side, &YUnitVector, &dir);
    normalize(&side);
    d = vdot(&dir, &to);
    if (d >= 0.0f) {
        AI_GetNegaVector(&side, &side);
        d = -d;
    }
    lerp(&step, &dir, &side, d * 0.3f + 0.8f);
    normalize(&step);
    vscale4(&step, &step, dist);
    vadd4(&pos, &pos, &step);
    vscale4(&vel, &side, -F(o, 0x358));
    vscale4(w + 0x30, w + 0x90, F(o, 0x354) / F(o, 0x350));
    *(s128 *)(w + 0x50) = *(s128 *)(w + 0x80);
    *(s128 *)(w + 0x40) = vel.q;
    *(s128 *)(w + 0x60) = pos.q;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(w + 0x70) : "memory");
    t = getTime(w + 0x80, w + 0x30, w + 0x60, w + 0x40, F(o, 0x358));
    F(w, 0xA0) = t;
    F(w, 0xA4) = gcGlobalVar.dt * F(o, 0x350);
    lim = 18.8495541f / F(o, 0x358);
    if (lim < t)
        F(w, 0xA0) = lim;
    if (F(w, 0xA0) < gcGlobalVar.dt * F(o, 0x350))
        F(w, 0xA0) = gcGlobalVar.dt * F(o, 0x350);
    {
        register char *a5 __asm__("$9") = w + 0x70;

        AI_GetAccelC3XYZ(w + 0x20, w + 0x30, w + 0x40, w + 0x50, w + 0x60, a5, F(w, 0xA0));
    }
    AI_GetAccelA3XYZ(w, w + 0x30, w + 0x50, w + 0x60, w + 0x70, w + 0x20, F(w, 0xA0));
    AI_GetAccelB3XYZ(w + 0x10, w + 0x30, w + 0x40, w + 0x50, w + 0x60, w + 0x20, F(w, 0xA0));
}
