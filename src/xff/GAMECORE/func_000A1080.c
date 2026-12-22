typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    Vec4 row[4];
} Matrix;
typedef struct {
    char pad0[0x40];
    s128 hit;
} Geometry;
typedef struct {
    char pad0[0x190];
    float delta;
    char pad194[0x230 - 0x194];
    char collision[4];
} GlobalView;

extern GlobalView gcGlobalVar;
extern Vec4 ZUnitVector;
extern int isysGetThisSubThread(void);
extern float iosGetRandom(void);
extern float iosGetACosfExact(float);
extern void iosRotMatrixY(void *, float);
extern char *GetLayoutClass(int);
extern float AI_GetInterRatioOutCut(float, float, float, float, float);
extern int AI_UpdateVelocity(void *, float, float);
extern int AI_JudgeNotCharaObjFunc();
extern int AI_JudgeColAttrFunc();
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, void *, int, int, void *, int);
extern float func_000A0600(char *, char *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(void **)((char *)(p) + (o)))
#define Q(p, o) (*(s128 *)((char *)(p) + (o)))
#define CLIP(geo, from, to) ClipCollisionDirectCallBack(geo, from, to, gcGlobalVar.collision, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0)

static inline void rotateTo(void *out, void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         : : "r"(v));
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         : : "r"(q));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vsub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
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

static inline void vscale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline float distXZ(void *a, void *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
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

static inline void transform(void *out, void *m, void *v)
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

/* Starts the next stretch from where the bat is, but no lower than its flying height. */
static inline void startHere(char *w, char *s)
{
    char *layout = GetLayoutClass(isysGetThisSubThread());
    float y;

    Q(s, 0x80) = *(s128 *)P(layout, 0x134);
    F(s, 0x14) = 0.0f;
    y = F(w, 0x54) + F(s, 0x64);
    if (F(s, 0x84) < y)
        F(s, 0x84) = y;
}

/* Puts the goal `dist` away from the target along `dir`, led by the target's own movement. */
static inline void setGoal(Vec4 *goal, Vec4 *dir, char *w, char *s, float dist, float height)
{
    int target = I(w, 0x24);
    char *layout = GetLayoutClass(isysGetThisSubThread());
    char *targetLayout = GetLayoutClass(target);
    Vec4 off;
    Vec4 lead;
    Vec4 pos;
    float t;
    float *own;

    vscale4(&off, dir, dist);
    off.f[1] = height;
    pos.q = off.q;
    vadd3(&pos, P(targetLayout, 0x134), &pos);
    t = AI_GetInterRatioOutCut(F(s, 0x1C), 3.0f, 15.0f, 0.0f, 10.0f);
    lead.q = Q(w, 0x340);
    lead.f[1] = 0.0f;
    normalize(&lead);
    vscale4(&lead, &lead, t);
    vadd3(&pos, &pos, &lead);
    goal->q = pos.q;
    own = P(layout, 0x134);
    t = distXZ(goal, own);
    if (own[1] - goal->f[1] > t)
        goal->f[1] = own[1] - t;
    dir->f[1] = goal->f[1] - F(P(targetLayout, 0x134), 4);
}

/* How fast the target turns away from the bat's heading, in degrees per second. */
static inline void updateTurn(char *w, char *s)
{
    char *layout = GetLayoutClass(I(w, 0x24));
    char *heading = w + 0x350;
    Vec4 own;
    Vec4 other;
    float angle;
    float dt;

    rotateTo(&own, &ZUnitVector, heading);
    rotateTo(&other, &ZUnitVector, P(layout, 0x13C));
    own.f[1] = 0.0f;
    other.f[1] = 0.0f;
    normalize(&own);
    normalize(&other);
    angle = iosGetACosfExact(vdot(&own, &other)) * 57.29578f;
    dt = gcGlobalVar.delta;
    if (dt > 0.0f)
        angle /= dt;
    else
        angle = 0.0f;
    AI_UpdateVelocity(s + 0x20, angle, 100.0f);
}

static inline void scaleAndLift(Vec4 *v, float dist, float height)
{
    vscale4(v, v, dist);
    v->f[1] += height;
}

/* A step from the start back past the goal: 20 along and 5 up, turned around. */
static inline void stepBack(Vec4 *back, void *start, void *goal)
{
    Matrix turn;

    vsub3(back, start, goal);
    back->f[1] = 0.0f;
    normalize(back);
    scaleAndLift(back, 20.0f, 5.0f);
    iosRotMatrixY(&turn, 3.1415927f);
    transform(back, &turn, back);
}

/* Runs one frame of the bat's flight state. */
static void func_000A1080(char *w, char *s)
{
    int me = isysGetThisSubThread();

    F(s, 0x18) = func_000A0600(w, s);
    switch (I(s, 0)) {
    case 0:
        I(s, 8) = 1;
        break;
    case 1:
        Q(s, 0x90) = Q(w, 0x50);
        break;
    case 2: {
        Vec4 ahead;
        char *layout = GetLayoutClass(me);

        setGoal((Vec4 *)(s + 0x50), (Vec4 *)(s + 0x60), w, s, 2.0f, 0.0f);
        Q(s, 0x70) = Q(s, 0x50);
        {
            Vec4 back;

            stepBack(&back, s + 0x80, s + 0x70);
            vadd3(&ahead, s + 0x70, &back);
            vadd3(s + 0x90, P(layout, 0x134), &back);
            if (I(s, 0x24) == 0) {
                Geometry first;
                Geometry second;

                if (!CLIP(&first, s + 0x80, s + 0x70) && !CLIP(&second, s + 0x70, &ahead))
                    I(s, 0x28) = 1;
                else
                    I(s, 0x28) = 0;
                Q(s, 0xA0) = first.hit;
                Q(s, 0xB0) = second.hit;
                I(s, 0x24) = 1;
            }
        }
        if (F(s, 0x14) > 5.0f)
            startHere(w, s);
        break;
    }
    case 5: {
        float dist = distXZ(s + 0x50, P(GetLayoutClass(me), 0x134));
        float height = AI_GetInterRatioOutCut(dist, 30.0f, 50.0f, 0.0f, 3.0f);
        float turn;

        updateTurn(w, s);
        turn = AI_GetInterRatioOutCut(F(s, 0x20), 20.0f, 90.0f, 0.0f, 5.0f);
        turn *= AI_GetInterRatioOutCut(dist, 5.0f, 20.0f, 1.0f, 0.5f);
        height += turn;
        setGoal((Vec4 *)(s + 0x50), (Vec4 *)(s + 0x60), w, s, 5.0f, height + 2.0f);
        Q(s, 0x70) = Q(s, 0x50);
        if (F(s, 0x14) > 5.0f)
            startHere(w, s);
        if (F(s, 0x14) == 0.0f) {
            F(s, 0x60) = iosGetRandom() * 2.0f - 1.0f;
            F(s, 0x68) = iosGetRandom() * 2.0f - 1.0f;
        }
        break;
    }
    }
}
