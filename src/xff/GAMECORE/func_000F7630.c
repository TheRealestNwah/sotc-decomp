typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    Vec4 pos;
    Vec4 rot;
} Anchor;
typedef struct {
    Vec4 pos;
    char pad10[0x10];
    Vec4 dir;
    char pad30[0xA8 - 0x30];
    int hasRest;
    char padAC[4];
    Vec4 rest;
    char padC0[0x100 - 0xC0];
    Anchor anchor[20];
    unsigned int count;
    char pad384[0x3C4 - 0x384];
    int owner;
    float limit;
} Reach;

extern int ClipCollisionDirectCallBackOneObj(void *, void *, void *, int, int, int, int, int);

static inline void sub(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void normalize(Vec4 *out, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(v), "r"(out) : "memory");
}

static inline float dot3(Vec4 *a, Vec4 *b)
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

static inline Vec4 *anchorAt(Reach *o, unsigned int i)
{
    if (i < o->count)
        return &o->anchor[i].pos;
    return 0;
}

static inline int blocked(Reach *o, Vec4 *from, Vec4 *to)
{
    char hit[0x50] __attribute__((aligned(16)));
    int r;

    if (o->owner != 0)
        r = ClipCollisionDirectCallBackOneObj(hit, from, to, o->owner, 0, 0, 0, 0);
    else
        r = 0;
    __asm__("" : "+r"(r));
    return r;
}

/* Tests a reach along its first two anchor points: nothing may block the way to them, the second must
 * lie closer to the heading than the first (or within the limit), and the bend towards the third
 * anchor, or the rest direction, must stay within the limit. A limit of -1 accepts every direction. */
static int func_000F7630(Reach *o)
{
    register int hit __asm__("$2");
    Vec4 *p0 = anchorAt(o, 0);
    Vec4 *p1 = anchorAt(o, 1);

    hit = blocked(o, &o->pos, p1);
    if (hit)
        return 0;
    hit = blocked(o, p0, p1);
    if (hit)
        return 0;
    {
        Vec4 d1;
        Vec4 d2;
        Vec4 d3;
        Vec4 d4;
        float a;
        float b;
        float c;
        float d;

        if (o->limit == -1.0f)
            return 1;
        sub(&d1, p0, &o->pos);
        sub(&d2, p1, &o->pos);
        normalize(&d1, &d1);
        normalize(&d2, &d2);
        a = dot3(&o->dir, &d1);
        b = dot3(&o->dir, &d2);
        if (!(a <= b)) {
            if (!(o->limit <= b))
                goto zero;
        }
        if (o->count >= 3) {
            sub(&d3, anchorAt(o, 2), p1);
            normalize(&d3, &d3);
        } else {
            if (o->hasRest == 0)
                goto yes;
            d3.q = o->rest.q;
        }
        sub(&d4, p1, p0);
        normalize(&d4, &d4);
        c = dot3(&d2, &d3);
        d = dot3(&d4, &d3);
        if (d <= c)
            return 1;
        if (!(o->limit <= c))
            goto zero;
    yes:
        return 1;
    zero:
        return 0;
    }
}
