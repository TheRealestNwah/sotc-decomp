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
extern void func_0009AE78(void *, void *, void *, void *, void *, CollisionNode *, void *, CollisionPlane *);
extern void EntryModifiedManager(void *, int);
extern s128 *func_0009B408(LayoutClass *, int);
extern void GetQuaternionByAxisDirZY(s128 *, Vec4 *, s128 *);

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

static s128 *func_0009E2D8(s128 *out, LayoutClass *layout, int plane)
{
    Vec4 dir;
    int v2[4];
    int aux2[8];
    Cache *cache;
    Cache *cache2;
    s128 *surf;
    s128 *entry;
    s128 *pos;

    cache = &layout->runtime.model->surf;
    entry = &cache->values[plane];
    if (cache->flags[plane] != 0) {
        surf = entry;
    } else {
        CollisionRuntime *rt = &layout->runtime;
        CollisionResource *resource = layout->collision->resource;
        void **v = (void **)&dir;
        float third;

        func_0009AE78(v, 0, rt->model->geometry, rt->model->nodes, rt->matrices, resource->nodes,
                      resource->vertices, &resource->planes[plane]);
        third = 1.0f / 3.0f;
        __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                             "lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             : : "r"(v[0]), "r"(v[1]), "r"(v[2]) : "memory");
        { register float t8 __asm__("$8") = third;
        __asm__ __volatile__("qmtc2.ni %0, vf8\n"
                             "vadd.xyz vf7, vf4, vf5\n"
                             "vadd.xyz vf7, vf7, vf6\n"
                             "vmulx.xyz vf7, vf7, vf8x\n"
                             "vsub.xyz vf4, vf4, vf7\n"
                             "vmul.xyz vf4, vf4, vf4\n"
                             "vaddy.x vf4, vf4, vf4y\n"
                             "vaddz.x vf4, vf4, vf4z\n"
                             "vsub.xyz vf5, vf5, vf7\n"
                             "vmul.xyz vf5, vf5, vf5\n"
                             "vaddy.x vf5, vf5, vf5y\n"
                             "vaddz.x vf5, vf5, vf5z\n"
                             "vmaxx.x vf8, vf4, vf5x\n"
                             "vsub.xyz vf6, vf6, vf7\n"
                             "vmul.xyz vf6, vf6, vf6\n"
                             "vaddy.x vf6, vf6, vf6y\n"
                             "vaddz.x vf6, vf6, vf6z\n"
                             "vmaxx.x vf8, vf8, vf6x\n"
                             "vmulx.w vf7, vf0, vf8x\n"
                             "sqc2 vf7, 0x0(%1)\n"
                             : : "r"(t8), "r"(entry) : "memory"); }
        EntryModifiedManager(cache, plane);
        surf = entry;
    }
    pos = func_0009B408(layout, plane);
    cache2 = &layout->runtime.model->plane;
    entry = &cache2->values[plane];
    if (cache2->flags[plane] == 0) {
        CollisionRuntime *rt = &layout->runtime;
        CollisionResource *resource = layout->collision->resource;

        func_0009AE78(v2, aux2, rt->model->geometry, rt->model->nodes, rt->matrices, resource->nodes,
                      resource->vertices, &resource->planes[plane]);
        computePlane((float *)entry, v2);
        EntryModifiedManager(cache2, plane);
    }
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&dir), "r"(surf), "r"(pos) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&dir) : "memory");
    GetQuaternionByAxisDirZY(out, &dir, entry);
    return pos;
}
