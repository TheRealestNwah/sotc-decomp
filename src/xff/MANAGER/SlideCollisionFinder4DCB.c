/* Parked: CB variant of SlideCollisionFinder4D (same inlined collision-attribute decode); see that file for notes. */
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
typedef struct { char pad0[0x184]; CollisionFile *collision; } LayoutClass;
typedef struct { void *object; unsigned int packed; } CollisionReference;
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
static inline void *attributeAddress(CollisionReference *reference)
{
    CollisionResource *resource = GetLayoutClass(reference->object)->collision->resource;
    int index = collisionAttributeIndex(reference);
    return resource->attributes + index * 16;
}
typedef int s128 __attribute__((mode(TI)));
typedef struct { char pad0[0x20]; CollisionReference ref; char tail[0x28]; } CollisionHit;
typedef struct { long long b[6]; } Blk30;
typedef struct { char b[0x30]; int have; } HitCopy;
typedef struct { char pad0[0x30]; CollisionHit best; int have; } Finder;
extern int ClipCollisionFinderWithKeep4DSlopeLimit(CollisionHit *, void *, void *, int, int, float, float);
extern int ClipCollisionFinderWithKeep4DSlopeLimitCB(CollisionHit *, void *, void *, int, int, void *, void *, void *, float, float);
extern int func_000A43F8(void *, void *, void *, int, int, float, float, void *, void *);

#ifdef NONMATCHING
/* Parked: 2 words differ with -fno-strict-aliasing (set for this file in config/ee_cflags.json; was 64). Written like the matched SlideCollisionFinder4D, with the two vector copies and a3/t0 in one stack struct. Left: the Original stores t0 before the second vector, ours after. */
int SlideCollisionFinder4DCB(char *finder_, s128 *p, s128 *q, int a3, int t0, void *filter, void *user, float f12, float f13)
{
    register char *finder asm("$21") = finder_;
    CollisionHit hit;
    struct { s128 pc; s128 qc; int a3; int t0; } L;
    HitCopy *keep = (HitCopy *)(finder + 0x30);
    CollisionReference *ref;
    CollisionHit *h;
    s128 *qq;
    int ok;
    int r;

    L.pc = *p;
    { s128 t = *q; L.a3 = a3; L.t0 = t0; L.qc = t; }
    keep->have = 0;
    if (filter != 0) {
        qq = &L.qc;
        ok = ClipCollisionFinderWithKeep4DSlopeLimitCB(&hit, &L.pc, qq, a3, t0, filter, 0, user, f12, f13);
    } else {
        qq = &L.qc;
        ok = ClipCollisionFinderWithKeep4DSlopeLimit(&hit, &L.pc, qq, a3, t0, f12, f13);
    }
    if (ok != 0) {
        h = &hit;
        if (keep->have == 0) {
            ref = &h->ref;
            if ((int)(*(unsigned long *)attributeAddress(ref) & 1) != 0) {
                {
                    unsigned long *d = (unsigned long *)keep, *s = (unsigned long *)h;
                    unsigned long x1 = s[1], x0 = s[0];
                    d[1] = x1;
                    d[0] = x0;
                    d[2] = s[2];
                    d[3] = s[3];
                    d[4] = s[4];
                    d[5] = s[5];
                }
                keep->have = 1;
            }
        }
        r = func_000A43F8(finder, &hit, qq, L.a3, L.t0, f12, f13, filter, user);
    } else {
        r = 0;
    }
    return r;
}
#else
extern int SlideCollisionFinder4DCB(char *, s128 *, s128 *, int, int, void *, void *, float, float);
#endif
