/* Built with -fno-strict-aliasing so block locals share stack slots like the Original (frame 0x1D0). */
typedef float Vec4[4] __attribute__((aligned(16)));
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    float f0;
    float f4;
    float f8;
    float fC;
    float f10;
    float f14;
    int n18;
} Spring;

typedef struct {
    char pad0[0x10];
    char *p10;
    int idx;
} NodeArg;

extern int D_0017B8C8;
typedef struct {
    char pad0[0x190];
    float f190;
    float f194;
    char pad198[0xA0];
    char col238[0x10];
} GcGlobal;
extern GcGlobal gcGlobalVar;
extern int coliJudgeNotWater(void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, int (*)(void *), int);
extern int SlideCollisionFinder4DCB(void *, void *, void *, void *, int, int (*)(void *), int, float, float);
extern void charrootdyn_getCollisionDB(void *, void *, int, void *, void *, float, int);
extern char *GetLayoutClass(int);

#define GF(o) (*(float *)(gcGlobalVar + (o)))
typedef struct {
    char pad0[0x10];
    float x, y, z, w;
    char pad20[0x30];
} Elem;


static inline float vecLength(void *v)
{
    float len;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(v) : "$2");
    return len;
}

static inline float vecDistance(void *a, void *b)
{
    float len;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(a), "r"(b) : "$2");
    return len;
}

