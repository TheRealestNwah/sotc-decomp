#ifdef NONMATCHING
/* 2 diffs, same length (117 words): mov.s $f12,$f23 and daddu $t2,$s3 before the call are scheduled the other way round. Draft from the asm; the dld ref helpers are copied from func_000AE758. Skips unless the game is not cleared, not hard mode, not time attack, the optional flag is unset and execCondition passes, then resolves the two refs and calls createScrEventDemoManager (the float args go through cvt.w.s). The unused pad[4] reproduces the Original's 0x10 bytes of locals (frame 0x80). The do-nothing `if (ref1 || f0)` branch (from the permuter) gives ref1 $s0 and flag $s1 like the Original; any float works in place of f0. Tried: float position in a cast prototype, register pins, computing dldBase earlier. */
extern int *DldSysUndefSymbol;

static inline char *dldBase(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (char *)t[4] : 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

extern int getGameClearCnt(void);
extern int getGameHardMode(void);
extern int gstatTimeAttackMode;
extern int _gameFlagChk(int);
extern int execCondition(void *, int);
extern void createScrEventDemoManager(int, int, int, int, int, int, int, int, float, int, int);

void SCRFuncStartEventDemoGameModeCheck(int a0, int flag, int a2, long a3, int unused, unsigned int *ref1, unsigned int *ref2, int cond, float f0, float f1, float f2, float f3)
{
    int pad[4];
    if (getGameClearCnt() > 0)
        return;
    if (getGameHardMode() != 0)
        return;
    if (gstatTimeAttackMode != 0)
        return;
    if (flag != 0 && _gameFlagChk(flag) != 0)
        return;
    if (execCondition((void *)a0, cond) == 0) {
        if (ref1 || f0)
            return;
        else
            return;
    }
    createScrEventDemoManager(a0, (int)dldBase(ref1), a2, (int)dldResolve(ref2), flag, (int)f1, cond, (int)f2, f0, (int)a3, (int)f3);
}
#endif
