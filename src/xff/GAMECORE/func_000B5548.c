#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    s128 pos;
    char pad10[4];
    short type;
    short max;
    short nflags;
    short flagBase;
    char pad1C[8];
    float radius;
    char pad28[8];
} Point;

typedef struct {
    long a;
    long b;
} Quad;

typedef struct Node {
    int obj;
    int obj2;
    int loaded;
    int fp;
    int tails;
    char pad14[0xC];
    Point data;
    short id;
    short idx;
    int busy;
    struct Node *next;
} Node;

typedef struct {
    int n;
    Node *head;
    Node *tail;
} List;

typedef struct {
    int id;
    int idx;
    float dist;
    Point *point;
    List list;
} Rec;

typedef struct {
    int count;
    Rec rec[10];
} Table;

typedef struct {
    Table old;
    Table cur;
    List free;
    List pool;
    char pad250[0x9D0 - 0x250];
    int max;
    int group;
    int full;
} Mgr;

typedef struct {
    char pad0[0xC];
    int flagged;
    int group;
    char pad14[4];
    void *(*geo)(s128 *, s128 *, void *, Point *, int);
    int needGeo;
    int boss;
    char pad24[0xC];
    int refs;
} AnimalType;

typedef struct {
    void *a;
    void *pos;
    void *rot;
    void *scale;
    int x8;
    void *model;
    float x40;
    int x44;
    void *geo;
    int z0;
    int z1;
    int one;
    int x14;
    int z2;
    int z3;
} LoadArgs;

typedef struct {
    char a[0x9E0];
    char b[0x13C0 - 0x9E0];
    int f13C0;
    int f13C4;
    int f13C8;
    int f13CC;
    int f13D0;
} SmallMgr;

extern char SH_SmallAnimalTypeDEFAULT[];
extern char gcGlobalVar[];
extern char rootPtn[];
extern char ZeroPoint[];
extern int *DldSysUndefSymbol;
extern const float RO_001800A4;
extern SmallMgr B_0019B870;
#define MGR B_0019B870

extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern char *getLayoutPointData(void *, int);
extern int gexsFlagChk(int, int);
extern int tailsFlagChk(int, int);
extern int bossStatGetDeadBossNum(void);
extern unsigned int iosGetMallocRootPtnRemainSize(void);
extern int stagemanager_checkstageAlreadyLoadedByStrptr(void *);
extern int stagemanager_getStageNumberWithStageDataStrptr(void *);
extern void stagemanager_loadstage_nowait_norefcount(int);
extern void getStageLayoutGeometryPointer(void *, int, void *);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern int loadObj(void *, LoadArgs *, void *, void *, int, int);
extern int func_000B6A58(Mgr *, List *, int, int);
extern unsigned int *func_000B7460(Node *);
extern int func_000B74C0(Rec *, int);
extern int func_000B7500(Rec *);
extern int func_000B7540(Table *);
extern Node *func_000B75B0(Mgr *, int);
extern Node *func_000B7600(Mgr *, int, int);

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

/* Keeps the ten nearest small-animal spawn points in m->cur, hands their nodes over from the last frame's
   table, trims and refills each point's list, and loads at most one animal per call. */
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
    types = *(AnimalType **)(SH_SmallAnimalTypeDEFAULT + 0x10);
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
    for (it = isysGroupForFirst(gcGlobalVar + 0x2F4, 0); it != 0; it = isysGroupForNext(it, 0)) {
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

                if (MGR.f13C4 != 0 || p->obj != 0 || stagemanager_checkstageAlreadyLoadedByStrptr(func_000B7460(p)) == 0) {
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
                                h = loadObj(model, &args, rootPtn, gcGlobalVar + 0x280, 0, 4);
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

