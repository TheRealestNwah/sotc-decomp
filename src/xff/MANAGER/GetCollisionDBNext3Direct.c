typedef struct { char pad0[0x30]; int attribute; } FullCollisionShape;
typedef struct { unsigned short attribute; char pad2[0x12]; } PackedCollisionShape;
typedef struct { char pad0[0x3C]; int attribute; } CollisionPlane;
typedef struct {
    char pad0[8];
    unsigned char packed;
    char pad9[0xB];
    void *shapes;
    char pad18[0x3C];
    int *planeIndices;
    char pad58[0x38];
} CollisionNode;
typedef struct {
    char pad0[8]; CollisionNode *nodes;
    char padC[8]; void *vertices; CollisionPlane *planes;
    char pad1C[0x18]; char *attributes;
} CollisionResource;
typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;
typedef struct { char pad0[0x24]; void *nodes; char geometry[16]; } CollisionModel;
typedef struct { char pad0[8]; void *matrices; char padC[0x14]; CollisionModel *model; char pad24[0xC]; } CollisionRuntime;
typedef struct { char pad0[0x154]; CollisionRuntime runtime; CollisionFile *collision; } LayoutClass;
typedef struct { void *object; unsigned int packed; } CollisionReference;
typedef struct { void *object; unsigned int packed; } CollisionNext;
extern LayoutClass *GetLayoutClass(void *);
#ifdef NONMATCHING
/* Parked: 17 words differ (was 60; obj pinned to $t0 gives 25 -> 17). Starts from an earlier unlanded 27-diff draft, plus an empty asm in the edge loop found by tools/sweep.py. GetCollisionDBEdgeInfo's $5 pin on the collision file shapes the head. Left: the edge loop's temporaries are numbered one register lower (t0-t4 vs t1-t5) and the 0x80000000 constant is loaded before the loop instead of inside it. */
int GetCollisionDBNext3Direct(CollisionNext *out, CollisionReference *reference)
{
    unsigned char b = ((unsigned char *)reference)[7];
    register CollisionFile *cf __asm__("$5") = GetLayoutClass(reference->object)->collision;
    CollisionNode *g = &cf->resource->nodes[b & 0x7F];

    if (g->packed != 0) {
        int i;
        unsigned short *p;
        CollisionNext *o;
        unsigned int hi, lo;
        CollisionResource *d;
        unsigned int k = reference->packed;
        int any;
        register void *obj asm("$8");
        lo = k & 0xFFFFFF;
        hi = (k >> 24) & 0x7F;
        d = GetLayoutClass(reference->object)->collision->resource;
        { CollisionNode *gr = d->nodes; gr += hi; p = (unsigned short *)((char *)gr->shapes + lo * 0x14 + 8); }
        any = 0;
        o = out;
        obj = reference->object;
        for (i = 2; i != -1; i--) {
            int ok = 0;
            if (!(p[0] & 0x8000)) {
                o->object = obj;
                ok = 1;
                __asm__ volatile("");
                o->packed = p[1] | 0x80000000;
            }
            if (ok != 0)
                any = 1;
            else
                o->object = 0;
            p += 2;
            o++;
        }
        return any;
    }
    {
        unsigned int key = reference->packed;
        int s1 = key & 0xFFFFFF;
        int s0 = (key >> 24) & 0x7F;
        CollisionResource *d = GetLayoutClass(reference->object)->collision->resource;
        int *p;
        CollisionNext *o;
        int i;
        int any;
        void *obj;

        if ((int)reference->packed < 0)
            { CollisionNode *gr = d->nodes; gr += s0; p = (int *)((char *)gr->shapes + s1 * 0x34 + 0xC); }
        else
            p = (int *)((char *)&d->planes[d->nodes[s0].planeIndices[s1]] + 0x18);
        any = 0;
        o = out;
        obj = reference->object;
        for (i = 2; i != -1; i--) {
            int a = p[1];
            int ok = 0;
            if (a != -1) {
                int v;
                o->object = obj;
                v = p[2];
                if (v < 0)
                    o->packed = ((v & 0x7FFFFFFF) << 24) | a | 0x80000000;
                else
                    o->packed = (v << 24) | a;
                ok = 1;
            }
            if (ok != 0)
                any = 1;
            else
                o->object = 0;
            p += 3;
            o++;
        }
        return any;
    }
}

#else
int GetCollisionDBNext3Direct(CollisionNext *out, CollisionReference *reference);
#endif
