/* Parked: 13 instructions differ after alignment (78 of 485 words by
 * position, the tail is shifted), with -fno-strict-aliasing (set for this
 * file in config/ee_cflags.json); same frame. The sphere version of
 * ClipCollisionDB: clips the segment a-b, widened by radius, against one
 * collision triangle and fills the hit record and the plane (w less radius).
 * Returns 1 for a hit, 0 for a miss and 2 when the triangle is out of reach.
 * What shaped it:
 * - getPlane is GetCollisionDBPlane's body with a separate entry variable
 *   and return in each arm, so plane stays its own register. The unused
 *   asm input of entry after the first computePlane gives entry $s0 and
 *   the node index $s1 (stand-in).
 * - planeDist is two asm: the first has no clobber, so cse forgets the 0.0
 *   and the Original's second mtc1 $zero appears.
 * - sphereFar returns the comparison from both arms (li 1 in each arm, movz
 *   in the caller).
 * - The S/T part is in the function body with hit, bnd, ea, eb, dv and v as
 *   function locals in slot order; pe1, pe2, vp declared in that order; the
 *   store to dv is its own asm without a clobber (the address is rebuilt
 *   for getST).
 * - getST's asm writes $f0/$f1 itself and has no outputs (outputs count
 *   every input twice and reorder $s3/$s6/$s7); the two swc1 are separate
 *   asm on register variables.
 * Remaining: the Original loads -0.00002 into $f2 between the div.s and the
 * two swc1; here it is loaded into $f0 after them. That moves three words
 * and, through the 8-byte label alignment, two nops further down. */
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
static inline void getST(float *s, float *t, Vec4 *a, Vec4 *b, Vec4 *p)
{
    float rs;
    float rt;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "lqc2 vf7, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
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
                         "div.s $f0, $f2, $f3\n"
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
                         "div.s $f1, $f2, $f3\n"
                         : : "r"(a), "r"(b), "r"(p) : "$2", "$f2", "$f3");
    {
        register float rs asm("$f0");
        register float rt asm("$f1");
        __asm__ ("swc1 %1, 0x0(%0)\n" : : "r"(s), "f"(rs) : "memory");
        __asm__ ("swc1 %1, 0x0(%0)\n" : : "r"(t), "f"(rt) : "memory");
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

#define vecLerp(dst, a, b, t) \
    __asm__ __volatile__("mfc1 $8, %3\n" \
                         "qmtc2.ni $8, vf7\n" \
                         "lqc2 vf5, 0x0(%1)\n" \
                         "lqc2 vf6, 0x0(%2)\n" \
                         "vsubx.w vf8, vf0, vf7x\n" \
                         "vmulax.xyz ACC, vf5, vf7x\n" \
                         "vmaddw.xyz vf5, vf6, vf8w\n" \
                         "sqc2 vf5, 0x0(%0)\n" \
                         : : "r"(dst), "r"(a), "r"(b), "f"(t) : "$8", "memory")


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
extern void GetCollisionDBSurfBoundary(Vec4 *, CollisionReference *);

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


#define vecAddScaled(dst, a, n, t) \
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n" \
                         "lqc2 vf5, 0x0(%2)\n" \
                         "mfc1 $8, %3\n" \
                         "qmtc2.ni $8, vf6\n" \
                         "vmulx.xyz vf5, vf5, vf6x\n" \
                         "vadd.xyz vf7, vf7, vf5\n" \
                         "sqc2 vf7, 0x0(%0)\n" \
                         : : "r"(dst), "r"(a), "r"(n), "f"(t) : "$8", "memory")

static inline int sphereFar(float rr, float r, float dsq)
{
    float lim = rr + r * r;
    float two = r + r;
    if (rr < 1.0f)
        return lim + two < dsq;
    return lim + two * rr < dsq;
}

int func_000A0DE8(Hit *out, Vec4 *nrm, Vec4 *a, Vec4 *b, CollisionReference *reference, float radius)
{
    float *plane = getPlane(reference);
    float e0;
    float e1;
    float d0;
    float d1;
    float d;
    Vec4 hit;
    Vec4 bnd;
    Vec4 ea;
    Vec4 eb;
    Vec4 dv;
    void *v[4];
    float fs;
    float ft;
    Vec4 *pos;
    float dsq;

    e0 = planeDist(plane, (float *)b);
    d0 = e0 - radius;
    if (0.0f <= d0)
        return 2;
    e1 = planeDist(plane, (float *)a);
    d1 = e1 - radius;
    if (0.0f < d1) {
        d = d0 - d1;
        if (d < 0.0f ? -0.00049999992f < d : d < 0.00049999992f)
            return 2;
        vecLerp(&hit, a, b, d0 / d);
    } else if (0.0f <= e1) {
        vecAddScaled(&hit, a, plane, -d1);
    } else if (0.0f < e0) {
        vecAddScaled(&hit, b, plane, -d0);
    } else {
        if (e0 < -radius)
            return 2;
        return 0;
    }
    GetCollisionDBSurfBoundary(&bnd, reference);
    dsq = distSq(&bnd, &hit);
    if (bnd.f[3] + radius < dsq) {
        return sphereFar(bnd.f[3], radius, dsq) ? 2 : 0;
    }
    {
        Vec4 *pe1 = &ea;
        Vec4 *pe2 = &eb;
        void **vp = v;
        unsigned int packed = reference->packed;
        int nodeIndex = (packed >> 24) & 0x7F;
        int shapeIndex = packed & 0xFFFFFF;
        LayoutClass *layout = GetLayoutClass(reference->object);

        if (__builtin_expect((int)reference->packed < 0, 1)) {
            func_000999E0((int *)vp, 0, layout, nodeIndex, shapeIndex);
        } else {
            CollisionResource *resource = layout->collision->resource;
            CollisionRuntime *rt = &layout->runtime;
            int pl = resource->nodes[nodeIndex].planeIndices[shapeIndex];

            func_0009AE78((int *)vp, 0, rt->model->geometry, rt->model->nodes, rt->matrices, resource->nodes,
                          resource->vertices, &resource->planes[pl]);
        }
        __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[1]) : "memory");
        __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n" : : "r"(v[0]) : "memory");
        __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                             "sqc2 vf31, 0x0(%0)\n" : : "r"(pe1) : "memory");
        __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[2]) : "memory");
        __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                             "sqc2 vf31, 0x0(%0)\n" : : "r"(pe2) : "memory");
        __asm__ __volatile__("lqc2 vf29, 0x0(%1)\n"
                             "mfc1 $8, %2\n"
                             "qmtc2.ni $8, vf30\n"
                             "vmove.xyzw vf31, vf29\n"
                             "vmulx.xyz vf31, vf29, vf30x\n"
                             "lqc2 vf29, 0x0(%0)\n"
                             "vmove.xyzw vf30, vf31\n"
                             "vmove.xyzw vf31, vf29\n"
                             "vadd.xyz vf31, vf29, vf30\n"
                             : : "r"(v[0]), "r"(plane), "f"(radius) : "$8", "memory");
        __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n"
                             "vmove.xyzw vf30, vf31\n"
                             "vsub.xyzw vf31, vf29, vf30\n"
                             : : "r"(&hit));
        __asm__ __volatile__("sqc2 vf31, 0x0(%0)\n" : : "r"(&dv));
        getST(&fs, &ft, pe1, pe2, &dv);
    }
    if (fs < -0.00002f)
        return 0;
    if (ft < -0.00002f)
        return 0;
    if (fs + ft - 1.0f > 0.00002f)
        return 0;
    out->s = fs;
    out->pos.q = hit.q;
    out->t = ft;
    out->object = reference->object;
    out->packed = reference->packed;
    pos = &out->pos;
    if ((int)reference->packed < 0) {
        LayoutClass *layout = GetLayoutClass(reference->object);

        out->kind = 2;
        xform(&out->normal, (Vec4 *)((char *)*(void **)((char *)layout + 0x164) + (((unsigned char *)reference)[7] & 0x7F) * 0x40), pos);
        mul3(&out->normal, &out->normal, (Vec4 *)((char *)layout + 0xA0));
    } else {
        out->kind = 3;
    }
    nrm->q = ((Vec4 *)plane)->q;
    nrm->f[3] -= radius;
    return 1;
}
#endif
