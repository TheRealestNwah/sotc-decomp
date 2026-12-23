#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "dld.h"
#include "gc_global.h"
#include "gamecore/stage_manager.h"
#ifdef TARGET_PC
#define sheetMgrLoadSegmentIndex(...) (((void (*)())sheetMgrLoadSegmentIndex)(__VA_ARGS__), 0)
#endif
#ifdef TARGET_PC
#define initstage(...) (((void (*)())initstage)(__VA_ARGS__), 0)
#endif
#ifdef TARGET_PC
#define iosInitKPrintfContext(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((void (*)(int, int, int, float, float, float, float, float, float))iosInitKPrintfContext)(a0, a7, a8, a1, a2, a3, a4, a5, a6)
#endif

typedef struct {
    unsigned int h;
    char pad[0x38];
} StageEnt;

/* SH_StageDataDEFAULT seen as a header: the record count and the records. */
typedef struct {
    char pad0[0xC];
    int nbStages;
    StageData *list;
} StageDataList;

static void preloadStageThread(int idx);
static void unloadPreloadedStageThread(int idx);
static void loadPartStageThread(int id);
static void unloadPartStageThread(int id);
static void reloadPartSegmentsThread(int handle);
static void loadPart(int handle);
static void unloadPart(int handle);
static void loadStageCoreThread(int packed);
static void unloadStageCoreThread(int stage);
static void loadPartThread(int id);
static void releasePartThread(int id);
static void loadPartSegments(int id);
static void unloadPartSegments(int id);
static void loadAreaStages(int id);
static void unloadAreaStages(int id);
static void preloadPartStages(int id);
static void unloadPreloadedPartStages(int id);
static void loadPartStages(int id);
static void unloadPartStages(int id);
static int func_00027D78(int id);
static void changeStageContext(int id);
static int getPartIdAtCell(void *unused, int x, int z);
static int isPartLinked(int key, unsigned int *ref);
static void requestPartsAtCamera(int *req, int *cur);
static void updatePartList(int *cur, int *req, void (*load)(int), void (*unload)(int), int first);
static void requestPreloadAtCamera(int *req, int *cur);
static void stageManagerThread(void);
static void unloadAllParts(void);
static void setupWorldLayout();

/* dldResolve with the handle word already loaded: unloadPartSegments reads it through the
   segment pointer and passes the handle's own address separately. */
static inline char *dldResolveV(unsigned int v, unsigned int *h)
{
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline int dldField(unsigned int *reference, int off)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module != 0 && module != (char *)DldSysUndefSymbol)
        return *(int *)(module + off);
    return 0;
}

static inline char *skipHeader(char *p)
{
    return p + 8;
}

