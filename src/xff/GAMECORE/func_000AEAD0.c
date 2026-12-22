typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;

extern int ControlMode_GEX_DEATH;
extern int ControlMode_GEX_RE_FALL_DEATH;
extern int ControlMode_GEX_DEATH_RE;
extern int ControlMode_SMALL_KAME_DEATH;
extern int ControlMode_GEX_RE_FALL;
extern int ControlMode_GEX_RE_CUT_TAIL;
extern int ControlMode_GEX_RE_FALL_CUT_TAIL;
extern int isysGetThisSubThread(void);
extern char *GetLayoutClass(int);
extern char *GetCharacterClass(int);
extern int GetGeometryPointerObject(void *);
extern Vec4 *GetCollisionDBPlane(void *);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern void *memset(void *, int, unsigned int);
extern int AI_CheckDamage_Impact(int, int);
extern int AI_CheckDamage_Sword(int, int);
extern int AI_CheckDamage_Reaction(int, int);
extern int AI_CheckDamage_SoundBow(int, int);
extern int AI_CheckNearArrow(void *, void *, void *);
extern int AI_CheckHorseParent(int);
extern void GAMEUTIL_get_object_scale(void *, int);
extern int func_000AE498(char *);
extern int func_000AE5E8(char *);
extern int func_000AE758(char *);
extern int func_000AE8C0(char *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(void **)((char *)(p) + (o)))

static inline int isFalling(int me)
{
    int mode = I(GetCharacterClass(me), 0x750);
    int falling = 1;

    if (mode == ControlMode_GEX_RE_FALL)
        goto done;
    {
        register int ref __asm__("$2") = ControlMode_GEX_RE_FALL_DEATH;

        if (mode == ref)
            goto done;
    }
    {
        register int ref __asm__("$2") = ControlMode_GEX_RE_CUT_TAIL;

        if (mode == ref)
            goto done;
    }
    falling = mode == ControlMode_GEX_RE_FALL_CUT_TAIL;
done:
    return falling;
}

static inline int onSteepGround(int me)
{
    char *layout = GetLayoutClass(me);
    Vec4 n;

    memset(&n, 0, 0x10);
    n.f[1] = 1.0f;
    if (I(layout, 0x124))
        n.q = GetCollisionDBPlane(layout + 0xC0)->q;
    if (n.f[1] <= 0.70710665f)
        return 1;
    return 0;
}

static inline int isDead(char *s)
{
    int me = isysGetThisSubThread();
    int mode = I(GetCharacterClass(me), 0x750);

    if (mode == ControlMode_GEX_DEATH || mode == ControlMode_GEX_RE_FALL_DEATH || mode == ControlMode_GEX_DEATH_RE ||
        mode == ControlMode_SMALL_KAME_DEATH)
        return 1;
    if (I(s, 0x1BC) && AI_CheckDamage_Impact(0, me))
        return 1;
    if (I(s, 0) == 2 && AI_CheckDamage_Sword(0, me))
        return 1;
    return 0;
}

static inline int isHit(char *s)
{
    int me = isysGetThisSubThread();
    char *layout = GetLayoutClass(me);
    Vec4 v;

    if (!I(s, 0x1BC) && AI_CheckDamage_Impact(0, me))
        return 1;
    return AI_CheckNearArrow(&v, P(layout, 0x134), s + 0x1B4);
}

static inline int isStartled(char *s)
{
    int me = isysGetThisSubThread();

    if (I(s, 0) == 2 && (AI_CheckDamage_Reaction(0, me) || AI_CheckDamage_SoundBow(0, me)))
        return 1;
    return 0;
}

static inline int inView(char *s)
{
    if (F(s, 0xF4) < F(s, 0x30) && F(s, 0xF8) < F(s, 0x34) && -F(s, 0x34) < F(s, 0xF8))
        return 1;
    return 0;
}

static inline int atWall(char *s)
{
    if (I(s, 0x1D4) && F(s, 0x1E8) < 0.0f)
        return 1;
    if (I(s, 0x1D8) && F(s, 0x1F8) < 0.0f)
        return 1;
    return 0;
}

static inline int canSee(char *s)
{
    return inView(s) != 0;
}

static inline int isFar(char *s)
{
    if (F(s, 0x134) > 20.0f)
        return 1;
    return 0;
}

/* 1 when the target is out of view and the 0x138 timer has passed 20. */
static inline int isLost(char *s)
{
    if (inView(s))
        return 0;
    if (F(s, 0x138) > 20.0f)
        return 1;
    return 0;
}

static inline int inWater(int me)
{
    char *layout = GetLayoutClass(me);

    if (I(layout, 0x124) && (*GetCollisionDBAttributeAdr(layout + 0xC0) & 0xF80000000) == 0x180000000)
        return 1;
    return 0;
}

static inline float minf(float a, float b)
{
    return a < b ? a : b;
}

/* 1 once the action's time is up and the target is out of range; a horse's range grows with its speed (0x140). */
static inline int isAway(char *s, float range)
{
    if (F(s, 0x128) < F(s, 0x124))
        return 0;
    if (AI_CheckHorseParent(I(s, 0x44))) {
        if (F(s, 0x140) > 3.0f) {
            if (!(F(s, 0x90) < F(s, 0x140) * 3.0f))
                goto away;
            goto near;
        } else {
            if (!(F(s, 0x90) < range))
                goto away;
            goto near;
        }
    away:
        return 1;
    near:
        return 0;
    }
    if (F(s, 0x90) < range)
        return 0;
    return 1;
}

static inline int leftGround(char *s)
{
    int me = isysGetThisSubThread();
    char *layout = GetLayoutClass(I(s, 0x44));

    if (F(s, 0x128) < F(s, 0x124))
        return 0;
    return GetGeometryPointerObject(layout + 0xC0) != me;
}

