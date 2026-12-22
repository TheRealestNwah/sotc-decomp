typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;

extern int isysGetThisSubThread(void);
extern char *GetLayoutClass(int);
extern void Kite_StartEventCheck(void *, int);
extern int Kite_CmpPathPoint(void *, void *);
extern void AI_GetSmallAnimalAIParam(void *, void *, void *, void *, void *, void *);
extern int func_000A0058(char *);
extern int func_000A1950(char *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(void **)((char *)(p) + (o)))

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vdist(void *a, void *b)
{
    float d;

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
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline float distSq(void *a, void *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void setState(char *k, int state, int event)
{
    I(k, 0x274) = state;
    Kite_StartEventCheck(k + 0x6A0, event);
}

/* Enters `state` with the current path point's event. */
static inline void enter(char *k, int state)
{
    I(k, 0x274) = state;
    Kite_StartEventCheck(k + 0x6A0, I(k, 0x610));
}

static inline int isGripped(char *k)
{
    if (!I(k, 0x40))
        return 0;
    if (I(k, 0x274) == 13)
        return 0;
    if (!I(P(k, 0x20), 0x108))
        return 0;
    if (F(k, 0x218) < 0.0f)
        return 0;
    return 1;
}

/* 1 when the way ahead turns more than 45 degrees or lies behind. */
static inline int mustTurn(char *k)
{
    int turn = 0;
    float side;
    float ahead;

    if (!((unsigned int)(I(k, 0x274) - 12) < 2))
        return 0;
    if (I(k, 0x40))
        return 0;
    AI_GetSmallAnimalAIParam(k + 0x170, k + 0x600, P(GetLayoutClass(isysGetThisSubThread()), 0x134), k + 0x250, k + 0x230, k + 0x240);
    side = F(k, 0x1B8);
    ahead = F(k, 0x1B0);
    if ((side < 0.0f ? -side : side) / ahead > 0.70710665f)
        turn = 1;
    if (F(k, 0x1BC) < 0.0f)
        turn = 1;
    return turn;
}

/* The empty asm statements keep each result in its own branch, as in the Original. */
static inline int hasArrived(char *k)
{
    if (I(k, 0x38)) {
        if (!Kite_CmpPathPoint(k + 0x600, k + 0x620)) {
            __asm__("");
            return 1;
        }
        return 0;
    }
    if (I(k, 0x45C))
        return 1;
    __asm__("");
    return 0;
}

static inline int isClose(char *k)
{
    if (vdist(k + 0x600, k + 0x50) < F(P(k, 0x20), 0xD0))
        return 1;
    return 0;
}

static inline int canLand(char *k)
{
    if (isClose(k))
        return 1;
    return 0;
}

static inline int canPass(char *k, char *way)
{
    if (I(k, 0x260) == 28)
        return 0;
    if (I(k, 0x44))
        return 0;
    if (I(k, 0x580)) {
        if (!((unsigned int)(I(k, 0x614) - 2) < 2 || I(k, 0x614) == 5 || I(k, 0x614) == 4 || I(k, 0x614) == 6))
            return 0;
        if (I(k, 0x38) && I(k, 0x610) == I(k, 0x7B8))
            return 0;
    } else {
        if ((F(way, 0x40) < 0.0f ? -F(way, 0x40) : F(way, 0x40)) < 2.0f)
            return 0;
    }
    if (F(way, 0x40) > F(P(k, 0x20), 0x114))
        return 0;
    return 1;
}

static inline int isOutOfReach(char *k)
{
    char *layout = GetLayoutClass(isysGetThisSubThread());
    float range = F(P(k, 0x20), 0x118) + 10.0f;

    if (I(k, 0) == 6 && distSq(P(layout, 0x134), k + 0x600) > range * range)
        return 1;
    return 0;
}

/* Moves the bat on to the next flight state (0x274) once the current one is done. */
static void func_000A5B80(char *k)
{
    int me = isysGetThisSubThread();

    if (func_000A0058(k))
        setState(k, 12, 12);
    else if (isGripped(k))
        setState(k, 13, 12);
    else if (mustTurn(k))
        setState(k, 14, 14);
    if (I(k, 0x274) != 9 || I(k, 0x40) || I(k, 0x3C) == 36)
        return;
    switch (I(k, 0x614)) {
    case 1:
        if (hasArrived(k))
            enter(k, I(k, 0x614));
        break;
    case 0:
    {
        float range = F(P(k, 0x20), 0x118);
        Vec4 point;

        range *= range;
        vadd3(&point, k + 0x600, k + 0x5D0);
        if (distSq(P(GetLayoutClass(me), 0x134), &point) < range)
            enter(k, I(k, 0x614));
        break;
    }
    case 6:
        if (canLand(k)) {
            I(k, 0x274) = 10;
            F(k, 0x604) = F(P(GetLayoutClass(me), 0x134), 4);
            Kite_StartEventCheck(k + 0x6A0, I(k, 0x610));
        } else if (canPass(k, k + 0x170))
            enter(k, I(k, 0x614));
        break;
    case 2:
    case 4:
        if (canPass(k, k + 0x170))
            enter(k, I(k, 0x614));
        break;
    case 3:
    case 5:
        if (canPass(k, k + 0x170))
            enter(k, I(k, 0x614));
        break;
    case 7:
        if (func_000A1950(k))
            enter(k, I(k, 0x614));
        break;
    case 9:
        I(k, 0x274) = I(k, 0x634);
        break;
    }
    if (I(k, 0x274) == 9 && isOutOfReach(k))
        enter(k, 11);
}