static inline int dldElem(int *h)
{
    int *t = dldModule(h);

    return (t != 0 && t != DldSysUndefSymbol) ? t[4] + ((*(unsigned *)h >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline int *dldObj(int *h)
{
    int *t = dldModule(h);

    return (t != 0 && t != DldSysUndefSymbol) ? t : 0;
}

static inline int stageIndex(StageData *e)
{
    char *t;
    StageData *b;

    if (e == 0)
        goto none;
    t = SH_StageDataDEFAULT != (char *)DldSysUndefSymbol ? SH_StageDataDEFAULT : 0;
    b = 0;
    if (t != 0)
        b = (StageData *)((DldModule *)t)->data;
    return e - b;
none:
    return -1;
}

static inline int stageNum(unsigned int *h)
{
    StageData *p = (StageData *)dldResolve(h);

    if (p != 0) {
        int *sh = DldSysUndefSymbol != (int *)SH_StageDataDEFAULT ? (int *)SH_StageDataDEFAULT : 0;
        StageData *base = 0;

        if (sh != 0)
            base = (StageData *)sh[4];
        return p - base;
    }
    return -1;
}

static inline StageData *stageData(int n)
{
    int *sh = DldSysUndefSymbol != (int *)SH_StageDataDEFAULT ? (int *)SH_StageDataDEFAULT : 0;

    return sh != 0 ? (StageData *)sh[4] + n : 0;
}

/* Nonzero while part id (area and index packed as in unloadPreloadedPartStages) is still busy. */
static inline int partBusy(int id)
{
    StageArea *sl = D_0017A86C + ((id >> 5) & 0x3FF);
    Part *part = (Part *)dldResolve(&sl->slot[0]) + ((id << 27) >> 27);
    return part->state;
}

static inline void fillNeg(int *p, int v)
{
    int i;

    for (i = 4; i >= 0; i--)
        *p++ = v;
}

static inline Part *getPart(int id, int slot)
{
    StageArea *area = D_0017A86C + ((id >> 5) & 0x3FF);

    return (Part *)dldResolve(&area->slot[slot]) + ((id << 27) >> 27);
}

/* The same part in the first slot, with the index added first. */
static inline Part *getFirstPart(int id)
{
    StageArea *area = D_0017A86C + ((id >> 5) & 0x3FF);

    return (Part *)(((id << 27) >> 27) * sizeof(Part) + (int)dldResolve(&area->slot[0]));
}

static inline void addPending(int id)
{
    getFirstPart(id)->state |= 2;
    B_00188738[D_0017A880++] = id;
}

static inline char *areaParts(int id, int slot)
{
    StageArea *s = D_0017A86C + ((id >> 5) & 0x3FF);

    return dldResolve(&s->slot[slot]);
}

#define INDEX(id) (((id) << 27) >> 27)
#define PART_IN(id, slot_) ((Part *)areaParts(id, slot_) + INDEX(id))
#define FIRST_PART(id) ((Part *)(INDEX(id) * sizeof(Part) + (int)areaParts(id, 0)))
#define ADD_PENDING(id) \
    { \
        FIRST_PART(id)->state |= 2; \
        B_00188738[D_0017A880++] = (id); \
    }

static inline int listHas(int *list, int v)
{
    int i;

    for (i = 0; list[i] >= 0; i++) {
        if (list[i] == v)
            return 1;
    }
    return 0;
}

static inline void unloadUnused(int *cur, int *req, void (*unload)(int))
{
    int i;

    for (i = 0; *(int *)((i << 2) + (int)cur) >= 0; i++) {
        if (!listHas(req, *(int *)((i << 2) + (int)cur)) && unload != 0)
            unload(*(int *)((i << 2) + (int)cur));
    }
}

/* Whether the area at grid cell (x, y) is in the list. */
static inline int hasArea(int *list, int x, int y)
{
    int id = getPartIdAtCell(list, x, y);

    if (id >= 0) {
        if (listHas(list, id))
            return 1;
    }
    return 0;
}

/* Requests the area at grid cell (x, y) as entry n and returns 1. An area the current one doesn't link to is only
 * marked as pending. */
static inline int addArea(int *req, int n, unsigned int *links, int x, int y)
{
    int id = getPartIdAtCell(req, x, y);

    if (id >= 0) {
        if (links == 0 || !isPartLinked(id, links)) {
            req[n] = id;
            return 1;
        }
        addPending(id);
    }
    return 0;
}

static inline int isPending(int *list, int n, int id)
{
    while (--n != -1) {
        if (*list == id)
            return 1;
        list++;
    }
    return 0;
}

static inline int setReq(int *req, int x, int y)
{
    int r = getPartIdAtCell(req, x, y);

    if (r >= 0) {
        *req = r;
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

static inline int clampPos(int i, float max)
{
    int r;

    if (i >= 0) {
        float f = i;
        r = f;
        if (max < f)
            r = max - 1.0f;
    } else {
        r = 0;
    }
    return r;
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

int getstagenumber(int id)
{
    int k = D_0017A874;
    StageArea *sl = &D_0017A86C[(id >> 5) & 0x3FF];
    StageEnt *e = (StageEnt *)dldResolve(&sl->slot[k]);
    StageData *p;

    if (e != 0) {
        p = (StageData *)dldResolve(&e[(int)((unsigned int)id << 27) >> 27].h);
        if (p != 0) {
            int *sh = DldSysUndefSymbol != (int *)SH_StageDataDEFAULT ? (int *)SH_StageDataDEFAULT : 0;
            StageData *base = 0;

            if (sh != 0)
                base = (StageData *)sh[4];
            return p - base;
        }
    }
    return -1;
}

void initlayout(int a0, int *h, int idx, int unused, int arg4, int flag)
{
    float v[4] __attribute__((aligned(16)));
    int *t;
    int n, i, j, k, l, m, m2, j2, any;
    Elem *base, *e;

    t = dldModule(h);
    n = (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
    if (n == 0)
        return;
    base = (Elem *)dldElem(h);
    if (idx >= 0) {
        StageGrid *L = D_0017A868;
        int ix = idx % L->columns, iz = idx / L->columns;

        v[0] = -((ix - L->columns * 0.5f) * L->width + L->width * 0.5f);
        v[1] = 0;
        v[2] = (iz - L->rows * 0.5f) * L->depth + L->depth * 0.5f;
        v[3] = 1.0f;
    } else {
        *(s128 *)v = ZeroPoint.q;
    }
    if (flag) {
        for (e = base, i = 0; i < n; i++, e++) {
            if (((GObj *)dldObj(&e->h))->type == _GameObject) {
                GObj *g = (GObj *)dldObj(&e->h);
                Ent *p = g->ents;

                for (m = g->n, j = 0; j < m; j++, p++) {
                    if (p->obj) {
                        char *c = GetLayoutClass(p->obj);
                        if (c)
                            *(int *)(c + 0x190) = 0;
                    }
                }
                p = g->ents;
                for (m2 = g->n, j2 = 0; j2 < m2; j2++, p++) {
                    int o = dldElem(&p->h);
                    if (p->obj) {
                        unloadObj(p->obj);
                        p->obj = 0;
                    }
                    if (o)
                        gStatSetGObjAdrs(o, 0);
                }
            }
            e->done = 0;
        }
    }
    for (e = base, k = 0; k < n; k++, e++)
        func_00026238(a0, (char *)e, v, 0, arg4);
    do {
        any = 0;
        for (e = base, l = 0; l < n; l++, e++)
            if (e->done == 0)
                any |= func_00026238(a0, (char *)e, (float *)&ZeroPoint, 1, arg4);
    } while (any);
}

/* Loads the stage data of part id (area and index packed), starts its stage and marks the part ready. The stage
   data is counted, so only the first part that uses it loads it. */
static void loadPartThread(int id)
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
    data = sheet != 0 ? (char *)((DldModule *)sheet)->data + stage * 20 : 0;
    if (++((StageData *)data)->cnt == 1) {
        sheetMgrLoadSegmentIndex(SH_StageDataDEFAULT, stage, &status);
        sheetMgrNopSegmentIndex(0);
        while ((unsigned int)(status - 0xDEAF) >= 2)
            scrRun();
        if (status != 0xDEB0)
            initstage(root, stage, area, index, 1, 0);
    }
    *(int *)(part + 4) = (*(int *)(part + 4) & ~3) | 5;
}

/* Releases one stage part: clears its busy flags and drops the stage data segment reference, unloading it when the
   count reaches zero. */
static void releasePartThread(int id)
{
    StageArea *sl = &D_0017A86C[(id >> 5) & 0x3FF];
    char *part = dldResolve(&sl->slot[0]) + ((id << 27) >> 27) * 0x3C;
    int idx;
    char *t;
    char *e;
    int status;

    *(int *)(part + 4) &= ~4;
    t = SH_StageDataDEFAULT != (char *)DldSysUndefSymbol ? SH_StageDataDEFAULT : 0;
    idx = (id >> 15) & 0x3FFF;
    e = t != 0 ? (char *)((DldModule *)t)->data + idx * 20 : 0;
    if (--((StageData *)e)->cnt == 0) {
        sheetMgrUnloadSegmentIndex(SH_StageDataDEFAULT, idx, &status);
        while ((unsigned int)(status - 0xDEAF) >= 2)
            scrRun();
    }
    *(int *)(part + 4) &= ~3;
}

/* Clears the loaded flag of the four segment references of part id in the current stage slot, then starts
   loadPartStageThread and sets the flag for each one whose segment is loaded. */
static void loadPartSegments(int id)
{
    int s = D_0017A874;
    int area = (id >> 5) & 0x3FF;
    StageArea *sl = D_0017A86C + area;
    char *part = dldResolve(&sl->slot[s]) + ((id << 27) >> 27) * 0x3C;
    SegRef *e = (SegRef *)(part + 0x14);
    char *g; void **gv; int z;
    int key = ((id >> 5) & 0x3FF) << 5;
    int i;

    /* Indexing e[i] through a per-iteration pointer, not walking e, sets the loop counter after the
       loadPartStageThread and B_00188730 addresses like the Original. */
    for (i = 0; i < 4; i++) {
        SegRef *f = &e[i];
        int n = stageIndex((StageData *)dldResolve(&f->ref));
        f->flags &= ~1;
        if (n >= 0 && backStageCheckLoadSeg(&f->ref)) {
            area = 0; z = area; gv = (void **)((g = ((char *)&gcGlobalVar)) + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(loadPartStageThread, (n << 15) | key, *gv, 0x1000, z, 1, z, z),
                B_00188730, 0, z);
            f->flags |= 1;
        }
    }
}

/* Clears the loaded flag of the four segment references of part id, starting unloadPartStageThread for
   each that had it set and resolves to stage data. The segments are {pad, ref, flags} words
   from part + 0x10 (stride 8): the handle address r advances as its own pointer while the
   words are read through h[i * 2], giving the Original's two loop registers (+0x14, +0x10).
   The flag clear reads through a pointer to the flag word, so gcc reloads it like the
   Original instead of reusing the tested value (found by the permuter), and the empty asm
   keeps r's setup ahead of the segment base. */
static void unloadPartSegments(int id)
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
    ASM_BARRIER("" : "+r"(r));
    for (i = 0; i < 4; i++, r += 2) {
        unsigned int *e = &h[i * 2];
        int n = stageIndex((StageData *)dldResolveV(e[1], r));
        if (n >= 0 && (e[2] & 1)) {
            area = 0; z = area; gv = (void **)((g = ((char *)&gcGlobalVar)) + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(unloadPartStageThread, (n << 15) | key, *gv, 0x1000, z, 1, z, z),
                B_00188730, 0, z);
        }
        f = &e[2];
        e[2] = *f & ~1;
    }
}

/* Starts loadPartStageThread for both stage data references of area (id >> 5) & 0x3FF. */
static void loadAreaStages(int id)
{
    int area = (id >> 5) & 0x3FF;
    char *g;
    unsigned int *h = D_0017A86C[area].ref;
    void **gv;
    int z;
    int key = area << 5;
    int i;

    ASM_BARRIER("" : "+r"(h));
    for (i = 1; i >= 0; i--, h++) {
        int n = stageIndex((StageData *)dldResolve(h));
        if (n >= 0) {
            area = 0;
            z = area;
            gv = (void **)((g = ((char *)&gcGlobalVar)) + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(loadPartStageThread, (n << 15) | key, *gv, 0x1000, z, 1, z, z),
                B_00188730, 0, z);
        }
    }
}

/* Starts unloadPartStageThread for both stage data references of area (id >> 5) & 0x3FF. */
static void unloadAreaStages(int id)
{
    int area = (id >> 5) & 0x3FF;
    char *g;
    unsigned int *h = D_0017A86C[area].ref;
    void **gv;
    int z;
    int key = area << 5;
    int i;

    ASM_BARRIER("" : "+r"(h));
    for (i = 1; i >= 0; i--, h++) {
        int n = stageIndex((StageData *)dldResolve(h));
        if (n >= 0) {
            area = 0;
            z = area;
            gv = (void **)((g = ((char *)&gcGlobalVar)) + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(unloadPartStageThread, (n << 15) | key, *gv, 0x1000, z, 1, z, z),
                B_00188730, 0, z);
        }
    }
}

/* Starts preloadStageThread for the stage part id links to, in the current stage slot. */
static void preloadPartStages(int id)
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
        ASM_BARRIER("" : "+r"(n));
        ASM_BARRIER("" : "+r"(n));
        if (n >= 0) {
            area = 0; z = area; gv = (void **)((g = ((char *)&gcGlobalVar)) + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(preloadStageThread, n, *gv, 0x1000, z, 1, z, z), B_00188730, 0,
                                      z);
        }
    }
}

/* Starts unloadPreloadedStageThread for the stage part id links to, in the current stage slot. */
static void unloadPreloadedPartStages(int id)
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
        ASM_BARRIER("" : "+r"(n));
        ASM_BARRIER("" : "+r"(n));
        if (n >= 0) {
            area = 0; z = area; gv = (void **)((g = ((char *)&gcGlobalVar)) + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(unloadPreloadedStageThread, n, *gv, 0x1000, z, 1, z, z),
                                      B_00188730, 0, z);
        }
    }
}

/* Starts loadPartStageThread for each of the three stage data references of part id in the current stage slot. */
static void loadPartStages(int id)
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
            area = 0; z = area; gv = (void **)((g = ((char *)&gcGlobalVar)) + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(loadPartStageThread, (n << 15) | key, *gv, 0x1000, z, 1, z, z),
                B_00188730, 0, z);
        }
    }
}

