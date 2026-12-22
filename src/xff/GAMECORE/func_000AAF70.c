/* Picks the minotaur AI's next state (+0x264) from its current one (+0x258): which side of the target
 * range the boss is on, whether the state's time is up, and whether the boss is dying (state 5). */
#define F(b, o) (*(float *)((char *)(b) + (o)))
#define I(b, o) (*(int *)((char *)(b) + (o)))
#define P(b, o) (*(char **)((char *)(b) + (o)))

extern void *isysGetThisSubThread(void);
extern char *GetCharacterClass(void *);
extern int ControlMode_MINOTOUR_DEATH;
extern char gcGlobalVar[];

static inline int isDead(char *o)
{
    if (I(o, 0x30) == 0)
        return 0;
    if (I(GetCharacterClass(P(o, 0x24)), 0x750) == ControlMode_MINOTOUR_DEATH) {
        F(o, 0x290) += F(gcGlobalVar, 0x190);
        return 1;
    }
    return 0;
}

static inline int isBelowRange(char *o)
{
    char *range = P(o, 0x34);
    char *target = P(o, 0x220);

    if (F(target, 0x48) - F(range, 0) < -F(range, 4))
        return 1;
    return 0;
}

static inline int isAboveRange(char *o)
{
    char *range = P(o, 0x34);
    char *target = P(o, 0x220);

    if (F(range, 4) < F(target, 0x48) - F(range, 0))
        return 1;
    return 0;
}

static inline int isTargetLow(char *o)
{
    if (F(P(o, 0x220), 0x44) < 10.0f)
        return 1;
    return 0;
}

static void func_000AAF70(char *o)
{
    isysGetThisSubThread();
    switch (I(o, 0x258)) {
    case 0:
        if (F(o, 0x280) > F(o, 0x270))
            I(o, 0x264) = 1;
        break;
    case 1:
        I(o, 0x264) = 2;
        break;
    case 2:
        if (isDead(o))
            I(o, 0x264) = 5;
        else if (isBelowRange(o))
            I(o, 0x264) = 2;
        else if (isAboveRange(o))
            I(o, 0x264) = 4;
        else if (F(o, 0x280) > F(o, 0x270))
            I(o, 0x264) = 3;
        break;
    case 3:
        if (isDead(o))
            I(o, 0x264) = 5;
        else if (isBelowRange(o))
            I(o, 0x264) = 2;
        else if (isAboveRange(o))
            I(o, 0x264) = 4;
        else if (F(o, 0x280) > F(o, 0x270))
            I(o, 0x264) = 2;
        break;
    case 4:
        if (isDead(o))
            I(o, 0x264) = 5;
        else if (isBelowRange(o))
            I(o, 0x264) = 2;
        else if (F(o, 0x280) > F(o, 0x270))
            I(o, 0x264) = 2;
        break;
    case 5:
        if (isTargetLow(o))
            I(o, 0x264) = 6;
        break;
    case 6:
        break;
    default:
        I(o, 0x264) = 2;
        break;
    }
}
