/* Parked: 2 diffs, same size. Allocates and initializes a collision work for a collision DB. INIT_MM being a do-while macro gives the Original's four separate offsets in the first loop. Remaining: in that loop the load of y and the addu for the first manager are swapped. Needs -fno-strict-aliasing. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    int x;
    char pad4[0xC];
    int y;
    char pad14[0x90 - 0x14];
} CollisionDBEntry;

typedef struct {
    char m[4][0x18];
} MMSet;

typedef struct {
    int unk0;
    int count;
    CollisionDBEntry *ary;
    int b;
    int a;
} CollisionDB;

typedef struct {
    s128 pos;
    char pad10[0x1C - 0x10];
    int unk1C;
    int unk20;
    MMSet *mm;
    char m28[0x18];
    char m40[0x18];
    char m58[0x18];
    char m70[0x18];
    int unk88;
} CollisionWork;

extern s128 ZeroVector;
extern int func_000A5028(CollisionDB *);
extern void *iosMallocAlign(int, int, int);
extern void *iosMallocInGarbagePtn(int, int);
extern void vschedSetNextFrameForceGarbage(void);
extern void InitTwoWayLink(void *, int);
extern void RelocateCollisionWork(CollisionWork *, CollisionDB *);
extern void InitModifiedManager(void *, int);
extern void FlushModifiedManager(void *);
extern void iosMallocSetExecGarbageCallback(void *, void *, int);
extern char func_000AE838[];

#define INIT_MM(m, n) do { InitModifiedManager(m, n); } while (0)
#define FLUSH_MM(m) do { FlushModifiedManager(m); } while (0)

CollisionWork *InitCollisionWork(int heap, CollisionDB *db, int arg, int garbage)
{
    CollisionWork *w;
    int n;
    int a;
    int b;
    int i;
    int j;
    MMSet *m;

    if (garbage != 0)
        w = iosMallocInGarbagePtn(func_000A5028(db), 0x10);
    else
        w = iosMallocAlign(heap, func_000A5028(db), 0x10);
    if (w == 0) {
        vschedSetNextFrameForceGarbage();
    } else {
    w->unk88 = arg;
    InitTwoWayLink((char *)w + 0x10, 0);
    RelocateCollisionWork(w, db);
    n = db->count;
    a = db->a;
    b = db->b;
    for (i = 0; i < n; i++) {
        int y = db->ary[i].y;
        char *p = w->mm[i].m[0];
        int x = db->ary[i].x;

        INIT_MM(p, x);
        INIT_MM(w->mm[i].m[1], x);
        INIT_MM(w->mm[i].m[2], y);
        INIT_MM(w->mm[i].m[3], y);
    }
    INIT_MM(w->m28, b);
    INIT_MM(w->m40, b);
    INIT_MM(w->m58, a);
    INIT_MM(w->m70, a);
    w->unk20 = 0x80000000;
    m = w->mm;
    w->pos = ZeroVector;
    for (j = 0; j < n; j++) {
        FlushModifiedManager(m->m[0]);
        FlushModifiedManager(m->m[2]);
        FlushModifiedManager(m->m[3]);
        FlushModifiedManager(m->m[1]);
        m++;
    }
    if (b != 0) {
        FlushModifiedManager(w->m28);
        FlushModifiedManager(w->m40);
    }
    if (a != 0) {
        FlushModifiedManager(w->m58);
        FlushModifiedManager(w->m70);
    }
    w->unk1C = 0;
    if (garbage != 0)
        iosMallocSetExecGarbageCallback(w, func_000AE838, arg);
    }
    return w;
}
#endif