/* Starts unloadPartStageThread for each of the three stage data references of part id in the current stage slot. */
static void unloadPartStages(int id)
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
            area = 0; z = area; gv = (void **)((g = ((char *)&gcGlobalVar)) + 0x308);
            isysAddGroupWithLinkParam(createScriptObj(unloadPartStageThread, (n << 15) | key, *gv, 0x1000, z, 1, z, z),
                B_00188730, 0, z);
        }
    }
}

static int func_00027D78(int id)
{
    int k = D_0017A874;
    StageArea *sl = &D_0017A86C[(id >> 5) & 0x3FF];
    StagePart *p = (StagePart *)dldResolve(&sl->slot[k]);
    int i;

    p += (id << 27) >> 27;
    for (i = 0; i < 3; i++) {
        if (dldModule(&p->slot[i]) != 0 && dldModule(&p->slot[i]) == DldSysUndefSymbol)
            return 0;
    }
    return 1;
}

/* changeStageContext calls unloadPartStages and unloadPartSegments, both defined above. With them in the same
   file, gcc fills the third loop's empty-list exit with a plain bltz like the Original (bltzl when
   they are only declared). */
/* Waits for the stage lock, then reruns every area and part list under stage context id before restoring the
   previous context. */
static void changeStageContext(int id)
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
        loadPartSegments(v);
        loadPartStages(v);
    }
    for (i = 0; B_00188650[i] >= 0; i++)
        preloadPartStages(B_00188650[i]);
    scrRun();
    D_0017A874 = save;
    for (i = 0; B_00188668[i] >= 0; i++) {
        int v = B_00188668[i];
        unloadPartStages(v);
        unloadPartSegments(v);
    }
    for (i = 0; B_00188650[i] >= 0; i++)
        unloadPreloadedPartStages(B_00188650[i]);
    scrRun();
    D_0017A874 = id;
    D_0017A878 = 0;
    D_0017A870 = 1;
}

static int getPartIdAtCell(void *unused, int x, int z)
{
    StageGrid *s = D_0017A868;
    int nx, nz, area, part;

    if (z < 0)
        z = 0;
    if (x < 0)
        x = 0;
    nz = (int)(s->depth * (float)s->rows / (s->depth / (float)s->subRows)) - 1;
    if (z < nz)
        nz = z;
    nx = (int)(s->width * (float)s->columns / (s->width / (float)s->subColumns)) - 1;
    if (x < nx)
        nx = x;
    {
        int ax = nx / s->subColumns, px = nx % s->subColumns;
        int az = nz / s->subRows, pz = nz % s->subRows;

        area = az * s->columns + ax;
        part = pz * s->subColumns + px;
    }
    if (dldCount(&D_0017A86C[area].slot[D_0017A874]) != 0) {
        area <<= 5;
        area |= part & 0x1F;
        return (getstagenumber(area) << 15) | area;
    }
    return -1;
}

