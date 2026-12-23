/* Clips the segment start-finish against the bevels around one collision shape, moved out by radius. For each edge
 * whose neighbour's plane has the shape's centre behind it (a convex edge), clips against the piece between the moved
 * edge and the neighbour's moved plane, then the piece towards the vertex moved along its cached normal; an unset
 * vertex normal is filled from the shape's plane instead. Each hit shortens the segment. Returns 1 if there was any
 * hit. Shapes of packed nodes have 4-byte edge records, all others 12-byte ones. The surface plane helpers are
 * func_000A2B30's. Needs -fno-strict-aliasing so the helper frames share stack slots. */
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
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
typedef struct { char pad0[8]; unsigned char *flags; char padC[8]; Vec4 *values; } PlaneCache;
typedef struct { char vertices[0x18]; PlaneCache normals; PlaneCache planes; char pad48[0x18]; } NodeCaches;
typedef struct {
    char pad0[0x24]; NodeCaches *nodes;
    char geometry[0x18]; PlaneCache normals; PlaneCache planes;
} CollisionModel;
typedef struct {
    char pad0[8]; void *matrices;
    char padC[4]; Vec4 (*inverses)[4];
    char pad14[0xC]; CollisionModel *model;
    char pad24[0xC];
} CollisionRuntime;
typedef struct {
    char pad0[0xA0]; Vec4 scale;
    char padB0[0xA4]; CollisionRuntime runtime; CollisionFile *collision;
} LayoutClass;
typedef struct { void *object; unsigned int packed; } CollisionReference;
extern LayoutClass *GetLayoutClass(void *);
extern void func_000999E0(int *, int *, LayoutClass *, int, int);
extern void func_0009AE78(int *, int *, void *, void *, void *, CollisionNode *, void *, CollisionPlane *);
extern void EntryModifiedManager(void *, int);
static inline void computePlane(Vec4 *out, int *v)
{
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n"
                         : : "r"(v[0]) : "memory");
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vsub.xyzw vf31, vf29, vf30\n"
                         "vmove.xyzw vf18, vf31\n"
                         "vmove.xyzw vf29, vf30\n"
                         : : "r"(v[1]) : "memory");
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)" : : "r"(v[2]) : "memory");
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30");
    __asm__ __volatile__("vmove.xyzw vf29, vf18");
    __asm__ __volatile__("vmove.xyzw vf30, vf31");
    __asm__ __volatile__("vopmula.xyz ACC, vf29, vf30");
    __asm__ __volatile__("vopmsub.xyz vf31, vf30, vf29");
    __asm__ __volatile__("vsub.w vf31, vf31, vf31");
    __asm__ __volatile__("vmove.xyzw vf29, vf31");
    __asm__ __volatile__("vmul.xyz vf7, vf29, vf29");
    __asm__ __volatile__("vmulax.w ACC, vf0, vf7x");
    __asm__ __volatile__("vmadday.w ACC, vf0, vf7y");
    __asm__ __volatile__("vmaddz.w vf7, vf0, vf7z");
    __asm__ __volatile__("vrsqrt Q, vf0w, vf7w");
    __asm__ __volatile__("vwaitq");
    __asm__ __volatile__("vmulq.xyz vf29, vf29, Q");
    __asm__ __volatile__("vmove.xyzw vf31, vf29");
    __asm__ __volatile__("sqc2 vf31, 0x0(%0)" : : "r"(out) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf5, vf4, vf5\n"
                         "vaddy.x vf5, vf5, vf5y\n"
                         "vaddz.x vf5, vf5, vf5z\n"
                         "vsubw.xyzw vf6, vf0, vf0w\n"
                         "vsubx.w vf4, vf6, vf5x\n"
                         "sqc2 vf4, 0x0(%0)\n"
                         : : "r"(out), "r"(v[0]) : "memory");
}

typedef struct { int node; int index; } VertexRef;
typedef struct { unsigned short edge; unsigned short shape; } PackedEdge;
typedef struct { int edge; int shape; int node; } FullEdge;
typedef struct {
    void *object;
    unsigned int packed;
    float s;
    float t;
    Vec4 local;
    char pad20[0x10];
    int kind;
    char pad34[0xC];
    Vec4 position;
} CollisionPoint;
typedef struct { int index; PlaneCache *cache; } VertexNormal;
extern int RO_001407D8[];
extern int clipVectorPlaneVolume(Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *);
extern void GetCollisionDBSurfBoundary(Vec4 *, CollisionReference *);

static inline void planeVertices(int *out, VertexRef *refs, CollisionRuntime *runtime, CollisionResource *resource,
                                 int nodeIndex, int shapeIndex)
{
    CollisionModel *model = runtime->model;
    func_0009AE78(out, (int *)refs, model->geometry, model->nodes, runtime->matrices,
        resource->nodes, resource->vertices,
        &resource->planes[resource->nodes[nodeIndex].planeIndices[shapeIndex]]);
}

