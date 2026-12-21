/* Parked attempt: 60 diffs (same size, 216 words).
 * Steps a cloth's strands: adds gravity, wind and random jitter to each
 * point's velocity and moves the point by it, then re-skins each strand's root
 * (and its anchor) from the layout's matrices and spreads the root's offset
 * along the strand.
 * Remaining: the root-spreading loop is written k = 1..n so the per-point loop
 * hoists n - 1 like the Original, but the Original counts it down from n - 2
 * against -1; the countdown forms hoist n - 2 instead and give about 126
 * diffs. The point loop's pointers and the skin loops' temps are allocated
 * in a different order. 0.3f and the 27 and -14.7 constants carry the
 * Original's 1-ulp-low bits. A 30-minute permuter run found nothing better. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    char pad0[4];
    int count;
    int n;
    float stiffness;
    char pad10[4];
    float gravity;
    float drag;
    float damping;
    float wind;
    char pad24[4];
    char *anchors;
} ClothHeader;

typedef struct {
    char pad0[8];
    s128 *vel;
    char padC[4];
    s128 *out;
    s128 *pos;
} ClothStrand;

typedef struct {
    ClothHeader *header;
    char pad4[8];
    ClothStrand *strands;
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

static inline void skin(s128 *out, SkinList *l, char *mats)
{
    SkinWeight *w = l->w;
    int n = l->n;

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
        n -= 2;
        w++;
        while (n != -1) {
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
            n--;
            w++;
        }
    }
    __asm__ __volatile__("sqc2 vf18, 0x0(%0)" : : "r"(out) : "memory");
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
    ClothStrand *s;
    ClothAnchor *a;
    s128 root;
    int c;
    int k;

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
    s = cloth->strands;
    for (c = count; c-- != 0; s++) {
        s128 *o = s->out;
        s128 *p = s->pos;
        s128 *v = s->vel;

        for (k = n; k-- != 0; p++, o++, v++)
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
    s = cloth->strands;
    a = (ClothAnchor *)h->anchors;
    for (c = count; c-- != 0; a++, s++) {
        s128 *o = s->out;

        skin(&root, &a->root, *(char **)(lc + 0x15C));
        skin(o, &a->anchor, *(char **)(lc + 0x15C));
        __asm__ __volatile__("lqc2 vf20, 0x0(%0)\n"
                             "lqc2 vf21, 0x0(%1)\n"
                             "vsub.xyzw vf22, vf20, vf21\n"
                             "vmulx.xyz vf22, vf22, vf3x\n"
                             : : "r"(&root), "r"(o));
        o = s->out + 1;
        for (k = 1; k < n; k++, o++)
            __asm__ __volatile__("lqc2 vf20, 0x0(%0)\n"
                                 "vmulx.xyz vf22, vf22, vf4x\n"
                                 "vadd.xyz vf20, vf20, vf22\n"
                                 "sqc2 vf20, 0x0(%0)\n"
                                 : : "r"(o) : "memory");
    }
}
#endif
