/* Allocates and initializes a collision work for a collision DB. The do-while (0) around each manager of the loop, with
 * the two counts read inside the first one, keeps gcc from merging the four entry offsets into one, as in the Original.
 * Needs -fno-strict-aliasing. */
typedef int s128 __attribute__((mode(TI)));
typedef struct ModMgr {
    char pad[0x14];
    int work;
} ModMgr;

typedef struct CollEntry {
    ModMgr m[4];
} CollEntry;

typedef struct CollSrc {
    int n0;
    char pad04[0xC];
    int n1;
    char pad14[0x7C];
} CollSrc;

typedef struct CollData {
    int pad0;
    int count;
    CollSrc *src;
    int n0;
    int n1;
} CollData;

typedef struct CollWork {
    s128 pos;
    char link[0xC];
    int unk1C;
    int unk20;
    CollEntry *entries;
    ModMgr m[4];
    int layout;
    char pad8C[4];
} CollWork;

extern s128 ZeroVector;
extern int func_000A5028(CollData *);
extern void *iosMallocAlign(int, int, int);
extern void *iosMallocInGarbagePtn(int, int);
extern void vschedSetNextFrameForceGarbage(void);
extern void InitTwoWayLink(void *, int);
extern void RelocateCollisionWork(CollWork *, CollData *);
extern void InitModifiedManager(ModMgr *, int);
extern void FlushModifiedManager(ModMgr *);
extern void iosMallocSetExecGarbageCallback(void *, void *, int);
extern char func_000AE838[];

#define INIT_MM(m, n) do { InitModifiedManager(m, n); } while (0)

CollWork *InitCollisionWork(int heap, CollData *db, int arg, int garbage)
{
    CollWork *w;
    CollEntry *e;
    int n;
    int a;
    int b;
    int i;
    int j;
    int n0;
    int n1;

    if (garbage != 0)
        w = iosMallocInGarbagePtn(func_000A5028(db), 0x10);
    else
        w = iosMallocAlign(heap, func_000A5028(db), 0x10);
    if (w == 0) {
        vschedSetNextFrameForceGarbage();
    } else {
        w->layout = arg;
        InitTwoWayLink(w->link, 0);
        RelocateCollisionWork(w, db);
        n = db->count;
        a = db->n1;
        b = db->n0;
        for (i = 0; i < n; i++) {
            do {
                n0 = db->src[i].n0;
                n1 = db->src[i].n1;
                InitModifiedManager(&w->entries[i].m[0], n0);
            } while (0);
            INIT_MM(&w->entries[i].m[1], n0);
            INIT_MM(&w->entries[i].m[2], n1);
            INIT_MM(&w->entries[i].m[3], n1);
        }
        INIT_MM(&w->m[0], b);
        INIT_MM(&w->m[1], b);
        INIT_MM(&w->m[2], a);
        INIT_MM(&w->m[3], a);
        w->unk20 = 0x80000000;
        e = w->entries;
        w->pos = ZeroVector;
        for (j = 0; j < n; j++) {
            FlushModifiedManager(&e->m[0]);
            FlushModifiedManager(&e->m[2]);
            FlushModifiedManager(&e->m[3]);
            FlushModifiedManager(&e->m[1]);
            e++;
        }
        if (b != 0) {
            FlushModifiedManager(&w->m[0]);
            FlushModifiedManager(&w->m[1]);
        }
        if (a != 0) {
            FlushModifiedManager(&w->m[2]);
            FlushModifiedManager(&w->m[3]);
        }
        w->unk1C = 0;
        if (garbage != 0)
            iosMallocSetExecGarbageCallback(w, func_000AE838, arg);
    }
    return w;
}
