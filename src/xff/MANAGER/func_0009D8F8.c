/* Moves pos with the collision plane entry names: straight by the node's matrix for a direct entry, else by how far the
 * plane's vertex nearest to pos moved (a vertex shared by several nodes is the sum of its parts). last picks the
 * runtime's first matrix set instead of the second. Returns the nearest vertex's number, or -1 for a direct entry. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { int node; int index; } VertexRef;
typedef struct { char pad0[4]; Vec4 *vertices; char pad8[0x4C]; int *planeIndices; char pad58[0x38]; } CollisionNode;
typedef struct { char pad0[8]; unsigned char *flags; char padC[8]; Vec4 *values; char pad18[0x48]; } VertexCache;
typedef struct { VertexRef v[3]; char pad18[0x28]; } CollisionPlane;
typedef struct {
    char pad0[8];
    CollisionNode *nodes;
    char padC[8];
    int **deps;
    CollisionPlane *planes;
} CollisionResource;
typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;
typedef struct { char pad0[0x24]; VertexCache *nodes; char geometry[0x30]; } CollisionModel;
typedef struct {
    char pad0[8];
    Vec4 (*matrices)[4];
    char padC[0xC];
    Vec4 (*now)[4];
    Vec4 (*last)[4];
    CollisionModel *model;
    char pad24[0xC];
} CollisionRuntime;
typedef struct { char pad0[0x154]; CollisionRuntime runtime; CollisionFile *collision; } LayoutClass;
typedef struct { void *layout; unsigned int plane : 24; unsigned int node : 7; unsigned int direct : 1; } FinderEntry;

extern LayoutClass *GetLayoutClass(void *);
extern void EntryModifiedManager(void *, int);
extern void func_0009AE78(Vec4 **, void *, void *, void *, void *, CollisionNode *, void *, CollisionPlane *);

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

static inline float squareDistance(Vec4 *a, Vec4 *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void subXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void zeroPoint(Vec4 *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v) : "memory");
}

/* Point index of node, moved to where the node is now and cached for this frame. */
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

static int func_0009D8F8(Vec4 *out, FinderEntry *entry, Vec4 *pos, int last)
{
    unsigned int id = *(unsigned int *)((char *)entry + 4);
    int plane = id & 0xFFFFFF;
    int node = (id >> 24) & 0x7F;
    LayoutClass *lc = GetLayoutClass(entry->layout);
    int best = -1;
    Vec4 (*mats)[4];

    if (last)
        mats = lc->runtime.now;
    else
        mats = lc->runtime.last;
    if (entry->direct) {
        applyM(out, mats[node], pos);
    } else {
        int vn;
        Vec4 **e;
        struct { Vec4 from; Vec4 to; Vec4 *v[3]; } w;
        Vec4 t;
        Vec4 move;
        CollisionRuntime *rt = &lc->runtime;
        CollisionResource *resource = lc->collision->resource;
        CollisionPlane *p = &resource->planes[resource->nodes[node].planeIndices[plane]];
        float min;
        float d;

        best = 0;
        func_0009AE78(w.v, 0, rt->model->geometry, rt->model->nodes, rt->matrices, resource->nodes, resource->deps, p);
        min = squareDistance(pos, w.v[0]);
        d = squareDistance(pos, w.v[1]);
        if (d < min) {
            best = 1;
            min = d;
        }
        d = squareDistance(pos, w.v[2]);
        if (d < min)
            best = 2;
        vn = p->v[best].node;
        e = (Vec4 **)&w + best;
        w.from.q = e[8]->q; /* w.v[best] */
        if (vn != -1) {
            applyM(&w.to, mats[vn], &w.from);
        } else {
            CollisionNode *cnodes = resource->nodes;
            VertexCache *nodes = rt->model->nodes;
            Vec4 (*cur)[4] = rt->matrices;
            int *list = resource->deps[p->v[best].index];
            VertexRef *r = (VertexRef *)(list + 1);
            int n = list[0];

            zeroPoint(&w.to);
            while (n--) {
                vn = r->node;
                applyM(&t, mats[vn], vtx(nodes, cnodes, cur, vn, r->index));
                addXYZ(&w.to, &w.to, &t);
                r++;
            }
        }
        subXYZ(&move, &w.to, &w.from);
        addXYZ(out, pos, &move);
    }
    return best;
}
