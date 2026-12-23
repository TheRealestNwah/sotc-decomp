#include "port.h"
#include "common.h"
#include "manager/sheetmgr.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

/* The sheet manager: loads and unloads sheets (XFF modules holding game
 * data) on its own thread, from requests the sheetMgr* functions queue.
 * Needs -fno-strict-aliasing (config/ee_cflags.json): the Original reloads
 * fields after stores through other types. */

extern Ptn rootPtn;
extern SheetXffHeader *DldSysUndefSymbol;
extern int sheetFsLanguageCode;
extern int D_00139F0C;
extern SheetHeaderObj **D_00139F10;
extern SheetHeaderObj *D_00139F14;
extern Sheet *D_00139F18;
extern int D_00139F1C;
extern int D_00139F20;
extern SheetReq *D_00139F24;
extern int D_00139F28;
extern int D_00139F2C;
extern int ischedExecSubThread;
extern int B_00151840;
extern Sheet *B_00151844;
extern Sheet *B_00151848;
extern Sheet *B_0015184C;
extern Sheet *B_00151850;
extern Sheet *B_00151854;
extern int B_00151860;
extern SheetReq B_00151868[0x140];
extern SheetReqQueue B_00155468;
extern SheetReqQueue B_00155470[5];
extern SheetReq *B_00155478;
extern int B_00155498;
extern char B_001554A0[];
extern SkipInfo B_0015D4A0;
extern unsigned char *B_0015D4A8;
extern int B_0015D4AC;
extern StageSegDef _StageSegDef;

extern EE_LONG iosGetTCount(void);
extern void iosGetSecondFromTCount(EE_LONG);
#ifdef TARGET_PC
#define iosGetSecondFromTCount(a0) ((float (*)(long long))iosGetSecondFromTCount)(a0)
#endif
extern int iosCreateSema(int, int, int);
extern int iosCreateThread(void *, void *, int, int, int);
extern void iosStartThread(int, int);
extern int iosSleepThread(void);
extern void iosWakeupThread(int);
extern int iosGetISchedulerExecCnt(void);
extern void iosAddISchedulerTaskList(void *, int);
extern void iosJumpRecoverPoint(const char *, ...);
extern void *iosMallocAlign(Ptn *, int, int);
extern void waitVscheduler(void);
extern int WaitSema(int);
extern int SignalSema(int);
extern void *memset(void *, int, unsigned int);
extern void *_isysCreateObj(Ptn *, int, int, int, int, int);
extern int isysGetXffWorkSize(void *);
extern void isysInitModuleObjExisted(void *, void *, int, int, int, Ptn *);
extern int isysDisposeModuleObjRelocationElement(void *);
extern void isysRelocateModuleObj(void *, int);
extern int isysSearchSymbol(void *, int);
extern int isysGetModuleObjMallocSize(void *);
extern void isysFlushModuleObj(Sheet *);
extern int isysResolveOneModuleObj(SheetHeaderObj *);
extern void isysResolveAllProgramModule(void);
extern void isysResolveAllModuleObjHasUndefSymbol(void);
extern void isysInitGroup(int *);
extern Sheet **isysGroupForFirst(int *, int);
extern Sheet **isysGroupForNext(Sheet **, int);
extern void isysGroupForExit(Sheet *, int);
extern void isysAddGroupWithLinkParam(Sheet *, int *, int, int);
extern void isysDeleteGroupAllObj(int *);
extern void isysRequestDeleteObj(Sheet *);
extern void AddObjectManagerSheetWorkSize(int);
extern void sheetfileInit(void);
extern void sheetFileLoadBootData(Ptn *, void *, void *, void *);
extern void sheetFileLoadRootSegment(Ptn *, void *);
extern void sheetFileLoadSegmentIndex(int, int, Ptn *, void *);
extern void sheetFileLoadMap(int, int, int, int, int, Ptn *, void *);
extern void sheetFileLoadStageTex(int, Ptn *, void *);
extern StageDef *sheetFsGetStageTexSegTexSegDef(void);
extern void sheetFsSetStageTexSegTexSegDef(int, Sheet *);
extern void sheetFsExistTexSegIndexCallBack(void *);
extern int sheetFsGetStageTexSegIndex(int, int);
extern int sheetFsAddStageTexSegIndex(int);
extern int sheetFsDecStageTexSegIndex(int);
extern void sheetFsLoadAdpcmInt(int, int, int, int, int, int, Ptn *);
extern void sheetFsLoadDirectFile(int, int, int, int, Ptn *);
extern int sheetFsSrhSpecialFs(int);
extern void sheetFsSetSpecialFs(int, int);
extern void sheetFileUnloadCallBack(Sheet *);
static void func_000E4BB0(Sheet *);

/* Messages, in the Original's .rodata order. */
static const char RO_00141BA0[] = "freeDecodeSheetDataObj:sdobj not found\n";
static const char RO_00141BC8[] = "sheetMgrSearchSheetDataObj" "sheet header %s not found";
static const char RO_00141C00[] =
    "sheetmgr: %s:%s\262\362\267\350\275\320\315\350\244\312\244\244\264\330\277\364 hash = %d\244\254\244\242\244\352\244\336\244\267\244\277\nsheetmgr: \245\327\245\354\245\323\245\345\241\274\264\304\266\255\244\316\277\315\244\317\244\271\244\337\244\336\244\273\244\363\244\254nicoupd\244\267\244\306\244\257\244\300\244\265\244\244\241\243\244\275\244\354\244\307\244\342\274\243\244\351\244\312\244\244\276\354\271\347\244\317\nsheetmgr: nico\267\257\244\316\245\327\245\355\245\260\245\351\245\340\244\254\270\305\244\244\244\316\244\307make nico\270\345\241\242nicoupd\244\252\264\352\244\244\244\267\244\336\244\271";