static int isPartLinked(int key, unsigned int *ref)
{
    unsigned int *it;
    char *base;
    int n, i;
    char *want;
    unsigned int *entry;
    int idx;
    int off;
    int col;

    { register unsigned int *r REGPIN("$2") = (unsigned int *)dldField(ref, 0x10); it = r; }
    if (it != 0) {
        off = 0xC;
        n = dldField(ref, off);
        idx = key;
        col = D_0017A874;
        { char *row = (char *)D_0017A86C + ((idx >> 5) & 0x3FF) * 0x9C;
          entry = (unsigned int *)skipHeader(col * 4 + row); }
        base = dldResolve(entry);
        idx = (idx << 27) >> 27;
        want = base + idx * 0x3C;
        i = n - 1;
        if (n != 0) {
            do {
                if (dldResolve(it) == want)
                    return 1;
                it++;
            } while (--i != -1);
        }
    }
    return 0;
}

/* Picks the stage areas to load around the camera: its own cell, then the neighbours on the side of the cell the
 * camera is in, and near the middle the neighbours already loaded (cur). Without an area under the camera the
 * request stays as it is. The areas they link to are added to the pending list.
 * The $6 pin puts the second test's row in place before its branch, and the $2 clobber keeps the first branch on ry
 * from being a likely one, both like the Original. */
static void requestPartsAtCamera(int *req, int *cur)
{
    float *cam = (float *)(gcGlobalVar.cameraPos);
    int x = (int)(D_0017A868->width * (float)D_0017A868->columns * 0.5f - cam[0]);
    int y = (int)(cam[2] + D_0017A868->depth * (float)D_0017A868->rows * 0.5f);
    int cw = (int)(D_0017A868->width / (float)D_0017A868->subColumns);
    int ch = (int)(D_0017A868->depth / (float)D_0017A868->subRows);
    int cx = x / cw, rx = x % cw;
    int cy = y / ch, ry = y % ch;
    int id = getPartIdAtCell(0, cx, cy);
    unsigned int *links;
    int n;
    int i, j;

    if (id < 0) {
        for (i = 0; cur[i] >= 0; i++)
            req[i] = cur[i];
        req[i] = -1;
        return;
    }
    links = &getPart(id, D_0017A874)->links;
    iosInitKPrintfContext(B_001886F0, (float)-getDrawScreenWidth() * 0.5f + 30.0f, 130.0f, 1.0f,
                          1.0f, 1.0f, 1.0f, 1, 0);
    for (i = 0; B_00188738[i] >= 0; i++)
        getFirstPart(B_00188738[i])->state &= ~2;
    D_0017A880 = 0;
    n = 0;
    if (addArea(req, 0, links, cx, cy))
        n = 1;
    if (rx < (cw >> 1) - (cw >> 6)) {
        int sx = cx - 1;

        if (addArea(req, n, links, sx, cy))
            n++;
        if (ry < (ch >> 1) - (ch >> 6)) {
            ASM_BARRIER("" : : : "$2");
            if (addArea(req, n, links, cx, cy - 1))
                n++;
            if (addArea(req, n, links, sx, cy - 1))
                n++;
        } else if (ry > (ch >> 1) + (ch >> 6)) {
            if (addArea(req, n, links, cx, cy + 1))
                n++;
            if (addArea(req, n, links, sx, cy + 1))
                n++;
        } else {
            if (hasArea(cur, cx, cy - 1)) {
                if (addArea(req, n, links, cx, cy - 1))
                    n++;
            } else {
                register int row REGPIN("$6");
                int below = cy + 1;
                int found = hasArea(cur, cx, below);

                row = below;
                if (found) {
                    if (addArea(req, n, links, cx, row))
                        n++;
                } else {
                    if (addArea(req, n, links, cx, cy - 1))
                        n++;
                }
            }
            if (hasArea(cur, sx, cy - 1)) {
                if (addArea(req, n, links, sx, cy - 1))
                    n++;
            } else if (hasArea(cur, sx, cy + 1)) {
                if (addArea(req, n, links, sx, cy + 1))
                    n++;
            } else {
                if (addArea(req, n, links, sx, cy - 1))
                    n++;
            }
        }
    } else if (rx > (cw >> 1) + (cw >> 6)) {
        int sx = cx + 1;

        if (addArea(req, n, links, sx, cy))
            n++;
        if (ry < (ch >> 1) - (ch >> 6)) {
            ASM_BARRIER("" : : : "$2");
            if (addArea(req, n, links, cx, cy - 1))
                n++;
            if (addArea(req, n, links, sx, cy - 1))
                n++;
        } else if (ry > (ch >> 1) + (ch >> 6)) {
            if (addArea(req, n, links, cx, cy + 1))
                n++;
            if (addArea(req, n, links, sx, cy + 1))
                n++;
        } else {
            if (hasArea(cur, cx, cy - 1)) {
                if (addArea(req, n, links, cx, cy - 1))
                    n++;
            } else {
                register int row REGPIN("$6");
                int below = cy + 1;
                int found = hasArea(cur, cx, below);

                row = below;
                if (found) {
                    if (addArea(req, n, links, cx, row))
                        n++;
                } else {
                    if (addArea(req, n, links, cx, cy - 1))
                        n++;
                }
            }
            if (hasArea(cur, sx, cy - 1)) {
                if (addArea(req, n, links, sx, cy - 1))
                    n++;
            } else if (hasArea(cur, sx, cy + 1)) {
                if (addArea(req, n, links, sx, cy + 1))
                    n++;
            } else {
                if (addArea(req, n, links, sx, cy - 1))
                    n++;
            }
        }
    } else {
        int side = -1;

        if (hasArea(cur, cx - 1, cy)) {
            if (addArea(req, n, links, cx - 1, cy))
                n++;
        } else if (hasArea(cur, cx + 1, cy)) {
            if (addArea(req, n, links, cx + 1, cy))
                n++;
            side = 1;
        } else {
            if (addArea(req, n, links, cx - 1, cy))
                n++;
        }
        if (ry < (ch >> 1) - (ch >> 6)) {
            ASM_BARRIER("" : : : "$2");
            if (addArea(req, n, links, cx, cy - 1))
                n++;
            if (addArea(req, n, links, cx + side, cy - 1))
                n++;
        } else if (ry > (ch >> 1) + (ch >> 6)) {
            if (addArea(req, n, links, cx, cy + 1))
                n++;
            if (addArea(req, n, links, cx + side, cy + 1))
                n++;
        } else {
            if (hasArea(cur, cx, cy - 1)) {
                if (addArea(req, n, links, cx, cy - 1))
                    n++;
            } else {
                register int row REGPIN("$6");
                int below = cy + 1;
                int found = hasArea(cur, cx, below);

                row = below;
                if (found) {
                    if (addArea(req, n, links, cx, row))
                        n++;
                } else {
                    if (addArea(req, n, links, cx, cy - 1))
                        n++;
                }
            }
            if (hasArea(cur, cx + side, cy - 1)) {
                if (addArea(req, n, links, cx + side, cy - 1))
                    n++;
            } else if (hasArea(cur, cx + side, cy + 1)) {
                if (addArea(req, n, links, cx + side, cy + 1))
                    n++;
            } else {
                if (addArea(req, n, links, cx + side, cy - 1))
                    n++;
            }
        }
    }
    req[n] = -1;
    for (i = 0; req[i] >= 0; i++) {
        unsigned int *ref;

        j = 0;
        ref = &PART_IN(req[i], D_0017A874)->links;
        if (dldResolve(ref) != 0) {
            for (; req[j] >= 0; j++) {
                if (i != j && isPartLinked(req[j], ref) && !isPending(B_00188738, D_0017A880, req[j]))
                    ADD_PENDING(req[j])
            }
        }
    }
    B_00188738[D_0017A880] = -1;
}

