/* The moved position of a collision plane's first point: a point that belongs to one node is that node's vertex, a point
 * shared by several nodes (node -1) is the sum of its parts, cached in the model's geometry (see func_0009AE78). */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { int node; int index; } VertexRef;
typedef struct { char pad0[4]; Vec4 *vertices; char pad8[0x88]; } CollisionNode;
typedef struct { char pad0[8]; unsigned char *flags; char padC[8]; Vec4 *values; char pad18[0x48]; } VertexCache;
typedef struct { VertexRef v[8]; } CollisionPlane;

typedef struct {
    char pad0[8];
    CollisionNode *nodes;
    char padC[8];
    int **deps;
    CollisionPlane *planes;
} CollisionResource;

typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;
typedef struct { char pad0[0x24]; VertexCache *nodes; VertexCache geometry; } CollisionModel;
typedef struct {
    char pad0[8];
    Vec4 (*matrices)[4];
    char padC[0x14];
    CollisionModel *model;
    char pad24[0xC];
} CollisionRuntime;
typedef struct { char pad0[0x154]; CollisionRuntime runtime; CollisionFile *collision; } LayoutClass;

extern void EntryModifiedManager(void *, int);

static inline void applyM(Vec4 *dst, Vec4 *m, Vec4 *src)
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
                         : : "r"(dst), "r"(m), "r"(src) : "memory");
}

static inline Vec4 *vtx(VertexCache *nodes, CollisionNode *cnodes, Vec4 (*mats)[4], int node, int index)
{
    VertexCache *cache = (VertexCache *)(node * 0x60 + (int)nodes);
    Vec4 *v = &cache->values[index];
    CollisionNode *cn = (CollisionNode *)(node * 0x90 + (int)cnodes);
    Vec4 *m = (Vec4 *)(node * 0x40 + (int)mats);
    Vec4 *src = cn->vertices;

    if (cache->flags[index] != 0)
        return v;
    applyM(v, m, (Vec4 *)(index * 16 + (int)src));
    EntryModifiedManager(cache, index);
    return v;
}

static Vec4 *func_0009B408(LayoutClass *layout, int plane)
{
    CollisionRuntime *rt = &layout->runtime;
    CollisionResource *resource = layout->collision->resource;
    VertexCache *geometry = &rt->model->geometry;
    Vec4 (*mats)[4] = rt->matrices;
    VertexCache *nodes = rt->model->nodes;
    CollisionNode *cnodes = resource->nodes;
    VertexRef *ref = resource->planes[plane].v;
    int **deps = resource->deps;
    int node = ref->node;
    int index = ref->index;
    Vec4 *out;

    if (node != -1) {
        out = vtx(nodes, cnodes, mats, node, index);
    } else {
        out = &geometry->values[index];
        if (geometry->flags[index] == 0) {
            int *list = deps[index];
            VertexRef *r = (VertexRef *)(list + 1);
            int j;

            node = r->node;
            __asm__ __volatile__("lqc2 vf31, 0x0(%0)" : : "r"(vtx(nodes, cnodes, mats, node, r->index)));
            r++;
            for (j = list[0] - 1; j-- != 0; r++) {
                node = r->node;
                __asm__ __volatile__("vmove.xyzw vf29, vf31");
                __asm__ __volatile__("lqc2 vf30, 0x0(%0)" : : "r"(vtx(nodes, cnodes, mats, node, r->index)));
                __asm__ __volatile__("vadd.xyzw vf31, vf29, vf30");
            }
            __asm__ __volatile__("sqc2 vf31, 0x0(%0)" : : "r"(out) : "memory");
            EntryModifiedManager(geometry, index);
        }
    }
    return out;
}
