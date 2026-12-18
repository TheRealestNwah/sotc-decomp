/* Parked attempt: full length (1348 words incl. the split epilogue tail), 1031 differing words. */
#ifdef NONMATCHING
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
    void *(*geo)(s128 *, s128 *, void *, Point *);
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
extern int bossStatGetDeadBossNum(int);
extern unsigned int iosGetMallocRootPtnRemainSize(void);
extern int stagemanager_checkstageAlreadyLoadedByStrptr(void *);
extern int stagemanager_getStageNumberWithStageDataStrptr(void *);
extern void stagemanager_loadstage_nowait_norefcount(int);
extern void getStageLayoutGeometryPointer(void *, int, void *);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern int loadObj(void *, LoadArgs *, void *, void *);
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
                         "qmfc2.ni %0, vf7\n"
                         : "=r"(d) : "r"(a), "r"(b));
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

static inline int listRemove(List *l, Node *n)
{
    Node *p;
    Node *prev;

    if (n == 0) {
        return 0;
    }
    p = l->head;
    prev = 0;
    while (p != 0) {
        if (p == n) {
            if (prev != 0) {
                prev->next = n->next;
            }
            if (l->head == n) {
                l->head = n->next;
            }
            if (l->tail == n) {
                l->tail = prev;
            }
            l->n--;
            return 1;
        }
        prev = p;
        p = p->next;
    }
    return 0;
}

#define LIST_APPEND(l, x)              \
    if ((x) != 0) {                    \
        if ((l)->tail == 0) {          \
            (l)->head = (x);           \
        } else {                       \
            (l)->tail->next = (x);     \
        }                              \
        (x)->next = 0;                 \
        (l)->tail = (x);               \
        (l)->n++;                      \
    }

static inline void release(Mgr *m, List *l, Node *n)
{
    if (listRemove(l, n)) {
        LIST_APPEND(&m->free, n);
    }
}

static inline Node *attach(Mgr *m, Rec *r, Node *n)
{
    if (n != 0) {
        listRemove(&m->free, n);
        LIST_APPEND(&r->list, n);
    } else {
        Node *h = m->pool.head;

        if (listRemove(&m->pool, h)) {
            LIST_APPEND(&r->list, h);
            n = h;
        }
    }
    return n;
}