static void updatePartList(int *cur, int *req, void (*load)(int), void (*unload)(int), int first)
{
    int tmp[8];
    int n;
    int i, j;

    if (first) {
        unloadUnused(cur, req, unload);
    }
    n = 0;
    for (i = 0; req[i] >= 0; i++) {
        if (!listHas(cur, req[i]))
            tmp[n++] = req[i];
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (tmp[i] > tmp[j]) {
                int t = tmp[i];
                tmp[i] = tmp[j];
                tmp[j] = t;
            }
        }
    }
    for (i = 0; i < n; i++) {
        if (load != 0)
            load(tmp[i]);
    }
    if (!first) {
        unloadUnused(cur, req, unload);
    }
    {
        int *p = cur;
        int k;

        for (k = 0; k < 5; k++)
            *p++ = -1;
    }
    for (i = 0; i < 5; i++)
        cur[i] = req[i];
}

static void requestPreloadAtCamera(int *req, int *cur)
{
    float *cam = (float *)(gcGlobalVar.cameraPos);
    float w = D_0017A868->width * (float)D_0017A868->columns;
    int x = (int)(w * 0.5f - cam[0]);
    int y = (int)(cam[2] + D_0017A868->depth * (float)D_0017A868->rows * 0.5f);
    int n;
    int cw, ch;
    int cx, cy, rx, ry;
    int nx, ny;
    int v, a, ox, oy;

    x = clampPos(x, w);
    if (y >= 0) {
        float f = y;

        y = f;
        if (D_0017A868->depth * (float)D_0017A868->rows < f)
            y = D_0017A868->depth * (float)D_0017A868->rows - 1.0f;
    } else {
        y = 0;
    }
    n = 0;
    cw = (int)(D_0017A868->width / (float)D_0017A868->subColumns);
    ch = (int)(D_0017A868->depth / (float)D_0017A868->subRows);
    cx = x / cw;
    rx = x % cw;
    nx = cx;
    cy = y / ch;
    ry = y % ch;
    ny = cy;
    if (hasArea(cur, nx, ny)) {
        if (setReq(req, cx, cy))
            n = 1;
    } else {
        register int nx1 REGPIN("$2");
        register int b REGPIN("$5");

        ASM_BARRIER("" : : "r"(req), "r"(req));
        v = *req;
        a = (v >> 5) & 0x3FF;
        b = (v << 27) >> 27;
        nx1 = D_0017A868->columns;
        ox = (a % nx1) * D_0017A868->subColumns + b % D_0017A868->subColumns;
        oy = (a / nx1) * D_0017A868->subRows;
        oy += b / D_0017A868->subColumns;
        if (ox < 0) {
            if (setReq(req, cx, cy))
                n = 1;
        } else if (ABS(cx - ox) >= 2 || ABS(cy - oy) >= 2) {
            if (setReq(req, cx, cy))
                n = 1;
        } else {
            if (cx < ox && cw - 20 < rx)
                nx = cx + 1;
            else if (ox < cx)
                nx = cx - (rx < 20);
            if (cy < oy && ch - 20 < ry)
                ny = cy + 1;
            else if (oy < cy)
                ny = cy - (ry < 20);
            n = setReq(req, nx, ny) != 0;
        }
    }
    req[n] = -1;
}

static void stageManagerThread(void)
{
    LoadReq req;
    LoadReq req2;
    GroupEntry *e;
    int task;
    int n;

    initSlowManager();
    for (;;) {
        while (!CheckCamFinalizerReady() || !D_0017A870)
            scrRun();
        if (D_0017A868 && D_0017A86C) {
            for (;;) {
                e = isysGroupForFirst(B_00188730, 0);
                n = 0;
                task = 0;
                while (e) {
                    task = e->task;
                    e = isysGroupForNext(e, 0);
                    n++;
                }
                if (task)
                    isysGroupForExit(task, 0);
                if (n <= 0)
                    break;
                requestPartsAtCamera((int *)&req, B_00188668);
                scrRun();
            }
            requestPartsAtCamera((int *)&req, B_00188668);
            updatePartList(B_00188668, (int *)&req, loadPart, unloadPart, 1);
            requestPreloadAtCamera((int *)&req2, B_00188650);
            updatePartList(B_00188650, (int *)&req2, preloadPartStages, unloadPreloadedPartStages, 0);
        }
        scrRun();
    }
}

