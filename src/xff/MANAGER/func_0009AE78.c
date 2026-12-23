/* Finds the three moved points of a collision plane. A point that belongs to one node is that node's vertex, moved by
 * its matrix and cached; a point shared by several nodes (node -1) is the sum of its parts, listed at deps[index] as a
 * count and node/index pairs, and is cached in geometry. With ids, each point's node/index pair is copied out too. */
typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    int node;
    int index;
} VertexRef;

typedef struct {
    char pad0[4];
    Vec4 *vertices;
    char pad8[0x88];
} CollisionNode;

typedef struct {
    char pad0[8];
    unsigned char *flags;
    char padC[8];
    Vec4 *values;
    char pad18[0x48];
} VertexCache;

typedef struct {
    VertexRef v[3];
} CollisionPlane;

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

/* A macro, not a function: the Original reuses the caller's node variable for the parts. */
#define FIND_POINT(ref)                                                                             \
    node = (ref)->node;                                                                             \
    index = (ref)->index;                                                                           \
    if (node != -1) {                                                                               \
        *out = vtx(nodes, cnodes, mats, node, index);                                               \
    } else {                                                                                        \
        *out = &geometry->values[index];                                                            \
        if (geometry->flags[index] == 0) {                                                          \
            int *list = deps[index];                                                                \
            VertexRef *r = (VertexRef *)(list + 1);                                                 \
            int j;                                                                                  \
                                                                                                    \
            node = r->node;                                                                         \
            __asm__ __volatile__("lqc2 vf31, 0x0(%0)"                                               \
                                 : : "r"(vtx(nodes, cnodes, mats, node, r->index)));                \
            r++;                                                                                    \
            for (j = list[0] - 1; j-- != 0; r++) {                                                  \
                node = r->node;                                                                     \
                __asm__ __volatile__("vmove.xyzw vf29, vf31");                                      \
                __asm__ __volatile__("lqc2 vf30, 0x0(%0)"                                           \
                                     : : "r"(vtx(nodes, cnodes, mats, node, r->index)));            \
                __asm__ __volatile__("vadd.xyzw vf31, vf29, vf30");                                 \
            }                                                                                       \
            __asm__ __volatile__("sqc2 vf31, 0x0(%0)" : : "r"(*out) : "memory");                    \
            EntryModifiedManager(geometry, index);                                                  \
        }                                                                                           \
    }

static void func_0009AE78(Vec4 **out, VertexRef *ids, VertexCache *geometry, VertexCache *nodes, Vec4 (*mats)[4],
    CollisionNode *cnodes, int **deps, CollisionPlane *plane)
{
    VertexRef *ref = plane->v;
    int i;
    int node;
    int index;

    if (ids != 0) {
        for (i = 3; i-- != 0; ref++, ids++, out++) {
            *ids = *ref;
            FIND_POINT(ref)
        }
    } else {
        for (i = 3; i-- != 0; ref++, out++) {
            FIND_POINT(ref)
        }
    }
}
