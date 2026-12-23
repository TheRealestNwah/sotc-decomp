/* Like SlideCollisionFinder4D, with an optional filter callback: clips a segment against the finder, keeps the first
 * hit whose collision attribute has bit 0 set, then continues in func_000A43F8. bestSlot and keepHit take the address
 * of a pointer variable: gcc then no longer knows that the result can't overlap the stack, so it keeps the order of
 * the Original's loads and stores. Needs -fno-strict-aliasing. The position of the float parameters in the
 * prototypes only sets the argument setup order (the EABI registers are the same). */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { void *object; unsigned int packed; } CollisionReference;
typedef struct { Vec4 position; Vec4 auxiliary; CollisionReference geometry; } KeepResult;
typedef struct { KeepResult hit; int have; } HitSlot;
typedef struct {
    KeepResult hit;
    HitSlot best;
    int lowest;
    int highest;
} SlideResult;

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
    char padC[0xC]; CollisionPlane *planes;
    char pad1C[0x18]; char *attributes;
} CollisionResource;
typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;
typedef struct { char pad0[0x20]; int level; } LayoutLevel;
typedef struct { char pad0[0x174]; LayoutLevel *level; char pad178[0xC]; CollisionFile *collision; } LayoutClass;
extern LayoutClass *GetLayoutClass(void *);
static inline int collisionAttributeIndex(CollisionReference *reference)
{
    int nodeIndex;
    int shapeIndex;
    CollisionResource *resource;
    shapeIndex = reference->packed & 0xFFFFFF;
    nodeIndex = (reference->packed >> 24) & 0x7F;
    resource = GetLayoutClass(reference->object)->collision->resource;
    if ((int)reference->packed < 0) {
        CollisionNode *node = &resource->nodes[nodeIndex];
        if (node->packed != 0)
            return ((PackedCollisionShape *)node->shapes)[shapeIndex].attribute;
        return ((FullCollisionShape *)node->shapes)[shapeIndex].attribute;
    }
    return resource->planes[resource->nodes[nodeIndex].planeIndices[shapeIndex]].attribute;
}
static inline void *attributeAddress(void *obj, CollisionReference *reference)
{
    CollisionResource *resource = GetLayoutClass(obj)->collision->resource;
    int index = collisionAttributeIndex(reference);
    return resource->attributes + index * 16;
}

static inline HitSlot *bestSlot(SlideResult **result)
{
    return &(*result)->best;
}

static inline void keepHit(HitSlot **slot, KeepResult *hit)
{
    HitSlot *best = *slot;
    if (best->have == 0) {
        CollisionReference *ref = &hit->geometry;
        if ((int)(*(unsigned long *)attributeAddress(ref->object, ref) & 1) != 0) {
            /* Copied in doublewords, the second before the first. */
            unsigned long *d = (unsigned long *)best, *s = (unsigned long *)hit;
            unsigned long x1 = s[1], x0 = s[0];
            d[1] = x1;
            d[0] = x0;
            d[2] = s[2];
            d[3] = s[3];
            d[4] = s[4];
            d[5] = s[5];
            best->have = 1;
        }
    }
}

extern int ClipCollisionFinderWithKeep4DSlopeLimit(void *, void *, void *, float, float, int, int);
extern int ClipCollisionFinderWithKeep4DSlopeLimitCB(void *, void *, void *, int, int, float, float, void *, void *,
                                                    void *);
extern int func_000A43F8(void *, void *, void *, float, float, int, int, void *, void *);

int SlideCollisionFinder4DCB(SlideResult *out, Vec4 *p, Vec4 *q, float slope, float push, int group, int judge,
                             void *filter, void *user)
{
    KeepResult hit;
    Vec4 spare[2]; /* unused, but in the Original's stack frame */
    Vec4 from;
    Vec4 to;
    HitSlot *best = bestSlot(&out);
    void *end;
    int ok;
    int r;

    from.q = p->q;
    to.q = q->q;
    best->have = 0;
    if (filter != 0) {
        end = &to;
        ok = ClipCollisionFinderWithKeep4DSlopeLimitCB(&hit, &from, end, group, judge, slope, push, filter, 0, user);
    } else {
        end = &to;
        ok = ClipCollisionFinderWithKeep4DSlopeLimit(&hit, &from, end, slope, push, group, judge);
    }
    if (ok != 0) {
        keepHit(&best, &hit);
        r = func_000A43F8(out, &hit, end, slope, push, group, judge, filter, user);
        return r;
    }
    return 0;
}
