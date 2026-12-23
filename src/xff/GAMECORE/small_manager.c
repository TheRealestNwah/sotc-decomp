#include "gamecore/small_manager.h"

#define MGR B_0019B870

static void func_000B5318(Node *a);
static void func_000B53E0(char *c, int a1, int a2);
static void func_000B5548(Mgr *m, char *layout);
static int func_000B6A58(char *w, List *list, int a2, int a3);
static int func_000B7220(char *w, List *list, Node *n, int group);
static void func_000B7318(char *a);
static void func_000B7360(char *p);
static void func_000B7388(GroupTable *table, int key);
static int *func_000B7460(char *p);
static int func_000B74C0(char *p, int key);
static int func_000B7500(char *p);
static int func_000B7540(Table *table);
static Node *func_000B75B0(Mgr *o, int id);
static Node *func_000B7600(Mgr *o, int a, int b);

/* Per-frame update for the given layout owner; with obj == 0 it shuts the manager down. Clears the tail flags once
   the saved clock is more than a day old, fills both pools and frees nodes when memory is low. */
void updateSmallManager(void *obj)
{
    void *layout;
    long now;
    long t;
    int hi, lo;
    char clk[16];

    if (obj == 0) {
        if (B_0019B870.f13CC != 0) {
            terminateSmallManager();
            func_000B53E0(B_0019B870.a, 10, 0);
            func_000B53E0(B_0019B870.b, 20, 1);
            B_0019B870.f13CC = 0;
            B_0019B870.f13D0 = 1;
        }
        return;
    }
    layout = GetLayoutClass(obj);
    B_0019B870.f13CC = 1;
    B_0019B870.f13C0 = 0;
    B_0019B870.f13C4 = 0;
    B_0019B870.f13C8 = 0;
    hi = _gameWorkChk(9);
    lo = _gameWorkChk(10);
    iosGetClock(clk);
    now = iosGetClockSecond(clk);
    t = ((unsigned long)hi << 32) | (unsigned int)lo;
    if (now != 0 && t != 0 && difftime(t, now) > 86400.0) {
        tailsFlagsAllClr();
        _gameWorkSet(9, 0);
        _gameWorkSet(10, 0);
    }
    func_000B5548(B_0019B870.a, layout);
    func_000B5548(B_0019B870.b, layout);
    if (iosGetMallocRootPtnRemainSize() < 0x100000) {
        func_000B7388(B_0019B870.b, 0);
        func_000B7388(B_0019B870.a, 0);
        func_000B7388(B_0019B870.b, 1);
        func_000B7388(B_0019B870.a, 1);
    }
}

/* Unloads a node's objects and drops its type's stage reference, unloading the stage with the last one. */
static void func_000B5318(Node *a)
{
    AnimalType *types;

    if (a->obj2)
        unloadObj(a->obj2);
    if (a->obj)
        unloadObj(a->obj);
    if (!a->loaded)
        return;
    types = SH_SmallAnimalTypeDEFAULT.types;
    types[a->data.type].refs--;
    if (types[a->data.type].refs != 0)
        return;
    stagemanager_unloadstageByStrptr_nowait_norefcount(func_000B7460(a));
}

/* Once gcc has seen func_000B5318's body it fills a delay slot in the list removal from the fall-through; the two
   callers that inline that removal call it through this second declaration instead. */
extern void unloadNode(Node *a) __asm__("func_000B5318");
/* Empties one pool of max nodes. The -1 for the first fill loop is set up between the c + 4 and c + 8 bases, so it
   is declared there; the RO_001800A0 load schedules above the header stores because the read-only static is const. */
