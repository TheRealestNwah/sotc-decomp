/* Starts a path actor at a spot next to its source, or at a random one when there is no geometry,
 * and turns it to look at the source. Needs -fno-strict-aliasing. */
typedef int s128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { V4 r[4]; } Mtx;
typedef struct { V4 pos; char pad10[0x10]; int count; char *geo; } Src;
typedef struct {
    char pad0[0x88];
    int x88, x8C, x90, x94, x98, x9C;
    V4 quat;
    V4 pos;
    V4 up;
    V4 org;
    V4 top;
} Actor;

extern V4 ZeroPoint;
extern void AI_GetRandomCircleOfsXZ(V4 *, float, float);
extern float iosGetRandom(void);
extern void GetGeometryPointerPosition(V4 *, char *, int);
extern V4 *GetGeometryPointerSurfacePlane(char *);
extern void GetQuaternionFromMatrix(V4 *, Mtx *);

#define COPY(d, s) (*(s128 *)(d) = *(s128 *)(s))

static inline void vecAdd(V4 *out, V4 *a, V4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecSub(V4 *out, V4 *a, V4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecNormalize(V4 *v)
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

static inline void vecCross(V4 *out, V4 *a, V4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void setMatrix(Mtx *m, V4 *x, V4 *y, V4 *z, V4 *t)
{
    COPY(&m->r[0], x);
    COPY(&m->r[1], y);
    COPY(&m->r[2], z);
    COPY(&m->r[3], t);
}

static inline void randomDir(V4 *d)
{
    d->x = 2.0f * iosGetRandom() - 1.0f;
    d->y = 2.0f * iosGetRandom() - 1.0f;
    d->z = 2.0f * iosGetRandom() - 1.0f;
    d->w = 0.0f;
    vecNormalize(d);
}

static inline void randomSpot(V4 *pos, V4 *org)
{
    V4 v = { -10.0f, 0.0f, 0.0f, 0.0f };

    AI_GetRandomCircleOfsXZ(&v, 10.0f, 15.0f);
    vecAdd(pos, org, &v);
}

static inline void lookQuat(V4 *q, V4 *from, V4 *at, V4 *up)
{
    Mtx m;
    V4 x, y, z;

    COPY(&y, up);
    vecSub(&z, from, at);
    vecNormalize(&z);
    vecCross(&x, &y, &z);
    vecNormalize(&x);
    vecCross(&z, &x, &y);
    x.w = 0.0f;
    y.w = 0.0f;
    z.w = 0.0f;
    setMatrix(&m, &x, &y, &z, &ZeroPoint);
    GetQuaternionFromMatrix(q, &m);
}

static void func_00045458(Actor *o, Src *src, int n)
{
    *(s128 *)&o->org = *(s128 *)&o->top = *(s128 *)&src->pos;
    o->x8C = 1;
    o->x98 = 0;
    o->top.y += 10.0f;
    o->x9C = 0;
    o->x94 = 0;
    o->x90 = 0;
    o->x88 = 0;
    if (src->count > 0) {
        int i = n % src->count;

        GetGeometryPointerPosition(&o->pos, src->geo + i * 0x40, 0x10);
        COPY(&o->up, GetGeometryPointerSurfacePlane(src->geo + i * 0x40));
    } else {
        randomSpot(&o->pos, &o->org);
        randomDir(&o->up);
    }
    lookQuat(&o->quat, &o->pos, &o->top, &o->up);
}