static inline Vec4 *getPlane(LayoutClass *layout, int plane)
{
    PlaneCache *cache = &layout->runtime.model->planes;
    Vec4 *entry = &cache->values[plane];

    if (cache->flags[plane] == 0) {
        int v[4];
        int aux[8];
        CollisionRuntime *rt = &layout->runtime;
        CollisionResource *resource = layout->collision->resource;

        func_0009AE78(v, aux, rt->model->geometry, rt->model->nodes, rt->matrices, resource->nodes,
                      resource->vertices, &resource->planes[plane]);
        computePlane(entry, v);
        /* Stand-in: one more use of entry gives it $s0 and the node index $s1, as in the Original. */
        __asm__("" : : "r"(entry));
        EntryModifiedManager(cache, plane);
    }
    return entry;
}

static inline Vec4 *getIndepPlane(LayoutClass *layout, int node, int shape)
{
    PlaneCache *cache = &layout->runtime.model->nodes[node].planes;
    Vec4 *entry = &cache->values[shape];

    if (cache->flags[shape] == 0) {
        int v[4];
        int aux[4];

        func_000999E0(v, aux, layout, node, shape);
        computePlane(entry, v);
        EntryModifiedManager(cache, shape);
    }
    return entry;
}

static inline Vec4 *surfacePlane(CollisionReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000) {
        return getIndepPlane(layout, nodeIndex, shapeIndex);
    } else {
        /* The plane index reuses nodeIndex, as in the Original's registers. */
        nodeIndex = layout->collision->resource->nodes[nodeIndex].planeIndices[shapeIndex];
        return getPlane(layout, nodeIndex);
    }
}

/* Two asm: only the second clobbers $2, so p can be in $2 as in the Original. */
static inline float planeDist(Vec4 *plane, Vec4 *p)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "vaddw.x vf6, vf6, vf5w\n"
                         : : "r"(plane), "r"(p));
    __asm__ __volatile__("qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : : "$2");
    return d;
}