static void func_000B53E0(char *c, int a1, int a2)
{
    SlotList *list = (SlotList *)(c + 0x244);
    int *b = (int *)(c + 0x238);
    int off;
    int n;
    int *p;
    Slot *s;
    int i;
    int k;
    float f;
    char *b4 = c + 4;
    int m = -1;
    char *b8 = c + 8, *bC = c + 0xC, *b10 = c + 0x10;

    *(int *)list = 0;
    list->last = 0;
    list->count = 0;
    *(int *)(c + 0x238) = 0;
    b[1] = 0;
    b[2] = 0;
    *(int *)c = 0;
    p = (int *)(c + 0x14);
    off = 0;
    n = 9;
    f = RO_001800A0;
    do {
        *(int *)(b4 + off) = m;
        *(int *)(b8 + off) = m;
        *(float *)(bC + off) = f;
        *(int *)(b10 + off) = 0;
        n--;
        off += 0x1C;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p += 7;
    } while (n >= 0);
    *(int *)(c + 0x9D4) = a2;
    *(int *)(c + 0x9D0) = a1;
    if (a1 > 0) {
        {register int m1 __asm__("$4") = -1;
        s = (Slot *)(c + 0x250);
        k = a1;
        do {
            if (s != 0) {
                Slot *t = (Slot *)list->count;

                if (t != 0)
                    t->next = s;
                else
                    list->last = s;
                s->next = 0;
                list->count = (int)s;
                *(int *)list = *(int *)list + 1;
            }
            k--;
            s->i0 = 0;
            s->i4 = 0;
            s->i8 = 0;
            s->iC = m1;
            s->i10 = 0;
            s->i54 = 0;
            s->s50 = m1;
            s->s52 = m1;
            s++;
        } while (k != 0);}
    }
    i = a1;
    if (i < 0x14) {
        Slot *s2 = (Slot *)((char *)(i * 0x60 + (int)c) + 0x250);
        do {
            i++;
            s2->i0 = 0;
            s2->i4 = 0;
            s2->i8 = 0;
            s2->iC = -1;
            s2->i10 = 0;
            s2->i54 = 0;
            s2->s50 = -1;
            s2->s52 = -1;
            s2++;
        } while (i < 0x14);
    }
}

static inline float distSq(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline char *dldBase(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] : 0;
}

static inline int dldCount(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
}

static inline int listRemove(List *list, Node *n)
{
    Node *p, *prev;

    if (list->head) {
        p = list->head;
        prev = 0;
        for (; p; p = p->next) {
            if (p == n) {
                if (prev)
                    prev->next = n->next;
                if (list->head == n)
                    list->head = n->next;
                if (list->tail == n)
                    list->tail = prev;
                list->n--;
                return 1;
            }
            prev = p;
        }
        return 0;
    }
    return 0;
}

static inline void listAppend(List *list, Node *n)
{
    if (n) {
        if (list->tail)
            list->tail->next = n;
        else
            list->head = n;
        n->next = 0;
        list->tail = n;
        list->n++;
    }
}

static inline void release(Mgr *m, List *l, Node *n)
{
    if (n && listRemove(l, n))
        listAppend(&m->free, n);
}

static inline Node *takeFromPool(Mgr *m, List *l)
{
    Node *n = m->pool.head;

    if (n) {
        if (listRemove(&m->pool, n)) {
            listAppend(l, n);
            return n;
        }
    }
    return 0;
}

/* Keeps the ten nearest small-animal spawn points in m->cur, hands their nodes over from the last frame's table,
   trims and refills each point's list, and loads at most one animal per call. */
