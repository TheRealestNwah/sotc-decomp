
typedef struct {
    int pad0[2];
    unsigned int slot[37];
} StageArea;

extern StageArea *D_0017A86C;
extern int D_0017A874;
extern int *DldSysUndefSymbol;
extern char SH_StageDataDEFAULT[];
extern char gcGlobalVar[];
extern char B_00188730[];
extern int B_00188650[];
extern int B_00188668[];
extern int B_00188738[];
extern void func_0002D198(int);
extern void func_00026CA8(int);
extern void func_00027070(int);
extern void func_00027418(int);
extern void func_00027B70(int);
extern void scrRun(void);
extern void *createScriptObj(void (*)(int), int, void *, int, int, int, int, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

typedef struct { int v[5]; } StageData;

static inline int stageIndex(StageData *e)
{
    char *t;
    StageData *b;

    if (e == 0)
        goto none;
    t = SH_StageDataDEFAULT != (char *)DldSysUndefSymbol ? SH_StageDataDEFAULT : 0;
    b = 0;
    if (t != 0)
        b = *(StageData **)(t + 0x10);
    return e - b;
none:
    return -1;
}

/* Starts func_0002D198 for each of the three stage data references of part id in the current stage slot. */
static void func_00027778(int id)
{
    int s = D_0017A874;
    int area = (id >> 5) & 0x3FF;
    StageArea *sl = D_0017A86C + area;
    char *part = dldResolve(&sl->slot[s]) + ((id << 27) >> 27) * 0x3C;
    unsigned int *h = (unsigned int *)(part + 0x34);
    char *g; void **gv; int z;
    int i;

    for (i = 0; i < 1; i++) {
        int n = stageIndex((StageData *)dldResolve(&h[i]));
        __asm__("" : "+r"(n));
        __asm__("" : "+r"(n));
        if (n >= 0) {
            area = 0; z = area; gv = (void **)((g = gcGlobalVar) + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(func_0002D198, n, *gv, 0x1000, z, 1, z, z), B_00188730, 0, z);
        }
    }
}

typedef struct { int pad0; unsigned int flags; char pad[0x3C - 8]; } Part;

/* Nonzero while part id (area and index packed as in func_00027778) is still busy. */
static inline int partBusy(int id)
{
    StageArea *sl = D_0017A86C + ((id >> 5) & 0x3FF);
    Part *part = (Part *)dldResolve(&sl->slot[0]) + ((id << 27) >> 27);
    return part->flags & 3;
}

/* Restarts every part in the B_00188668 list (waiting for each to settle), starts the
   B_00188650 parts, then clears all three lists. It shares this file with its callee
   func_00027778: with the callee defined earlier in the same file, gcc fills the
   empty-list exit before the func_00027778 loop with a plain bltz like the Original,
   instead of bltzl. */
static void func_0002B838(void)
{
    int i;
    int id;

    for (i = 0; B_00188668[i] >= 0; i++) {
        id = B_00188668[i];
        func_00027B70(id);
        func_00027070(id);
        {
            char *g = gcGlobalVar;
            void *p = *(void **)(g + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(func_00026CA8, id, p, 0x1000, 0, 1, 0, 0), B_00188730, 0, 0);
        }
        func_00027418(id);
        while (partBusy(B_00188668[i]))
            scrRun();
    }
    {
        int *q;
        int n;
        q = B_00188668;
        for (n = 0; n < 5; n++)
            *q++ = -1;
    }
    for (i = 0; B_00188650[i] >= 0; i++)
        func_00027778(B_00188650[i]);
    {
        int *q;
        int n;
        q = B_00188650;
        for (n = 0; n < 5; n++)
            *q++ = -1;
    }
    {
        int *q;
        int n;
        q = B_00188738;
        for (n = 0; n < 5; n++)
            *q++ = -1;
    }
}
