/* Clips the segment a-b against one collision triangle: the plane from the plane cache (GetCollisionDBPlane's body),
 * the signed distances of both ends, the crossing point, the triangle's bounding sphere, then the S/T test
 * (GetSTPositionOfCollisionDB's body). Fills the hit record and returns 1 for a hit. */
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    char pad0[0x40];
} CollisionPlane;

typedef struct {
    char pad0[0x54];
    int *planeIndices;
    char pad58[0x38];
} CollisionNode;

typedef struct {
    char pad0[8];
    CollisionNode *nodes;
    char padC[8];
    void *vertices;
    CollisionPlane *planes;
} CollisionResource;

typedef struct {
    char pad0[0x20];
    CollisionResource *resource;
} CollisionFile;

typedef struct {
    char pad0[8];
    unsigned char *flags;
    char padC[8];
    Vec4 *values;
} PlaneCache;

typedef struct {
    char pad0[0x24];
    char *nodes;
    char geometry[0x30];
    PlaneCache planes;
} CollisionModel;

typedef struct {
    char pad0[8];
    void *matrices;
    char padC[4];
    Vec4 (*normalMatrices)[4];
    char pad14[0xC];
    CollisionModel *model;
    char pad24[0xC];
} CollisionRuntime;

typedef struct {
    char pad0[0xA0];
    Vec4 normalScale;
    char padB0[0xA4];
    CollisionRuntime runtime;
    CollisionFile *collision;
} LayoutClass;

typedef struct {
    void *object;
    unsigned int packed;
} CollisionReference;

typedef struct {
    void *object;
    unsigned int packed;
    float s;
    float t;
    Vec4 normal;
    char pad20[0x10];
    int kind;
    char pad34[0xC];
    Vec4 pos;
} Hit;

extern LayoutClass *GetLayoutClass(void *);
extern void GetCollisionDBSurfBoundary(Vec4 *, CollisionReference *);
extern void func_000999E0(Vec4 **, int *, LayoutClass *, int, int);
extern void func_0009AE78(Vec4 **, int *, void *, void *, void *, CollisionNode *, void *, CollisionPlane *);
extern void EntryModifiedManager(void *, int);

/* VU0 steps of the plane through v[0], v[1], v[2]: the working value is in vf29 or vf31, the operand in vf30. */
static inline void computePlane(Vec4 *out, Vec4 **v)
{
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)" : : "r"(v[0]) : "memory");
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vsub.xyzw vf31, vf29, vf30\n"
                         "vmove.xyzw vf18, vf31\n"
                         "vmove.xyzw vf29, vf30\n"
                         : : "r"(v[1]) : "memory");
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)" : : "r"(v[2]) : "memory");
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30");
    __asm__ __volatile__("vmove.xyzw vf29, vf18\n"
                         "vmove.xyzw vf30, vf31");
    __asm__ __volatile__("vopmula.xyz ACC, vf29, vf30\n"
                         "vopmsub.xyz vf31, vf30, vf29\n"
                         "vsub.w vf31, vf31, vf31");
    __asm__ __volatile__("vmove.xyzw vf29, vf31\n"
                         "vmul.xyz vf7, vf29, vf29\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf29, vf29, Q");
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

/* The reference's plane, computed on first use (GetCollisionDBPlane's body). */
static inline Vec4 *getPlane(CollisionReference *reference)
{
    unsigned int packed = reference->packed;
    int shapeIndex = packed & 0xFFFFFF;
    int nodeIndex = (packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);
    Vec4 *entry;
    Vec4 *v[4];
    int aux[4];
    Vec4 *v2[4];
    int aux2[8];

    if (reference->packed & 0x80000000) {
        PlaneCache *cache = (PlaneCache *)(layout->runtime.model->nodes + nodeIndex * 0x60 + 0x30);

        entry = &cache->values[shapeIndex];
        if (cache->flags[shapeIndex] == 0) {
            func_000999E0(v, aux, layout, nodeIndex, shapeIndex);
            computePlane(entry, v);
            EntryModifiedManager(cache, shapeIndex);
        }
        return entry;
    } else {
        CollisionResource *resource = layout->collision->resource;
        CollisionRuntime *rt;
        int plane = resource->nodes[nodeIndex].planeIndices[shapeIndex];
        PlaneCache *cache = &layout->runtime.model->planes;

        entry = &cache->values[plane];
        if (cache->flags[plane] == 0) {
            rt = &layout->runtime;
            func_0009AE78(v2, aux2, rt->model->geometry, rt->model->nodes, rt->matrices, resource->nodes,
                          resource->vertices, &resource->planes[plane]);
            computePlane(entry, v2);
            EntryModifiedManager(cache, plane);
        }
        return entry;
    }
}

