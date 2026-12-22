typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;
typedef struct {
    char pad000[4];
    float f004;
    char pad008[0x11C - 8];
    float f11C;
    float f120;
    float f124;
    float f128;
    float f12C;
    float f130;
} Def;
typedef struct {
    char pad000[0x134];
    Vec4 *pos;
} Layout;
typedef struct {
    float x;
    float y;
} Pair;
typedef struct {
    char pad000[0x20];
    Def *def;
    char pad024[0x38 - 0x24];
    int f038;
    char pad03C[0x50 - 0x3C];
    Vec4 f050;
    char pad060[0x150 - 0x60];
    float f150;
    char pad154[0x1A0 - 0x154];
    Vec4 f1A0;
    char pad1B0[4];
    float f1B4;
    char pad1B8[8];
    float f1C0;
    char pad1C4[0x240 - 0x1C4];
    Vec4 f240;
    char pad250[0x270 - 0x250];
    int f270;
    int f274;
    char pad278[0x294 - 0x278];
    float f294;
    int f298;
    char pad29C[0x2B0 - 0x29C];
    Vec4 f2B0;
    Vec4 f2C0;
    float f2D0;
    char pad2D4[0x324 - 0x2D4];
    float f324;
    char pad328[0x580 - 0x328];
    int f580;
    char pad584[0x590 - 0x584];
    Vec4 f590;
    Vec4 f5A0;
    Vec4 f5B0;
    char pad5C0[0x10];
    Vec4 f5D0;
    char pad5E0[0x20];
    Vec4 f600;
    char pad610[0x70];
    Vec4 f680;
    char pad690[0x760 - 0x690];
    float f760;
    char pad764[0x780 - 0x764];
    Vec4 f780;
    float f790;
    char pad794[0x7A8 - 0x794];
    float f7A8;
    float f7AC;
    float f7B0;
    char pad7B4[0x7D0 - 0x7B4];
    int f7D0;
    int f7D4;
    int f7D8;
    int f7DC;
    int f7E0;
    char pad7E4[8];
    float f7EC;
    char pad7F0[0x830 - 0x7F0];
    Vec4 f830;
    Vec4 f840;
    Vec4 f850;
    Vec4 f860;
    char pad870[0x20];
    int f890[8];
    Pair f8B0[3];
    int f8C8;
    int f8CC;
} Work;

extern Vec4 ZUnitVector;
extern Vec4 YUnitVector;
extern Vec4 ZeroVector;
extern Layout *GetLayoutClass(void *);
extern void *isysGetThisSubThread(void);
extern float iosGetRandom(void);
extern float iosGetACosfExact(float);
extern float AI_GetRandomRange(float, float);
extern int AI_GetSideSignalFromDirLev(void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void iosRotMatrixY(void *, float);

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

static inline void clearQuat(Vec4 *q)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
}

static inline void clearPair(volatile Pair *p)
{
    p->y = 0.0f;
    p->x = 0.0f;
}

static inline void setBoth(int *p)
{
    p[14] = 1;
    p[15] = 1;
}

static inline float absf(float x)
{
    if (x < 0.0f)
        return -x;
    return x;
}

static inline float copySign(float x, float y)
{
    x = absf(x);
    if (y < 0.0f)
        x = -x;
    return x;
}

static inline void clearAll(int *n, Pair *p)
{
    clearPair(&p[0]);
    clearPair(&p[1]);
    clearPair(&p[2]);
    setBoth(n);
}

