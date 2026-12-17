/* ClipCollisionDB, then GetCollisionDBPlane's body inlined (a static inline shared with it in the Original, since GetCollisionDBPlane comes later in the text). The returned plane pointer and the loaded quadword are pinned to $v0, where the Original copies and loads them. */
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
    float *entry;
    PlaneCache *mc;
    int mi;
    int v[4];
    int aux[4];
    int v2[4];
    int aux2[8];
    if (__builtin_expect((int)reference->packed < 0, 1)) {
        PlaneCache *cache = (PlaneCache *)((char *)((CollisionModel *)layout->runtime.model)->nodes + nodeIndex * 0x60 + 0x30);
        entry = (float *)&cache->values[shapeIndex];
        if (cache->flags[shapeIndex] != 0) goto end;
        func_000999E0(v, aux, layout, nodeIndex, shapeIndex);
        computePlane(entry, v);
        mc = cache; mi = shapeIndex;
    } else {
        CollisionResource *resource = layout->collision->resource;
        CollisionRuntime *rt;
        int plane = resource->nodes[nodeIndex].planeIndices[shapeIndex];
        PlaneCache *cache = (PlaneCache *)((char *)layout->runtime.model + 0x58);
        entry = (float *)&cache->values[plane];
        if (cache->flags[plane] != 0) goto end;
        rt = &layout->runtime;
        func_0009AE78(v2, aux2, rt->model->geometry, rt->model->nodes, rt->matrices,
            resource->nodes, resource->vertices, &resource->planes[plane]);
        computePlane(entry, v2);
        mc = cache; mi = plane;
    }
    EntryModifiedManager(mc, mi);
end:
    return entry;
}

extern int ClipCollisionDB(int, int, int, CollisionReference *);
typedef int s128 __attribute__((mode(TI)));
static int func_000A3F00(int a0, s128 *out, int a2, int a3, CollisionReference *key)
{
    int hit = ClipCollisionDB(a0, a2, a3, key);
    if (hit != 0)
    {
        register float *r __asm__("$2") = getPlane(key);
        __asm__("" : "+r"(r));
        {
            register s128 q __asm__("$2") = *(s128 *)r;
            *out = q;
        }
    }
    return hit;
}