/* Barycentric s,t of p in the triangle spanned by a and b (GetSTPositionOfVectorPlane). */
static inline void getST(float *s, float *t, Vec4 *a, Vec4 *b, Vec4 *p)
{
    float rs;
    float rt;

    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "lqc2 vf7, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(p));
    __asm__ __volatile__("vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf8, vf6, vf5\n"
                         "vsub.w vf8, vf8, vf8\n"
                         "vopmula.xyz ACC, vf8, vf6\n"
                         "vopmsub.xyz vf9, vf6, vf8\n"
                         "vsub.w vf9, vf9, vf9\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf7\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf5\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s %0, $f2, $f3\n"
                         "vopmula.xyz ACC, vf8, vf5\n"
                         "vopmsub.xyz vf9, vf5, vf8\n"
                         "vsub.w vf9, vf9, vf9\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf7\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf6\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s %1, $f2, $f3\n"
                         : "=f"(rs), "=f"(rt) : : "$2", "$f2", "$f3");
    *s = rs;
    *t = rt;
}

/* Whether point is inside the reference's triangle, and its s,t there (GetSTPositionOfCollisionDB's body). */
static inline int getSTPos(float *s, float *t, CollisionReference *reference, Vec4 *point)
{
    Vec4 e1;
    Vec4 e2;
    Vec4 d;
    Vec4 *v[4];
    Vec4 *pe1 = &e1;
    Vec4 *pe2 = &e2;
    Vec4 **vp = v;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000) {
        func_000999E0(vp, 0, layout, nodeIndex, shapeIndex);
    } else {
        CollisionResource *resource = layout->collision->resource;
        CollisionRuntime *rt = &layout->runtime;
        int plane = resource->nodes[nodeIndex].planeIndices[shapeIndex];

        func_0009AE78(vp, 0, rt->model->geometry, rt->model->nodes, rt->matrices, resource->nodes,
                      resource->vertices, &resource->planes[plane]);
    }
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)" : : "r"(v[1]) : "memory");
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)" : : "r"(v[0]) : "memory");
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)" : : "r"(pe1) : "memory");
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)" : : "r"(v[2]) : "memory");
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)" : : "r"(pe2) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(point), "r"(v[0]), "r"(&d) : "memory");
    getST(s, t, &e1, &e2, &d);
    if (*s < -0.00002f || *t < -0.00002f || *s + *t - 1.0f > 0.00002f)
        return 0;
    return 1;
}

/* Two asm, the first without a clobber: gcc then loads 0.0 again for the second distance test, as the Original does. */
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

static inline void lerp3(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline float distSq(Vec4 *a, Vec4 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void xform(Vec4 *out, Vec4 *m, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void mul3(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

/* 0.0005 as the Original has it (0x3A03126D, 2 ulp below 0.0005f). */
#define EPS 0.00049999992f

int ClipCollisionDB(Hit *out, Vec4 *a, Vec4 *b, CollisionReference *reference)
{
    Vec4 *plane = getPlane(reference);
    float d0;
    float d1;
    float d;
    Vec4 hit;
    Vec4 bnd;
    float s;
    Vec4 *pos;
    float t;

    d0 = planeDist(plane, a);
    if (d0 < 0.0f)
        return 0;
    d1 = planeDist(plane, b);
    if (0.0f < d1)
        return 0;
    d = d1 - d0;
    if (d < 0.0f ? -EPS < d : d < EPS)
        hit.q = a->q;
    else
        lerp3(&hit, a, b, d1 / d);
    GetCollisionDBSurfBoundary(&bnd, reference);
    if (bnd.f[3] < distSq(&bnd, &hit))
        return 0;
    if (!getSTPos(&s, &t, reference, &hit))
        return 0;
    out->pos.q = hit.q;
    out->s = s;
    out->t = t;
    out->object = reference->object;
    out->packed = reference->packed;
    pos = &out->pos;
    if ((int)reference->packed < 0) {
        LayoutClass *layout = GetLayoutClass(reference->object);

        out->kind = 2;
        xform(&out->normal, layout->runtime.normalMatrices[((unsigned char *)reference)[7] & 0x7F], pos);
        mul3(&out->normal, &out->normal, &layout->normalScale);
    } else {
        out->kind = 3;
    }
    return 1;
}
