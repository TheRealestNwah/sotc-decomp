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

static inline CollisionResource *getResource(void *object)
{
    return GetLayoutClass(object)->collision->resource;
}

static inline CollisionNode *getNode(void *object, int nodeIndex)
{
    return &getResource(object)->nodes[nodeIndex];
}

static inline int nextPacked(CollisionNext *dst, void *obj, unsigned short *p)
{
    if (p[0] & 0x8000)
        return 0;
    dst->object = obj;
    dst->packed = p[1] | 0x80000000;
    return 1;
}

/* The 0x80000000 constant goes through a $8-pinned asm copy so the loop rebuilds it each
   iteration like the Original; -fno-strict-aliasing orders the object store before the p[2] load. */
static inline int nextFull(CollisionNext *dst, void *obj, int *p)
{
    int a = p[1];
    int v;
    unsigned int m;
    if (a == -1)
        return 0;
    dst->object = obj;
    { register unsigned int t asm("$8") = 0x80000000; __asm__("" : "+r"(t)); m = t; }
    v = p[2];
    if (v < 0)
        dst->packed = ((v & 0x7FFFFFFF) << 24) | a | m;
    else
        dst->packed = (v << 24) | a;
    return 1;
}

static inline CollisionNode *nodeAt(CollisionResource *r, int i)
{
    return &r->nodes[i];
}

int GetCollisionDBNext3(CollisionNext *out, CollisionReference *reference)
{
    if (getNode(reference->object, ((unsigned char *)reference)[7] & 0x7F)->packed != 0) {
        unsigned short *p;
        unsigned int packed = reference->packed;
        int nodeIndex = (packed >> 24) & 0x7F;
        CollisionNext *dst;
        void *obj;
        int n, i;
        packed &= 0xFFFFFF;
        p = (unsigned short *)((char *)getNode(reference->object, nodeIndex)->shapes + packed * 0x14 + 8);
        n = 0;
        dst = out;
        obj = reference->object;
        for (i = 2; i != -1; i--) {
            if ((p[0] & 0x7FFF) == 0) {
                if (nextPacked(dst, obj, p)) {
                    dst++;
                    n++;
                }
            }
            p += 2;
        }
        return n;
    } else {
        int *p;
        unsigned int packed = reference->packed;
        int nodeIndex = (packed >> 24) & 0x7F;
        int shapeIndex = packed & 0xFFFFFF;
        CollisionResource *resource = getResource(reference->object);
        CollisionNext *dst;
        void *obj;
        int n, i;
        if ((int)reference->packed < 0) {
            p = (int *)((char *)nodeAt(resource, nodeIndex)->shapes + shapeIndex * 0x34 + 0xC);
        } else {
            p = (int *)((char *)&resource->planes[resource->nodes[nodeIndex].planeIndices[shapeIndex]] + 0x18);
        }
        n = 0;
        dst = out;
        obj = reference->object;
        for (i = 2; i != -1; i--) {
            if (p[0] == 0) {
                if (nextFull(dst, obj, p)) {
                    dst++;
                    n++;
                }
            }
            p += 3;
        }
        return n;
    }
}