static void func_000B5548(Mgr *m, char *layout)
{
    char buf[0x40];
    Vec4 pos;
    Vec4 quat;
    LoadArgs args;
    float posv[4];
    float rotq[4];
    float scale[4];
    float sc[4];
    AnimalType *types;
    Table *cur;
    Table *t;
    void **it;
    char *obj;
    int i;
    int j;
    int k;
    int pass;
    int base;
    int total;

    t = &m->cur;
    types = *(AnimalType **)((char *)&SH_SmallAnimalTypeDEFAULT + 0x10);
    m->full = 0;
    t->count = 0;
    {
        int n;

        for (n = 0; n < 10; n++) {
            List *l = &t->rec[n].list;

            t->rec[n].id = -1;
            t->rec[n].idx = -1;
            t->rec[n].dist = RO_001800A4;
            t->rec[n].point = 0;
            l->n = 0;
            l->head = 0;
            l->tail = 0;
        }
    }

    obj = 0;
    for (it = isysGroupForFirst((char *)&gcGlobalVar + 0x2F4, 0); it != 0; it = isysGroupForNext(it, 0)) {
        unsigned int idx;
        register unsigned int *pd asm("$3");

        obj = *it;
        pd = *(unsigned int **)(obj + 0x58);
        if (pd != 0) {
            for (idx = 0; idx < *pd; idx++, pd = *(unsigned int **)(obj + 0x58)) {
                Point *pt = (Point *)getLayoutPointData(pd, idx);
                float d = distSq(pt, *(void **)(layout + 0x134));
                float r2 = 22500.0f;

                if (types[pt->type].group != m->group)
                    continue;
                if (pt->radius > 0.0f)
                    r2 = pt->radius * pt->radius;
                if (!(d < r2))
                    continue;
                if (t->count == 0) {
                    Rec *r = m->cur.rec;

                    r->id = *(int *)(*(char **)(obj + 0x38) + 0x1C);
                    r->idx = idx;
                    r->dist = d;
                    r->point = pt;
                    t->count++;
                } else {
                    int a;
                    int b;

                    if (t->count == 10) {
                        if (t->rec[9].dist < d)
                            continue;
                        t->count = 9;
                    }
                    for (a = 0; a <= t->count; a++) {
                        Rec *r = &t->rec[a];

                        if (d < r->dist || a == t->count) {
                            for (b = t->count - 1; b >= a; b--)
                                t->rec[b + 1] = t->rec[b];
                            r->id = *(int *)(*(char **)(obj + 0x38) + 0x1C);
                            r->idx = idx;
                            r->dist = d;
                            r->point = pt;
                            t->count++;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (obj != 0) {
        isysGroupForExit(obj, 0);
    }

    /* Keeps gcse from reusing t: the Original computes m + 0x11C a second time. */
    __asm__("" : "+r"(m));
    {
        int count = m->old.count;

        cur = &m->cur;
        __asm__("");
        k = 0;
        if (count > 0) {
            do {
                Rec *o = &m->old.rec[k];
                int jj;
                int found = 0;

                for (jj = 0; jj < cur->count; jj++) {
                    Rec *r = &cur->rec[jj];

                    if (r->id == o->id && r->idx == o->idx) {
                        r->list = o->list;
                        found = 1;
                        break;
                    }
                }
                if (found == 0) {
                    Node *n = o->list.head;
                    int c = o->list.n;

                    if (c > 0) {
                        int left = c;

                        do {
                            Node *next = n->next;

                            if (n->busy == 0) {
                                release(m, &o->list, n);
                            }
                            n = next;
                        } while (--left != 0);
                    }
                    if (o->list.n > 0) {
                        Rec *dst = 0;

                        if (cur->count >= 10) {
                            for (jj = 0; jj < cur->count; jj++) {
                                if (func_000B7500(&cur->rec[jj]) == 0) {
                                    dst = &cur->rec[jj];
                                    break;
                                }
                            }
                        } else {
                            dst = &cur->rec[cur->count++];
                        }
                        if (dst != 0) {
                            *dst = *o;
                            dst->point = &dst->list.head->data;
                            dst->dist = distSq(dst->point, *(void **)(layout + 0x134));
                        }
                    }
                }
            } while (++k < m->old.count);
        }
    }

    base = func_000B7540(cur);
    pass = 0;
    do {
        total = base;
        for (j = 0; j < cur->count; j++) {
            Rec *r = &cur->rec[j];
            List *l = &r->list;
            Point *pt = r->point;
            float r2 = 22500.0f;
            int want = 0;

            if (pt->radius > 0.0f) {
                r2 = pt->radius * pt->radius;
            }
            if (types[pt->type].flagged != 0) {
                int f1i;

                for (f1i = 0; f1i < pt->nflags; f1i++) {
                    int f = pt->flagBase + f1i;

                    if (f < 0x40) {
                        if (gexsFlagChk(r->id, f) == 0 || func_000B74C0(r, pt->flagBase + f1i) != 0) {
                            want += want < pt->max;
                        }
                    }
                }
            } else {
                want = pt->max;
            }
            if (types[pt->type].boss != 0 && bossStatGetDeadBossNum() < want) {
                want = bossStatGetDeadBossNum();
            }
            if (m->max < want + total) {
                want = m->max - total;
            }
            if (pass == 0) {
                if (want < l->n) {
                    Node *p = l->head;
                    int n0 = l->n;

                    if (p != 0) {
                        int ti;

                        p = p->next;

                        for (ti = 1; ti < n0; ti++) {
                            Node *next = p->next;

                            if (p->busy == 0) {
                                release(m, l, p);
                            }
                            if (!(want < l->n)) {
                                goto trimmed;
                            }
                            p = next;
                        }
                    }
                    if (want < l->n) {
                        p = l->head;
                        if (p->busy == 0) {
                            release(m, l, p);
                        }
                    }
                trimmed:
                    want = l->n;
                }
            } else if (MGR.f13D0 == 0 && l->n < want && MGR.f13C0 == 0 && r->dist < r2) {
                Node *n = 0;
                int fp = -1;

                if (types[pt->type].flagged != 0) {
                    int f2i = 0;

                    if (pt->nflags > 0) {
                        do {
                            int f = pt->flagBase + f2i;

                            if (f < 0x40 && gexsFlagChk(r->id, f) == 0 && func_000B74C0(r, pt->flagBase + f2i) == 0) {
                                fp = pt->flagBase + f2i;
                                break;
                            }
                        } while (++f2i < pt->nflags);
                    }
                    if (fp != -1) {
                        n = func_000B75B0(m, fp);
                        if (n != 0) {
                            listRemove(&m->free, n);
                            listAppend(l, n);
                        } else {
                            n = takeFromPool(m, l);
                        }
                    }
                } else {
                    n = func_000B7600(m, r->idx, r->id);
                    if (n != 0) {
                        listRemove(&m->free, n);
                        listAppend(l, n);
                    } else {
                        n = takeFromPool(m, l);
                    }
                }
                if (n != 0) {
                    n->data = *pt;
                    n->id = r->id;
                    n->idx = r->idx;
                    n->fp = fp;
                    if (types[n->data.type].flagged != 0 && tailsFlagChk(n->id, fp) != 0) {
                        n->tails = 1;
                    }
                    if (n->loaded == 0) {
                        n->loaded = 1;
                        if (types[n->data.type].refs == 0) {
                            stagemanager_loadstage_nowait_norefcount(
                                stagemanager_getStageNumberWithStageDataStrptr(func_000B7460(n)));
                        }
                        types[n->data.type].refs++;
                    }
                    MGR.f13C0 = 1;
                }
            }
            total += want;
            total -= func_000B7500(r);
        }
        if (MGR.f13C8 == 0 && pass == 1 && m->free.head != 0) {
            MGR.f13C8 = func_000B6A58(m, &m->free, 0, 1);
        }
        pass++;
    } while (pass < 2);

    if (MGR.f13D0 == 0) {
        for (j = 0; j < cur->count; j++) {
            Rec *r = &cur->rec[j];
            List *l = &r->list;
            Node *p = l->head;
            Point *pt = r->point;
            int loaded = 0;
            Node *q;

            for (q = p; q != 0; q = q->next) {
                if (q->obj != 0)
                    loaded++;
            }
            for (; p != 0; p = p->next) {
                int fail = 0;

                if (MGR.f13C4 != 0 || p->obj != 0 ||
                    stagemanager_checkstageAlreadyLoadedByStrptr(func_000B7460(p)) == 0) {
                    continue;
                }
                if ((float)iosGetMallocRootPtnRemainSize() > 1258291.2f) {
                    char *cls = dldResolve(func_000B7460(p));
                    unsigned int *tbl = (unsigned int *)dldBase((unsigned int *)(cls + 4));

                    if (tbl != 0 && dldBase(tbl) != 0) {
                        char *e = dldBase(tbl);
                        int cnt = dldCount(tbl);
                        int ok = 1;

                        if (cnt >= 3) {
                            cnt = 2;
                        }
                        for (i = 0; i < cnt; i++, e += 0x4C) {
                            if (dldResolve((unsigned int *)(e + 4)) == 0) {
                                ok = 0;
                                break;
                            }
                        }
                        if (ok) {
                            e = dldBase(tbl);
                            for (i = 0; i < cnt; i++, e += 0x4C) {
                                char *model = dldResolve((unsigned int *)(e + 4));
                                void *geo = 0;
                                int loadedObj;
                                int h;

                                loadedObj = p->obj;
                                pos.q = pt->pos;
                                __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&quat) : "memory");
                                if (loadedObj != 0) {
                                    geo = buf;
                                    getStageLayoutGeometryPointer(buf, loadedObj, e + 0x10);
                                } else {
                                    if (types[pt->type].geo != 0) {
                                        geo = types[pt->type].geo(&pos, &quat, buf, pt, loaded);
                                        if (types[pt->type].needGeo != 0 && geo == 0) {
                                            fail = 1;
                                            break;
                                        }
                                    }
                                }
                                {
                                    float v = *(float *)(e + 0x30);

                                    sc[0] = v;
                                    {
                                        register float y asm("$f1") = *(float *)(e + 0x34);

                                        sc[1] = y;
                                    }
                                    v = *(float *)(e + 0x38);
                                    sc[2] = v;
                                }
                                sc[3] = 1.0f;
                                *(Quad *)scale = *(Quad *)sc;
                                posv[0] = -*(float *)(e + 0x18);
                                posv[1] = *(float *)(e + 0x1C);
                                posv[2] = -*(float *)(e + 0x20);
                                posv[3] = 1.0f;
                                GetQuaternionByDegEulerYXZ(rotq, *(float *)(e + 0x24), -*(float *)(e + 0x28),
                                                           *(float *)(e + 0x2C));
                                args.a = 0;
                                args.pos = posv;
                                args.rot = rotq;
                                args.scale = scale;
                                args.geo = geo;
                                args.x8 = *(int *)(e + 8);
                                args.model = dldResolve((unsigned int *)(e + 0x3C));
                                args.x40 = *(float *)(e + 0x40);
                                args.x44 = *(int *)(e + 0x44);
                                args.z0 = 0;
                                args.z1 = 0;
                                args.one = 1;
                                args.x14 = *(int *)(e + 0x14);
                                args.z2 = 0;
                                args.z3 = 0;
                                if (i == 0) {
                                    args.a = ZeroPoint;
                                    args.pos = &pos;
                                    args.rot = &quat;
                                }
                                h = loadObj(model, &args, rootPtn, (char *)&gcGlobalVar + 0x280, 0, 4);
                                if (i == 0) {
                                    p->obj = h;
                                    if (h == 0)
                                        break;
                                } else {
                                    p->obj2 = h;
                                }
                            }
                        }
                    }
                } else {
                    m->full = 1;
                }
                if (fail == 0) {
                    MGR.f13C4 = 1;
                }
                break;
            }
        }
    }
    m->old = *cur;
}

static inline int moveNode(char *w, List *list, Node *n)
{
    if (n && listRemove(list, n)) {
        unloadNode(n);
        listAppend((List *)(w + 0x244), n);
        func_000B7360(n);
        return 1;
    }
    return 0;
}

/* Frees one node of the list: a loaded one that is not locked, then (a3) any loaded one, then (without a2) the head. */
static int func_000B6A58(char *w, List *list, int a2, int a3)
{
    Node *n;
    Node *first;

    for (n = list->head; n; n = n->next) {
        if (n->obj && !n->busy) {
            moveNode(w, list, n);
            return 1;
        }
    }
    if (a3) {
        for (n = list->head; n; n = n->next) {
            if (n->obj) {
                moveNode(w, list, n);
                return 1;
            }
        }
    }
    if (a2)
        return 0;
    n = list->head;
    first = n;
    if (first) {
        moveNode(w, list, first);
        return 1;
    }
    return 0;
}

/* Calls func for each flagged spawn point that still has an unset flag. */
void getSmallAnimalSaveTypePos(void (*func)(char *, void *), void *arg)
{
    char *types = *(char **)((char *)&SH_SmallAnimalTypeDEFAULT + 0x10);
    char *o = 0;
    int *g;

    for (g = isysGroupForFirst((char *)&gcGlobalVar + 0x2F4, 0); g != 0; g = isysGroupForNext(g, 0)) {
        unsigned int i;
        unsigned int **points;

        o = (char *)*g;
        points = (unsigned int **)(o + 0x58);
        if (*points == 0)
            continue;
        for (i = 0; i < **(unsigned int **)(o + 0x58); i++) {
            char *pd = getLayoutPointData(*(unsigned int **)(o + 0x58), i);
            int j;

            if (*(int *)(types + *(short *)(pd + 0x14) * 52 + 0xC) == 0)
                continue;
            for (j = 0; j < *(short *)(pd + 0x18); j++) {
                int k = *(short *)(pd + 0x1A) + j;

                if (k < 0x40 && gexsFlagChk(*(int *)(*(char **)(o + 0x38) + 0x1C), k) == 0) {
                    func(pd, arg);
                    break;
                }
            }
        }
    }
    if (o != 0)
        isysGroupForExit(o, 0);
}

/* Empties both pools. */
void initSmallManager(void)
{
    char *m = (char *)&B_0019B870;
    func_000B53E0(m, 10, 0);
    func_000B53E0(m + 0x9E0, 20, 1);
    *(int *)(m + 0x13CC) = 0;
    *(int *)(m + 0x13D0) = 1;
}

/* Unloads every node of both pools. */
void terminateSmallManager(void)
{
    func_000B7318((char *)&B_0019B870);
    func_000B7318((char *)&B_0019B870 + 0x9E0);
}

/* The node with the given id, in either pool. */
SObjNode *getSObjNode(int id)
{
    int j, i;
    for (j = 0; j < 2; j++) {
        SObjSet *s = j == 0 ? (SObjSet *)&B_0019B870 : &B_0019C250;
        for (i = 0; i < s->n; i++) {
            if (id == s->node[i].id)
                return &s->node[i];
        }
    }
    return 0;
}

/* The node with the given second object id, in either pool. */
SObjNode *getSObjNodeBySubObj(int id)
{
    int j, i;
    for (j = 0; j < 2; j++) {
        SObjSet *s = j == 0 ? (SObjSet *)&B_0019B870 : &B_0019C250;
        for (i = 0; i < s->n; i++) {
            if (id == s->node[i].sub)
                return &s->node[i];
        }
    }
    return 0;
}

/* Sets the node's lock (busy) word. */
void setSObjNodeLock(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x54)) = arg1;
}

/* Finds the node with the given id and returns it to the free list. */
int deleteRequestSObjNode(int id)
{
    SReqSet *s = (SReqSet *)&B_0019C250;
    SNode *p;
    int i, j;

    for (i = 0; i < s->n; i++) {
        for (j = 0; j < s->n; j++) {
            SGroup *g = &s->grp[j];
            for (p = g->list.head; p != 0; p = p->next) {
                if (id == p->id) {
                    func_000B7220(s, &g->list, p, j);
                    return 1;
                }
            }
        }
    }
    for (p = s->list.head; p != 0; p = p->next) {
        if (id == p->id) {
            func_000B7220(s, &s->list, p, j);
            return 1;
        }
    }
    return 0;
}

/* Saves the current clock in game work 9 (high word) and 10 (low word). */
void setTailCutTime(void)
{
    char clk[16] __attribute__((aligned(16)));
    long t;
    int hi, lo;
    iosGetClock(clk);
    t = iosGetClockSecond(clk);
    lo = t & 0xFFFFFFFF;
    hi = t >> 32;
    _gameWorkSet(9, hi);
    _gameWorkSet(10, lo);
    t = 0;
}

/* Sets the manager's system lock word. */
void setSmallManagerSystemLock(int arg0)
{
    B_0019CC40 = arg0;
}

/* The first animal the perception test accepts. */
char *getNearInterestSmallAnimal(void *a, void *b)
{
    float buf[4];
    AnimalTable *t = (AnimalTable *)&B_0019B870;
    int i;
    char *o;

    for (i = 0; i < t->num; i++) {
        o = t->ent[i].obj;
        if (o != 0 && perceptionExec(a, b, buf, o + 0x20))
            return o;
    }
    return 0;
}

/* Moves a node from list to the free list. */
static int func_000B7220(char *w, List *list, Node *n, int group)
{
    if (n && listRemove(list, n)) {
        unloadNode(n);
        listAppend((List *)(w + 0x244), n);
        func_000B7360(n);
        return 1;
    }
    return 0;
}

/* Unloads a pool's twenty nodes. */
static void func_000B7318(char *a)
{
    int i;
    char *p = a + 0x250;

    for (i = 0x13; i >= 0; i--) {
        func_000B5318(p);
        p += 0x60;
    }
}

/* Resets a node. */
static void func_000B7360(char *p)
{
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0x4) = 0;
    *(int *)(p + 0x8) = 0;
    *(int *)(p + 0xC) = -1;
    *(int *)(p + 0x10) = 0;
    *(int *)(p + 0x54) = 0;
    *(short *)(p + 0x50) = -1;
    *(short *)(p + 0x52) = -1;
}

/* Frees one node, from the extra list first, unless one was already freed this frame. */
static void func_000B7388(GroupTable *table, int key)
{
    int i;

    if (B_0019B870.f13C8)
        return;
    if ((B_0019B870.f13C8 = func_000B6A58(table, &table->extra, 1, key)))
        return;
    for (i = table->count - 1; i >= 0; i--) {
        if (func_000B6A58(table, &table->groups[i].count, 1, key)) {
            B_0019B870.f13C8 = 1;
            return;
        }
    }
}

/* The stage data name of the node's type (the flagged one if its tail is cut). */
static int *func_000B7460(char *p)
{
    AnimalType *t = *(AnimalType **)((char *)&SH_SmallAnimalTypeDEFAULT + 0x10);
    if (*(int *)(p + 0x10) != 0)
        return &t[*(short *)(p + 0x34)].flaggedStage;
    return &t[*(short *)(p + 0x34)].stage;
}

/* Whether a node of the record already has this flag. */
static int func_000B74C0(char *p, int key)
{
    char *node = *(char **)(p + 0x14);
    while (node != 0) {
        if (key == *(int *)(node + 0xC)) {
            return 1;
        }
        node = *(char **)(node + 0x58);
    }
    return 0;
}

/* Number of locked nodes in the record. */
static int func_000B7500(char *p)
{
    int n = 0;
    int count = *(int *)(p + 0x10);
    char *node = *(char **)(p + 0x14);
    int i;

    if (count > 0) {
        i = count;
        do {
            if (*(int *)(node + 0x54) != 0) {
                n++;
            }
            node = *(char **)(node + 0x58);
        } while (--i != 0);
    }
    return n;
}

/* Number of locked nodes in the whole table. */
static int func_000B7540(Table *table)
{
    int n = 0;
    int i;
    int j;
    Node *node;

    for (i = 0; i < table->count; i++) {
        node = table->rec[i].list.head;
        for (j = 0; j < table->rec[i].list.n; j++) {
            if (node->busy)
                n++;
            node = node->next;
        }
    }
    return n;
}

/* The free node that had this flag. */
static Node *func_000B75B0(Mgr *o, int id)
{
    Node *n;
    if (id != -1) {
        for (n = o->free.head; n != 0; n = n->next) {
            if (id == n->fp) return n;
        }
    }
    return 0;
}
/* The free node that had this index and id, preferring a loaded one. */
static Node *func_000B7600(Mgr *o, int a, int b)
{
    Node *n;
    Node *head;
    if (a != -1 && b != -1) {
        head = o->free.head;
        for (n = head; n != 0; n = n->next) {
            if (n->obj != 0 && a == n->idx && b == n->id) return n;
        }
        for (n = head; n != 0; n = n->next) {
            if (a == n->idx && b == n->id) return n;
        }
    }
    return 0;
}
