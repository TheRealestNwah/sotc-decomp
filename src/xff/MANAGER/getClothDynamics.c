/* One cloth simulation step: getClothDynamics swaps the point buffers, moves the points, solves them and skins the
 * result. The three static functions are in this file because gcc fills getClothDynamics' delay slots from what it
 * knows about them. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

typedef struct {
    short type;
    short pad2;
    int count;
    int n;
    float stiffness;
    char pad10[4];
    float gravity;
    float drag;
    float damping;
    float wind;
    char pad24[4];
    float *param; /* Or the strands' anchors (ClothAnchor), by type. */
} ClothHeader;

typedef struct {
    Vec4 *buf[2];
    Vec4 *vel;
    char padC[4];
    Vec4 *pts;
    Vec4 *old;
} ClothStrand;

typedef struct { char pad[0x40]; char flag; } ClothGeo;

typedef struct {
    ClothHeader *header;
    char pad4[8];
    ClothStrand *strands;
    char pad10[0x20];
    ClothGeo geo;
    char pad71[0x80 - 0x71];
    unsigned char flip;
} Cloth;

typedef struct {
    int mat;
    char pad4[0xC];
    s128 pt;
} SkinWeight;

typedef struct {
    int n;
    SkinWeight *w;
} SkinList;

typedef struct {
    char pad0[0xC];
    SkinList anchor;
    SkinList root;
    char pad1C[8];
} ClothAnchor;

typedef void (*ClothCallback)(Cloth *, void *, void *);

extern void func_000BC3B0(Cloth *, void *, float, float);

static inline void skin(Vec4 *out, SkinList *l, char *mats)
{
    int n = l->n;
    SkinWeight *w = l->w;

    __asm__ __volatile__("lqc2 vf13, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf13x\n"
                         "vmadday.xyzw ACC, vf15, vf13y\n"
                         "vmaddaz.xyzw ACC, vf16, vf13z\n"
                         "vmaddw.xyzw vf18, vf17, vf13w\n"
                         : : "r"(&w->pt), "r"(mats + w->mat * 64));
    if (n != 1) {
        n--;
        w++;
        while (n--) {
            __asm__ __volatile__("lqc2 vf13, 0x0(%0)\n"
                                 "lqc2 vf14, 0x0(%1)\n"
                                 "lqc2 vf15, 0x10(%1)\n"
                                 "lqc2 vf16, 0x20(%1)\n"
                                 "lqc2 vf17, 0x30(%1)\n"
                             "vmulax.xyzw ACC, vf14, vf13x\n"
                             "vmadday.xyzw ACC, vf15, vf13y\n"
                             "vmaddaz.xyzw ACC, vf16, vf13z\n"
                             "vmaddw.xyzw vf13, vf17, vf13w\n"
                             "vadd.xyzw vf18, vf18, vf13\n"
                                 : : "r"(&w->pt), "r"(mats + w->mat * 64));
            w++;
        }
    }
    __asm__ __volatile__("sqc2 vf18, 0x0(%0)" : : "r"(out) : "memory");
}

static inline void stepPoints(Vec4 *o, Vec4 *p, Vec4 *v, int n)
{
    while (n--) {
        __asm__ __volatile__("lqc2 vf10, 0x0(%0)\n"
                                 "lqc2 vf20, 0x0(%1)\n"
                             "vaddx.y vf10, vf10, vf3x\n"
                             "vadd.xyz vf10, vf10, vf2\n"
                             "vrnext.x vf11, R\n"
                             "vrnext.y vf11, R\n"
                             "vrnext.z vf11, R\n"
                             "vsubw.xyz vf11, vf11, vf0w\n"
                             "vadd.xyz vf11, vf11, vf11\n"
                             "vsubw.xyz vf11, vf11, vf0w\n"
                             "vmulx.xyz vf11, vf11, vf5x\n"
                             "vadd.xyz vf10, vf10, vf11\n"
                             "vmulx.xyz vf12, vf10, vf4x\n"
                             "vadd.xyz vf20, vf20, vf12\n"
                                 "sqc2 vf10, 0x0(%0)\n"
                                 "sqc2 vf20, 0x0(%2)\n"
                                 : : "r"(v), "r"(p), "r"(o) : "memory");
        o++;
        p++;
        v++;
    }
}