/* Sets up the state the object is about to enter (f274): its timer, target angle, target point or path. */
static void func_000A6A68(Work *w)
{
    Vec4 a;
    Vec4 b;
    Vec4 q;
    Vec4 m[4];

    if (w->f270 == w->f274)
        return;
    w->f298 = 0;
    w->f580 = 1;
    clearQuat(&w->f2B0);
    clearQuat(&w->f2C0);
    switch (w->f274) {
    case 0:
    case 10: {
        Layout *lc = GetLayoutClass(isysGetThisSubThread());
        float d;
        float ang;

        w->f780.q = lc->pos->q;
        w->f790 = w->f150;
        w->f294 = 0.0f;
        subV(&a, &w->f5A0, &w->f590);
        subV(&b, &w->f5B0, &w->f590);
        a.f[1] = 0.0f;
        b.f[1] = 0.0f;
        normalizeTo(&a, &a);
        normalizeTo(&b, &b);
        d = dot3(&a, &b);
        GetDifferencialQuaternionWithNoRegularize(&q, &ZUnitVector, &a, &YUnitVector);
        quatRotateVector(&b, &q, &b);
        ang = 3.1415926f - iosGetACosfExact(d);
        if (b.f[0] < 0.0f)
            ang = -ang;
        w->f760 = ang;
        break;
    }
    case 1: {
        float lo = w->def->f12C - w->def->f130;
        float hi = w->def->f12C + w->def->f130;

        w->f294 = w->def->f124 + w->def->f128 * iosGetRandom();
        w->f5D0.q = ZeroVector.q;
        if (w->f038 != 0) {
            w->f2D0 = w->def->f12C;
        } else {
            w->f2D0 = AI_GetRandomRange(lo, hi);
            w->f5D0.f[1] = AI_GetRandomRange(-w->def->f004, w->def->f004);
        }
        break;
    }
    case 2:
    case 4:
    case 6:
        w->f294 = 10.0f;
        w->f5D0.q = ZeroVector.q;
        break;
    case 8:
        w->f294 = w->def->f11C + w->def->f120 * iosGetRandom();
        w->f2B0.f[3] = iosGetRandom();
        break;
    case 3:
    case 5:
        w->f294 = 3.0f;
        w->f5D0.q = ZeroVector.q;
        break;
    case 7:
        a.f[0] = 2.0f * iosGetRandom() - 1.0f;
        a.f[1] = 0.0f;
        a.f[2] = 2.0f * iosGetRandom() - 1.0f;
        a.f[3] = 0.0f;
        normalizeTo(&w->f830, &a);
        w->f7D0 = 1;
        w->f7EC = w->f324;
        w->f850.q = w->f680.q;
        w->f840.q = w->f600.q;
        w->f860.q = w->f050.q;
        w->f7D4 = 0;
        w->f7D8 = 0;
        w->f7DC = 0;
        w->f7E0 = 0;
        w->f2D0 = w->def->f12C;
        break;
    case 11:
        clearAll(w->f890, w->f8B0);
        break;
    case 13: {
        Layout *lc = GetLayoutClass(isysGetThisSubThread());

        w->f7A8 = 0.0f;
        w->f7B0 = 0.0f;
        w->f7AC = lc->pos->f[1];
        break;
    }
    case 14: {
        void *th = isysGetThisSubThread();
        float step = 20.0f;
        float lim = -20.0f;
        Layout *lc = GetLayoutClass(th);
        float dy;
        float r;
        float l;
        float ang;

        {
            /* y is the height and then the zero it is compared with; the empty asm keep the loads in order. */
            register float y __asm__("$f1");
            float h;

            __asm__ __volatile__("");
            h = w->f600.f[1];
            __asm__ __volatile__("");
            y = lc->pos->f[1];
            h -= y;
            y = 0.0f;
            dy = h * 0.5f;
            r = w->f1B4;
            if (!(dy < y))
                lim = step;
        }
        if (r > 40.0f)
            r = 40.0f;
        ang = iosGetACosfExact(r * r / (r * 40.0f));
        if (w->f1C0 < 0.0f ? w->f1C0 > -0.99f : w->f1C0 < 0.99f)
            ang *= AI_GetSideSignalFromDirLev(&w->f240, &w->f1A0);
        l = lim < 0.0f ? -lim : lim;
        if (dy < 0.0f ? -dy < l : dy < l)
            lim = copySign(dy, lim);
        scaleV(&b, &w->f240, step);
        b.f[1] += lim;
        {
            Vec4 *mp = m;
            register float fa __asm__("$f12") = ang;

            __asm__("" : "+r"(mp) : "f"(fa));
            iosRotMatrixY(mp, fa);
        }
        matApply(&b, m, &b);
        addXYZ(&w->f590, lc->pos, &b);
        w->f5A0.q = lc->pos->q;
        break;
    }
    case 9: {
        void *th = isysGetThisSubThread();

        w->f294 = 0.0f;
        w->f590.q = GetLayoutClass(th)->pos->q;
        break;
    }
    case 12:
        w->f294 = 0.0f;
        break;
    default:
        w->f294 = 0.0f;
        break;
    }
}
