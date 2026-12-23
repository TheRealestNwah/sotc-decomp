typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { int a; int b; } Key;
typedef int (*NodeCb)(Vec4 *, float, Vec4 *, Vec4 *, void *);
typedef int (*BoundCb)(Vec4 *, Vec4 *, void *);
typedef int (*KeyCb)(Key *, void *);
typedef struct { int count; } FinderSet;
typedef struct {
    int count;
    int *indices;
    Vec4 *bounds;
    float radius;
    Vec4 center;
} DepList;
typedef struct {
    char pad0[4];
    int used;
    char pad8[8];
    int indepCount;
    char pad14[8];
    float indepRadius;
    Vec4 indepCenter;
    char pad30[0x20];
    DepList dep;
    char pad70[0x20];
} CollisionNode;
typedef struct {
    int version;
    int nodeCount;
    CollisionNode *nodes;
    char padC[8];
    void *vertices;
    char *planes;
    void *tree;
    char pad20[0xC];
    float radius;
} CollisionResource;
typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;
typedef struct { char pad0[8]; unsigned char *flags; char padC[8]; Vec4 *values; } Cache;
typedef struct { Vec4 sphere; char pad10[0xC]; int sphereValid; char pad20[4]; char *nodes; char geometry[0x48]; Cache plane; } CollisionModel;
typedef struct {
    char pad0[4];
    Vec4 *mtx158;
    Vec4 *mtx15C;
    char padC[4];
    Vec4 *mtx164;
    Vec4 *mtx168;
    char pad18[8];
    CollisionModel *model;
} Runtime;
typedef struct {
    char pad0[0x90];
    float scale[3];
    char pad9C[0x98];
    Vec4 *boxMin;
    Vec4 *boxMax;
    char pad13C[0x18];
    Runtime rt;
    char pad178[0xC];
    CollisionFile *collision;
    char pad188[0x30];
    char active;
    char pad1B9[2];
    char enabled;
} LayoutClass;

extern LayoutClass *GetLayoutClass(void *);
extern Vec4 *getLayoutClassCollisionIndepSurfBoundary(LayoutClass *, int, int);
extern void func_000999E0(int *, int *, LayoutClass *, int, int);
extern void func_0009AE78(int *, int *, char *, char *, Vec4 *, CollisionNode *, void *, char *);
extern void func_0009AA70(FinderSet *, char *, CollisionResource *, CollisionNode *, Vec4 *, Vec4 *, Vec4 *,
    LayoutClass *, float, float, void *, int, BoundCb, KeyCb, void *);
extern void EntryModifiedManager(void *, int);
extern void EntryCollisionFinder(FinderSet *, void *, int);

static inline void computePlane(Vec4 *out, int *v)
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


static inline void xform(Vec4 *out, Vec4 *m, Vec4 *v)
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
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline float distSq(Vec4 *a, Vec4 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

static inline float dist(Vec4 *a, Vec4 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

static inline void lerp4(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void scale3(Vec4 *out, Vec4 *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

static inline void scale4(Vec4 *out, Vec4 *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "$1", "memory");
}

static inline float planeDist(Vec4 *plane, Vec4 *p)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "vaddw.x vf6, vf6, vf5w\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(plane), "r"(p) : "memory");
    return d;
}

static inline Vec4 *getPlane(LayoutClass *layout, int node, int key, int *v, int *aux)
{
    Cache *cache = (Cache *)(layout->rt.model->nodes + node * 0x60 + 0x30);
    Vec4 *entry = &cache->values[key];

    if (cache->flags[key] != 0)
        return entry;
    func_000999E0(v, aux, layout, node, key);
    computePlane(entry, v);
    EntryModifiedManager(cache, key);
    return entry;
}

static inline void modelSphere(CollisionModel *model, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf9, vf5, vf6\n"
                         "vmul.xyz vf9, vf9, vf9\n"
                         "vaddy.x vf9, vf9, vf9y\n"
                         "vaddz.x vf9, vf9, vf9z\n"
                         "vsqrt Q, vf9x\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf7\n"
                         "vadd.xyzw vf8, vf5, vf6\n"
                         "vmulx.xyzw vf8, vf8, vf7x\n"
                         "vwaitq\n"
                         "vmulq.w vf10, vf0, Q\n"
                         "vmulx.w vf8, vf10, vf7x\n"
                         "sqc2 vf8, 0x0(%3)\n"
                         : : "r"(a), "r"(b), "f"(0.5f), "r"(model) : "$8", "memory");
}

static inline void triSphere(Vec4 *entry, int *v, float third)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf8\n"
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
                         "sqc2 vf7, 0x0(%4)\n"
                         : : "r"(v[0]), "r"(v[1]), "r"(v[2]), "f"(third), "r"(entry) : "$8", "memory");
}