static const char RO_00141CD8[] = "segLoadCallBackSheetDataRead" "sheet header %d not found";
static const char RO_00141D10[] = "getSheetMgrReqEmpty: req over\n";
static const char RO_00141D30[] = "sheetManager: op error\n";

static void func_000E2A40(SheetXffHeader *seg, int depth, Sheet **table);
static void func_000E47A0(Sheet *s);
static void T_000E47C0(void *xff, int index);
static void func_000E4800(void *xff, int index, int count);
static Sheet *func_000E48A0(void *xff, int arg, int index);
static Sheet *func_000E4990(void *xff, int arg, int id);
static Sheet *func_000E4A90(void *xff, int arg, int index);

void sheetMgrResolve(int all)
{
    Sheet *s = D_00139F18;
    SheetHeaderObj *m;

    if (s != 0) {
        do {
            int i;
            int unresolved = 0;
            Sheet *next = s->next;
            SheetXffHeader *t = s->hdr;
            SheetImport *entries = t->imp;
            EE_LONG start = iosGetTCount();

            for (i = 0; i < t->nimp; i++) {
                SheetImport *e = &entries[i];
                if (e->id != 0 && (e->f.lang == 0 || e->f.lang == sheetFsLanguageCode)) {
                    if (isysSearchSymbol(e, e->id) == 0) {
                        e->addr = DldSysUndefSymbol;
                        unresolved++;
                        if (!s->f.locked && !e->f.weak)
#ifdef TARGET_PC
                            {
                                __builtin_trap(); /* break 0 */
                            }
#else
                            __asm__ __volatile__("break 0");
#endif
                    } else if (s->f.locked || e->f.weak) {
                        int found = 0;
                        Sheet *g = 0;
                        int *head = &e->addr->sheet->group;
                        Sheet **n = isysGroupForFirst(head, 0);

                        while (n != 0) {
                            g = *n;
                            if (s == g) {
                                found = 1;
                                break;
                            }
                            n = isysGroupForNext(n, 0);
                        }
                        if (g != 0)
                            isysGroupForExit(g, 0);
                        if (found == 0)
                            isysAddGroupWithLinkParam(s, head, 0, 0);
                    }
                }
            }
            if (unresolved == 0 && s->prev != 0) {
                if (D_00139F18 != s) {
                    Sheet *nx = s->next;
                    s->prev->next = nx;
                    if (nx != 0)
                        s->next->prev = s->prev;
                } else {
                    Sheet *nx = s->next;
                    D_00139F18 = nx;
                    if (nx != 0)
                        nx->prev = (Sheet *)-1;
                }
                s->next = 0;
                s->prev = 0;
            }
            s = next;
            iosGetSecondFromTCount(iosGetTCount() - start);
        } while (s != 0);
    }
    m = D_00139F14;
    while (m != 0) {
        SheetHeaderObj *nm = m->next;
        if (isysResolveOneModuleObj(m) == 0 && m->prev != 0) {
            if (D_00139F14 != m) {
                SheetHeaderObj *nx = m->next;
                m->prev->next = nx;
                if (nx != 0)
                    m->next->prev = m->prev;
            } else {
                SheetHeaderObj *nx = m->next;
                D_00139F14 = nx;
                if (nx != 0)
                    nx->prev = (SheetHeaderObj *)-1;
            }
            m->next = 0;
            m->prev = 0;
        }
        m = nm;
    }
    if (all != 0)
        isysResolveAllProgramModule();
}

static SheetHeaderObj *func_000E21D0(int id, void *xff)
{
    SheetHeaderObj *o = (SheetHeaderObj *)_isysCreateObj(&rootPtn, 4, 0x4C, isysGetXffWorkSize(xff), 0, 8);
    SheetXffHeader *h;
    int i;

    o->id = id;
    o->head = 0;
    isysInitModuleObjExisted(o, xff, 1, 1, 1, &rootPtn);
    isysDisposeModuleObjRelocationElement(o);
    if (o->prev == 0) {
        *(int *)&o->prev = -1;
        if ((o->next = D_00139F14) != 0)
            D_00139F14->prev = o;
        D_00139F14 = o;
    }
    h = *(SheetXffHeader **)((char *)o + 0x20);
    o->hdr = h;
    isysSearchSymbol(&h->id, h->id);
    isysSearchSymbol((int *)&h->unload, (int)h->unload);
    for (i = 0; i < h->nimp; i++) {
        SheetImport *e = &h->imp[i];
        isysSearchSymbol(&e->id, e->id);
        isysSearchSymbol((int *)&e->flags, e->flags);
    }
    *(SheetHeaderObj **)((char *)o->hdr + 0x2C) = o;
    AddObjectManagerSheetWorkSize((**(int **)(*(char **)o - 4) & 0xFFFFFF) * 4);
    AddObjectManagerSheetWorkSize(isysGetModuleObjMallocSize(o));
    return o;
}

/* Unloads a sheet: unlinks it from the pending list, queues the sheets of its group and
 * points their imports from it at DldSysUndefSymbol, then unlinks it from its manager and
 * frees its work size. */
