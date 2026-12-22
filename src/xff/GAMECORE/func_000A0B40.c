typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;

extern int isysGetThisSubThread(void);
extern float iosGetRandom(void);
extern char *GetLayoutClass(int);
extern float AI_GetInterRatioOutCut(float, float, float, float, float);
extern void KiteSpecial_SetNewPathPoint(void *, void *, void *, void *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(void **)((char *)(p) + (o)))
#define Q(p, o) (*(s128 *)((char *)(p) + (o)))
#define ZERO(p) __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(p) : "memory")

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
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

/* Starts the next stretch from where the animal is, but no lower than its flying height. */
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

static inline void randomDir(Vec4 *dir)
{
    dir->f[0] = iosGetRandom() * 2.0f - 1.0f;
    dir->f[1] = 0.0f;
    dir->f[2] = iosGetRandom();
    dir->f[3] = 0.0f;
    normalize(dir);
}

/* Sets up the bat's flight when its state (0x4 of the flight work) changes. */
static void func_000A0B40(char *w, char *s)
{
    int me = isysGetThisSubThread();

    if (I(s, 4) == I(s, 0))
        return;
    F(s, 0xC) = 0.0f;
    switch (I(s, 0)) {
    case 1:
        F(s, 0x10) = F(P(w, 0x20), 0x124) + F(P(w, 0x20), 0x128) * iosGetRandom();
        break;
    case 2:
    {
        randomDir((Vec4 *)(s + 0x60));
        setGoal((Vec4 *)(s + 0x50), (Vec4 *)(s + 0x60), w, s, 2.0f, 0.0f);
        startHere(w, s);
        Q(s, 0x70) = Q(s, 0x50);
        I(s, 0x28) = 1;
        F(s, 0x24) = 0.0f;
        ZERO(s + 0xA0);
        ZERO(s + 0xB0);
        break;
    }
    case 3:
        startHere(w, s);
        Q(s, 0x70) = Q(s, 0x90);
        Q(s, 0x90) = Q(w, 0x600);
        break;
    case 5:
    {
        float height = AI_GetInterRatioOutCut(distXZ(s + 0x50, P(GetLayoutClass(me), 0x134)), 10.0f, 30.0f, 0.0f, 3.0f) + 2.0f;

        setGoal((Vec4 *)(s + 0x50), (Vec4 *)(s + 0x60), w, s, 5.0f, height);
        startHere(w, s);
        Q(s, 0x70) = Q(s, 0x50);
        F(s, 0x20) = 0.0f;
        break;
    }
    case 6:
    {
        Vec4 point;

        Q(s, 0x80) = Q(s, 0x70);
        KiteSpecial_SetNewPathPoint(&point, w + 0x560, w + 0x370, s + 0x80);
        Q(s, 0x70) = point.q;
        break;
    }
    }
}
