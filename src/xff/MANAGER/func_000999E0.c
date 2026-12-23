/* The three moved vertices of a collision node's shape, and their indices if idx is given. Each vertex is decoded from
 * the node's vertices (packed shorts with an offset and scale, three floats, or whole vectors), moved by the node's
 * matrix and cached (see func_00099EC8 for a shape's first point only). */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    int x, y, z, w;
} IVec __attribute__((aligned(8)));

typedef struct {
    float x, y, z, w;
} FVec __attribute__((aligned(8)));

typedef union {
    s128 q;
    float f[4];
    IVec i;
    FVec v;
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

typedef struct {
    unsigned short attribute;
    unsigned short index[3];
    char pad8[12];
} ShortShape;

typedef struct {
    int index[3];
    char padC[40];
} IntShape;

extern void EntryModifiedManager(void *, int);

/* VU0 steps: the working value is in vf29 or vf31, the operand in vf30. They are separate, as
 * the instruction count of the loops decides whether 1.0f is kept in a register. */
static inline void load(const void *src)
{
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)" : : "r"(src) : "memory");
}

static inline void itof15(void)
{
    __asm__ __volatile__("vitof15.xyzw vf29, vf30");
}

static inline void mul(void)
{
    __asm__ __volatile__("vmul.xyzw vf31, vf29, vf30");
}

static inline void add3(void)
{
    __asm__ __volatile__("vmove.xyzw vf29, vf31\n"
                         "vmove.xyzw vf31, vf29\n"
                         "vadd.xyz vf31, vf29, vf30");
}

static inline void store(void *dst)
{
    __asm__ __volatile__("sqc2 vf31, 0x0(%0)" : : "r"(dst) : "memory");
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

static inline void decode(Vec4 *dst, short *sh, Dequant *dq)
{
    Vec4 tmp;

    tmp.i = (IVec){sh[0], sh[1], sh[2], 0};
    tmp.i.w >>= 1;
    load(&tmp);
    itof15();
    load(&dq->scale);
    mul();
    load(&dq->offset);
    add3();
    store(dst);
}

static inline Vec4 *pointPacked(VertexCache *cache, CollisionNode *cn, Vec4 *m, int id)
{
    Vec4 *v = &cache->values[id];
    void *verts = cn->vertices;
    Dequant *dq = cn->dequant;

    if (cache->flags[id] != 0)
        return v;
    {
        Vec4 dec;
        short *sh = (short *)verts + id * 3;

        decode(&dec, sh, dq);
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

    if (cache->flags[id] != 0)
        return v;
    {
        Vec4 dec;
        float *fv = (float *)verts + id * 3;

        dec.v = (FVec){fv[0], fv[1], fv[2], 1.0f};
        applyM(v, m, &dec);
        EntryModifiedManager(cache, id);
    }
    return v;
}

static inline Vec4 *pointVec4(VertexCache *cache, CollisionNode *cn, Vec4 *m, int id)
{
    Vec4 *v = &cache->values[id];
    void *verts = cn->vertices;

    if (cache->flags[id] != 0)
        return v;
    applyM(v, m, (Vec4 *)(id * 16 + (int)verts));
    EntryModifiedManager(cache, id);
    return v;
}

static void func_000999E0(Vec4 **out, int *idx, LayoutClass *layout, int node, int shape)
{
    int buf[3];
    CollisionNode *cn = &layout->collision->resource->nodes[node];
    VertexCache *cache = &layout->model->nodes[node];
    Vec4 *m = layout->matrices[node];
    int i;

    if (idx == 0) {
        idx = buf;
    }
    if (cn->packed) {
        if (cn->shortIndices) {
            ShortShape *sp = &((ShortShape *)cn->shapes)[shape];

            for (i = 0; i < 3; i++) {
                idx[i] = sp->index[i];
                out[i] = pointPacked(cache, cn, m, idx[i]);
            }
        } else {
            IntShape *sp = &((IntShape *)cn->shapes)[shape];

            for (i = 0; i < 3; i++) {
                idx[i] = sp->index[i];
                out[i] = pointPacked(cache, cn, m, idx[i]);
            }
        }
    } else {
        if (cn->shortIndices) {
            ShortShape *sp = &((ShortShape *)cn->shapes)[shape];

            for (i = 0; i < 3; i++) {
                idx[i] = sp->index[i];
                out[i] = pointFloat3(cache, cn, m, idx[i]);
            }
        } else {
            IntShape *sp = &((IntShape *)cn->shapes)[shape];

            for (i = 0; i < 3; i++) {
                idx[i] = sp->index[i];
                out[i] = pointVec4(cache, cn, m, idx[i]);
            }
        }
    }
}