void func_000B5548(Mgr *m, char *layout)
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
    void **it;
    char *obj;
    int i;
    int j;
    int k;
    register int pass asm("$23");
    int base;
    int total;

    cur = &m->cur;
    {
        char *b0 = (char *)m + 0x120;
        int mm = -1;
        char *b4 = (char *)m + 0x124, *b8 = (char *)m + 0x128, *bC = (char *)m + 0x12C;
        int *p = (int *)((char *)m + 0x130);
        int off = 0;
        int n = 9;
        float f;

        types = *(AnimalType **)(SH_SmallAnimalTypeDEFAULT + 0x10);
        f = RO_001800A4;
        m->full = 0;
        cur->count = 0;
        do {
            *(int *)(b0 + off) = mm;
            *(int *)(b4 + off) = mm;
            *(float *)(b8 + off) = f;
            *(int *)(bC + off) = 0;
            n--;
            off += 0x1C;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0;
            p += 7;
        } while (n >= 0);
    }

    obj = 0;
    for (it = isysGroupForFirst(gcGlobalVar + 0x2F4, 0); it != 0; it = isysGroupForNext(it, 0)) {
        unsigned int idx;

        obj = *it;
        if (*(unsigned int **)(obj + 0x58) == 0) {
            continue;
        }
        for (idx = 0; idx < **(unsigned int **)(obj + 0x58); idx++) {
            Rec *first = (Rec *)((char *)m + 0x120);
            Point *pt = (Point *)getLayoutPointData(*(void **)(obj + 0x58), idx);
            float d = distSq(pt, *(void **)(layout + 0x134));
            float r2 = 22500.0f;
            int n;

            if (types[pt->type].group != m->group) {
                continue;
            }
            if (pt->radius > 0.0f) {
                r2 = pt->radius * pt->radius;
            }
            if (!(d < r2)) {
                continue;
            }
            n = cur->count;
            if (n == 0) {
                first->dist = d;
                first->id = *(int *)(*(char **)(obj + 0x38) + 0x1C);
                first->point = pt;
                first->idx = idx;
            } else {
                Rec *r;

                if (n == 10) {
                    if (cur->rec[9].dist < d) {
                        continue;
                    }
                    n = 9;
                    cur->count = 9;
                }
                j = 0;
                if (n < 0) {
                    continue;
                }
                r = &cur->rec[0];
                while (!(d < r->dist)) {
                    if (j == n) {
                        break;
                    }
                    j++;
                    r++;
                    if (n < j) {
                        goto next;
                    }
                }
                for (k = n - 1; k >= j; k--) {
                    cur->rec[k + 1] = cur->rec[k];
                }
                r->point = pt;
                r->id = *(int *)(*(char **)(obj + 0x38) + 0x1C);
                r->dist = d;
                r->idx = idx;
            }
            cur->count++;
        next:;
        }
    }
    if (obj != 0) {
        isysGroupForExit(obj, 0);
    }

    for (k = 0; k < m->old.count; k++) {
        Rec *o = &m->old.rec[k];
        int found = 0;

        {
            int n = cur->count;

            j = 0;
            if (n <= 0) {
                goto done;
            }
            if (cur->rec[0].id == o->id && cur->rec[0].idx == o->idx) {
                cur->rec[0].list = o->list;
                found = 1;
                goto done;
            }
            j = 1;
        top:
            if (j < n) {
                if (cur->rec[j].id == o->id && cur->rec[j].idx == o->idx) {
                    cur->rec[j].list = o->list;
                    found = 1;
                } else {
                    j++;
                    goto top;
                }
            }
        done:;
        }
        if (found == 0) {
            int c = o->list.n;

            if (c > 0) {
                Node *n = o->list.head;

                do {
                    Node *next = n->next;

                    if (n->busy == 0) {
                        release(m, &o->list, n);
                    }
                    n = next;
                } while (--c != 0);
            }
            if (o->list.n > 0) {
                Rec *dst = 0;

                if (cur->count >= 10) {
                    Rec *r = &cur->rec[0];

                    for (j = 1; j < cur->count; j++, r++) {
                        if (func_000B7500(r) == 0) {
                            dst = r;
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
    }

    pass = 0;
    base = func_000B7540(cur);
    do {
        total = base;
        for (j = 0; j < cur->count; j++) {
            Rec *r = &cur->rec[j];
            Point *pt = r->point;
            float r2 = 22500.0f;
            int want = 0;

            if (pt->radius > 0.0f) {
                r2 = pt->radius * pt->radius;
            }
            if (types[pt->type].flagged != 0) {
                if (pt->nflags > 0) {
                    i = 0;
                    do {
                        int f = pt->flagBase + i;

                        if (f < 0x40) {
                            if (gexsFlagChk(r->id, f) == 0 || func_000B74C0(r, pt->flagBase + i) != 0) {
                                want += want < pt->max;
                            }
                        }
                    } while (++i < pt->nflags);
                }
            } else {
                want = pt->max;
            }
            if (types[pt->type].boss != 0 && bossStatGetDeadBossNum(pt->type) < want) {
                want = bossStatGetDeadBossNum(pt->type);
            }
            if (m->max < want + total) {
                want = m->max - total;
            }
            if (pass == 0) {
                if (want < r->list.n) {
                    Node *h = r->list.head;
                    int n0 = r->list.n;

                    if (h != 0) {
                        Node *p = h->next;

                        for (i = 1; i < n0; i++) {
                            Node *next = p->next;

                            if (p->busy == 0) {
                                release(m, &r->list, p);
                            }
                            if (!(want < r->list.n)) {
                                goto trimmed;
                            }
                            p = next;
                        }
                    }
                    if (want < r->list.n && r->list.head->busy == 0) {
                        release(m, &r->list, r->list.head);
                    }
                trimmed:
                    want = r->list.n;
                }
            } else if (MGR.f13D0 == 0 && r->list.n < want && MGR.f13C0 == 0 && r->dist < r2) {
                Node *n = 0;
                int fp = -1;

                if (types[pt->type].flagged != 0) {
                    if (pt->nflags > 0) {
                        i = 0;
                        do {
                            int f = pt->flagBase + i;

                            if (f < 0x40 && gexsFlagChk(r->id, f) == 0 && func_000B74C0(r, pt->flagBase + i) == 0) {
                                fp = pt->flagBase + i;
                                break;
                            }
                        } while (++i < pt->nflags);
                    }
                    if (fp != -1) {
                        n = attach(m, r, func_000B75B0(m, fp));
                    }
                } else {
                    n = attach(m, r, func_000B7600(m, r->idx, r->id));
                }
                if (n != 0) {
                    n->data = *pt;
                    n->id = r->id;
                    n->fp = fp;
                    n->idx = r->idx;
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
            Node *p = r->list.head;
            Point *pt = r->point;
            int loaded = 0;
            Node *q;

            for (q = p; q != 0; q = q->next) {
                loaded = q->obj != 0 ? loaded + 1 : loaded;
            }
            for (; p != 0; p = p->next) {
                int fail = 0;

                if (MGR.f13C4 != 0 || p->obj != 0 || stagemanager_checkstageAlreadyLoadedByStrptr(func_000B7460(p)) == 0) {
                    continue;
                }
                if ((float)iosGetMallocRootPtnRemainSize() > 1258291.1f) {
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
                                int h;
                                AnimalType *t;

                                pos.q = pt->pos;
                                __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&quat) : "memory");
                                if (p->obj != 0) {
                                    geo = buf;
                                    getStageLayoutGeometryPointer(buf, p->obj, e + 0x10);
                                } else {
                                    t = &types[pt->type];
                                    if (t->geo != 0) {
                                        geo = t->geo(&pos, &quat, buf, pt);
                                        if (types[pt->type].needGeo != 0 && geo == 0) {
                                            fail = 1;
                                            break;
                                        }
                                    }
                                }
                                sc[0] = *(float *)(e + 0x30);
                                sc[1] = *(float *)(e + 0x34);
                                sc[3] = 1.0f;
                                sc[2] = *(float *)(e + 0x38);
                                *(s128 *)scale = *(s128 *)sc;
                                posv[0] = -*(float *)(e + 0x18);
                                posv[1] = *(float *)(e + 0x1C);
                                posv[3] = 1.0f;
                                posv[2] = -*(float *)(e + 0x20);
                                GetQuaternionByDegEulerYXZ(rotq, *(float *)(e + 0x24), -*(float *)(e + 0x28),
                                                           *(float *)(e + 0x2C));
                                args.scale = scale;
                                args.pos = posv;
                                args.geo = geo;
                                args.a = 0;
                                args.rot = rotq;
                                args.x8 = *(int *)(e + 8);
                                args.model = dldResolve((unsigned int *)(e + 0x3C));
                                args.x40 = *(float *)(e + 0x40);
                                args.z0 = 0;
                                args.x44 = *(int *)(e + 0x44);
                                args.z1 = 0;
                                args.one = 1;
                                args.z2 = 0;
                                args.x14 = *(int *)(e + 0x14);
                                args.z3 = 0;
                                if (i == 0) {
                                    args.pos = &pos;
                                    args.a = ZeroPoint;
                                    args.rot = &quat;
                                }
                                h = loadObj(model, &args, rootPtn, gcGlobalVar + 0x280);
                                if (i != 0) {
                                    p->obj2 = h;
                                } else {
                                    p->obj = h;
                                    if (h == 0) {
                                        break;
                                    }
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
    m->old = m->cur;
}
#endif
