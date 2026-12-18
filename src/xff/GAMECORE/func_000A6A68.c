/* func_000A6A68: Parked attempt, 166 diffs, same size. Archived draft (dropped at 181) plus edits from tools/sweep.py (empty asm / register pin). Remaining: register allocation and scheduling. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;

extern char ZUnitVector[];
extern char YUnitVector[];
extern s128 ZeroVector;
extern char *GetLayoutClass(void *);
extern void *isysGetThisSubThread(void);
extern float iosGetRandom(void);
extern float iosGetACosfExact(float);
extern float AI_GetRandomRange(float, float);
extern int AI_GetSideSignalFromDirLev(void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void iosRotMatrixY(void *, float);

#define F(o) (*(float *)(w + (o)))
#define I(o) (*(int *)(w + (o)))
#define Q(o) (*(s128 *)(w + (o)))

static inline void subV(Vec4 *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalizeTo(void *out, Vec4 *v)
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

static inline float dot3(void *a, void *b)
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
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void quatRotateVector(Vec4 *out, void *quat, Vec4 *vec)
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
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline void scaleV(Vec4 *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void matApply(Vec4 *out, void *m, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(m) : "memory");
}

static inline void addXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void zero2(float *p)
{
    p[1] = 0.0f;
    p[0] = 0.0f;
}

static inline void set2(int *p)
{
    p[15] = 1;
    p[14] = 1;
}

static inline float absf(float x)
{
    if (x < 0.0f)
        return -x;
    return x;
}

static inline float copysgn(float x, float y)
{
    x = absf(x);
    if (y < 0.0f)
        x = -x;
    return x;
}

static void func_000A6A68(char *w)
{
    Vec4 a;
    Vec4 b;
    Vec4 q;
    float m[16] __attribute__((aligned(16)));
    register char * lc asm("$2");
    void *th;
    float d, ang, lo, hi, h, lim, r, t, s, step;

    if (I(0x270) == I(0x274))
        return;
    I(0x298) = 0;
    I(0x580) = 1;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(w + 0x2B0) : "memory");
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(w + 0x2C0) : "memory");
    switch (I(0x274)) {
    case 0:
    case 10:
        lc = GetLayoutClass(isysGetThisSubThread());
        F(0x790) = F(0x150);
        Q(0x780) = **(s128 **)(lc + 0x134);
        F(0x294) = 0.0f;
        subV(&a, w + 0x5A0, w + 0x590);
        subV(&b, w + 0x5B0, w + 0x590);
        a.i[1] = 0;
        b.i[1] = 0;
        normalizeTo(&a, &a);
        normalizeTo(&b, &b);
        d = dot3(&a, &b);
        GetDifferencialQuaternionWithNoRegularize(&q, ZUnitVector, &a, YUnitVector);
        quatRotateVector(&b, &q, &b);
        ang = 3.1415926f - iosGetACosfExact(d);
        if (b.f[0] < 0.0f)
            ang = -ang;
        F(0x760) = ang;
        break;
    case 1:
        lo = *(float *)(*(char **)(w + 0x20) + 0x12C) - *(float *)(*(char **)(w + 0x20) + 0x130);
        hi = *(float *)(*(char **)(w + 0x20) + 0x12C) + *(float *)(*(char **)(w + 0x20) + 0x130);
        F(0x294) = *(float *)(*(char **)(w + 0x20) + 0x124) +
                   *(float *)(*(char **)(w + 0x20) + 0x128) * iosGetRandom();
        Q(0x5D0) = ZeroVector;
        if (I(0x38) != 0) {
            F(0x2D0) = *(float *)(*(char **)(w + 0x20) + 0x12C);
        } else {
            F(0x2D0) = AI_GetRandomRange(lo, hi);
            F(0x5D4) = AI_GetRandomRange(-*(float *)(*(char **)(w + 0x20) + 4),
                                         *(float *)(*(char **)(w + 0x20) + 4));
        }
        break;
    case 2:
    case 4:
    case 6:
        F(0x294) = 10.0f;
        Q(0x5D0) = ZeroVector;
        break;
    case 8:
        F(0x294) = *(float *)(*(char **)(w + 0x20) + 0x11C) +
                   *(float *)(*(char **)(w + 0x20) + 0x120) * iosGetRandom();
        F(0x2BC) = iosGetRandom();
        break;
    case 3:
    case 5:
        F(0x294) = 3.0f;
        Q(0x5D0) = ZeroVector;
        break;
    case 7:
        a.f[0] = iosGetRandom() * 2.0f - 1.0f;
        a.i[1] = 0;
        a.f[2] = iosGetRandom() * 2.0f - 1.0f;
        a.i[3] = 0;
        normalizeTo(w + 0x830, &a);
        Q(0x850) = Q(0x680);
        I(0x7D0) = 1;
        F(0x7EC) = F(0x324);
        Q(0x840) = Q(0x600);
        Q(0x860) = Q(0x50);
        I(0x7D4) = 0;
        I(0x7D8) = 0;
        I(0x7DC) = 0;
        I(0x7E0) = 0;
        __asm__ volatile("");
        F(0x2D0) = *(float *)(*(char **)(w + 0x20) + 0x12C);
        break;
    case 11:
        zero2((float *)(w + 0x8B0));
        zero2((float *)(w + 0x8B8));
        zero2((float *)(w + 0x8C0));
        set2((int *)(w + 0x890));
        break;
    case 13:
        lc = GetLayoutClass(isysGetThisSubThread());
        F(0x7A8) = 0.0f;
        F(0x7B0) = 0.0f;
        F(0x7AC) = (*(float **)(lc + 0x134))[1];
        break;
    case 14:
        th = isysGetThisSubThread();
        step = 20.0f;
        h = -20.0f;
        lc = GetLayoutClass(th);
        t = (F(0x604) - (*(float **)(lc + 0x134))[1]) * 0.5f;
        r = F(0x1B4);
        if (!(t < 0.0f))
            h = step;
        if (40.0f < r)
            r = 40.0f;
        s = iosGetACosfExact(r * r / (r * 40.0f));
        if (F(0x1C0) < 0.0f) {
            if (-0.99f < F(0x1C0))
                goto side;
        } else if (F(0x1C0) < 0.99f) {
        side:
            s *= AI_GetSideSignalFromDirLev(w + 0x240, w + 0x1A0);
        }
        if (absf(t) < absf(h))
            h = copysgn(t, h);
        scaleV(&b, w + 0x240, step);
        b.f[1] += h;
        iosRotMatrixY(m, s);
        matApply(&b, m, &b);
        addXYZ(w + 0x590, *(void **)(lc + 0x134), &b);
        Q(0x5A0) = **(s128 **)(lc + 0x134);
        break;
    case 9:
        lc = GetLayoutClass(isysGetThisSubThread());
        F(0x294) = 0.0f;
        Q(0x590) = **(s128 **)(lc + 0x134);
        break;
    case 12:
        F(0x294) = 0.0f;
        break;
    default:
        F(0x294) = 0.0f;
        break;

    }
}

#endif