static void func_000E2358(Sheet *s)
{
    Sheet *prev;
    Sheet *o;
    Sheet **it;
    Sheet *p;
    SheetHeaderObj *mgr;

    if (s->prev != 0) {
        if (D_00139F18 != s) {
            if ((s->prev->next = s->next) != 0)
                s->next->prev = s->prev;
        } else {
            Sheet *n = s->next;
            D_00139F18 = n;
            if (n != 0)
                n->prev = (Sheet *)-1;
        }
        s->next = 0;
        s->prev = 0;
    }
    s->prev = (Sheet *)-1;
    o = 0;
    for (it = isysGroupForFirst(&s->group, 0); it != 0; it = isysGroupForNext(it, 0)) {
        SheetXffHeader *h;
        SheetImport *im;
        int n;
        int id;
        int j;

        o = *it;
        if (o->prev == 0) {
            o->prev = (Sheet *)-1;
            if ((o->next = D_00139F18) != 0)
                D_00139F18->prev = o;
            D_00139F18 = o;
        }
        h = o->hdr;
        n = h->nimp;
        id = s->hdr->id;
        im = h->imp;
        for (j = 0; j < n; j++) {
            if (im[j].id == id)
                im[j].addr = DldSysUndefSymbol;
        }
    }
    if (o != 0)
        isysGroupForExit(o, 0);
    isysDeleteGroupAllObj(&s->group);
    prev = 0;
    mgr = s->parent;
    for (p = mgr->head; p != 0 && s != p; p = p->mgrNext)
        prev = p;
    if (p == 0)
        iosJumpRecoverPoint(RO_00141BA0);
    if (prev != 0)
        prev->mgrNext = s->mgrNext;
    else
        mgr->head = s->mgrNext;
    AddObjectManagerSheetWorkSize(-((*s->code[-1] & 0xFFFFFF) << 2));
    AddObjectManagerSheetWorkSize(-isysGetModuleObjMallocSize(s));
    isysFlushModuleObj(s);
}

typedef struct { char pad0[0x14]; Sheet *sheet; } ImpObj;

/* Drops a reference to sheet s and to every sheet it imports from (skipping
 * imports for another language, weak imports and locked sheets), calling
 * release on each one whose count reaches 0. */
static void func_000E2568(Sheet *s, void (*release)(Sheet *))
{
    SheetXffHeader *h;
    int i;

    h = s->hdr;
    s->f.refs--;
    if (s->f.refs == 0)
        release(s);
    for (i = 0; i < h->nimp; i++) {
        SheetImport *e = &h->imp[i];
        SheetXffHeader *o;
        Sheet *t;

        if (e->f.lang != 0 && e->f.lang != sheetFsLanguageCode)
            continue;
        if (e->addr == 0 || e->addr == DldSysUndefSymbol)
            o = 0;
        else
            o = e->addr;
        if (o == 0)
            continue;
        if (e->f.weak)
            continue;
        t = o->sheet;
        if (t->f.locked)
            continue;
        t->f.refs--;
        if (t->f.refs == 0)
            release(t);
    }
}

/* Resolves pending sheets, then requests deletion of every idle loaded sheet, sleeping every 50 deletions. */
static void func_000E26D8(void)
{
    Sheet *s;
    int count;

    for (s = B_00151850; s != 0; s = s->initNext)
        func_000E47A0(s);
    {
        Sheet *p = B_00151848, *n;

        while (p != 0) {
            n = p->loadNext;
            if (!(p->flags & 0x3FF00000))
                func_000E2358(p);
            p = n;
        }
    }
    sheetMgrResolve(1);
    if (D_00139F20 == 0) {
        D_00139F1C = 1;
        iosSleepThread();
    }
    count = 50;
    {
        Sheet *p = B_00151848, *n;

        for (; p != 0; p = n) {
            n = p->loadNext;
            if (!(p->flags & 0x3FF00000)) {
                isysRequestDeleteObj(p);
                if (--count <= 0) {
                    if (D_00139F20 == 0) {
                        D_00139F1C = 1;
                        iosSleepThread();
                    }
                    count = 50;
                }
            }
        }
    }
}

static void func_000E2808(void *xff, int id, Sheet *s)
{
    char *h;
    char *m;
    int *p;
    int i;
    int n;
    int j;
    int k;
    int stride;
    int *dst;

    s->flags = (s->flags & 0xFFF80000) | (id & 0x7FFFF);
    isysInitModuleObjExisted(s, xff, 1, 1, 1, &rootPtn);
    isysDisposeModuleObjRelocationElement(s);
    if (s->prev == 0) {
        *(int *)&s->prev = -1;
        if ((s->next = D_00139F18) != 0)
            D_00139F18->prev = s;
        D_00139F18 = s;
    }
    isysRelocateModuleObj(s, s->xff = *(int *)((char *)s + 0x1C));
    h = *(char **)((char *)s + 0x20);
    *(char **)&s->hdr = h;
    p = (int *)(h + 8);
    *(Sheet **)(h + 0x14) = s;
    s->mgrNext = s->parent->head;
    s->parent->head = s;
    if (isysSearchSymbol(p, *p) == 0) {
        iosJumpRecoverPoint(RO_00141C00, s->parent->hdr->name, *(int *)h, *p);
#ifdef TARGET_PC
        {
            __builtin_trap(); /* break 0 */
        }
#else
        __asm__ __volatile__("break 0");
#endif
    }
    n = *(int *)(h + 0x20);
    m = (char *)s->parent->hdr;
    p = *(int **)(h + 0x24) + 1;
    i = n - 1;
    while (i-- > 0) {
        if (isysSearchSymbol(p, *p) == 0) {
            iosJumpRecoverPoint(RO_00141C00, *(int *)m, *(int *)h, *p);
#ifdef TARGET_PC
            {
                __builtin_trap(); /* break 0 */
            }
#else
            __asm__ __volatile__("break 0");
#endif
        }
        p++;
    }
    dst = *(int **)(h + 0x10);
    stride = *(int *)(m + 0xC);
    for (j = 0; j < *(int *)(h + 0xC); j++) {
        for (k = 0; k < *(int *)(m + 0x20); k++) {
            int *q = (int *)((char *)dst + ((int *)*(int *)(m + 0x24))[k]);
            if (*q != 0)
                *q = (*(int **)(h + 0x24))[*q];
        }
        dst = (int *)((char *)dst + stride);
    }
    AddObjectManagerSheetWorkSize((**(int **)(*(char **)s - 4) & 0xFFFFFF) * 4);
    AddObjectManagerSheetWorkSize(isysGetModuleObjMallocSize(s));
}

