/* Parked: 96 of 344 words differ, with -fno-strict-aliasing (set for this
 * file in config/ee_cflags.json); same length, frame and saved registers.
 * Returns the three cached, transformed vertices of a collision plane
 * whose vertices may belong to several nodes: a vertex with node -1 is
 * the sum of its dependent node vertices (list at deps[index]: count,
 * then node/index pairs), cached in the geometry cache. The ids != 0 half
 * also copies each node/index pair out.
 * What shaped it: the cached-vertex helper has two `return v` exits, its
 * locals are declared cache, v, m, cn, src (any other order is 80 words
 * worse), the vertex pointer is read above the cache test, the loops
 * count down, and the first pair's node is read before the vmove.
 * Remaining: register choice only, in all four inlined helper copies.
 * The matrix pointer and the helper's result copy take each other's
 * registers ($v1/$a0 here, $a3 for the result in the Original's inner
 * loop, which moves the temporaries after it up by one), and the shift
 * for the matrix offset reuses the node register in the outer copies. */
#ifdef NONMATCHING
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
    Vec4 *m = (Vec4 *)(node * 0x40 + (int)mats);
    CollisionNode *cn = (CollisionNode *)(node * 0x90 + (int)cnodes);
    Vec4 *src = cn->vertices;

    if (cache->flags[index] != 0) {
        return v;
    }
    applyM(v, m, (Vec4 *)(index * 16 + (int)src));
    EntryModifiedManager(cache, index);
    return v;
}

static inline void shared(Vec4 **out, VertexCache *geometry, VertexCache *nodes, Vec4 (*mats)[4],
    CollisionNode *cnodes, int **deps, int index)
{
    *out = &geometry->values[index];
    if (geometry->flags[index] == 0) {
        int *list = deps[index];
        VertexRef *r = (VertexRef *)(list + 1);
        int j;

        __asm__ __volatile__("lqc2 vf31, 0x0(%0)" : : "r"(vtx(nodes, cnodes, mats, r->node, r->index)));
        r++;
        for (j = list[0] - 1; j-- != 0; r++) {
            int node = r->node;

            __asm__ __volatile__("vmove.xyzw vf29, vf31");
            __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                                 "vadd.xyzw vf31, vf29, vf30"
                                 : : "r"(vtx(nodes, cnodes, mats, node, r->index)));
        }
        __asm__ __volatile__("sqc2 vf31, 0x0(%0)" : : "r"(*out) : "memory");
        EntryModifiedManager(geometry, index);
    }
}

void func_0009AE78(Vec4 **out, VertexRef *ids, VertexCache *geometry, VertexCache *nodes, Vec4 (*mats)[4],
    CollisionNode *cnodes, int **deps, CollisionPlane *plane)
{
    VertexRef *ref = plane->v;
    int i;

    if (ids != 0) {
        for (i = 3; i-- != 0; ref++, ids++, out++) {
            int node;
            int index;

            *ids = *ref;
            node = ref->node;
            index = ref->index;
            if (node != -1) {
                *out = vtx(nodes, cnodes, mats, node, index);
            } else {
                shared(out, geometry, nodes, mats, cnodes, deps, index);
            }
        }
    } else {
        for (i = 3; i-- != 0; ref++, out++) {
            int node = ref->node;
            int index = ref->index;

            if (node != -1) {
                *out = vtx(nodes, cnodes, mats, node, index);
            } else {
                shared(out, geometry, nodes, mats, cnodes, deps, index);
            }
        }
    }
}
#endif