int GetStageContext(StageContext *c)
{
    float *pos;

    strcpy(c->name, "--");
    c->center.q = ZeroPoint.q;
    if (D_0017A868 != 0 && D_0017A86C != 0) {
        pos = c->position->f;
        c->offsetX = D_0017A868->width * D_0017A868->columns * 0.5f - pos[0];
        c->offsetZ = pos[2] + D_0017A868->depth * D_0017A868->rows * 0.5f;
        c->width = D_0017A868->width;
        c->depth = D_0017A868->depth;
        c->x = c->offsetX / c->width;
        c->z = c->offsetZ / c->depth;
        c->x = c->x < 0 ? 0 : c->x;
        c->z = c->z < 0 ? 0 : c->z;
        c->x = c->x < D_0017A868->columns - 1 ? c->x : D_0017A868->columns - 1;
        c->z = c->z < D_0017A868->rows - 1 ? c->z : D_0017A868->rows - 1;
        c->center.f[0] = D_0017A868->width * D_0017A868->columns * 0.5f
            - (c->x * D_0017A868->width + D_0017A868->width * 0.5f);
        c->center.f[2] = (c->z * D_0017A868->depth + D_0017A868->depth * 0.5f)
            - D_0017A868->depth * D_0017A868->rows * 0.5f;
        c->area = c->z * D_0017A868->columns + c->x;
        c->part = (c->center.f[2] < pos[2] ? 2 : 0) + (pos[0] < c->center.f[0]);
        iosSPrintf(c->name, "%c%d", c->x + 'A', c->z);
        return 1;
    }
    return 0;
}

int StageManagerCheckAreaExist(float *pos)
{
    StageGrid *g;
    StageArea *sl;
    float fx, fz;
    int ix, iz, sub, sx, sz;
    char *part;
    unsigned int v;
    int ret;

    if ((g = D_0017A868) == 0)
        goto one;
    if ((sl = D_0017A86C) == 0)
        goto one;
    fx = g->width * g->columns * 0.5f - pos[0];
    fz = pos[2] + g->depth * g->rows * 0.5f;
    ix = fx / g->width;
    iz = fz / g->depth;
    if (ix < 0 || iz < 0 || ix >= g->columns || iz >= g->rows)
        return 0;
    sx = (fx - ix * g->width) / (g->width / g->subColumns);
    sz = (fz - iz * g->depth) / (g->depth / g->subRows);
    sub = sz * g->subColumns + sx;
    ret = 0;
    if (D_0017A878 == 0) {
        part = dldResolve(&sl[iz * g->columns + ix].slot[0]);
        if (part != 0) {
            unsigned int w = *(unsigned int *)(part + sub * 0x3C + 4);
            v = ((w >> 2) & 1) | (w & 2);
        } else {
            v = 0;
        }
        if (v == 0)
            goto out;
    }
    ret = 1;
out:
    return ret;
one:
    return 1;
}

/* Restarts every part in the B_00188668 list (waiting for each to settle), starts the
   B_00188650 parts, then clears all three lists. It shares this file with its callee
   unloadPreloadedPartStages: with the callee defined earlier in the same file, gcc fills the
   empty-list exit before the unloadPreloadedPartStages loop with a plain bltz like the Original,
   instead of bltzl. */
