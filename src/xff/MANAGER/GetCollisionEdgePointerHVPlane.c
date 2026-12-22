/* Builds the horizontal and vertical planes through a collision edge: rejects near-horizontal surfaces, then crosses the edge direction with the surface normal and with the Y axis. The cached plane helpers are GetCollisionDBPlaneNormalZQuaternion's with a single exit; the plane-distance macro names its output twice. Needs -fno-strict-aliasing so the helper frames share the later vectors' stack slots. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { char pad0[0x3C]; int attribute; } CollisionPlane;
typedef struct { char pad0[0x54]; int *planeIndices; char pad58[0x38]; } CollisionNode;
typedef struct {
    char pad0[8]; CollisionNode *nodes;
    char padC[8]; void *vertices; CollisionPlane *planes;
} CollisionResource;
typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;
typedef struct { char pad0[8]; unsigned char *flags; char padC[8]; s128 *values; } Cache;
typedef struct { char pad0[0x24]; void *nodes; char geometry[0x30]; Cache plane; Cache surf; } CollisionModel;
typedef struct { char pad0[8]; void *matrices; char padC[0x14]; CollisionModel *model; char pad24[0xC]; } CollisionRuntime;
typedef struct { char pad0[0x154]; CollisionRuntime runtime; CollisionFile *collision; } LayoutClass;
typedef struct { void *object; unsigned int packed; } CollisionReference;
extern LayoutClass *GetLayoutClass(void *);
extern s128 *getLayoutClassCollisionIndepSurfBoundary(LayoutClass *, int, int);
extern s128 *func_00099EC8(LayoutClass *, int, int);
extern void func_000999E0(int *, int *, LayoutClass *, int, int);
extern void GetPlaneFittingVector(void *, void *, void *);
extern void func_0009AE78(void *, void *, void *, void *, void *, CollisionNode *, void *, CollisionPlane *);
extern void EntryModifiedManager(void *, int);
extern s128 *func_0009B408(LayoutClass *, int);
extern void GetQuaternionByAxisDirZY(s128 *, s128 *, Vec4 *);

static inline void computePlane(float *out, int *v)
{
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[0]) : "memory");
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n""vsub.xyzw vf31, vf29, vf30\n""vmove.xyzw vf18, vf31\n""vmove.xyzw vf29, vf30\n" : : "r"(v[1]) : "memory");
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
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n""lqc2 vf5, 0x0(%1)\n""vmul.xyz vf5, vf4, vf5\n""vaddy.x vf5, vf5, vf5y\n""vaddz.x vf5, vf5, vf5z\n""vsubw.xyzw vf6, vf0, vf0w\n""vsubx.w vf4, vf6, vf5x\n""sqc2 vf4, 0x0(%0)\n" : : "r"(out), "r"(v[0]) : "memory");
}

static inline s128 *getPlane(LayoutClass *layout, int plane)
{
    Cache *cache = &layout->runtime.model->plane;
    s128 *entry = &cache->values[plane];

    if (cache->flags[plane] == 0) {
        int v[4];
        int aux[8];
        CollisionRuntime *rt = &layout->runtime;
        CollisionResource *resource = layout->collision->resource;

        func_0009AE78(v, aux, rt->model->geometry, rt->model->nodes, rt->matrices, resource->nodes,
                      resource->vertices, &resource->planes[plane]);
        computePlane((float *)entry, v);
        EntryModifiedManager(cache, plane);
    }
    return entry;
}

static inline s128 *getIndepPlane(LayoutClass *layout, int node, int shape)
{
    Cache *cache = (Cache *)((char *)layout->runtime.model->nodes + node * 0x60 + 0x30);
    s128 *entry = &cache->values[shape];

    if (cache->flags[shape] == 0) {
        int v[4];
        int aux[4];

        func_000999E0(v, aux, layout, node, shape);
        computePlane((float *)entry, v);
        __asm__("" : : "r"(entry), "r"(entry));
        EntryModifiedManager(cache, shape);
    }
    return entry;
}

extern float YUnitVector[];
extern int GetCollisionEdgePointerGlobalVerticalPlane(int *, Vec4 *, Vec4 *, CollisionReference *);

#define CROSS(dst, a, b) \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n" "lqc2 vf6, 0x0(%2)\n" "vopmula.xyz ACC, vf5, vf6\n" "vopmsub.xyz vf7, vf6, vf5\n" "vsub.w vf7, vf7, vf7\n" "sqc2 vf7, 0x0(%0)\n" : : "r"(dst), "r"(a), "r"(b) : "memory")
#define NORMALIZE(v) \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" "vmul.xyz vf7, vf5, vf5\n" "vmulax.w ACC, vf0, vf7x\n" "vmadday.w ACC, vf0, vf7y\n" "vmaddz.w vf7, vf0, vf7z\n" "vrsqrt Q, vf0w, vf7w\n" "vwaitq\n" "vmulq.xyz vf5, vf5, Q\n" "sqc2 vf5, 0x0(%0)\n" : : "r"(v) : "memory")
#define PLANE_D(n, p) \
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n" "lqc2 vf5, 0x0(%1)\n" "vmul.xyz vf5, vf4, vf5\n" "vaddy.x vf5, vf5, vf5y\n" "vaddz.x vf5, vf5, vf5z\n" "vsubw.xyzw vf6, vf0, vf0w\n" "vsubx.w vf4, vf6, vf5x\n" "sqc2 vf4, 0x0(%0)\n" : : "r"(n), "r"(p), "r"(n) : "memory")
#define SCALE(dst, src, k) \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n" "qmtc2.ni %2, vf6\n" "vmulx.xyz vf5, vf5, vf6x\n" "sqc2 vf5, 0x0(%0)\n" : : "r"(dst), "r"(src), "r"(k) : "memory")

int GetCollisionEdgePointerHVPlane(Vec4 *outH, Vec4 *outDir, Vec4 *outBack, Vec4 *outV, CollisionReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);
    float *plane;
    if (reference->packed & 0x80000000) {
        plane = (float *)getIndepPlane(layout, nodeIndex, shapeIndex);
    } else {
        nodeIndex = layout->collision->resource->nodes[nodeIndex].planeIndices[shapeIndex];
        plane = (float *)getPlane(layout, nodeIndex);
    }
    {
    int pts[4];
    Vec4 normal;
    Vec4 dir;
    Vec4 h;
    Vec4 v;
    int sign;
    int *p0, *p1;

    {
        register float *n __asm__("$4") = plane;
        float y = n[1];
        __asm__("" : : "r"(n));
        if (y < 0.0f ? y < -0.95f : 0.95f < y)
            return 0;
    }
    sign = 1;
    if (GetCollisionEdgePointerGlobalVerticalPlane(pts, &normal, &dir, reference) == 0)
        return 0;
    p0 = (int *)pts[0];
    p1 = (int *)pts[1];
    if (outDir != 0)
        outDir->q = dir.q;
    CROSS(&h, &normal, &dir);
    NORMALIZE(&h);
    if (h.f[1] < 0.0f)
        sign = -1;
    if (outH != 0) {
        outH->q = h.q;
        PLANE_D(outH, p0);
    }
    CROSS(&v, YUnitVector, &dir);
    NORMALIZE(&v);
    if (outV != 0) {
        outV->q = v.q;
        PLANE_D(outV, p1);
    }
    if (outBack != 0) {
        SCALE(outBack, &v, -1.0f);
        PLANE_D(outBack, p0);
    }
    return sign;
    }
}