static inline int addLoad(Sheet **table, Sheet *s)
{
    int h = ((int)s >> 4) & 0x3FF;

    while (table[h] != 0) {
        if (table[h] == s)
            return 1;
        h = (h + 1) & 0x3FF;
    }
    table[h] = s;
    s->loadNext = B_00151848;
    B_00151848 = s;
    return 0;
}

static inline int addSeg(SheetXffHeader *seg, Sheet **table, Sheet **out)
{
    Sheet *s = seg->sheet;

    if ((s->flags >> 19) & 1)
        return -2;
    if (addLoad(table, s))
        return -1;
    *out = s;
    return 1;
}

static inline void addInit(Sheet *p)
{
    p->initNext = 0;
    if (B_00151850 != 0)
        B_00151854->initNext = p;
    else
        B_00151850 = p;
    B_00151854 = p;
}

static inline SheetXffHeader *getSym(SheetImport *e)
{
    SheetXffHeader *s = e->addr;

    if (s == 0 || s == DldSysUndefSymbol)
        return 0;
    return s;
}

static void func_000E2A40(SheetXffHeader *seg, int depth, Sheet **table)
{
    Sheet *first;
    int res[seg->nimp];
    int i;

    for (i = seg->nimp - 1; i >= 0; i--) {
        /* The entry pointer and skip flag share a register in the original. */
        union {
            SheetImport *entry;
            int skip;
        } entryState;
        SheetXffHeader *s;
        int r;

        entryState.entry = &seg->imp[i];
        s = getSym(entryState.entry);

        if (s != 0) {
            unsigned int flags = entryState.entry->flags;
            entryState.skip = 0;

            if (((flags >> 10) & 1) || (((flags >> 11) & 0xF) != 0 && ((flags >> 11) & 0xF) != sheetFsLanguageCode))
                entryState.skip = 1;
            if (entryState.skip)
                r = -3;
            else
                r = addSeg(s, table, &first);
            if (r == 1)
                addInit(first);
            res[i] = r;
        }
    }
    for (i = seg->nimp - 1; i >= 0; i--) {
        SheetImport *e = seg->imp;
        SheetXffHeader *s;

        e += i;
        s = getSym(e);

        if (s != 0 && res[i] == 1)
            func_000E2A40(s, depth + 1, table);
    }
}

static inline SheetImport *getEnt(int *p)
{
    return (SheetImport *)((char *)p - (*p & 0x3FFFF));
}

static inline SheetXffHeader *getSymAt(int *p)
{
    SheetXffHeader *s;

    if (*p & 0x3FFFF)
        s = getEnt(p)->addr;
    else
        s = 0;
    if (s == 0 || s == DldSysUndefSymbol)
        return 0;
    return s;
}

/* The table pointer copy (tbl) taken after the skip test gets the Original's scheduling. */
static void func_000E2CC8(SegIndexMod *mod, int idx, int unused)
{
    Sheet *table[0x400];
    Sheet *first;
    Sheet **tbl;
    SegIndexInfo *info = mod->info;
    char *base = mod->base + info->stride * idx;
    int res[info->count];
    int i;

    B_0015184C = 0;
    B_00151848 = 0;
    B_00151850 = 0;
    B_00151854 = 0;
    memset(table, 0, sizeof(table));
    for (i = info->count - 1; i >= 0; i--) {
        int *p = (int *)(base + info->offs[i]);
        SheetXffHeader *s = getSymAt(p);
        SheetImport *e = getEnt(p);
        int r;

        if (s != 0) {
            int skip = 0;

            if (((e->flags >> 10) & 1) || (((e->flags >> 11) & 0xF) != 0 && ((e->flags >> 11) & 0xF) != sheetFsLanguageCode))
                skip = 1;
            tbl = table;
            if (skip)
                r = -3;
            else
                r = addSeg(s, tbl, &first);
            if (r == 1)
                addInit(first);
            res[i] = r;
        } else {
            res[i] = 0;
        }
    }
    for (i = info->count - 1; i >= 0; i--) {
        SheetXffHeader *s = getSymAt((int *)(base + info->offs[i]));

        if (s != 0 && res[i] == 1)
            func_000E2A40(s, 0, table);
    }
}

static void func_000E2FD8(int seg)
{
    Sheet *table[0x400];
    Sheet *first;
    StageDef *def;
    int r;

#ifdef TARGET_PC
    def = ((StageDef *(*)(int))sheetFsGetStageTexSegTexSegDef)(seg);
#else
    def = sheetFsGetStageTexSegTexSegDef();
#endif
    B_0015184C = 0;
    B_00151848 = 0;
    B_00151850 = 0;
    B_00151854 = 0;
    memset(table, 0, sizeof(table));
    r = addSeg(def->seg, table, &first);
    if (r == 1)
        addInit(first);
    if (r == 1)
        func_000E2A40(def->seg, 0, table);
    func_000E26D8();
    sheetFsSetStageTexSegTexSegDef(seg, 0);
}

static inline SheetReq *pop(SheetReqQueue *q)
{
    SheetReq *v = q->head;

    if (v != 0) {
        q->head = v->next;
        if (q->head == 0) {
            q->tail = 0;
        }
    }
    return v;
}

static inline SheetReq *popAny(void)
{
    int i;

    for (i = 0; i < 5; i++) {
        SheetReq *r = pop(&B_00155470[i]);

        if (r != 0) {
            return r;
        }
    }
    return 0;
}

