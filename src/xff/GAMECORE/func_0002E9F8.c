extern int *DldSysUndefSymbol;
extern char *B_001888B0;
extern int B_001888D0[2];
extern int D_0017A934;
extern int D_0017A938;
extern void bossNormalHook(void);
extern void func_000304F8(void);
extern void func_0002E510(char *, int, int, int, int *, void *, void (*)(void), void (*)(void));
extern void func_0002E7A8(char *, int, int, int *, int *, void *, void (*)(void), void (*)(void));

static inline int *dldBase(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    return off != 0 ? *(int **)((char *)h - off) : 0;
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

static inline int dldCount(unsigned int *h)
{
    int *t = dldBase(h);

    return (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
}

/* Boss BGM tick: for the two boss BGM entries, starts and updates their play slots
   (B_001888D0) through func_0002E510 and func_0002E7A8 at priorities 4 and 3. The table is read
   through a pointer to B_001888B0, which keeps its address live for the null test and the loop. */
static void func_0002E9F8(void *obj)
{
    int i;
    char *s;
    int n;
    int lvl;
    char **tbl;

    tbl = &B_001888B0;
    if (tbl == 0) {
        D_0017A934 = 0;
        B_001888D0[1] = 0;
        B_001888D0[0] = 0;
        return;
    }
    for (i = 0; i < 2; i++) {
        char *b = *tbl;

        s = dldResolve((unsigned int *)(b + 4) + i);
        lvl = 4 - i;
        if (s == 0)
            continue;
        if (lvl < D_0017A938)
            continue;
        n = dldCount((unsigned int *)(b + 4) + i);
        func_0002E510(s, n, lvl, B_001888D0[i], &D_0017A934, obj, bossNormalHook, func_000304F8);
        func_0002E7A8(s, n, lvl, &B_001888D0[i], &D_0017A934, obj, bossNormalHook, func_000304F8);
    }
}
