/* Clips the segment start-finish against one wall of a wall finder: the vertical quad above a collision edge, moved
 * out by radius, then the two bevels towards the neighbouring edges' walls. The wall's up direction is the finder's
 * own or, if it has none, the edge's surface normal. Returns 0 for a miss, 3 or 4 for a hit on the quad or a bevel,
 * and 5 or 6 when the clip result is 2. The surface plane helpers are GetCollisionEdgePointerGlobalVerticalPlane's.
 * Needs -fno-strict-aliasing so the helper frames share stack slots. */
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
typedef struct { char pad0[0x24]; void *nodes; char geometry[16]; } CollisionModel;
typedef struct {
    char pad0[8]; void *matrices;
    char padC[0x14]; CollisionModel *model;
    char pad24[0xC];
} CollisionRuntime;
typedef struct { char pad0[0x154]; CollisionRuntime runtime; CollisionFile *collision; } LayoutClass;
typedef struct { void *object; unsigned int packed; int edge; } CollisionReference;
typedef struct { char pad0[8]; unsigned char *flags; char padC[8]; Vec4 *values; } PlaneCache;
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

typedef struct { Vec4 geometry[4]; Vec4 position; } CollisionPoint;
typedef struct { CollisionReference edge; CollisionReference *previous; CollisionReference *next; } WallEntry;
typedef struct {
    Vec4 direction;
    char pad10[2];
    signed char reversed;
    char pad13[1];
    int ownDirection;
    float height;
    char pad1C[4];
    int count;
    WallEntry *entries;
} WallFinderView;
extern int RO_001407D8[];
extern int RO_001407E8[];
extern void CompletePlaneD(Vec4 *, Vec4 *);
extern int clipVectorPlaneVolume(Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *);

static inline void planeVertices(int *out, CollisionRuntime *runtime, CollisionResource *resource, int nodeIndex,
                                 int shapeIndex)
{
    CollisionModel *model = runtime->model;
    func_0009AE78(out, 0, model->geometry, model->nodes, runtime->matrices,
        resource->nodes, resource->vertices,
        &resource->planes[resource->nodes[nodeIndex].planeIndices[shapeIndex]]);
}

static inline void edgePoints(Vec4 **out, CollisionReference *reference)
{
    int vertices[4];
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int edge = reference->edge;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000)
        func_000999E0(vertices, 0, layout, nodeIndex, shapeIndex);
    else
        planeVertices(vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    out[0] = (Vec4 *)vertices[edge];
    out[1] = (Vec4 *)vertices[RO_001407D8[edge]];
}

static inline void edgePoints3(Vec4 **out, CollisionReference *reference)
{
    int vertices[4];
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int edge = reference->edge;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000)
        func_000999E0(vertices, 0, layout, nodeIndex, shapeIndex);
    else
        planeVertices(vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    out[0] = (Vec4 *)vertices[edge];
    out[1] = (Vec4 *)vertices[RO_001407D8[edge]];
    out[2] = (Vec4 *)vertices[RO_001407E8[edge]];
}