static void T_000E3150(void)
{
    B_0015D4AC = iosGetISchedulerExecCnt();
    if (D_00139F1C != 0) {
        D_00139F1C = 0;
        iosWakeupThread(B_00155498);
    }
    if (D_00139F24 == 0) {
        SheetReq *r;

        WaitSema(B_00151860);
        r = popAny();
        D_00139F24 = r;
        if (r != 0) {
            iosWakeupThread(B_00155498);
        }
        SignalSema(B_00151860);
    }
}

static inline void push(SheetReqQueue *q, SheetReq *r)
{
    r->next = 0;
    if (q->tail != 0) {
        q->tail->next = r;
    } else {
        q->head = r;
    }
    q->tail = r;
}

static inline void clearLoads(void)
{
    B_00151848 = 0;
    B_0015184C = 0;
    B_00151850 = 0;
    B_00151854 = 0;
}

static inline void loadSegmentIndex(int a8, int aC)
{
    clearLoads();
    sheetFileLoadSegmentIndex(a8, aC, &rootPtn, func_000E48A0);
}

static inline void loadMap(int *p, int a, int b, int c, int d)
{
    clearLoads();
    sheetFileLoadMap(*p, a, b, c, d, &rootPtn, func_000E48A0);
}

/* Cancels the pending load/unload request with the same arguments as req, so
 * that a load and its matching unload drop each other. Returns 1 when found. */
static inline int cancelPair(SheetReq *req, int op0)
{
    SheetReq *e = B_00155478;

    if (e != 0) {
        register int op REGPIN("$6") = op0;

        do {
            if (e->flags & 1) {
                continue;
            }
            if (e->a8 != req->a8) {
                continue;
            }
            if (e->aC != req->aC) {
                continue;
            }
            if ((e->op == 0 && op == 1) || (e->op == 1 && op == 0)) {
                e->flags |= 1;
                return 1;
            }
        } while ((e = e->next) != 0);
    }
    return 0;
}

/* The sheet manager thread (started by sheetMgrInit). Loads the boot data and
 * the root segment, signals readiness through D_00139F28, then sleeps until a
 * request is posted in D_00139F24. Each request reports 0xDEAE while it runs
 * and 0xDEAF (done) or 0xDEB0 (cancelled or skipped) when finished, then goes
 * back to the free list; queued unload-type requests run without sleeping.
 * The idx and op pins and the empty asm after push give the Original's
 * register allocation and keep the D_00139F20 load after the free-list store. */
static void T_000E3230(void)
{
    SheetReq *req;
    int code;
    int *st;
    register int idx REGPIN("$17");
    register int op REGPIN("$5");

    iosAddISchedulerTaskList(T_000E3150, 0);
    D_00139F2C = 1;
    sheetfileInit();
    clearLoads();
    sheetFileLoadBootData(&rootPtn, func_000E4800, func_000E4A90, T_000E47C0);
    sheetMgrResolve(1);
    clearLoads();
    sheetFileLoadRootSegment(&rootPtn, func_000E4990);
    D_00139F28 = 1;
sleep:
    iosSleepThread();
next:
    req = D_00139F24;
    code = 0xDEAE;
    if (req->status != 0) {
        *req->status = code;
    }
    if (req->flags & 1) {
    skip:
        st = req->status;
        code = 0xDEB0;
        goto done;
    }
    op = req->op;
    switch (op) {
    case 0:
        if (D_00139F0C != 0) {
            goto skip;
        }
        if (cancelPair(req, op)) {
            goto skip;
        }
        B_0015D4A0.entries[req->aC]++;
        if (B_0015D4A0.entries[req->aC] >= 2) {
            goto skip;
        }
        loadSegmentIndex(req->a8, req->aC);
        B_0015D4A0.bits[req->aC / 8] |= 1 << (req->aC & 7);
        break;
    case 1:
        if (cancelPair(req, op)) {
            goto skip;
        }
        B_0015D4A0.entries[req->aC]--;
        if (B_0015D4A0.entries[req->aC] != 0) {
            goto skip;
        }
        B_0015D4A0.bits[req->aC / 8] &= ~(1 << (req->aC & 7));
        func_000E2CC8((SegIndexMod *)req->a8, req->aC, 0);
        func_000E26D8();
        break;
    case 2:
        if (D_00139F0C != 0) {
            goto skip;
        }
        loadMap((int *)req->a8, req->a10, req->a18, req->a14, req->a1C);
        break;
    case 3:
        _StageSegDef.fns[2](req->a14, req->a10);
        clearLoads();
        func_000E26D8();
        break;
    case 4:
        if (D_00139F0C != 0) {
            goto skip;
        }
        {
            idx = req->aC;
            if (idx >= 0) {
                clearLoads();
                sheetFileLoadStageTex(idx, &rootPtn, func_000E48A0);
                sheetFsSetStageTexSegTexSegDef(idx, B_00151848);
            }
        }
        break;
    case 5:
        if (req->aC >= 0) {
            func_000E2FD8(req->aC);
        }
        break;
    case 6:
        sheetFsExistTexSegIndexCallBack(func_000E2FD8);
        break;
    case 7:
        sheetFsLoadAdpcmInt(req->a10, req->a14, req->a18, req->a1C, req->a20, req->a24, &rootPtn);
        break;
    case 8:
        sheetFsLoadDirectFile(req->a10, req->a14, req->a18, req->a1C, &rootPtn);
        break;
    case 9:
    case 10:
        break;
    case 11:
        sheetFsSetSpecialFs(req->a18, req->a14);
        break;
    case 12:
        sheetFsSetSpecialFs(0, 0);
        break;
    default:
        iosJumpRecoverPoint(RO_00141D30);
        break;
    }
    st = req->status;
    code = 0xDEAF;
done:
    if (st != 0) {
        *st = code;
    }
    WaitSema(B_00151860);
    push(&B_00155468, req);
    ASM_BARRIER_VOLATILE("");
    if (D_00139F20 != 0 && ischedExecSubThread == 0
        && (D_00139F24->op == 1 || D_00139F24->op == 3 || D_00139F24->op == 5 || D_00139F24->op == 6)) {
        D_00139F24 = popAny();
        SignalSema(B_00151860);
        if (D_00139F24 != 0) {
            goto next;
        }
        goto sleep;
    }
    D_00139F24 = 0;
    SignalSema(B_00151860);
    goto sleep;
}