static inline void vecSub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecAdd(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecMul(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecScale(void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline int clipNotWater(void *from, void *to)
{
    char hit[0x50];
    return ClipCollisionDirectCallBack(hit, from, to, gcGlobalVar.col238, 0, 0, 0, coliJudgeNotWater, 0);
}

static inline void springStart(Spring *s, float y, float k, float v, float d, float g)
{
    if (k < 0.0f)
        k = 0.0f;
    s->f0 = y;
    s->f8 = 0.0f;
    s->fC = 0.0f;
    s->f14 = d;
    s->n18 = 6;
    s->f4 = v;
    s->f10 = v * g * k;
}

static inline void springBounce(Spring *s, float y, float k, float g)
{
    float dz = y - s->f0;
    float q;

    if (k < 0.0f)
        k = 0.0f;
    q = s->f14;
    s->f8 = 0.0f;
    s->fC = 0.0f;
    s->n18--;
    s->f14 = q * q;
    s->f10 = (s->f4 * g + dz) * q * k;
}

typedef struct {
    char pad0[0xE20];
    float f[1];
} WF;
static void func_00129E10(int unused, NodeArg *arg, int id, char *w, Elem *e, char *fp)
{
    Vec4 p10;
    Vec4 p20;
    Vec4 p30;
    char *sp;
    Spring *s;
    int r;
    unsigned int was;
    float dt;

    *(s128 *)p30 = *(s128 *)&e[D_0017B8C8 + 1].x;
    sp = w + 0xF00;
    s = (Spring *)sp + D_0017B8C8;
    dt = gcGlobalVar.f190;
    p30[1] += 100.0f;
    r = clipNotWater(p30, &e[D_0017B8C8 + 1].x);
    was = ((char *)(D_0017B8C8 + (int)w))[0xEA0];
    if (w[0x1299] == 0) {
        float hi = e[D_0017B8C8 + 1].y;
        float lo = e[D_0017B8C8].y;
        float d = hi - lo;
        float lim = gcGlobalVar.f190 * 9.8f;
        if (d < 0.0f ? lim < -d : lim < d) {
            if (d < 0.0f)
                d = -lim;
            else
                d = lim;
            d = hi - d;
        } else
            d = lo;
        e[D_0017B8C8 + 1].y = d;
    } else if (r == 0) {
        if (was == 0) {
            e[D_0017B8C8 + 1].y += *(float *)(sp + 0x384) * dt;
        } else {
            goto block;
        }
    }
    if (((char *)(D_0017B8C8 + (int)w))[0xEA0] != 0) {
        float g, a, v;
    block:
        g = gcGlobalVar.f190;
        a = *(float *)(sp + 0x384) * g;
        v = a;
        if (r != 0) {
            v = 0.0f;
            s->f10 = 0.0f;
            s->fC = 0.0f;
        }
        if (s->n18 <= 0) {
            s->f10 = 0.0f;
            s->f8 = 0.0f;
            s->fC = a * s->f14;
        } else {
            float n = s->f10 * g + v;
            s->fC *= g;
            s->f8 *= g;
            s->f10 = n;
            if (n < a)
                s->f10 = a;
            s->f10 *= 0.98999995f;
        }
        if (r == 0)
            e[D_0017B8C8 + 1].y += s->fC;
    }
    {
        Vec4 diff;
        char *p10;
        int idx;
        char *lay;
        float l1, l2, lim;
        vecSub4(diff, &e[D_0017B8C8 + 1].x, &e[D_0017B8C8].x);
        p10 = arg->p10;
        idx = arg->idx;
        lay = GetLayoutClass(id);
        vecMul(p30, *(char **)(p10 + 8) + idx * 0x40 + 0x10, lay + 0x90);
        l1 = vecLength(p30);
        l2 = vecLength(diff);
        lim = l1 + (l2 - l1) * 0.149999992f;
        if (l2 < lim) {
            vecScale(diff, l2 / lim);
            vecAdd(&e[D_0017B8C8 + 1].x, &e[D_0017B8C8].x, diff);
        }
    }
    *(s128 *)p10 = *(s128 *)&e[D_0017B8C8 + 1].x;
    *(s128 *)p20 = *(s128 *)(w + D_0017B8C8 * 0x10 + 0xC30);
    if (D_0017B8C8 % 6 == 0)
        charrootdyn_getCollisionDB(fp + 0xE20, *(char **)(fp + 0xE38) + *(short *)(fp + 0x370) * 4, id, &e[D_0017B8C8].x,
                                   w + D_0017B8C8 * 0x10 + 0xC20, *(float *)(w + 0x1290), *(int *)(fp + 0x1C0));
    if (clipNotWater(p20, p10) != 0) {
        ((char *)(D_0017B8C8 + (int)w))[0xEA0] = 1;
        w[0x1299] = 1;
    } else if (r != 0) {
        ((char *)(D_0017B8C8 + (int)w))[0xEA0] = 1;
        w[0x1299] = 1;
        ((char *)(D_0017B8C8 + (int)w))[0xEE0] = 1;
    }
    if (((char *)(D_0017B8C8 + (int)w))[0xEA0] != 0) {
        float f10;
        float m;
        if (r == 0) {
            char slide[0x80];
            if (SlideCollisionFinder4DCB(slide, p20, p10, fp + 0xE20, 0, coliJudgeNotWater, 0, 0.02f, 0.01f) != 0) {
                s128 q = *(s128 *)slide;

                ((char *)(D_0017B8C8 + (int)w))[0xEC0] = 1;
                *(s128 *)&e[D_0017B8C8 + 1].x = q;
                ((WF *)w)->f[D_0017B8C8] *= 0.75f;
                if (was == 0) {
                    springStart(s, e[D_0017B8C8 + 1].y, *(float *)(slide + 0x14), *(float *)(sp + 0x380), *(float *)(sp + 0x388), gcGlobalVar.f190);
                    *(float *)(w + D_0017B8C8 * 4 + 0xE20) = 0.95f;
                } else {
                    springBounce(s, e[D_0017B8C8 + 1].y, *(float *)(slide + 0x14), gcGlobalVar.f190);
                }
            } else {
                ((char *)(D_0017B8C8 + (int)w))[0xEC0] = 0;
            }
            if (vecDistance(&e[D_0017B8C8 + 1].x, w + D_0017B8C8 * 0x10 + 0xC30) * gcGlobalVar.f194 < 0.39999998f)
                ((char *)(D_0017B8C8 + (int)w))[0xEE0] = 1;
            else
                ((char *)(D_0017B8C8 + (int)w))[0xEE0] = 0;
        }
        f10 = s->f10;
        m = (s->fC + f10) * gcGlobalVar.f194;
        s->f10 = f10 * gcGlobalVar.f194;
        s->fC = m;
        s->f8 = m;
    }
    *(s128 *)(w + D_0017B8C8 * 0x10 + 0xC30) = *(s128 *)&e[D_0017B8C8 + 1].x;
}