static inline float sqrtf_(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline float centerDistSq(Vec4 *p, Vec4 *center, float scale)
{
    Vec4 c;

    scale3(&c, center, scale);
    return distSq(p, &c);
}

#define MAX(a, b) ((a) >= (b) ? (a) : (b))

static int func_0009B6C8(FinderSet *set, void *obj, float extra, float margin, Vec4 *p0, Vec4 *p1, Vec4 *center,
    NodeCb cbNode, BoundCb cbBound, KeyCb cbKey, void *user)
{
    Vec4 mid;
    Vec4 midW;
    Vec4 q0;
    Vec4 q1;
    LayoutClass *layout = GetLayoutClass(obj);
    int before;
    CollisionResource *res;
    Vec4 *m15C;
    Vec4 *m15C0;
    Vec4 *m158;
    Vec4 *m164;
    Vec4 *m168;
    char *nodes0;
    char *nodes;
    char *geometry;
    int i;
    int n;
    float scale;
    CollisionModel *model;
    float r;
    CollisionNode *cn;
    float *sc;
    Runtime *rt;

    if (!layout->enabled || !layout->active)
        return 0;
    sc = layout->scale;
    if (sc[0] == 0.0f)
        return 0;
    before = set->count;
    scale = MAX(sc[0], MAX(sc[1], sc[2]));
scaled:
    res = layout->collision->resource;
    model = layout->rt.model;
    if (model->sphereValid == 0) {
        modelSphere(model, layout->boxMax, layout->boxMin);
        model->sphereValid = 1;
    }
    r = res->radius * scale + model->sphere.f[3] + margin + extra;
    if (res->radius != 0.0f) {
        if (!(distSq(&layout->rt.model->sphere, center) < r * r))
            goto done;
    }
    n = res->nodeCount;
    i = 0;
    rt = &layout->rt;
    m15C = rt->mtx15C;
    m15C0 = m15C;
    m158 = layout->rt.mtx158;
    m164 = rt->mtx164;
    m168 = rt->mtx168;
    nodes = rt->model->nodes;
    geometry = rt->model->geometry;
    nodes0 = nodes;
    cn = res->nodes;
    for (; i < n; i++, cn++, nodes += 0x60, m15C += 4, m158 += 4, m164 += 4, m168 += 4) {
        float rad;
        float d0;

        __asm__(""); /* one-insn live-length lever for the s-register tie */
        if (cn->used == 0)
            continue;
        xform(&q0, m164, p0);
        xform(&q1, m168, p1);
        lerp4(&mid, &q0, &q1, 0.5f);
        d0 = dist(&mid, &q0);
        xform(&midW, m158, &mid);
        rad = d0 + extra;
        if (cn->indepCount != 0) {
            float rr = rad + cn->indepRadius * scale;
            Vec4 c;

            scale3(&c, &cn->indepCenter, scale);
            if (distSq(&mid, &c) < rr * rr && (cbNode == 0 || cbNode(&mid, rr, m15C, m164, user))) {
                if (res->tree != 0) {
                    func_0009AA70(set, nodes, res, cn, m15C, &mid, &midW, layout, rad, scale, obj, i, cbBound,
                        cbKey, user);
                } else {
                    int v[4];
                    int aux[4];
                    int k = cn->indepCount;
                    Vec4 *w = &midW;
                    int j = 0;

                    while (k-- != 0) {
                        Vec4 *b = getLayoutClassCollisionIndepSurfBoundary(layout, i, j);
                        int t = (int)(b->f[3] + rad);

                        t = t * t;
                        if (distSq(b, w) < (float)t) {
                            if (cbBound == 0 || cbBound(b, m15C, user)) {
                                Vec4 *entry = getPlane(layout, i, j, v, aux);
                                float d = planeDist(entry, w);

                                if (d < 0.0f)
                                    d = -d;
                                if (d < rad) {
                                    int packed = (i << 24) | j | 0x80000000;

                                    if (cbKey != 0) {
                                        register void *u __asm__("$5") = user;

                                        v[0] = (int)obj;
                                        v[1] = packed;
                                        if (!cbKey((Key *)v, u))
                                            goto nextIndep;
                                    }
                                    EntryCollisionFinder(set, obj, packed);
                                }
                            }
                        }
nextIndep:
                        j++;
                    }
                }
            }
        }
        if (cn->dep.count != 0) {
            float rr = rad + cn->dep.radius * scale;

            if (centerDistSq(&mid, &cn->dep.center, scale) < rr * rr && (cbNode == 0 || cbNode(&mid, rr, m15C, m164, user))) {
                int aux[4];
                Vec4 sb;
                int v[4];
                DepList *dl = &cn->dep;
                CollisionNode *cnodes;
                void *vertices;
                int *idx;
                int n2 = dl->count;
                Vec4 *w = &midW;
                Cache *cache = (Cache *)(geometry + 0x48);
                int k = 0;
                Vec4 *bp;

                idx = dl->indices;
                cnodes = res->nodes;
                bp = dl->bounds;
                vertices = res->vertices;

                for (; k < n2; k++, bp++, idx++) {
                    int pl = *idx;
                    char *rec = res->planes + pl * 0x40;
                    Vec4 *entry = &cache->values[pl];
                    float f;
                    float e;
                    float d;

                    if (cache->flags[pl] == 0) {
                        int t = (int)(bp->f[3] * scale + rad);
                        float dd;

                        t = t * t;
                        scale4(&sb, bp, scale);
                        dd = distSq(&sb, &mid);
                        if ((float)t < dd)
                            continue;
                        func_0009AE78(v, 0, geometry, nodes0, m15C0, cnodes, vertices, rec);
                        triSphere(entry, v, 1.0f / 3.0f);
                        EntryModifiedManager(cache, pl);
                    }
                    e = entry->f[3];
                    d = distSq(entry, w);
                    f = sqrtf_(e) + rad;
                    if (d <= f * f) {
                        int packed;

                        if (cbBound != 0 && !cbBound(entry, 0, user))
                            continue;
                        packed = (i << 24) | k;
                        if (cbKey != 0) {
                            register void *u __asm__("$5") = user;

                            v[0] = (int)obj;
                            v[1] = packed;
                            if (!cbKey((Key *)v, u))
                                continue;
                        }
                        EntryCollisionFinder(set, obj, packed);
                    }
                }
            }
        }
    }
done:
    return set->count - before;
}