void sheetMgrInit(void)
{
    int i;
    int thread;
    SheetReq *arr;

    B_00151860 = iosCreateSema(1, 1, 0);
    arr = B_00151868;
    {
        SheetReq **link = &arr[0x13E].next;
        SheetReq *next = &arr[0x13F];
        for (i = 0x13E; i >= 0; i--) {
            *link = next;
            link = (SheetReq **)((char *)link - sizeof(SheetReq));
            next--;
        }
    }
    {
        SheetReq *list = B_00151868;
        list[0x13F].next = 0;
        B_00155468.head = list;
        B_00155468.tail = &list[0x13F];
    }
    thread = iosCreateThread(T_000E3230, B_001554A0, 0x8000, 0x2B, 0);
    B_00155498 = thread;
    iosStartThread(thread, 0);
    while (D_00139F28 == 0)
        waitVscheduler();
}

void sheetWait(void)
{
    D_00139F1C = 1;
    iosSleepThread();
}

int sheetIdToName(int i)
{
    return D_00139F10[i]->hdr->name;
}

SheetHeaderObj *sheetHeaderObjSearchSheetId(int i)
{
    return D_00139F10[i];
}

Sheet *sheetMgrSheetHeaderSearchSheetDataObj(SheetHeaderObj *mgr, int id)
{
    Sheet *obj = mgr->head;

    while (obj != 0 && id != obj->hdr->id) {
        obj = obj->mgrNext;
    }
    return obj;
}

Sheet *sheetMgrSearchSheetDataObj(int idx, int hash)
{
    SheetHeaderObj *s = D_00139F10[idx];
    Sheet *o;

    if (s == 0)
        iosJumpRecoverPoint(RO_00141BC8, s->hdr->name);
    for (o = s->head; o != 0; o = o->mgrNext) {
        if (hash == o->hdr->id)
            break;
    }
    return o;
}

void sheetMgrAddSegLoadList(Sheet *s)
{
    s->loadNext = B_00151848;
    B_00151848 = s;
}

Sheet *sheetMgrGetSegLoadHeader(void)
{
    return B_00151848;
}

void sheetMgrAddSegInitList(Sheet *p)
{
    p->initNext = 0;
    if (B_00151850 != 0)
        B_00151854->initNext = p;
    else
        B_00151850 = p;
    B_00151854 = p;
}

int sheetMgrCheckSegInitList(Sheet *entry)
{
    Sheet *node = B_00151850;
    int found = 0;

    while (node != 0) {
        if (node == entry) {
            found = 1;
            break;
        }
        node = node->initNext;
    }
    return found;
}

Sheet *sheetMgrGetSegInitHeader(void)
{
    return B_00151850;
}

void sheetMgrCreateStageIndexSkipInfo(int count)
{
    int bytes = (count - 1) / 8 + 1;
    B_0015D4A0.entries = iosMallocAlign(&rootPtn, count, 4);
    B_0015D4A0.bits = iosMallocAlign(&rootPtn, bytes, 4);
    memset(B_0015D4A0.entries, 0, count);
    memset(B_0015D4A0.bits, 0, bytes);
}

int sheetMgrChkStageIndexResolve(int i)
{
    return (B_0015D4A8[i / 8] >> (i & 7)) & 1;
}

static inline SheetReq *popReq(SheetReqQueue *fl)
{
    SheetReq *r = fl->head;

    if (r != 0) {
        SheetReq *n = r->next;
        fl->head = n;
        if (n == 0)
            fl->tail = 0;
    }
    return r;
}

static inline SheetReq *getSheetMgrReqEmpty(void)
{
    SheetReq *r = popReq(&B_00155468);

    if (r == 0)
        iosJumpRecoverPoint(RO_00141D10);
    return r;
}

void sheetMgrLoadSegmentIndex(int a, int b, int *result)
{
    SheetReq *r;
    char *qq;
    SheetReqQueue *q;

    WaitSema(B_00151860);
    r = getSheetMgrReqEmpty();
    r->flags &= ~1;
    qq = (char *)B_00155470;
    q = (SheetReqQueue *)(qq + 8);
    r->a8 = a;
    r->aC = b;
    r->op = 0;
    r->status = result;
    if (result != 0)
        *result = 0xDEAD;
    r->next = 0;
    if (q->tail != 0)
        q->tail->next = r;
    else
        q->head = r;
    q->tail = r;
    do {
    } while (0);
    SignalSema(B_00151860);
}

void sheetMgrUnloadSegmentIndex(int a, int b, int *result)
{
    SheetReq *r;
    char *qq;
    SheetReqQueue *q;

    WaitSema(B_00151860);
    r = getSheetMgrReqEmpty();
    r->flags &= ~1;
    qq = (char *)B_00155470;
    q = (SheetReqQueue *)(qq + 8);
    r->op = 1;
    r->a8 = a;
    r->aC = b;
    r->status = result;
    if (result != 0)
        *result = 0xDEAD;
    r->next = 0;
    if (q->tail != 0)
        q->tail->next = r;
    else
        q->head = r;
    q->tail = r;
    do {
    } while (0);
    SignalSema(B_00151860);
}