/* 1 when the animal has sunk more than a tenth of its height below its start (0x1B0). */
static inline int isSunk(char *s)
{
    int me = isysGetThisSubThread();
    char *layout = GetLayoutClass(me);
    Vec4 scale;
    float depth;

    GAMEUTIL_get_object_scale(&scale, me);
    depth = scale.f[1] * 0.1f;
    if (F(P(layout, 0x134), 4) - F(s, 0x1B0) < -depth)
        return 1;
    return 0;
}

static inline int hasStopped(char *s)
{
    if (F(s, 0xC8) <= 0.0f)
        return 1;
    return 0;
}

static inline int onLand(int me)
{
    return !inWater(me);
}

#define NEXT(state) I(s, 0x194) = state

/* Chooses the animal's next action (0x194) from the current one (0x190). */
static void func_000AEAD0(char *s)
{
    if (!I(s, 0x1AC) && isDead(s)) {
        NEXT(28);
        return;
    }
    if (I(s, 0x190) < 28 && I(s, 0x1C4) == 1) {
        if (onSteepGround(isysGetThisSubThread()))
            NEXT(24);
        else
            NEXT(23);
        return;
    }
    if (I(s, 0x190) < 28 && I(s, 0x190) != 23 && I(s, 0x190) != 24 && isHit(s)) {
        NEXT(25);
        return;
    }
    if (I(s, 0x190) < 28 && isStartled(s) && !isFalling(isysGetThisSubThread())) {
        NEXT(26);
        return;
    }
    switch (I(s, 0x190)) {
    case 1:
        if (F(s, 0x128) < F(P(s, 0x40), 4)) {
            if (func_000AE498(s)) {
                if (inView(s))
                    NEXT(4);
                else
                    NEXT(16);
            }
        } else if (func_000AE5E8(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (isFar(s))
            NEXT(19);
        else if (isLost(s))
            NEXT(18);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (func_000AE498(s)) {
            if (inView(s))
                NEXT(4);
            else
                NEXT(16);
        } else if (!inView(s))
            NEXT(14);
        else if (F(s, 0x128) > F(s, 0x124))
            NEXT(2);
        break;
    case 4:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (!inView(s)) {
            if (F(s, 0x90) < 4.0f || !I(s, 0x120))
                NEXT(16);
            else
                NEXT(14);
        } else if (isAway(s, minf(6.0f, F(s, 0x30) * 0.5f)))
            NEXT(1);
        else if (F(s, 0x128) > F(s, 0x124) && !func_000AE498(s))
            NEXT(1);
        break;
    case 2:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (func_000AE498(s)) {
            if (!inView(s))
                NEXT(16);
            else
                NEXT(4);
        } else if (!inView(s)) {
            if (I(s, 0x120))
                NEXT(14);
            else
                NEXT(16);
        } else if (F(s, 0x128) > F(s, 0x124))
            NEXT(1);
        break;
    case 14:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (func_000AE498(s)) {
            if (!inView(s))
                NEXT(16);
            else
                NEXT(4);
        } else if (F(s, 0x128) > F(s, 0x124)) {
            if (inView(s))
                NEXT(15);
            else
                NEXT(20);
        }
        break;
    case 15:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (hasStopped(s))
            NEXT(2);
        break;
    case 16:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (isFar(s))
            NEXT(19);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (isLost(s))
            NEXT(18);
        else if (inView(s) && func_000AE498(s))
            NEXT(4);
        else if (func_000AE498(s))
            NEXT(16);
        else if (isAway(s, minf(6.0f, F(s, 0x30) * 0.5f)))
            NEXT(1);
        break;
    case 20:
        if (func_000AE5E8(s))
            NEXT(10);
        else if (atWall(s))
            NEXT(21);
        else if (func_000AE498(s))
            NEXT(16);
        else if (isFar(s))
            NEXT(19);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (inView(s))
            NEXT(1);
        else if (isLost(s))
            NEXT(18);
        else if (F(s, 0x128) > F(s, 0x124))
            NEXT(1);
        break;
    case 17:
        if (isFar(s))
            NEXT(19);
        else if (!inWater(isysGetThisSubThread())) {
            if (isLost(s))
                NEXT(18);
            else
                NEXT(2);
        } else if (F(s, 0x128) > F(s, 0x124))
            NEXT(1);
        break;
    case 18:
        if (isFar(s))
            NEXT(19);
        else if (inWater(isysGetThisSubThread()))
            NEXT(17);
        else if (canSee(s))
            NEXT(2);
        else if (func_000AE498(s))
            NEXT(16);
        else if (F(s, 0x128) > F(s, 0x124))
            NEXT(1);
        break;
    case 19:
        if (onLand(isysGetThisSubThread()))
            NEXT(2);
        else if (F(s, 0x128) > F(s, 0x124))
            NEXT(1);
        break;
    case 21:
        if (F(s, 0x128) > F(s, 0x124))
            NEXT(22);
        break;
    case 22:
        if (F(s, 0x128) > F(s, 0x124))
            NEXT(2);
        break;
    case 10:
        if (leftGround(s))
            NEXT(11);
        break;
    case 11:
        if (func_000AE758(s))
            NEXT(1);
        break;
    case 23:
        if (I(s, 0x1CC) && !isFalling(isysGetThisSubThread()))
            NEXT(4);
        break;
    case 24:
        if (I(s, 0x1CC) && !isFalling(isysGetThisSubThread()))
            NEXT(4);
        break;
    case 25:
        NEXT(4);
        break;
    case 26:
        NEXT(4);
        break;
    case 28:
        if (func_000AE8C0(s))
            NEXT(29);
        break;
    case 29:
        if (isSunk(s))
            NEXT(30);
        break;
    }
}
