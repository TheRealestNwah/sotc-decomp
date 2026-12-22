/* Parked: 32 of 314 words differ, with -fno-strict-aliasing (set for this
 * file in config/ee_cflags.json); same length and frame. Returns the three
 * cached, transformed vertices of an independent collision shape and their
 * indices: four loops, by vertex format (packed shorts, three floats, four
 * floats) and index width (u16 at +2 of a 20-byte shape, int in a 52-byte
 * shape). A miss decodes the vertex, applies the node matrix and registers
 * the entry with EntryModifiedManager.
 * What shaped it: an explicit byte offset n next to i for the index
 * output, a per-loop copy of out that is walked as a pointer (plain
 * indexing in the last loop), a function-level `one` shared by the two
 * packed loops (stops the 1.0f hoist), and the dequant record read above
 * the cache test.
 * Remaining: &dec and the index pointer / offset swap $s6 and $s1 in the
 * packed loops, and scratch registers around the index stores. The index
 * output pointer is kept in a local struct here; as a plain variable it
 * is spilled to the same slot with the Original's reload registers, but
 * the matrix pointer and i then swap $s4 and $s5 (60 words). */
#ifdef NONMATCHING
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

void func_000999E0(Vec4 **out, int *idx, LayoutClass *layout, int node, int shape)
{
    int buf[4];
    Vec4 dec;
    Vec4 tmp;
    Vec4 dv;
    CollisionNode *cn;
    VertexCache *cache;
    Vec4 *m;
    int i;
    int packed;
    float one;
    struct { int *ids; int *ix; } w;

    cn = &layout->collision->resource->nodes[node];
    cache = &layout->model->nodes[node];
    m = layout->matrices[node];
    packed = cn->packed;
    if (idx == 0) {
        idx = buf;
    }
    w.ids = idx;
    if (packed) {
        if (cn->shortIndices) {
            unsigned short *ix = (unsigned short *)((char *)cn->shapes + shape * 20 + 2);

            Vec4 **o = out;

            { int n; for (i = 0, n = 0; i < 3; i++, n += 4) {
                int id = ix[i];
                Vec4 *v;
                short *sh;
                Dequant *dq;

                *(int *)(n + (int)w.ids) = id;
                v = &cache->values[id];
                sh = (short *)cn->vertices + id * 3;
                dq = cn->dequant;
                if (cache->flags[id] == 0) {
                    dv.i.x = sh[0];
                    dv.i.y = sh[1];
                    dv.i.z = sh[2];
                    dv.i.w = 0;
                    tmp.i = dv.i;
                    tmp.i.w >>= 1;
                    itof15(&tmp);
                    dequant(&dec, dq);
                    one = 1.0f;
                    dec.f[3] = one;
                    applyM(v, m, &dec);
                    EntryModifiedManager(cache, id);
                }
                *o++ = v;
            } }
        } else {
            Vec4 **o = out;

            w.ix = (int *)((char *)cn->shapes + shape * 52);
            { int n; for (i = 0, n = 0; i < 3; i++, n += 4) {
                int id = *(int *)((int)w.ix + n);
                Vec4 *v;
                short *sh;
                Dequant *dq;

                *(int *)(n + (int)w.ids) = id;
                v = &cache->values[id];
                sh = (short *)cn->vertices + id * 3;
                dq = cn->dequant;
                if (cache->flags[id] == 0) {
                    dv.i.x = sh[0];
                    dv.i.y = sh[1];
                    dv.i.z = sh[2];
                    dv.i.w = 0;
                    tmp.i = dv.i;
                    tmp.i.w >>= 1;
                    itof15(&tmp);
                    dequant(&dec, dq);
                    one = 1.0f;
                    dec.f[3] = one;
                    applyM(v, m, &dec);
                    EntryModifiedManager(cache, id);
                }
                *o++ = v;
            } }
        }
    } else {
        if (cn->shortIndices) {
            unsigned short *ix = (unsigned short *)((char *)cn->shapes + shape * 20 + 2);
            Vec4 **o = out;

            { int n; for (i = 0, n = 0; i < 3; i++, n += 4) {
                int id = ix[i];
                Vec4 *v;
                float *fv;

                *(int *)(n + (int)w.ids) = id;
                v = &cache->values[id];
                fv = (float *)cn->vertices + id * 3;
                if (cache->flags[id] == 0) {
                    tmp.f[0] = fv[0];
                    tmp.f[1] = fv[1];
                    tmp.f[2] = fv[2];
                    tmp.f[3] = 1.0f;
                    dec = tmp;
                    applyM(v, m, &dec);
                    EntryModifiedManager(cache, id);
                }
                *o++ = v;
            } }
        } else {
            int *ix = (int *)((char *)cn->shapes + shape * 52);

            for (i = 0; i < 3; i++) {
                int id = ix[i];
                Vec4 *v;
                Vec4 *src;

                w.ids[i] = id;
                v = &cache->values[id];
                src = (Vec4 *)cn->vertices + id;
                if (cache->flags[id] == 0) {
                    applyM(v, m, src);
                    EntryModifiedManager(cache, id);
                }
                out[i] = v;
            }
        }
    }
}
#endif