void sheetMgrNopSegmentIndex(int *result)
{
    SheetReq *r;
    char *qq;
    SheetReqQueue *q;

    WaitSema(B_00151860);
    r = popReq(&B_00155468);
    if (r == 0)
        iosJumpRecoverPoint(RO_00141D10);
    r->flags &= ~1;
    qq = (char *)B_00155470;
    q = (SheetReqQueue *)(qq + 8);
    r->op = 9;
    r->status = result;
    if (result)
        *result = 0xDEAD;
    r->next = 0;
    if (!(q->tail == 0))
        q->tail->next = r;
    else
        q->head = r;
    q->tail = r;
    do {
    } while (0);
    SignalSema(B_00151860);
}

void sheetMgrMapDataLoad(int arg, int b, int c, int d, int e, int *result)
{
    SheetReq *r;
    char *qq;
    SheetReqQueue *q;

    WaitSema(B_00151860);
    r = getSheetMgrReqEmpty();
    r->flags &= ~1;
    qq = (char *)B_00155470;
    q = (SheetReqQueue *)(qq + 24);
    r->op = 2;
    r->a8 = arg;
    r->a10 = b;
    r->a18 = c;
    r->a14 = d;
    r->a1C = e;
    r->status = result;
    if (result != 0)
        *result = 0xDEAD;
    r->next = 0;
    if (q->tail != 0)
        q->tail->next = r;
    else
        q->head = r;
    q->tail = r;
    do {
    } while (0);
    SignalSema(B_00151860);
}

void sheetMgrMapDataUnloadOneBlock(int a, int b, int c, int *result)
{
    SheetReq *r;
    char *qq;
    SheetReqQueue *q;

    WaitSema(B_00151860);
    r = getSheetMgrReqEmpty();
    r->flags &= ~1;
    qq = (char *)B_00155470;
    q = (SheetReqQueue *)(qq + 8);
    r->op = 3;
    r->a8 = c;
    r->a10 = a;
    r->a14 = b;
    r->status = result;
    if (result != 0)
        *result = 0xDEAD;
    r->next = 0;
    if (q->tail != 0)
        q->tail->next = r;
    else
        q->head = r;
    q->tail = r;
    do {
    } while (0);
    SignalSema(B_00151860);
}

void sheetMgrStageTexLoad(int arg, int a, int b, int *result)
{
    int seg;

    WaitSema(B_00151860);
    seg = sheetFsGetStageTexSegIndex(a, b);
    if (sheetFsAddStageTexSegIndex(seg) == 0) {
        {
            SheetReq *r = getSheetMgrReqEmpty();
            char *qq;
            SheetReqQueue *q;

            r->flags &= ~1;
            qq = (char *)B_00155470;
            q = (SheetReqQueue *)(qq + 16);
            r->op = 4;
            r->a8 = arg;
            r->aC = seg;
            r->status = result;
            if (result != 0)
                *result = 0xDEAD;
            r->next = 0;
            if (q->tail != 0) {
                q->tail->next = r;
                q->tail = r;
            } else {
                q->head = r;
                do {
                } while (0);
                q->tail = r;
            }
        }
    } else if (result != 0) {
        *result = 0xDEAF;
    }
    SignalSema(B_00151860);
}

void sheetMgrStageTexUnload(int arg, int a, int b, int *result)
{
    int seg;

    WaitSema(B_00151860);
    seg = sheetFsGetStageTexSegIndex(a, b);
    if (sheetFsDecStageTexSegIndex(seg) == 0) {
        {
            SheetReq *r = getSheetMgrReqEmpty();
            char *qq;
            SheetReqQueue *q;

            r->flags &= ~1;
            qq = (char *)B_00155470;
            q = (SheetReqQueue *)(qq + 8);
            r->op = 5;
            r->a8 = arg;
            r->aC = seg;
            r->status = result;
            if (result != 0)
                *result = 0xDEAD;
            r->next = 0;
            if (q->tail != 0) {
                q->tail->next = r;
                q->tail = r;
            } else {
                q->head = r;
                do {
                } while (0);
                q->tail = r;
            }
        }
    } else if (result != 0) {
        *result = 0xDEAF;
    }
    SignalSema(B_00151860);
}

void sheetMgrAdpcmIntLoad(int a, int b, int c, int d, int e, int f, int *result)
{
    SheetReq *r;
    SheetReqQueue *q;
    unsigned fl;

    register int aa REGPIN("$18") = a;
    WaitSema(B_00151860);
    r = getSheetMgrReqEmpty();
    fl = r->flags;
    r->op = 7;
    *(volatile unsigned *)&r->flags = fl & ~1;
    q = B_00155470;
    *(volatile int *)&r->a10 = aa;
    r->a14 = b;
    r->a18 = c;
    r->a1C = d;
    r->a20 = e;
    r->a24 = f;
    r->status = result;
    if (result != 0)
        *result = 0xDEAD;
    r->next = 0;
    if (q->tail != 0)
        q->tail->next = r;
    else
        q->head = r;
    q->tail = r;
    do {
    } while (0);
    SignalSema(B_00151860);
}

void sheetMgrDirectFileLoad(int a, int b, int c, int d, int *result)
{
    SheetReq *r;
    SheetReqQueue *q;
    unsigned fl;

    register int aa REGPIN("$18") = a;
    WaitSema(B_00151860);
    r = getSheetMgrReqEmpty();
    fl = r->flags;
    r->op = 8;
    *(volatile unsigned *)&r->flags = fl & ~1;
    q = B_00155470;
    *(volatile int *)&r->a10 = aa;
    r->a14 = b;
    r->a18 = c;
    r->a1C = d;
    r->status = result;
    if (result != 0)
        *result = 0xDEAD;
    r->next = 0;
    if (q->tail != 0)
        q->tail->next = r;
    else
        q->head = r;
    q->tail = r;
    do {
    } while (0);
    SignalSema(B_00151860);
}