static inline Vec4 *getPlane(LayoutClass *layout, int plane)
{
    PlaneCache *cache = (PlaneCache *)((char *)layout->runtime.model + 0x58);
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
    PlaneCache *cache = (PlaneCache *)((char *)layout->runtime.model->nodes + node * 0x60 + 0x30);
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

/* The scaled normal of the wall through the neighbour's edge, its up direction and the edge's point (0 or 1, swapped on
 * a reversed wall). */
static inline Vec4 *sideNormal(Vec4 *out, Vec4 **up, CollisionReference *reference, int fixed, WallFinderView *finder,
                               int reversed, int point, float radius)
{
    Vec4 *points[4];

    edgePoints3(points, reference);
    *up = fixed ? &finder->direction : surfacePlane(reference);
    {
        Vec4 edge;

        vu0_sub3(&edge, points[1], points[0]);
        if (reversed) {
            vu0_scale3(&edge, &edge, -1.0f);
            point = !point;
        }
        vu0_cross(out, &edge, *up);
        vu0_normalize3(out, out);
        vu0_scale3(out, out, radius);
        return points[point];
    }
}

static int func_000A2B30(CollisionPoint *out, Vec4 *outNormal, Vec4 *start, Vec4 *finish, WallEntry *entry,
                         float radius, WallFinderView *finder)
{
    Vec4 *pair[2];
    Vec4 end;
    Vec4 *p0;
    Vec4 *p1;
    int fixed;
    int reversed;
    float height;
    Vec4 *plane;
    Vec4 *up;
    int r;

    edgePoints(pair, &entry->edge);
    end.q = finish->q;
    fixed = finder->ownDirection == 0;
    reversed = finder->reversed;
    height = finder->height;
    {
        Vec4 rise;
        Vec4 dir;

        plane = surfacePlane(&entry->edge);
        up = &finder->direction;
        if (!fixed)
            up = plane;
        if (fixed && vu0_dot3(plane, up) < 0.0f)
            return 0;
        vu0_scale3(&rise, up, height);
        if (reversed) {
            p0 = pair[1];
            p1 = pair[0];
        } else {
            p0 = pair[0];
            p1 = pair[1];
        }
        vu0_sub3(&dir, p1, p0);
        {
            Vec4 normal;
            Vec4 offset;
            Vec4 base;
            Vec4 hit;
            Vec4 diagonal;

            vu0_cross(&normal, &dir, up);
            vu0_normalize3(&normal, &normal);
            CompletePlaneD(&normal, p0);
            vu0_scale3(&offset, &normal, radius);
            vu0_add3(&base, p0, &offset);
            vu0_add3(&diagonal, &dir, &rise);
            r = clipVectorPlaneVolume(&end, &hit, start, &end, &base, p0, &diagonal, &dir);
            if (r == 0)
                r = clipVectorPlaneVolume(&end, &hit, start, &end, &base, p0, &rise, &diagonal);
            if (r != 0) {
                out->position.q = end.q;
                outNormal->q = hit.q;
                return r == 2 ? 5 : 3;
            }
            {
                CollisionReference *side = reversed ? entry->next : entry->previous;

                if (side != 0) {
                    Vec4 cap;
                    Vec4 *capUp;
                    Vec4 *p = sideNormal(&cap, &capUp, side, fixed, finder, reversed, 0, radius);

                    if (!fixed || planeDist(&normal, p) < 0.0f) {
                        Vec4 span;

                        vu0_sub3(&span, &cap, &offset);
                        r = clipVectorPlaneVolume(&end, &hit, start, &end, &base, p0, &span, &rise);
                        if (r != 0) {
                            out->position.q = end.q;
                            outNormal->q = hit.q;
                            return r == 2 ? 6 : 4;
                        }
                    }
                }
            }
            {
                CollisionReference *side = reversed ? entry->previous : entry->next;

                if (side != 0) {
                    Vec4 base2;
                    Vec4 cap;
                    Vec4 span;
                    Vec4 capRise;
                    Vec4 *capUp;
                    Vec4 *p;

                    vu0_add3(&base2, p1, &offset);
                    p = sideNormal(&cap, &capUp, side, fixed, finder, reversed, 1, radius);
                    if (!fixed || planeDist(&normal, p) < 0.0f) {
                        vu0_sub3(&span, &cap, &offset);
                        vu0_scale4(&capRise, capUp, height);
                        vu0_add3(&span, &span, &capRise);
                        r = clipVectorPlaneVolume(&end, &hit, start, &end, &base2, p1, &rise, &span);
                        if (r != 0) {
                            out->position.q = end.q;
                            outNormal->q = hit.q;
                            return r == 2 ? 6 : 4;
                        }
                    }
                }
            }
            return 0;
        }
    }
}
