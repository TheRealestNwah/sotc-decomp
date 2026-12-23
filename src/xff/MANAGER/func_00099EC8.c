/* The moved position of a collision node's shape's first point. The point is decoded from the node's vertices (packed
 * shorts with an offset and scale, three floats, or whole vectors), moved by the node's matrix and cached. */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    int x, y, z, w;
} IVec __attribute__((aligned(8)));

typedef union {
    s128 q;
    float f[4];
    IVec i;
} Vec4;

typedef struct {
    Vec4 offset;
    Vec4 scale;
} Dequant;

typedef struct {
    char pad0[4];
    void *vertices;
    unsigned char shortIndices;
    unsigned char packed;
    char padA[2];
    Dequant *dequant;
    char pad10[4];
    void *shapes;
    char pad18[0x78];
} CollisionNode;

typedef struct {
    char pad0[8];
    CollisionNode *nodes;
} CollisionResource;

typedef struct {
    char pad0[8];
    unsigned char *flags;
    char padC[8];
    Vec4 *values;
    char pad18[0x48];
} VertexCache;

typedef struct {
    char pad0[0x24];
    VertexCache *nodes;
} CollisionModel;

typedef struct {
    char pad0[0x20];
    CollisionResource *resource;
} CollisionFile;

typedef struct {
    char pad0[0x15C];
    Vec4 (*matrices)[4];
    char pad160[0x174 - 0x160];
    CollisionModel *model;
    char pad178[0x184 - 0x178];
    CollisionFile *collision;
} LayoutClass;

extern void EntryModifiedManager(void *, int);

static inline void itof15(Vec4 *src)
{
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vitof15.xyzw vf29, vf30\n"
                         : : "r"(src) : "memory");
}

static inline void dequant(Vec4 *dst, Dequant *dq)
{
    __asm__ __volatile__("lqc2 vf30, 0x0(%2)\n"
                         "vmul.xyzw vf31, vf29, vf30\n"
                         "lqc2 vf30, 0x0(%1)\n"
                         "vmove.xyzw vf29, vf31\n"
                         "vmove.xyzw vf31, vf29\n"
                         "vadd.xyz vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)\n"
                         : : "r"(dst), "r"(dq), "r"(&dq->scale)
                         : "memory");
}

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

static inline Vec4 *pointPacked(VertexCache *cache, CollisionNode *cn, Vec4 *m, int id)
{
    Vec4 *v = &cache->values[id];
    void *verts = cn->vertices;
    Dequant *dq = cn->dequant;

    if (cache->flags[id] == 0) {
        Vec4 dec;
        Vec4 tmp;
        Vec4 dv;
        short *sh = (short *)verts + id * 3;

        dv.i.x = sh[0];
        dv.i.y = sh[1];
        dv.i.z = sh[2];
        dv.i.w = 0;
        tmp.i = dv.i;
        tmp.i.w >>= 1;
        itof15(&tmp);
        dequant(&dec, dq);
        dec.f[3] = 1.0f;
        applyM(v, m, &dec);
        EntryModifiedManager(cache, id);
    }
    return v;
}

static inline Vec4 *pointFloat3(VertexCache *cache, CollisionNode *cn, Vec4 *m, int id)
{
    Vec4 *v = &cache->values[id];
    void *verts = cn->vertices;

    if (cache->flags[id] == 0) {
        Vec4 dec;
        Vec4 tmp;
        float *fv = (float *)verts + id * 3;

        tmp.f[0] = fv[0];
        tmp.f[1] = fv[1];
        tmp.f[2] = fv[2];
        tmp.f[3] = 1.0f;
        dec = tmp;
        applyM(v, m, &dec);
        EntryModifiedManager(cache, id);
    }
    return v;
}

static inline Vec4 *pointVec4(VertexCache *cache, CollisionNode *cn, Vec4 *m, int id)
{
    Vec4 *v = &cache->values[id];
    void *verts = cn->vertices;

    if (cache->flags[id] == 0) {
        applyM(v, m, (Vec4 *)(id * 16 + (int)verts));
        EntryModifiedManager(cache, id);
    }
    return v;
}

static Vec4 *func_00099EC8(LayoutClass *layout, int node, int shape)
{
    CollisionNode *cn = &layout->collision->resource->nodes[node];
    VertexCache *cache = &layout->model->nodes[node];
    Vec4 *m = layout->matrices[node];
    Vec4 *out;

    if (cn->packed) {
        if (cn->shortIndices) {
            unsigned short *ix = (unsigned short *)((char *)cn->shapes + shape * 20 + 2);

            out = pointPacked(cache, cn, m, ix[0]);
        } else {
            int *ix = (int *)((char *)cn->shapes + shape * 52);

            out = pointPacked(cache, cn, m, ix[0]);
        }
    } else {
        if (cn->shortIndices) {
            unsigned short *ix = (unsigned short *)((char *)cn->shapes + shape * 20 + 2);

            out = pointFloat3(cache, cn, m, ix[0]);
        } else {
            int *ix = (int *)((char *)cn->shapes + shape * 52);

            out = pointVec4(cache, cn, m, ix[0]);
        }
    }
    return out;
}
