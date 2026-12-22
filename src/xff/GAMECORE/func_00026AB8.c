typedef struct {
    int pad0[2];
    unsigned int slot[37];
} StageArea;
typedef struct {
    int pad0;
    unsigned int state : 2;
    unsigned int flags : 30;
    char pad8[0x3C - 8];
} Part;

extern StageArea *D_0017A86C;
extern int *DldSysUndefSymbol;
extern char SH_StageDataDEFAULT[];
extern char rootPtn[];
extern void sheetMgrLoadSegmentIndex(void *, int, int *);
extern void sheetMgrNopSegmentIndex(int);
extern void initstage(void *, int, int, int, int, int);
extern void scrRun(void);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* Loads the stage data of part id (area and index packed), starts its stage and marks the part ready. The stage
   data is counted, so only the first part that uses it loads it. */
static void func_00026AB8(int id)
{
    StageArea *sl = &D_0017A86C[(id >> 5) & 0x3FF];
    char *part = dldResolve(&sl->slot[0]) + ((id << 27) >> 27) * 0x3C;
    int stage = (id >> 15) & 0x3FFF;
    int area = (id >> 5) & 0x3FF;
    int index, status;
    char *sheet, *data, *root;

    ((Part *)part)->state &= ~1;
    sheet = SH_StageDataDEFAULT != (char *)DldSysUndefSymbol ? SH_StageDataDEFAULT : 0;
    index = (id << 27) >> 27;
    root = rootPtn;
    data = sheet != 0 ? *(char **)(sheet + 0x10) + stage * 20 : 0;
    if (++*(unsigned short *)(data + 0x10) == 1) {
        sheetMgrLoadSegmentIndex(SH_StageDataDEFAULT, stage, &status);
        sheetMgrNopSegmentIndex(0);
        while ((unsigned int)(status - 0xDEAF) >= 2)
            scrRun();
        if (status != 0xDEB0)
            initstage(root, stage, area, index, 1, 0);
    }
    *(int *)(part + 4) = (*(int *)(part + 4) & ~3) | 5;
}
