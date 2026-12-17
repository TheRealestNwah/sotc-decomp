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
/* Parked: 52 words differ with -fno-strict-aliasing (64 before ok was pinned to $v0). GetCollisionDBEdgeInfo's $5 pin on the collision file and a $18 pin on reference shape the head; both loops' temporaries still get different registers, and the second loop doesn't hoist reference->object/out like the Original. */
int GetCollisionDBNext3(CollisionNext *out, CollisionReference *ref0)
{
    register CollisionReference *reference __asm__("$18") = ref0;
    unsigned char hi = ((unsigned char *)reference)[7];
    int nodeIndex;
    register CollisionFile *cf __asm__("$5") = GetLayoutClass(reference->object)->collision;
    CollisionResource *resource = cf->resource;
    int shapeIndex;
    unsigned int packed;
    int i;
    int n;
    register int ok asm("$2");
    CollisionNext *dst;
    void *obj;
    nodeIndex = hi & 0x7F;
    if (resource->nodes[nodeIndex].packed != 0) {
        unsigned short *p;
        packed = reference->packed;
        nodeIndex = packed >> 24;
        packed &= 0xFFFFFF;
        resource = GetLayoutClass(reference->object)->collision->resource;
        nodeIndex &= 0x7F;
        p = (unsigned short *)((char *)resource->nodes[nodeIndex].shapes + packed * 0x14 + 8);
        n = 0;
        dst = out;
        obj = reference->object;
        for (i = 2; i != -1; i--) {
            if ((p[0] & 0x7FFF) == 0) {
                ok = 0;
                if (!(p[0] & 0x8000)) {
                    dst->object = obj;
                    ok = 1;
                    dst->packed = p[1] | 0x80000000;
                }
                if (ok) {
                    dst++;
                    n++;
                }
            }
            p += 2;
        }
        return n;
    } else {
        int *p;
        packed = reference->packed;
        nodeIndex = (packed >> 24) & 0x7F;
        shapeIndex = packed & 0xFFFFFF;
        resource = GetLayoutClass(reference->object)->collision->resource;
        if ((int)reference->packed < 0) {
            p = (int *)((char *)resource->nodes[nodeIndex].shapes + shapeIndex * 0x34 + 0xC);
        } else {
            p = (int *)((char *)&resource->planes[resource->nodes[nodeIndex].planeIndices[shapeIndex]] + 0x18);
        }
        n = 0;
        for (i = 2; i != -1; i--) {
            if (p[0] == 0) {
                int a = p[1];
                ok = 0;
                if (a != -1) {
                    int v;
                    out->object = reference->object;
                    v = p[2];
                    if (v < 0)
                        out->packed = ((v & 0x7FFFFFFF) << 24) | a | 0x80000000;
                    else
                        out->packed = (v << 24) | a;
                    ok = 1;
                }
                if (ok) {
                    out++;
                    n++;
                }
            }
            p += 3;
        }
        return n;
    }
}
#else
int GetCollisionDBNext3(CollisionNext *out, CollisionReference *reference);
#endif