void sheetMgrAllReqWait(int *result)
{
    WaitSema(B_00151860);
    {
        SheetReq *r = getSheetMgrReqEmpty();
        char *qq;
        SheetReqQueue *q;

        r->flags &= ~1;
        qq = (char *)B_00155470;
        q = (SheetReqQueue *)(qq + 32);
        r->op = 10;
        r->status = result;
        if (result != 0)
            *result = 0xDEAD;
        r->next = 0;
        if (q->tail != 0)
            q->tail->next = r;
        else
            q->head = r;
        q->tail = r;
    }
    do {
    } while (0);
    SignalSema(B_00151860);
}

void sheetMgrSpecialFsStart(int name, int arg, int *result)
{
    SheetReq *r;
    SheetReqQueue *q;

    WaitSema(B_00151860);
    r = getSheetMgrReqEmpty();
    r->op = 11;
    r->flags &= ~1;
    r->a18 = sheetFsSrhSpecialFs(name);
    r->a14 = arg;
    q = B_00155470;
    q += 4;
    r->status = result;
    if (result != 0)
        *result = 0xDEAD;
    r->next = 0;
    if (q->tail != 0)
        q->tail->next = r;
    else
        q->head = r;
    q->tail = r;
    do {
    } while (0);
    SignalSema(B_00151860);
}

void sheetMgrSpecialFsEnd(int fs, int *result)
{
    SheetReq *r;
    char *qq;
    SheetReqQueue *q;

    WaitSema(B_00151860);
    r = popReq(&B_00155468);
    if (r == 0)
        iosJumpRecoverPoint(RO_00141D10);
    r->flags &= ~1;
    qq = (char *)B_00155470;
    q = (SheetReqQueue *)(qq + 0x20);
    r->op = 12;
    r->status = result;
    if (result)
        *result = 0xDEAD;
    r->next = 0;
    if (!(q->tail == 0))
        q->tail->next = r;
    else
        q->head = r;
    q->tail = r;
    do {
    } while (0);
    SignalSema(B_00151860);
}

void sheetMgrSetNoWaitMode(int arg0)
{
    D_00139F20 = arg0;
}

static void func_000E47A0(Sheet *s)
{
    func_000E2568(s, func_000E4BB0);
}

static void T_000E47C0(void *xff, int index)
{
    D_00139F10[index] = func_000E21D0(index, xff);
}

static void func_000E4800(void *xff, int index, int count)
{
    B_00151840 = count + 1;
    D_00139F10 = iosMallocAlign(&rootPtn, B_00151840 * 4, 16);
    memset(D_00139F10, 0, B_00151840 * 4);
    D_00139F10[index] = func_000E21D0(index, xff);
}

static Sheet *func_000E48A0(void *xff, int arg, int index)
{
    SheetHeaderObj *parent = D_00139F10[index];
    Sheet *obj;

    if (parent == 0)
        iosJumpRecoverPoint(RO_00141CD8, index);
    obj = _isysCreateObj(&rootPtn, 5, 0x60, isysGetXffWorkSize(xff), 0, 8);
    obj->parent = parent;
    obj->next = 0;
    obj->prev = 0;
    obj->f.refs = 0;
    obj->f.locked = 0;
    isysInitGroup(&obj->group);
    if (xff)
        func_000E2808(xff, arg, obj);
    else
        obj->xff = 0;
    return obj;
}

static Sheet *func_000E4990(void *xff, int arg, int id)
{
    SheetHeaderObj *parent = D_00139F10[id];
    Sheet *obj;

    if (!parent)
        iosJumpRecoverPoint(RO_00141CD8, id);
    obj = _isysCreateObj(&rootPtn, 5, 0x60, isysGetXffWorkSize(xff), 0, 8);
    obj->parent = parent;
    obj->f.refs = 0;
    obj->next = 0;
    obj->f.locked = 0;
    obj->prev = 0;
    isysInitGroup(&obj->group);
    if (xff)
        func_000E2808(xff, arg, obj);
    else
        obj->xff = 0;
    obj->f.locked = 1;
    return obj;
}

/* The pins and the store through g keep the Original's order for the final
 * flag store and the B_00151844 store. */
static Sheet *func_000E4A90(void *xff, int arg, int index)
{
    SheetHeaderObj *parent;
    Sheet *o;
    unsigned int t;

    parent = D_00139F10[index];
    if (parent == 0)
        iosJumpRecoverPoint(RO_00141CD8, index);
    o = _isysCreateObj(&rootPtn, 5, 0x60, isysGetXffWorkSize(xff), 0, 8);
    o->parent = parent;
    t = o->flags & 0xC00FFFFF;
    o->next = 0;
    t &= 0xFFF7FFFF;
    o->prev = 0;
    o->flags = t;
    isysInitGroup(&o->group);
    if (xff != 0)
        func_000E2808(xff, arg, o);
    else
        o->xff = 0;
    isysResolveAllModuleObjHasUndefSymbol();
    {
        register unsigned int u REGPIN("$4") = o->flags;
        register Sheet **g REGPIN("$5");

        u |= 0x80000;
        g = &B_00151844;
        o->flags = u;
        *g = o;
    }
    return o;
}

int *getSheetDebugNoLoadMode(void)
{
    return &D_00139F0C;
}

/* Unloads a sheet nothing uses any more. */
static void func_000E4BB0(Sheet *s)
{
    void (*unload)(SheetXffHeader *);

    if (s->flags & 0x3FF00000)
        return;
    unload = s->parent->hdr->unload;
    if (unload)
        unload(s->hdr);
    if (s->flags & 0x3FF00000)
        return;
    sheetFileUnloadCallBack(s);
}
