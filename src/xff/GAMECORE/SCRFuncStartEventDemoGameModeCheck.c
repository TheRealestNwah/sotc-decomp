/* Matches. The float parameter f0 is declared before cond: param copies are emitted in declaration
 * order, so cond's live range starts one insn later and outranks a0 in global alloc (cond $s3, a0 $s4).
 * createScrEventDemoManager is declared with the float 7th, as in SCRFuncStartEventDemo (same EABI
 * registers as the header): that orders mov.s $f12 before $t2 at the call. The do-nothing
 * `if (ref1 || f0)` branch gives ref1 $s0 and flag $s1; pad[4] gives the 0x10 bytes of locals. */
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
extern void createScrEventDemoManager(int, int, int, int, int, int, float, int, int, int, int);

void SCRFuncStartEventDemoGameModeCheck(int a0, int flag, int a2, long a3, int unused, unsigned int *ref1, unsigned int *ref2, float f0, int cond, float f1, float f2, float f3)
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
    createScrEventDemoManager(a0, (int)dldBase(ref1), a2, (int)dldResolve(ref2), flag, (int)f1, f0, cond, (int)f2, (int)a3, (int)f3);
}
