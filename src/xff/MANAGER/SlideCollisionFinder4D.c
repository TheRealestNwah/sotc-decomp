/* Parked: 8 diffs with -fno-strict-aliasing (was 55), same length (135 words). Clips a 4D slide segment against the finder (ClipCollisionFinderWithKeep4DSlopeLimit with copies of both input quads at sp+0x50/0x60), then, when the finder has no kept hit yet, reads the hit collision attribute with the same node/plane decode as CollisionPlaneJudgeCallbackParticle and, if bit 0 is set, copies the 0x30-byte hit into finder+0x30 and marks it kept; always finishes with func_000A43F8. Taking &hit.ref before the keep test gives the Original's branch shape, the copy is written out in doublewords, and the callee's prototype takes its floats first. Remaining: the Original sets up the hit pointer (s3) before ref (s0), reads the first GetLayoutClass argument as 0x20(sp) rather than through s0, and has a1/a2 the other way round in the decode. */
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
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    CollisionResource *resource = GetLayoutClass(reference->object)->collision->resource;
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
/* Floats first: the EABI registers are the same, and the Original sets up f12/f13 before a3/t0. */
extern int func_000A43F8(void *, void *, void *, float, float, int, int, int, int);

#ifdef NONMATCHING
int SlideCollisionFinder4D(char *finder_, s128 *p, s128 *q, int a3, int t0, float f12, float f13)
{
    register char *finder asm("$21") = finder_;
    CollisionHit hit;
    s128 pc = *p;
    s128 qc = *q;
    HitCopy *keep = (HitCopy *)(finder + 0x30);
    CollisionReference *ref;
    int r;

    keep->have = 0;
    if (ClipCollisionFinderWithKeep4DSlopeLimit(&hit, &pc, &qc, a3, t0, f12, f13) != 0) {
        ref = &hit.ref;
        if (keep->have == 0) {
            CollisionHit *h = &hit;
            if ((int)(*(unsigned long *)attributeAddress(ref) & 1) != 0) {
                {
                    /* The Original copies the hit in doublewords, the second before the first. */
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
        r = func_000A43F8(finder, &hit, &qc, f12, f13, a3, t0, 0, 0);
    } else {
        r = 0;
        __asm__ volatile("");
    }
    return r;
}
#endif