static inline void mul3(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline CollisionNode *getNode(CollisionResource *resource, int nodeIndex)
{
    return &resource->nodes[nodeIndex];
}

static inline CollisionNode *getObjectNode(void *object, int nodeIndex)
{
    return getNode(GetLayoutClass(object)->collision->resource, nodeIndex);
}

static inline PackedEdge *packedEdges(CollisionReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;

    return (PackedEdge *)((char *)getObjectNode(reference->object, nodeIndex)->shapes + shapeIndex * 0x14 + 8);
}

static inline FullEdge *fullEdges(CollisionReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    CollisionResource *resource = GetLayoutClass(reference->object)->collision->resource;

    if (reference->packed & 0x80000000)
        return (FullEdge *)((char *)getNode(resource, nodeIndex)->shapes + shapeIndex * 0x34 + 0xC);
    return (FullEdge *)((char *)&resource->planes[resource->nodes[nodeIndex].planeIndices[shapeIndex]] + 0x18);
}

static inline int nextPacked(CollisionReference *out, void *object, PackedEdge *edge)
{
    if (edge->edge & 0x8000)
        return 0;
    out->object = object;
    out->packed = edge->shape | 0x80000000;
    return 1;
}

static inline int nextFull(CollisionReference *out, void *object, FullEdge *edge)
{
    int shape = edge->shape;
    int node;

    if (shape == -1)
        return 0;
    out->object = object;
    node = edge->node;
    if (node & 0x80000000)
        out->packed = (node << 24) | (shape | 0x80000000);
    else
        out->packed = (node << 24) | shape;
    return 1;
}

static inline void shapeVertices(Vec4 **out, VertexRef *refs, CollisionReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000) {
        int indices[4];

        func_000999E0((int *)out, indices, layout, nodeIndex, shapeIndex);
        refs[0].node = refs[1].node = refs[2].node = nodeIndex;
        refs[0].index = indices[0];
        refs[1].index = indices[1];
        refs[2].index = indices[2];
    } else {
        planeVertices((int *)out, refs, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
}

static inline void vertexNormal(VertexNormal *out, LayoutClass *layout, VertexRef *vertex)
{
    int node = vertex->node;

    out->index = vertex->index;
    if (node != -1)
        out->cache = &layout->runtime.model->nodes[node].normals;
    else
        out->cache = &layout->runtime.model->normals;
}

static inline void setPoint(CollisionPoint *out, CollisionReference *reference, Vec4 *position, float s, float t)
{
    out->position.q = position->q;
    out->s = s;
    out->t = t;
    out->object = reference->object;
    out->packed = reference->packed;
    if (reference->packed & 0x80000000) {
        LayoutClass *layout = GetLayoutClass(reference->object);

        out->kind = 2;
        vu0_apply(&out->local, layout->runtime.inverses[((unsigned char *)reference)[7] & 0x7F], position);
        mul3(&out->local, &out->local, &layout->scale);
    } else {
        out->kind = 3;
    }
}

#define HIT                                                                                                          \
    setPoint(out, reference, &hit, 0.0f, 0.0f);                                                                      \
    found = 1;                                                                                                       \
    end.q = hit.q;                                                                                                   \
    outNormal->q = normal.q;

/* A macro, not a function: the Original has both copies open-coded, with their variables in different slots. */
#define CLIP_SIDES(Edge, getEdges, nextEdge)                                                                         \
    {                                                                                                                \
        Vec4 offset;                                                                                                 \
        Edge *edge = getEdges(reference);                                                                            \
        int found = 0;                                                                                               \
        int i;                                                                                                       \
        Vec4 *plane = surfacePlane(reference);                                                                       \
        LayoutClass *layout = GetLayoutClass(reference->object);                                                     \
        Vec4 *v[4];                                                                                                  \
        Vec4 moved[3];                                                                                               \
        VertexRef vertices[3];                                                                                       \
        Vec4 end;                                                                                                    \
        Vec4 boundary;                                                                                               \
                                                                                                                     \
        end.q = finish->q;                                                                                           \
        GetCollisionDBSurfBoundary(&boundary, reference);                                                            \
        vu0_scale3(&offset, plane, radius);                                                                          \
        shapeVertices(v, vertices, reference);                                                                       \
        for (i = 0; i < 3; i++)                                                                                      \
            vu0_add3(&moved[i], v[i], &offset);                                                                      \
        for (i = 0; i < 3; i++, edge++) {                                                                            \
            CollisionReference next;                                                                                 \
                                                                                                                     \
            if (nextEdge(&next, reference->object, edge)) {                                                          \
                Vec4 *nextPlane = surfacePlane(&next);                                                               \
                                                                                                                     \
                if (planeDist(nextPlane, &boundary) < 0.0f) {                                                        \
                    Vec4 corner;                                                                                     \
                    Vec4 side;                                                                                       \
                    Vec4 bevel;                                                                                      \
                    Vec4 hit;                                                                                        \
                    Vec4 normal;                                                                                     \
                    VertexNormal vertex;                                                                             \
                    PlaneCache *cache;                                                                               \
                    int index;                                                                                       \
                                                                                                                     \
                    vu0_scale3(&corner, nextPlane, radius);                                                          \
                    vu0_add3(&corner, v[i], &corner);                                                                \
                    vu0_sub3(&side, &moved[RO_001407D8[i]], &moved[i]);                                              \
                    vu0_sub3(&bevel, &corner, &moved[i]);                                                            \
                    if (clipVectorPlaneVolume(&hit, &normal, start, &end, &moved[i], v[i], &side, &bevel) != 0) {    \
                        HIT                                                                                          \
                    }                                                                                                \
                    vertexNormal(&vertex, layout, &vertices[i]);                                                     \
                    cache = vertex.cache;                                                                            \
                    index = vertex.index;                                                                            \
                    if (cache->flags[index] == 0) {                                                                  \
                        cache->values[index].q = plane->q;                                                           \
                        EntryModifiedManager(cache, index);                                                          \
                    } else {                                                                                         \
                        Vec4 tip;                                                                                    \
                        Vec4 push;                                                                                   \
                                                                                                                     \
                        vu0_scale4(&push, &cache->values[index], radius);                                            \
                        vu0_add3(&tip, v[i], &push);                                                                 \
                        vu0_sub3(&side, &moved[i], &tip);                                                            \
                        vu0_sub3(&bevel, &corner, &tip);                                                             \
                        if (clipVectorPlaneVolume(&hit, &normal, start, &end, &tip, v[i], &side, &bevel) != 0) {     \
                            HIT                                                                                      \
                        }                                                                                            \
                    }                                                                                                \
                }                                                                                                    \
            }                                                                                                        \
        }                                                                                                            \
        return found;                                                                                                \
    }

static int func_000A1580(CollisionPoint *out, Vec4 *outNormal, Vec4 *start, Vec4 *finish, CollisionReference *reference,
                         float radius)
{
    if (getObjectNode(reference->object, ((unsigned char *)reference)[7] & 0x7F)->packed != 0) {
        CLIP_SIDES(PackedEdge, packedEdges, nextPacked)
    } else {
        CLIP_SIDES(FullEdge, fullEdges, nextFull)
    }
}
