/* Parked: 2 of 517 words differ, with -fno-strict-aliasing (set for this
 * file in config/ee_cflags.json); same length and frame. Debug display of
 * one collision triangle: draws it lifted along its plane normal by off,
 * then for each edge whose neighbour faces away, prints at the neighbour and
 * draws a second triangle with (r2, g2, b2).
 * What shaped it:
 * - getPlane keeps a separate entry variable and return in each arm (one
 *   shared variable gets copy-propagated and the two EntryModifiedManager
 *   calls merge at both sites). The first call is nested as scaleTo's
 *   argument, which keeps its stack temporaries apart from the later ones.
 * - The vertex fetch uses func_000999E0 directly in one arm and the
 *   planeVertices inline in the other; its test is packed & 0x80000000
 *   (the signed compare predicts the branch the other way).
 * - edge is filled field by field, object first.
 * - The print part is a plain block with p = &pos; iosInitKPrintfContext3D
 *   is declared with the floats before the two ints.
 * Stand-in: the unused asm input of entry in getPlane's first arm (entry
 * $s0, node index $s1).
 * - The neighbour's plane pointer is copied into a function-level p3 for
 *   scaleTo and the second distance test (permuter find); that separates the
 *   tied priorities of r2 and g2 ($f25/$f24).
 * Remaining: the delay slot of the fetch branch takes addiu $a1,$sp,0x30
 * where the Original takes daddu $a2,$s4. sched2 orders the address first
 * (longer chain) and reorg takes the first eligible instruction. Setting $a2
 * through a pinned variable before the if fills the slot but then $a3 is
 * set one instruction early (3 words). */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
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
typedef struct { char pad0[8]; unsigned char *flags; char padC[8]; long long (*values)[2]; } PlaneCache;
extern LayoutClass *GetLayoutClass(void *);
extern void func_000999E0(int *, int *, LayoutClass *, int, int);
extern void func_0009AE78(int *, int *, void *, void *, void *, CollisionNode *, void *, CollisionPlane *);
extern void EntryModifiedManager(void *, int);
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
static inline float *getPlane(CollisionReference *reference)
{
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    LayoutClass *layout = GetLayoutClass(reference->object);
    int v[4];
    int aux[4];
    int v2[4];
    int aux2[8];
    if (__builtin_expect((int)reference->packed < 0, 1)) {
        PlaneCache *cache = (PlaneCache *)((char *)((CollisionModel *)layout->runtime.model)->nodes + nodeIndex * 0x60 + 0x30);
        float *entry = (float *)&cache->values[shapeIndex];
        if (cache->flags[shapeIndex] == 0) {
            func_000999E0(v, aux, layout, nodeIndex, shapeIndex);
            computePlane(entry, v);
        __asm__("" : : "r"(entry));
            EntryModifiedManager(cache, shapeIndex);
        }
        return entry;
    } else {
        CollisionResource *resource = layout->collision->resource;
        CollisionRuntime *rt;
        int plane = resource->nodes[nodeIndex].planeIndices[shapeIndex];
        PlaneCache *cache = (PlaneCache *)((char *)layout->runtime.model + 0x58);
        float *entry = (float *)&cache->values[plane];
        if (cache->flags[plane] == 0) {
            rt = &layout->runtime;
            func_0009AE78(v2, aux2, rt->model->geometry, rt->model->nodes, rt->matrices,
                resource->nodes, resource->vertices, &resource->planes[plane]);
            computePlane(entry, v2);
            EntryModifiedManager(cache, plane);
        }
        return entry;
    }
}
static inline float planeDist(float *plane, float *p)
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

extern void GetCollisionDBSurfBoundary(Vec4 *, CollisionReference *);
extern int GetCollisionEdgePointerOtherSideDBData(CollisionReference *, void *);
extern void DebugDispTriangleVectorPointerArray(void **, float, float, float, float, int);
extern int iosInitKPrintfContext3D(void *, void *, float, float, float, float, int, int);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern int RO_0011A538[];

static inline void scaleTo(Vec4 *dst, float *src, float *k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(*(int *)k) : "memory");
}

static inline void addTo(Vec4 *dst, void *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void printAt(CollisionReference *other, Vec4 *vec)
{
    Vec4 pos;
    char ctx[0x40];
    Vec4 *p = &pos;

    GetCollisionDBSurfBoundary(p, other);
    pos.f[3] = 1.0f;
    addTo(p, p, vec);
    iosInitKPrintfContext3D(ctx, p, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1);
}

static inline void planeVertices(int *out, CollisionRuntime *runtime, CollisionResource *resource, int nodeIndex, int shapeIndex)
{
    CollisionModel *model = runtime->model;
    func_0009AE78(out, 0, model->geometry, model->nodes, runtime->matrices,
        resource->nodes, resource->vertices,
        &resource->planes[resource->nodes[nodeIndex].planeIndices[shapeIndex]]);
}
static inline void fullVertices(int *out, LayoutClass *layout, int nodeIndex, int shapeIndex)
{
    func_000999E0(out, 0, layout, nodeIndex, shapeIndex);
}
typedef struct { CollisionReference ref; int index; } EdgeReference;

void func_000A5A28(CollisionReference *reference, float r1, float g1, float b1, float u4, float u5, float u6,
    float r2, float g2, float b2, float a, float off)
{
    Vec4 moved[3];
    void *verts[4];
    void *ptrs[4];
    Vec4 vec;
    Vec4 bnd0;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);
    float *p3;
    int i;

    scaleTo(&vec, getPlane(reference), &off);
    GetCollisionDBSurfBoundary(&bnd0, reference);
    if (reference->packed & 0x80000000) {
        func_000999E0((int *)verts, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices((int *)verts, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
    for (i = 0; i < 3; i++) {
        addTo(&moved[i], verts[i], &vec);
        ptrs[i] = &moved[i];
    }
    DebugDispTriangleVectorPointerArray(ptrs, r1, g1, b1, a, reference->packed & 0x80000000);
    for (i = 0; i < 3; i++) {
        EdgeReference edge;
        CollisionReference other;
        Vec4 bnd1;
        float *p2;

        edge.ref.object = reference->object;
        edge.ref.packed = reference->packed;
        edge.index = i;
        GetCollisionDBSurfBoundary(&bnd1, reference);
        if (!GetCollisionEdgePointerOtherSideDBData(&other, &edge))
            continue;
        p2 = getPlane(&other);
        if (0.0f <= planeDist(p2, (float *)&bnd1))
            continue;
        p3 = p2;
        scaleTo(&vec, p3, &off);
        iosDlPushLayer(0x18);
        {
            Vec4 pos;
            char ctx[0x40];
            Vec4 *p = &pos;

            GetCollisionDBSurfBoundary(p, &other);
            pos.f[3] = 1.0f;
            addTo(p, p, &vec);
            iosInitKPrintfContext3D(ctx, p, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1);
        }
        iosDlPopLayer();
        if (planeDist(p3, (float *)&bnd1) < 0.0f) {
            Vec4 tmp;

            addTo(&tmp, verts[i], &vec);
            ptrs[0] = &moved[i];
            ptrs[1] = &moved[RO_0011A538[i]];
            ptrs[2] = &tmp;
            DebugDispTriangleVectorPointerArray(ptrs, r2, g2, b2, a, 1);
        }
    }
}
#endif