static void unloadAllParts(void)
{
    int i;
    int id;

    for (i = 0; B_00188668[i] >= 0; i++) {
        id = B_00188668[i];
        unloadPartStages(id);
        unloadPartSegments(id);
        {
            GcGlobalVar *g = &gcGlobalVar;
            void *p = g->ptn;
            isysAddGroupWithLinkParam(createScriptObj(releasePartThread, id, p, 0x1000, 0, 1, 0, 0), B_00188730, 0, 0);
        }
        unloadAreaStages(id);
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
        unloadPreloadedPartStages(B_00188650[i]);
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

static void setupWorldLayout(int idx, int arg)
{
    int status;
    char *stages;
    char *entry;
    unsigned int *h;
    int off;
    int *sym;
    int *area;
    char **stage = (char **)&D_0017A868;

    D_0017A870 = 0;
    ResetCamFinalizer();
    if (*stage != 0)
        unloadAllParts();
    *stage = 0;
    D_0017A86C = 0;
    if (idx >= 0) {
        stages = SH_StageDataDEFAULT != (char *)DldSysUndefSymbol ? SH_StageDataDEFAULT : 0;
        entry = stages != 0 ? (char *)((DldModule *)stages)->data + idx * 20 : 0;
        h = (unsigned int *)(entry + 8);
        off = *h & 0x3FFFF;
        sym = off != 0 ? *(int **)((char *)h - off) : 0;
        *stage = (sym != 0 && sym != DldSysUndefSymbol) ? (char *)sym[4] : 0;
        if (D_0017A868 != 0) {
            area = (int *)&D_0017A86C;
            h = (unsigned int *)((char *)D_0017A868 + 0x30);
            off = *h & 0x3FFFF;
            sym = off != 0 ? *(int **)((char *)h - off) : 0;
            *area = (sym != 0 && sym != DldSysUndefSymbol) ? sym[4] : 0;
        }
    }
    D_0017A878 = 0;
    D_0017A87C = arg;
    D_0017A874 = arg;
    D_0017A870 = 1;
    status = 0;
    scrRun();
    sheetMgrAllReqWait(&status);
    while ((unsigned int)(status - 0xDEAF) >= 2)
        scrRun();
}

int stagemanager_checkstageAlreadyLoadRequestedByStrptr(unsigned int *h)
{
    return stageData(stageNum(h))->cnt;
}

EE_LONG stagemanager_loadstageByStrptrWithTargetObjectAreaCenter(unsigned int *reference, void *target)
{
    char context[0x40] __attribute__((aligned(16)));
    char *layout = GetLayoutClass(target);
    int stage = stageNum(reference);
    int area;
    *(char **)(context + 4) = layout;
    GetStageContext((StageContext *)context);
    area = D_0017A868 && D_0017A86C ? *(int *)(context + 0x20) : -1;
    return (int)createScriptObj(loadStageCoreThread, (stage << 16) | area,
        (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
}

int GetStageContextByPos(StageContext *context, const float *position)
{
    context->position = (Vec4 *)position;
    GetStageContext(context);
    if (D_0017A868 != 0 && D_0017A86C != 0) {
        return context->area;
    }
    return -1;
}

int GetWorldLayoutSheetSegHeader(void)
{
    return D_0017A884;
}

StageData *gcGetStageData(int i)
{
    StageDataList *l = DldSysUndefSymbol == (int *)SH_StageDataDEFAULT ? 0 : (StageDataList *)SH_StageDataDEFAULT;
    if (l != 0)
        return &l->list[i];
    return 0;
}

int gcGetNbStages(void)
{
    StageDataList *s = DldSysUndefSymbol == (int *)SH_StageDataDEFAULT ? 0 : (StageDataList *)SH_StageDataDEFAULT;

    if (s) {
        return s->nbStages;
    }
    return 0;
}

void *CreateStageManager(int arg)
{
    D_0017A868 = 0;
    D_0017A86C = 0;
    fillNeg(B_00188668, -1);
    fillNeg(B_00188650, -1);
    fillNeg(B_00188738, -1);
    isysInitGroup(B_00188730);
    setupWorldLayout(-1, 0);
    return gcCreateScriptObj((void *)stageManagerThread, 0, rootPtn, 0x1800, 0, arg, RO_0017CE30);
}

void SetupStageManager(int a)
{
    setupWorldLayout(a, 0);
}

void SetupStageManagerWithVariationId(int idx, int arg)
{
    setupWorldLayout(idx, arg);
}

int CheckStageManagerLoadArea(int x, int z, int k)
{
    AreaStage *s;
    unsigned int f;

    if (D_0017A868 != 0 && D_0017A86C != 0) {
        s = (AreaStage *)dldResolve(&D_0017A86C[z * D_0017A868->columns + x].slot[0]);
        if (s != 0) {
            f = s[k].flags;
            return ((f >> 2) & 1) | (f & 2);
        }
    }
    return 0;
}

void GetStageCenter(s128 *center, const float *position)
{
    StageContext context;

    context.position = (Vec4 *)position;
    GetStageContext(&context);
    *center = context.center.q;
}

void GetStageName(char *name)
{
    StageContext context;
    context.position = (Vec4 *)(gcGlobalVar.cameraPos);
    GetStageContext(&context);
    strcpy(name, context.name);
}

int GetStageAreaNumber(void)
{
    StageContext context;
    int result;
    context.position = (Vec4 *)(gcGlobalVar.cameraPos);
    GetStageContext(&context);
    result = -1;
    if (D_0017A868 != 0 && D_0017A86C != 0) {
        result = *(volatile int *)&context.area;
    }
    return result;
}

int GetStageAreaNumberByPos(const float *position)
{
    StageContext context;
    context.position = (Vec4 *)position;
    GetStageContext(&context);
    if (D_0017A868 != 0 && D_0017A86C != 0) {
        return context.area;
    }
    return -1;
}

int GetStageNumberByPos(void)
{
    StageContext context;
    context.position = (Vec4 *)(gcGlobalVar.cameraPos);
    GetStageContext(&context);
    if (D_0017A868 != 0 && D_0017A86C != 0) {
        return getstagenumber(
            (getstagenumber((context.area << 5) | (context.part & 0x1F)) << 15)
            | ((context.area << 5) | (context.part & 0x1F)));
    }
    return -1;
}

void SetStageManagerAreaPreload(int index)
{
    Vec4 position;
    StageGrid *grid;
    int column;
    PauseCamFinalizer(1);
    grid = D_0017A868;
    column = index % grid->columns;
    index /= grid->columns;
    position.f[0] = -(((float)column - (float)grid->columns * 0.5f) * grid->width + grid->width * 0.5f);
    position.f[1] = 0;
    position.f[2] = ((float)index - (float)grid->rows * 0.5f) * grid->depth + grid->depth * 0.5f;
    position.f[3] = 1;
    SetCamFinalizerGeometry(&position, &ZUnitVector);
}

void SetStageManagerAreaPreloadWithAreaOffset(int index, Vec4 *offset)
{
    Vec4 position;
    StageGrid *grid;
    int column;
    PauseCamFinalizer(1);
    grid = D_0017A868;
    column = index % grid->columns;
    index /= grid->columns;
    position.f[0] = -(((float)column - (float)grid->columns * 0.5f) * grid->width + grid->width * 0.5f);
    position.f[1] = 0;
    position.f[2] = ((float)index - (float)grid->rows * 0.5f) * grid->depth + grid->depth * 0.5f;
    position.f[3] = 1;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&position);
        EeReg o1 = EE_REG(offset);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&position), "r"(offset) : "memory");
#endif
    SetCamFinalizerGeometry(&position, &ZUnitVector);
}

void *stagemanager_createsubthread(void *a, void *b, int link)
{
    void *o = createScriptObj(a, b, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
    if (link != 0)
        isysAddGroupWithLinkParam(o, B_00188730, 0, 0);
    return o;
}

void stagemanager_loadstage(int a, int b)
{
    void *o = createScriptObj(loadStageCoreThread, (a << 16) | b, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
    o = 0;
}

void stagemanager_unloadstage(int s)
{
    void *o = createScriptObj(unloadStageCoreThread, s, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
    o = 0;
}

int stagemanager_getStageNumberWithStageDataStrptr(unsigned int *h)
{
    StageData *p = (StageData *)dldResolve(h);

    if (p != 0) {
        int *sh = DldSysUndefSymbol != (int *)SH_StageDataDEFAULT ? (int *)SH_StageDataDEFAULT : 0;
        StageData *base = 0;

        if (sh != 0)
            base = (StageData *)sh[4];
        return p - base;
    }
    return -1;
}

void stagemanager_loadstagecore(void *a, int n, int c, int d)
{
    StageData *s = stageData(n);
    int st;

    if (++s->cnt == 1) {
        sheetMgrLoadSegmentIndex(SH_StageDataDEFAULT, n, &st);
        sheetMgrNopSegmentIndex(0);
        while ((unsigned int)(st - 0xDEAF) >= 2)
            scrRun();
        if (st != 0xDEB0)
            initstage(a, n, c, -1, d, 0);
    }
}

void stagemanager_unloadstagecore(int n)
{
    StageData *d = stageData(n);
    int st;

    if (--d->cnt != 0)
        return;
    sheetMgrUnloadSegmentIndex(SH_StageDataDEFAULT, n, &st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        scrRun();
}

int stagemanager_GetStageAlignParam(void)
{
    return (int)D_0017A868;
}

int GetStageNumberNumber(void)
{
    StageContext context;
    int result;
    context.position = (Vec4 *)(gcGlobalVar.cameraPos);
    GetStageContext(&context);
    result = -1;
    if (D_0017A868 != 0 && D_0017A86C != 0) {
        result = getstagenumber(
            (getstagenumber((context.area << 5) | (context.part & 0x1F)) << 15)
            | ((context.area << 5) | (context.part & 0x1F)));
    }
    return result;
}

void stagemanager_refleshCurrentArea(void)
{
    int i;

    for (i = 0; B_00188668[i] >= 0; i++) {
        /* Taking gcGlobalVar inside the loop keeps its full address in a
           saved register instead of folding 0x308 into the load. */
        GcGlobalVar *g = &gcGlobalVar;
        isysAddGroupWithLinkParam(
            createScriptObj(reloadPartSegmentsThread, B_00188668[i], (int)g->ptn, 0x1000, 0, 1, 0, 0),
            B_00188730, 0, 0);
    }
}

int stagemanager_restartstagecore(int a, int b, int c, int d)
{
    return initstage((void *)a, b, c, -1, d, 1);
}

void stagemanager_getCenterFromAreaId(float *out, int id)
{
    StageGrid *s = D_0017A868;
    int x = id % s->columns;
    int z = id / s->columns;

    out[0] = -(((float)x - (float)s->columns * 0.5f) * s->width + s->width * 0.5f);
    *(int *)&out[1] = 0;
    out[2] = ((float)z - (float)D_0017A868->rows * 0.5f) * D_0017A868->depth + D_0017A868->depth * 0.5f;
    out[3] = 1.0f;
}

int stagemanager_getNbWorldLayoutDatas(void) {
    if ((D_0017A868 != 0) && (D_0017A86C != 0)) {
        return D_0017A868->columns * D_0017A868->rows;
    }
    return 0;
}

int stagemanager_checkstageAlreadyLoadRequested(int i)
{
    StageDataList *l = DldSysUndefSymbol == (int *)SH_StageDataDEFAULT ? 0 : (StageDataList *)SH_StageDataDEFAULT;
    StageData *s = l != 0 ? &l->list[i] : 0;
    return s->cnt;
}

int stagemanager_checkstageAlreadyLoaded(int a, int b, int c, int d)
{
    return sheetMgrChkStageIndexResolve(a);
}

EE_LONG stagemanager_checkstageAlreadyLoadedByStrptr(unsigned int *h)
{
    return sheetMgrChkStageIndexResolve(stageNum(h));
}

int stagemanager_checkstageAlreadyLoadedByStageData(StageData *s)
{
    char *d = (char *)DldSysUndefSymbol == SH_StageDataDEFAULT ? 0 : SH_StageDataDEFAULT;
    StageData *base = d != 0 ? (StageData *)((DldModule *)d)->data : 0;
    int r = sheetMgrChkStageIndexResolve(s - base);
    s = 0;
    return r;
}

EE_LONG stagemanager_unloadstageByStrptr(unsigned int *h)
{
    return (int)createScriptObj(unloadStageCoreThread, stageNum(h), (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
}

void stagemanager_changeSegmentVariation(int stage)
{
    int *cur = &D_0017A87C;

    if (*cur != stage) {
        isysAddGroupWithLinkParam(createScriptObj(changeStageContext, stage,
            (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0),
            B_00188730, 0, 0);
        *cur = stage;
    }
}

int stagemanager_getSegmentVariation(void)
{
    return D_0017A87C;
}

void FlushStageManager(int stage)
{
    int *cur = &D_0017A87C;

    if (*cur != stage) {
        isysAddGroupWithLinkParam(createScriptObj(changeStageContext, stage,
            (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0),
            B_00188730, 0, 0);
        *cur = stage;
    }
}

int stagemanager_loadstage_nowait_norefcount(int a, int b, int c, int d)
{
    return sheetMgrLoadSegmentIndex((int)SH_StageDataDEFAULT, a, 0, d);
}

void stagemanager_unloadstageByStrptr_nowait_norefcount(unsigned int *h)
{
    int n = stageNum(h);

    sheetMgrUnloadSegmentIndex(SH_StageDataDEFAULT, n, 0);
}

int getWorldLayoutHead(void)
{
    return (int)D_0017A86C;
}

void initStageLayout(void)
{

}

void deleteStageLayout(void)
{

}

void initWorldLayout(int arg0)
{
    D_0017A884 = arg0;
}

void deleteWorldLayout(void)
{
    D_0017A884 = 0;
}

void initGameObject(char *g)
{
    int n = ((DldModule *)g)->count;
    GObjEnt *e = (GObjEnt *)((DldModule *)g)->data;
    int i;

    for (i = 0; i < n; i++, e++) {
        char *p = dldResolve(&e->h);

        e->obj = 0;
        if (p != 0)
            gStatSetGObjAdrs((int)p, (int)e);
    }
}

void deleteGameObject(char *g)
{
    int n = ((DldModule *)g)->count;
    GObjEnt *e = (GObjEnt *)((DldModule *)g)->data;
    int i;

    for (i = 0; i < n; i++, e++) {
        char *p = dldResolve(&e->h);

        if (e->obj != 0) {
            unloadObj((int)e->obj);
            e->obj = 0;
        }
        if (p != 0)
            gStatSetGObjAdrs((int)p, 0);
    }
}

/* Counts one more use of a stage data segment; the first use loads it and sets up the stage. */
static inline void loadStage(int idx, int area, int part)
{
    char *ptn = rootPtn;
    StageData *s = stageData(idx);
    int status;

    if (++s->cnt == 1) {
        sheetMgrLoadSegmentIndex(SH_StageDataDEFAULT, idx, &status);
        sheetMgrNopSegmentIndex(0);
        while ((unsigned int)(status - 0xDEAF) >= 2)
            scrRun();
        if (status != 0xDEB0)
            initstage(ptn, idx, area, part, 1, 0);
    }
}

/* Counts one use less; the last one unloads the segment. */
static inline void unloadStage(int idx)
{
    int status;
    StageData *s = stageData(idx);

    if (--s->cnt == 0) {
        sheetMgrUnloadSegmentIndex(SH_StageDataDEFAULT, idx, &status);
        while ((unsigned int)(status - 0xDEAF) >= 2)
            scrRun();
    }
}

static void preloadStageThread(int idx)
{
    loadStage(idx, -1, -1);
}

static void unloadPreloadedStageThread(int idx)
{
    unloadStage(idx);
}

static void loadPartStageThread(int id)
{
    loadStage((id >> 15) & 0x3FFF, (id >> 5) & 0x3FF, (id << 27) >> 27);
}

static void unloadPartStageThread(int id)
{
    unloadStage((id >> 15) & 0x3FFF);
}

static void reloadPartSegmentsThread(int handle)
{
    unloadPartSegments(handle);
    loadPartSegments(handle);
}

static void loadPart(int handle)
{
    void *object;

    loadAreaStages(handle);
    object = createScriptObj(loadPartThread, handle, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
    isysAddGroupWithLinkParam(object, B_00188730, 0, 0);
    loadPartSegments(handle);
    loadPartStages(handle);
}

static void unloadPart(int handle)
{
    void *object;

    unloadPartStages(handle);
    unloadPartSegments(handle);
    object = createScriptObj(releasePartThread, handle, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
    isysAddGroupWithLinkParam(object, B_00188730, 0, 0);
    unloadAreaStages(handle);
}

static void loadStageCoreThread(int packed)
{
    loadStage(packed >> 16, packed & 0xFFFF, -1);
}

static void unloadStageCoreThread(int stage)
{
    unloadStage(stage);
}
