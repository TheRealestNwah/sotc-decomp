typedef int s128 __attribute__((mode(TI)));

typedef struct {
    s128 dir;
    s128 color;
    float a;
    float b;
    float c;
    float pad2C;
    char pad30[0x10];
} DLight;

typedef struct {
    DLight d[3];
    s128 lpos;
    s128 quat;
    s128 scale;
    s128 trans;
    s128 color;
    int flags;
    char pad114[4];
    float range;
    float rate;
    char pad120[8];
    float dist;
    float k12C;
    float k130;
    float key;
    float weight;
    float k13C;
    float k140;
    int enable;
    char pad148[8];
} Light;

typedef struct {
    char pad0[0xF0];
    Light gamb;
    Light out;
    char pad390[0x510 - 0x390];
    int count;
    char pad514[0x2C];
    Light *sel[0x21];
    Light *list[1];
} GLight;

typedef union {
    s128 q;
    float f[4];
} Vec;

extern void *memset(void *, int, unsigned int);

static inline void vecScale(s128 *d, s128 *s, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(s), "r"(k)
                         : "memory");
}

static inline void vecScale3(s128 *d, s128 *s, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(s), "r"(k)
                         : "memory");
}

static inline void vecAdd3(s128 *d, s128 *a, s128 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline float vecDot4(s128 *a, s128 *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

static inline void vecLerp(s128 *d, s128 *a, s128 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static inline int isNegative(float f)
{
    union {
        float f;
        int i;
    } u;

    u.f = f;
    return u.i < 0;
}

static inline void addAmbient(Light *out, Light *in, float w)
{
    Vec tmp;

    vecScale(&tmp.q, &in->color, w);
    vecAdd3(&out->color, &out->color, &tmp.q);
    out->k12C += out->k12C * w;
}

/* Blends the n selected lights in gl->sel into gl->out by weight, filling up with the ambient light. */
static void func_0007D0D0(GLight *gl, int n, s128 *pos)
{
    Vec col;
    float sum[3];
    float total = 0.0f;
    float w;
    DLight *s;
    DLight *d;
    int i;
    int j;
    Light *l;
    Light *out = &gl->out;

    memset(sum, 0, sizeof(sum));
    out->flags |= 0x3C;
    for (i = 0; i < 3; i++) {
        d = &out->d[i];
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&d->dir) : "memory");
    }
    for (j = 0; j < n; j++) {
        l = gl->sel[j];
        w = l->rate * (1.0f - total);
        l->weight = w;
        if (l->flags & 4) {
            addAmbient(out, l, w);
        } else {
            addAmbient(out, &gl->gamb, w);
        }
        total += w;
        out->flags |= l->flags & 0x1C0;
        for (i = 0; i < 3; i++) {
            s = &l->d[i];
            sum[i] += s->c * w;
        }
        if (total >= 1.0f) {
            j++;
            break;
        }
    }
    n = j;
    if (total < 1.0f) {
        Light *g = &gl->gamb;

        w = 1.0f - total;
        gl->sel[j] = g;
        g->weight = w;
        addAmbient(out, g, w);
        total += w;
        for (i = 0; i < 3; i++) {
            s = &g->d[i];
            sum[i] += s->c * w;
        }
        n = j + 1;
    }
    for (j = 0; j < n; j++) {
        l = gl->sel[j];
        w = l->weight;
        for (i = 0; i < 3; i++) {
            float r;

            s = &l->d[i];
            d = &out->d[i];
            r = s->c * w / sum[i];

            vecScale3(&col.q, &s->color, w);
            vecAdd3(&d->color, &d->color, &col.q);
            d->a += s->a * w;
            d->b += s->b * w;
            d->c += s->c * w;
            if (j != 0) {
                if (w != 0.0f) {
                    float t = (1.0f - r) / (total + r);
                    Vec tmp;

                    tmp.q = s->dir;
                    if (isNegative(vecDot4(&d->dir, &tmp.q))) {
                        vecScale(&tmp.q, &tmp.q, -1.0f);
                    }
                    vecLerp(&d->dir, &d->dir, &tmp.q, t);
                }
            } else if (w != 0.0f) {
                d->dir = s->dir;
            }
        }
    }
}