static inline void spread(Vec4 *o, int n)
{
    o++;
    n--;
    while (n--) {
            __asm__ __volatile__("lqc2 vf20, 0x0(%0)\n"
                             "vmulx.xyz vf22, vf22, vf4x\n"
                             "vadd.xyz vf20, vf20, vf22\n"
                                 "sqc2 vf20, 0x0(%0)\n"
                                 : : "r"(o) : "memory");
        o++;
    }
}

static void func_000BBE58(Cloth *cloth, char *lc, int mode, float t0, float t1)
{
    ClothHeader *h = cloth->header;
    int count = h->count;
    int n = h->n;
    float d = 1.0f - h->drag;
    float vel;
    float wind;
    float grav;
    float jitter;
    float stiff;
    char *ctx;

    if (mode == 0)
        vel = d * 0.5f * t0;
    else
        vel = d * t0;
    ctx = *(char **)(lc + 0x19C);
    wind = h->wind;
    jitter = *(float *)(ctx + 0x84) * wind * 0.3f;
    if (mode != 0)
        grav = t0 * -14.699999f * h->gravity;
    else
        grav = 0.0f;
    __asm__ __volatile__("lqc2 vf2, 0x0(%0)\n"
                         "qmtc2.ni %1, vf3\n"
                         "qmtc2.ni %2, vf4\n"
                         "qmtc2.ni %3, vf5\n"
                         "qmtc2.ni %4, vf6\n"
                         "vmulx.xyz vf2, vf2, vf6x\n"
                         : : "r"(ctx + 0x70), "r"(grav), "r"(vel), "r"(jitter), "r"(wind));
    {
        ClothStrand *s = cloth->strands;
        int c = count;

        while (c--) {
            stepPoints(s->pts, s->old, s->vel, n);
            s++;
        }
    }
    t0 *= 26.999999f;
    stiff = h->stiffness;
    if (mode != 0)
        grav = h->damping * t0;
    else
        grav = h->damping * 0.5f * t0;
    __asm__ __volatile__("qmtc2.ni %0, vf3\n"
                         "qmtc2.ni %1, vf4\n"
                         : : "r"(stiff), "r"(grav));
    {
        ClothStrand *s = cloth->strands;
        ClothAnchor *a = (ClothAnchor *)h->param;
        int c = count;
        Vec4 root;

        while (c--) {
            Vec4 *o = s->pts;

            skin(&root, &a->root, *(char **)(lc + 0x15C));
            skin(o, &a->anchor, *(char **)(lc + 0x15C));
        __asm__ __volatile__("lqc2 vf20, 0x0(%0)\n"
                             "lqc2 vf21, 0x0(%1)\n"
                             "vsub.xyzw vf22, vf20, vf21\n"
                             "vmulx.xyz vf22, vf22, vf3x\n"
                             : : "r"(&root), "r"(o));
            spread(s->pts, n);
            a++;
            s++;
        }
    }
}

static inline float subRsqrt(Vec4 *out, Vec4 *a, Vec4 *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf8, vf5, vf6\n"
                         "vmul.xyz vf7, vf8, vf8\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vrsqrt Q, vf0w, vf7x\n"
                         "sqc2 vf8, 0x0(%3)\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b), "r"(out) : "$2", "memory");
    return r;
}

static inline void scaleAdd(Vec4 *out, Vec4 *base, Vec4 *dir, float k)
{
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "vadd.xyz vf7, vf7, vf5\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(base), "r"(dir), "f"(k), "r"(out) : "$8", "memory");
}

static inline void subXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float dot3(Vec4 *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline void scaleXYZW(Vec4 *out, Vec4 *src, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(src), "r"(k) : "memory");
}

static inline void addXYZ(Vec4 *out, Vec4 *a)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a) : "memory");
}

