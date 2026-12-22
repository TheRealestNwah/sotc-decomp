typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    float x;
    float y;
} Pair;
typedef struct {
    float x;
    float y;
} PV __attribute__((aligned(16)));
typedef struct {
    char pad000[0xF4];
    float f0F4;
    float f0F8;
} Def;
typedef struct {
    char pad000[0x134];
    Vec4 *pos;
    char pad138[4];
    int rot;
} Layout;
typedef struct {
    char pad000[0x20];
    Def *def;
    char pad024[0x274 - 0x24];
    int state;
    char pad278[0x890 - 0x278];
    Pair angle;
    char pad898[0x10];
    Pair vel;
    Pair target;
    Pair timer;
    Pair limit;
    int moving[2];
    float roll;
    char pad8D4[0x8E0 - 0x8D4];
    Vec4 ofs;
    Pair speed;
    Pair spring;
    Pair accel;
} Work;
typedef struct {
    char pad00[0x40];
    Vec4 pos;
} Geo;
typedef struct {
    char pad000[0x190];
    float dt;
    char pad194[0x230 - 0x194];
    char collision[0x10];
} GlobalVar;

extern GlobalVar gcGlobalVar;
extern void *isysGetThisSubThread(void);
extern Layout *GetLayoutClass(void *);
extern float iosGetRandom(void);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int (*)(), int, int, int (*)(), int);
extern void *GetGeometryPointerCollisionDB(void *);
extern Vec4 *GetCollisionDBPlane(void *);
extern int AI_JudgeNotCharaObjFunc();
extern int AI_JudgeColAttrFunc();
extern void AI_UpdateVelocity(float *, float, float);
extern float AI_UpdateVelocity2(float, float, float, float);
extern float AI_GetInterRatio(float, float, float, float, float);
extern float AI_GetInterRatioOutCut(float, float, float, float, float);
extern void AI_GetYRotQuaternion(Vec4 *, int);

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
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

static inline void quatRotate(Vec4 *out, Vec4 *q, Vec4 *v)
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
                         : : "r"(v), "r"(q));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline float absf(float x)
{
    if (x < 0.0f)
        x = -x;
    return x;
}

static inline float randomSpeed(void)
{
    float r = iosGetRandom() + 2.0f;

    return iosGetRandom() - 0.5f < 0.0f ? -r : r;
}

static inline void copyPair(Pair *out, Pair *in)
{
    out->x = in->x;
    out->y = in->y;
}

static inline int findGround(Vec4 *hit, Vec4 *pos, Work *w)
{
    Vec4 from;
    Vec4 to;
    Geo res;

    to.q = from.q = pos->q;
    to.f[1] -= w->def->f0F8;
    if (ClipCollisionDirectCallBack(&res, &from, &to, gcGlobalVar.collision, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0) != 0) {
        Vec4 *plane = GetCollisionDBPlane(GetGeometryPointerCollisionDB(&res));
        register float y __asm__("$f1") = plane->f[1];

        if (y > 0.70710665f) {
            hit->q = res.pos.q;
            return 1;
        }
    }
    return 0;
}

/* Swings a hovering actor around its path: in state 11 it picks new side and height speeds at random and
 * rises when the ground is close, then a spring pulls it back, and the roll follows its movement. */
static void func_000A6450(Work *w)
{
    Vec4 hit;
    Vec4 pos;
    Layout *lc = GetLayoutClass(isysGetThisSubThread());

    if (w->state == 11) {
        if (w->timer.x > w->limit.x) {
            if (w->moving[0] != 0)
                w->target.x = randomSpeed();
            else
                w->target.x = 0.0f;
            w->timer.x = 0.0f;
            w->limit.x = iosGetRandom() * 0.5f + 1.0f;
            w->moving[0] = w->moving[0] == 0;
        }
        addXYZ(&pos, lc->pos, &w->ofs);
        if (findGround(&hit, &pos, w) && pos.f[1] - hit.f[1] < w->def->f0F4) {
            w->target.y = 2.0f;
        } else if (w->timer.y > w->limit.y) {
            if (w->moving[1] != 0)
                w->target.y = randomSpeed();
            else
                w->target.y = 0.0f;
            w->timer.y = 0.0f;
            w->limit.y = iosGetRandom() * 1.5f;
            w->moving[1] = w->moving[1] == 0;
        }
    }
    {
        PV ratio;
        PV next;
        Pair old;
        float roll;
        float d;
        float lo;
        float span;
        float range;
        float f;

        AI_UpdateVelocity(&w->vel.x, w->target.x, 3.0f);
        AI_UpdateVelocity(&w->vel.y, w->target.y, 3.0f);
        ratio.x = AI_GetInterRatioOutCut(absf(w->angle.x), 0.0f, 3.0f, 3.0f, 1.0f);
        ratio.y = AI_GetInterRatioOutCut(absf(w->angle.y), 0.0f, 3.0f, 3.0f, 1.0f);
        lo = 0.79999999f;
        range = 0.78539815f;
        w->speed.x += w->vel.x * gcGlobalVar.dt;
        next.x = w->speed.x + w->spring.x;
        w->speed.y += w->vel.y * gcGlobalVar.dt;
        next.y = w->speed.y + w->spring.y;
        copyPair(&old, &w->spring);
        w->spring.x = AI_UpdateVelocity2(next.x, 0.0f, -w->angle.x, ratio.x) - w->speed.x;
        w->spring.y = AI_UpdateVelocity2(next.y, 0.0f, -w->angle.y, ratio.y) - w->speed.y;
        w->accel.x = (w->spring.x - old.x) / gcGlobalVar.dt;
        w->accel.y = (w->spring.y - old.y) / gcGlobalVar.dt;
        w->angle.x += (w->spring.x + w->speed.x) * gcGlobalVar.dt;
        w->angle.y += (w->spring.y + w->speed.y) * gcGlobalVar.dt;
        ratio.x = w->vel.x + w->accel.x;
        ratio.y = w->vel.y + w->accel.y;
        f = AI_GetInterRatio(absf(ratio.x), 0.0f, 2.0f, 0.0f, range);
        if (ratio.x < 0.0f)
            f = -f;
        next.x = f;
        f = AI_GetInterRatio(absf(ratio.y), 0.0f, 2.0f, 0.0f, range);
        if (ratio.y < 0.0f)
            f = -f;
        next.y = f;
        span = 0.20000005f;
        __asm__("" : "+f"(span) : "m"(next.y));
        roll = next.x * ((f < 0.0f ? 1.0f - -f / range : 1.0f - f / range) * span + lo);
        d = roll - w->roll;
        if (d < 0.0f)
            d = -d * 10.0f;
        else
            d = d * 10.0f;
        AI_UpdateVelocity(&w->roll, roll, d);
    }
    {
        Vec4 v;
        Vec4 q;

        clearQuat(&v);
        v.f[0] = w->angle.x;
        AI_GetYRotQuaternion(&q, lc->rot);
        quatRotate(&w->ofs, &q, &v);
        w->ofs.f[1] = w->angle.y;
    }
}
