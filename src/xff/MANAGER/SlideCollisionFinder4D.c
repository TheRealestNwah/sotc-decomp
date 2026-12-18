/* 55 diffs with -fno-strict-aliasing (59 before finder was pinned to $s5; was 69; empty asms after the *(Blk30 *)keep = *(Blk30 *)h copy and after r = 0, found by tools/sweep.py), same length (135 words). Clips a 4D slide segment against the finder (ClipCollisionFinderWithKeep4DSlopeLimit with copies of both input quads at sp+0x50/0x60), then, when the finder has no kept hit yet, reads the hit collision attribute with the same node/plane decode as CollisionPlaneJudgeCallbackParticle and, if bit 0 is set, copies the 0x30-byte hit into finder+0x30 and marks it kept; always finishes with func_000A43F8. Laundering the hit pointer through an empty asm makes the 0x30-byte copy interleave its loads and stores like the Original (73 -> 69). Remaining: f12/f13 homes are swapped (f20/f21), the keep->have = 0 store belongs in the Clip call delay slot, the return-0 path sets v0 explicitly and branches to a second epilogue, the first GetLayoutClass argument is read as 0x20(sp), and the block copy pairs words 8/0 rather than 0/8. */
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
extern int func_000A43F8(void *, void *, void *, int, int, float, float, int, int);

#ifdef NONMATCHING
int SlideCollisionFinder4D(char *finder_, s128 *p, s128 *q, int a3, int t0, float f12, float f13)
{
    register char *finder asm("$21") = finder_;
    CollisionHit hit;
    s128 pc = *p;
    s128 qc = *q;
    HitCopy *keep = (HitCopy *)(finder + 0x30);
    int r;

    keep->have = 0;
    if (ClipCollisionFinderWithKeep4DSlopeLimit(&hit, &pc, &qc, a3, t0, f12, f13) != 0) {
        if (keep->have == 0) {
            CollisionHit *h = &hit;
            CollisionReference *ref = &h->ref;
            if ((int)(*(unsigned long *)attributeAddress(ref) & 1) != 0) {
                __asm__("" : "+r"(h));
                *(Blk30 *)keep = *(Blk30 *)h;
                __asm__ volatile("");
                keep->have = 1;
            }
        }
        r = func_000A43F8(finder, &hit, &qc, a3, t0, f12, f13, 0, 0);
    } else {
        r = 0;
        __asm__ volatile("");
    }
    return r;
}
#endif