static inline float sqrtF(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void limitLen(Vec4 *out, Vec4 *base, float len, float lim)
{
    Vec4 g;
    float r = subRsqrt(&g, out, base);
    if (r < lim) {
        scaleAdd(out, base, &g, len * r);
    }
}

/* out is listed twice in scaleAdd's asm, and tp is taken before subRsqrt: together they put
 * &tmp in a3 and &d in t1 and set them up in the Original's order. */
static void func_000BC1B8(Cloth *cloth, void *work)
{
    ClothHeader *h = cloth->header;
    ClothStrand *s = cloth->strands;
    float len = h->param[1];
    float lim = h->param[2];
    float len2 = len * len;
    int n = h->count;

    while (n-- != 0) {
        Vec4 *p = s->pts;
        int j;
        for (j = 1; j < h->n; j++) {
            Vec4 tmp;
            Vec4 d;
            Vec4 *next = p + 1;
            Vec4 *tp = &tmp;
            float r = subRsqrt(&d, next, p);
            if (r < lim) {
                scaleAdd(tp, p, &d, len * r);
            } else {
                tmp.q = next->q;
            }
            if (j < h->n - 1) {
                Vec4 e;
                float l2;
                subXYZ(&e, p + 2, &tmp);
                l2 = dot3(&e);
                if (len2 < l2) {
                    Vec4 f;
                    float l = sqrtF(l2);
                    float k = 1.0f - (l - len) / l;
                    scaleXYZW(&f, &e, 1.0f - k * k);
                    addXYZ(&tmp, &f);
                    limitLen(&tmp, p, len, lim);
                }
            }
            p[1].q = tmp.q;
            p = next;
        }
        s++;
    }
}

/* In case 1, one q variable serves as the loops' first argument and as the s->pts reload,
 * which keeps those loads in $a0; m pinned to $a0 fixes case 0's rotation, and case 0's
 * locals are declared len, s, lim, m, n for the Original's load order. */
extern void GetGeometryPointerPosition(Vec4 *, ClothGeo *);
extern void clothmath_doubleTensionMove(Vec4 *p, Vec4 *q, Vec4 *anchor, float maxSq, float k, float lim);

static void func_000BC5C8(Cloth *cloth, void *work, int unused)
{
    ClothHeader *h = cloth->header;

    switch (h->type) {
    case 0:
    default: {
        float len = h->param[1];
        ClothStrand *s = cloth->strands;
        float lim = h->param[2];
        register int m asm("$4") = h->n - 1;
        int n = h->count;

        while (n--) {
            Vec4 *p = s->pts;
            int j = m;
            while (j--) {
                limitLen(p + 1, p, len, lim);
                p++;
            }
            s++;
        }
        break;
    }
    case 1: {
        ClothGeo *geo = &cloth->geo;
        if (geo->flag != 0) {
            int n = h->n;
            ClothStrand *s = cloth->strands;
            float len = h->param[1];
            float lim = h->param[2];
            float len2;
            Vec4 *p;
            int j;
            int m;
            Vec4 *q;

            {
                int k = n - 1;
                GetGeometryPointerPosition(&s->pts[k], geo);
            }
            len2 = len * len;
            q = s->pts;
            p = q + 1;
            m = n - 2;
            j = m;
            while (j--) {
                q = p;
                p++;
                clothmath_doubleTensionMove(q, p, q - 1, len2, len, lim);
            }
            q = s->pts;
            p = q + m;
            j = m;
            while (j--) {
                q = p;
                p--;
                clothmath_doubleTensionMove(q, p, q + 1, len2, len, lim);
            }
        } else {
            func_000BC1B8(cloth, work);
        }
        break;
    }
    }
}

int getClothDynamics(Cloth *cloth, void *work, int flag, ClothCallback callback, void *arg, float t0, float t1)
{
    if (t0 != 0.0f) {
        ClothStrand *s = cloth->strands;
        int n = cloth->header->count;

        cloth->flip = (cloth->flip + 1) & 1;
        if (cloth->flip) {
            while (n--) {
                s->pts = s->buf[1];
                s->old = s->buf[0];
                s++;
            }
        } else {
            while (n--) {
                s->pts = s->buf[0];
                s->old = s->buf[1];
                s++;
            }
        }
        func_000BBE58(cloth, work, flag, t0, t1);
        if (callback)
            callback(cloth, work, arg);
        else
            func_000BC5C8(cloth, work, 0);
        func_000BC3B0(cloth, work, t0, t1);
    }
    return 1;
}
