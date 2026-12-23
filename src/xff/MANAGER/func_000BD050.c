/* Sets up one cloth: creates its mesh and fills both vertex buffers with the definition's texture
 * coordinates and colours, allocates the strands' point arrays, runs one simulation step and copies
 * each strand's first point down the strand. Returns 1 for a type 1 cloth without a sub type.
 * Built with -fno-strict-aliasing (config/ee_cflags.json). */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    char pad0[0x1C];
    float (*uv)[2];
    unsigned char (*col)[4];
} ClothDefStrand;

typedef struct {
    short type;
    short sub;
    int count;
    int n;
    char padC[0x1C];
    ClothDefStrand *def;
} ClothHeader;

typedef struct {
    s128 *a;
    s128 *b;
    s128 *vel;
    s128 *nrm;
    s128 *pts;
    s128 *prev;
} ClothStrand;

typedef struct {
    int w[5];
} CollisionFinder;

typedef struct {
    ClothHeader *header;
    char pad4[4];
    char group[4];
    ClothStrand *strands;
    CollisionFinder finder;
    void *mesh;
    char *lc;
    char pad2C[0x44];
    char f70;
    char pad71[0xF];
    char f80;
    char f81;
    char f82;
} Cloth;

typedef struct {
    char *buf[3];
    int verts;
    int cur;
} MeshClass;

typedef struct {
    s128 pos;
    s128 nrm;
    float u;
    float v;
    float one;
    int zero;
    float r;
    float g;
    float b;
    float a;
} MeshVertex;

typedef struct {
    char pad0[0xB0];
    MeshVertex v[1];
} MeshBuffer;

extern char rootPtn[];
extern s128 ZeroVector;
extern CollisionFinder InitialCollisionFinder;
extern MeshClass *GetMeshClass(void *);
extern char *GetLayoutClass(void *);
extern void isysInitGroup(void *);
extern void *meshCreate(void *, int, int, int, int);
extern void *iosMallocAlign(void *, int, int);
extern void func_000BBE58(Cloth *, char *, int, float, float);

#define VERT(k, i, j) \
    ((MeshVertex *)((char *)&((MeshBuffer *)GetMeshClass(c->mesh)->buf[k])->v[j] + (i) * (GetMeshClass(c->mesh)->verts * 64 + 16)))

static inline void swapPoints(Cloth *c, ClothHeader *h)
{
    ClothStrand *s;
    int i;

    c->f80 = 0;
    s = c->strands;
    i = h->count;
    c->f80 = 1;
    while (i-- != 0) {
        s->pts = s->b;
        s->prev = s->a;
        s++;
    }
}

static inline void spreadFirst(Cloth *c)
{
    ClothHeader *h = c->header;
    ClothStrand *s = c->strands;
    int i = h->count;

    while (i-- != 0) {
        s128 *p = s->pts;
        int j;

        s128 *q = p;

        for (j = 1; j < h->n; j++) {
            q[1] = *p;
            q++;
        }
        s++;
    }
}

static int func_000BD050(Cloth *c, void *heap, ClothHeader *h, void *obj)
{
    char *lc = GetLayoutClass(obj);
    int ret;
    int k;
    int i;
    int j;
    int n;
    s128 *p;

    isysInitGroup(c->group);
    ret = 0;
    c->f81 = 1;
    c->f82 = 1;
    c->header = h;
    c->lc = lc;
    c->mesh = 0;
    switch (h->type) {
    case 0:
    default:
        c->mesh = meshCreate(rootPtn, h->count, h->n, 1, 1);
        for (k = 0; k < 2; k++) {
            for (i = 0; i < h->count; i++) {
                for (j = 0; j < h->n; j++) {
                    unsigned char *col = h->def[i].col[j];

                    VERT(k, i, j)->u = h->def[i].uv[j][0];
                    VERT(k, i, j)->v = h->def[i].uv[j][1];
                    VERT(k, i, j)->one = 1.0f;
                    VERT(k, i, j)->zero = 0;
                    VERT(k, i, j)->r = col[0];
                    VERT(k, i, j)->g = col[1];
                    VERT(k, i, j)->b = col[2];
                    VERT(k, i, j)->a = col[3];
                }
            }
        }
        break;
    case 1:
        ret = h->sub == 0;
        c->f70 = 0;
        break;
    }
    n = h->count * h->n;
    p = iosMallocAlign(heap, n * 64 + h->count * 24, 0x10);
    c->strands = (ClothStrand *)(p + n * 4);
    {
        int i;
        int j;

        for (i = 0; i < h->count; i++) {
            c->strands[i].a = p;
            p += h->n;
            c->strands[i].b = p;
            p += h->n;
            c->strands[i].vel = p;
            p += h->n;
            c->strands[i].nrm = p;
            p += h->n;
            for (j = 0; j < h->n; j++) {
                c->strands[i].vel[j] = ZeroVector;
                c->strands[i].nrm[j] = ZeroVector;
            }
        }
    }
    swapPoints(c, h);
    func_000BBE58(c, lc, 1, 0.0f, 0.0f);
    spreadFirst(c);
    c->finder = InitialCollisionFinder;
    return ret;
}
