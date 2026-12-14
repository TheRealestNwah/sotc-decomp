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
extern void func_0002D388(int);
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
extern int D_0017A870;
extern int D_0017A878;
extern int B_00188650[];
extern int B_00188668[];
extern void scrRun(void);
extern void func_00026E38(int);
extern void func_00027588(int);
extern void func_00027778(int);
extern void func_00027968(int);

/* dldResolve with the handle word already loaded: func_00027070 reads it through the
   segment pointer and passes the handle's own address separately. */
static inline char *dldResolveV(unsigned int v, unsigned int *h)
{
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* Clears the loaded flag of the four segment references of part id, starting func_0002D388 for
   each that had it set and resolves to stage data. The segments are {pad, ref, flags} words
   from part + 0x10 (stride 8): the handle address r advances as its own pointer while the
   words are read through h[i * 2], giving the Original's two loop registers (+0x14, +0x10).
   The flag clear reads through a pointer to the flag word, so gcc reloads it like the
   Original instead of reusing the tested value (found by the permuter), and the empty asm
   keeps r's setup ahead of the segment base. */
static void func_00027070(int id)
{
    int s = D_0017A874;
    int area = (id >> 5) & 0x3FF;
    StageArea *sl = D_0017A86C + area;
    char *part = dldResolve(&sl->slot[s]) + ((id << 27) >> 27) * 0x3C;
    unsigned int *h = (unsigned int *)(part + 0x10);
    char *g; void **gv; int z;
    int key = ((id >> 5) & 0x3FF) << 5;
    int i;
    unsigned int *r;
    unsigned int *f;

    r = &h[1];
    __asm__("" : "+r"(r));
    for (i = 0; i < 4; i++, r += 2) {
        unsigned int *e = &h[i * 2];
        int n = stageIndex((StageData *)dldResolveV(e[1], r));
        if (n >= 0 && (e[2] & 1)) {
            area = 0; z = area; gv = (void **)((g = gcGlobalVar) + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(func_0002D388, (n << 15) | key, *gv, 0x1000, z, 1, z, z), B_00188730, 0, z);
        }
        f = &e[2];
        e[2] = *f & ~1;
    }
}

/* Starts func_0002D388 for each of the three stage data references of part id in the current stage slot. */
static void func_00027B70(int id)
{
    int s = D_0017A874;
    int area = (id >> 5) & 0x3FF;
    StageArea *sl = D_0017A86C + area;
    char *part = dldResolve(&sl->slot[s]) + ((id << 27) >> 27) * 0x3C;
    unsigned int *h = (unsigned int *)(part + 8);
    char *g; void **gv; int z;
    int key = ((id >> 5) & 0x3FF) << 5;
    int i;

    for (i = 0; i < 3; i++) {
        int n = stageIndex((StageData *)dldResolve(&h[i]));
        if (n >= 0) {
            area = 0; z = area; gv = (void **)((g = gcGlobalVar) + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(func_0002D388, (n << 15) | key, *gv, 0x1000, z, 1, z, z), B_00188730, 0, z);
        }
    }
}

/* func_00027EB8 calls func_00027B70 and func_00027070, both defined above. With them in the same
   file, gcc fills the third loop's empty-list exit with a plain bltz like the Original (bltzl when
   they are only declared). */
/* Waits for the stage lock, then reruns every area and part list under stage context id before restoring the previous context. */
static void func_00027EB8(int id)
{
    int i;
    int save;

    while (D_0017A870 == 0)
        scrRun();
    D_0017A870 = 0;
    D_0017A878 = 1;
    save = D_0017A874;
    D_0017A874 = id;
    for (i = 0; B_00188668[i] >= 0; i++) {
        int v = B_00188668[i];
        func_00026E38(v);
        func_00027968(v);
    }
    for (i = 0; B_00188650[i] >= 0; i++)
        func_00027588(B_00188650[i]);
    scrRun();
    D_0017A874 = save;
    for (i = 0; B_00188668[i] >= 0; i++) {
        int v = B_00188668[i];
        func_00027B70(v);
        func_00027070(v);
    }
    for (i = 0; B_00188650[i] >= 0; i++)
        func_00027778(B_00188650[i]);
    scrRun();
    D_0017A874 = id;
    D_0017A878 = 0;
    D_0017A870 = 1;
}
