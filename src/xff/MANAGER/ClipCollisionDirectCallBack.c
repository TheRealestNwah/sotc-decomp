/* Parked: 36 instructions differ after alignment (ours is 3 words longer),
 * with -fno-strict-aliasing (config/ee_cflags.json). ClipCollisionDirect
 * with four optional callbacks and a user argument: cbObj(obj, user) per
 * object, cbNode(&centre, radius, tmp, inv, user) per node part,
 * cbBound(&boundary, inv or 0, user) and cbKey(&key, user) per surface;
 * the tree walk gets cbBound, cbKey and user in its context.
 * Remaining: the Original's node loop is at least four instructions longer
 * when the loop pass runs (424 here), so it does not hoist &d out of the
 * tree walk (addiu $a1,$sp,0x120 before iosAbsVector); ours hoists it and
 * rebuilds it through $v0/$v1. With that fixed by padding, only the
 * independent scan's key callback differs: the Original reloads obj into
 * $v1 and tests cbKey in $a0, ours uses $a0 and $v0. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { int a; int b; } Key;
typedef int (*ObjCb)(void *, void *);
typedef int (*NodeCb)(Vec4 *, float, Vec4 *, Vec4 *, void *);
typedef int (*BoundCb)(Vec4 *, Vec4 *, void *);
typedef int (*KeyCb)(Key *, void *);
typedef struct { Key key; char pad8[0x38]; Vec4 pos; } Hit;
typedef struct { float split; unsigned int w; } Node8;
typedef struct { char pad0[8]; void *nodes; int root; int wide; } Tree;
typedef struct {
    void *id;
    void *layout;
    float height;
    Vec4 *mtx;
    Vec4 *mtx2;
    float scale;
    int mode;
    BoundCb filter;
    KeyCb filter2;
    void *arg;
} Ctx;
typedef struct {
    char pad0[4];
    int used;
    char pad8[8];
    int indepCount;
    char pad14[8];
    float indepRadius;
    Vec4 indepCenter;
    char pad30[0x20];
    int depCount;
    int *depIndices;
    Vec4 *depBounds;
    float depRadius;
    Vec4 depCenter;
    char pad70[0x20];
} CollisionNode;
typedef struct {
    int version;
    int nodeCount;
    CollisionNode *nodes;
    char padC[8];
    void *vertices;
    char *planes;
    Tree *tree;
    char pad20[0xC];
    float radius;
} CollisionResource;
typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;
typedef struct { char pad0[8]; unsigned char *flags; char padC[8]; Vec4 *values; } Cache;
typedef struct { char pad0[0x24]; void *nodes; char geometry[0x48]; Cache plane; } CollisionModel;
typedef struct {
    char pad0[0x90];
    float scale;
    char pad94[0xA0];
    Vec4 *center;
    char pad138[0x20];
    Vec4 *mtx158;
    Vec4 *mtx15C;
    char pad160[4];
    Vec4 *mtx164;
    char pad168[0xC];
    CollisionModel *model;
    char pad178[0xC];
    CollisionFile *collision;
    char pad188[0x30];
    char active;
    char pad1B9[2];
    char enabled;
} LayoutClass;

extern float GetArbitraryDirectionInverseMatrix(Vec4 *, Vec4 *, Vec4 *, Vec4 *);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern LayoutClass *GetLayoutClass(void *);
extern Vec4 *getLayoutClassCollisionIndepSurfBoundary(LayoutClass *, int, int);
extern int ClipCollisionDB(Hit *, Vec4 *, Vec4 *, Key *);
extern void iosAbsVector(Vec4 *, Vec4 *);
extern void _CalcCollisionMultiDepSurfBoundary(Vec4 *, Cache *, void *, void *, Vec4 *, CollisionNode *, void *, char *);
extern void EntryModifiedManager(void *, int);
extern int func_000AFA40(Hit *, Vec4 *, Vec4 *, Tree *, void *, Ctx *);
extern int func_000B0600(Hit *, Vec4 *, Vec4 *, Tree *, Node8 *, Ctx *);
extern int func_000B1208(Hit *, Vec4 *, Vec4 *, Tree *, Node8 *, Ctx *);
extern int func_000B1380(Hit *, Vec4 *, Vec4 *, Tree *, Node8 *, Ctx *);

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

static inline void mulMatrix(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf24, 0x0(%2)\n"
                         "lqc2 vf25, 0x10(%2)\n"
                         "lqc2 vf26, 0x20(%2)\n"
                         "lqc2 vf27, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf24x\n"
                         "vmadday.xyzw ACC, vf15, vf24y\n"
                         "vmaddaz.xyzw ACC, vf16, vf24z\n"
                         "vmaddw.xyzw vf24, vf17, vf24w\n"
                         "vmulax.xyzw ACC, vf14, vf25x\n"
                         "vmadday.xyzw ACC, vf15, vf25y\n"
                         "vmaddaz.xyzw ACC, vf16, vf25z\n"
                         "vmaddw.xyzw vf25, vf17, vf25w\n"
                         "vmulax.xyzw ACC, vf14, vf26x\n"
                         "vmadday.xyzw ACC, vf15, vf26y\n"
                         "vmaddaz.xyzw ACC, vf16, vf26z\n"
                         "vmaddw.xyzw vf26, vf17, vf26w\n"
                         "vmulax.xyzw ACC, vf14, vf27x\n"
                         "vmadday.xyzw ACC, vf15, vf27y\n"
                         "vmaddaz.xyzw ACC, vf16, vf27z\n"
                         "vmaddw.xyzw vf27, vf17, vf27w\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void sub4(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline int inCylinder(Vec4 *v, float r, float h)
{
    int in = 0;
    if (v->f[0] * v->f[0] + v->f[1] * v->f[1] < r * r && -r < v->f[2] && v->f[2] < h + r)
        in = 1;
    return in;
}

static inline int inCapsule(Vec4 *v, float rr, float h)
{
    int in = 0;
    if (v->f[0] * v->f[0] + v->f[1] * v->f[1] < rr) {
        if (0.0f <= v->f[2] || v->f[2] * v->f[2] < rr) {
            if (v->f[2] <= h || (v->f[2] - h) * (v->f[2] - h) < rr)
                in = 1;
        }
    }
    return in;
}

static inline int inSphere(Vec4 *c, Vec4 *inv, float r, float len)
{
    Vec4 loc;

    xform(&loc, inv, c);
    return inCylinder(&loc, r, len);
}

static inline int walk3(Hit *out, Vec4 *a, Vec4 *b, Tree *tree, Node8 *n, Ctx *c)
{
    int hit;

    if ((&a->f[0])[n->w & 3] >= (&b->f[0])[n->w & 3]) {
        hit = 0;
        if (func_000B1380(out, a, b, tree, n, c) || func_000B1208(out, a, b, tree, n, c))
            hit = 1;
    } else {
        hit = 0;
        if (func_000B1208(out, a, b, tree, n, c) || func_000B1380(out, a, b, tree, n, c))
            hit = 1;
    }
    return hit;
}

static inline int walkTree(Hit *out, Vec4 *p0, Vec4 *p1, void *obj, CollisionResource *res, Vec4 *m0, Vec4 *m2,
    Vec4 *inv, float len, float scale, BoundCb cbBound, KeyCb cbKey, void *user)
{
    LayoutClass *layout = GetLayoutClass(obj);
    Ctx c;
    Vec4 save;
    Vec4 abs;
    Vec4 d;
    Vec4 q0;
    Vec4 q1;
    Tree *tree;

    c.id = obj;
    c.layout = layout;
    c.height = len;
    c.mtx = m0;
    c.mtx2 = inv;
    c.scale = scale;
    c.mode = 0;
    c.filter = cbBound;
    c.filter2 = cbKey;
    c.arg = user;
    tree = res->tree;
    xform(&q0, m2, p0);
    xform(&q1, m2, p1);
    save.q = q0.q;
    sub4(&d, &q1, &q0);
    iosAbsVector(&abs, &d);
    if (tree->wide != 0) {
        return func_000AFA40(out, &q0, &q1, tree, (char *)tree->nodes + tree->root * 16, &c);
    }
    if (layout->collision->resource->version >= 3) {
        return walk3(out, &q0, &q1, tree, (Node8 *)tree->nodes + tree->root, &c);
    } else {
        return func_000B0600(out, &q0, &q1, tree, (Node8 *)tree->nodes + tree->root, &c);
    }
}

static inline int scanIndep(Hit *out, Vec4 *p0, Vec4 *p1, void *obj, CollisionNode *cn, int node, Vec4 *inv, float len,
    BoundCb cbBound, KeyCb cbKey, void *user)
{
    int j;
    int hit = 0;
    LayoutClass *layout = GetLayoutClass(obj);
    Vec4 q1;
    Vec4 bnd;
    Vec4 loc;
    Key key;

    q1.q = p1->q;
    for (j = 0; j < cn->indepCount; j++) {
        Vec4 *b = getLayoutClassCollisionIndepSurfBoundary(layout, node, j);
        float r;

        Vec4 *pb = &bnd;
        pb->q = b->q;
        pb->f[3] = 1.0f;
        r = b->f[3];
        xform(&loc, inv, pb);
        if (inCylinder(&loc, r, len)) {
            if (cbBound != 0 && !cbBound(&bnd, inv, user))
                continue;
            key.b = (node << 24) | j | 0x80000000;
            key.a = (int)obj;
            if (cbKey != 0 && !cbKey(&key, user))
                continue;
            if (ClipCollisionDB(out, p0, &q1, &key)) {
                hit = 1;
                out->key.a = key.a;
                out->key.b = key.b;
                q1.q = out->pos.q;
            }
        }
    }
    return hit != 0;
}

static inline int scanDep(Hit *out, Vec4 *p0, Vec4 *p1, void *obj, LayoutClass *layout, CollisionResource *res,
    CollisionNode *cn, int node, void *nodes, char *geometry, Vec4 *mm, Vec4 *inv, float len, float scale,
    BoundCb cbBound, KeyCb cbKey, void *user)
{
    Vec4 q;
    Vec4 bnd;
    Vec4 loc;
    Vec4 loc2;
    Key key;
    int hit;
    CollisionNode *cnodes;
    void *vertices;
    int n;
    Vec4 *matrices;
    int k;
    Cache *cache = (Cache *)(geometry + 0x48);
    Vec4 *bp;
    int *idx;

    n = cn->depCount;
    k = 0;
    matrices = layout->mtx15C;
    bp = cn->depBounds;
    hit = 0;
    idx = cn->depIndices;
    cnodes = res->nodes;
    vertices = res->vertices;
    q.q = p1->q;
    for (; k < n; k++, bp++, idx++) {
        int pl = *idx;
        char *rec = res->planes + pl * 0x40;
        Vec4 *entry = &cache->values[pl];

        if (cache->flags[pl] == 0) {
            float r;

            bnd.q = bp->q;
            bnd.f[3] = 1.0f;
            r = bp->f[3] * scale;
            xform(&loc, mm, &bnd);
            if (!inCylinder(&loc, r, len))
                continue;
            _CalcCollisionMultiDepSurfBoundary(entry, cache, geometry, nodes, matrices, cnodes, vertices, rec);
            EntryModifiedManager(cache, pl);
        }
        loc.q = entry->q;
        loc.f[3] = 1.0f;
        {
            float rr = entry->f[3];

            xform(&loc2, inv, &loc);
            if (inCapsule(&loc2, rr, len)) {
                if (cbBound != 0 && !cbBound(entry, 0, user))
                    continue;
                key.b = (node << 24) | k;
                key.a = (int)obj;
                if (cbKey != 0 && !cbKey(&key, user))
                    continue;
                if (ClipCollisionDB(out, p0, &q, &key)) {
                    hit = 1;
                    out->key.a = key.a;
                    out->key.b = key.b;
                    q.q = out->pos.q;
                }
            }
        }
    }
    return hit;
}

static inline int clipGroup(Hit *out, Vec4 *p0, Vec4 *p1, void *group, Vec4 *inv, float len, Vec4 *tmp,
    ObjCb cbObj, NodeCb cbNode, BoundCb cbBound, KeyCb cbKey, void *user)
{
    Vec4 end;
    Vec4 loc;
    Vec4 end2;
    Vec4 w;
    int found = 0;
    void *obj;
    void **it;

    if (len < 0.0f)
        return 0;
    end.q = p1->q;
    obj = 0;
    for (it = isysGroupForFirst(group, 0); it != 0; it = isysGroupForNext(it, 0)) {
        LayoutClass *layout;
        CollisionResource *res;
        float scale;
        CollisionModel *model;
        void *nodes;
        char *geometry;
        Vec4 *m0;
        Vec4 *m1;
        Vec4 *m2;
        int i;
        int any;
        CollisionNode *cn;
        int hit;

        Vec4 *pl;

        obj = *it;
        if (cbObj != 0 && !cbObj(obj, user))
            continue;
        pl = &loc;
        layout = GetLayoutClass(obj);
        if (!layout->active || !layout->enabled)
            goto miss;
        res = layout->collision->resource;
        scale = layout->scale;
        if (res->radius != 0.0f) {
            float r = res->radius * scale;

            xform(pl, inv, layout->center);
            if (!inCylinder(&loc, r, len))
                goto miss;
        }
        model = layout->model;
        i = 0;
        any = 0;
        nodes = model->nodes;
        geometry = model->geometry;
        cn = res->nodes;
        m0 = layout->mtx158;
        m1 = layout->mtx15C;
        m2 = layout->mtx164;
        end2.q = end.q;
        for (; i < res->nodeCount; i++, cn++, m1 += 4, m2 += 4, m0 += 4) {
            int nodeHit;

            if (cn->used == 0)
                continue;
            nodeHit = 0;
            if (cn->indepCount != 0) {
                float r = cn->indepRadius * scale;

                xform(&w, m1, &cn->indepCenter);
                if (inSphere(&w, inv, r, len) && (cbNode == 0 || cbNode(&w, r, tmp, inv, user))) {
                    if (res->tree != 0) {
                        if (walkTree(out, p0, &end2, obj, res, m0, m2, inv, len, scale, cbBound, cbKey, user))
                            nodeHit = 1;
                    } else {
                        nodeHit = scanIndep(out, p0, &end2, obj, cn, i, inv, len, cbBound, cbKey, user);
                    }
                }
            }
            if (cn->depCount != 0) {
                Vec4 c;
                float r = cn->depRadius * scale;

                xform(&c, m1, &cn->depCenter);
                if (inSphere(&c, inv, r, len) && (cbNode == 0 || cbNode(&c, r, tmp, inv, user))) {
                    Vec4 mm[4];

                    mulMatrix(mm, inv, m1);
                    if (scanDep(out, p0, &end2, obj, layout, res, cn, i, nodes, geometry, mm, inv, len, scale, cbBound, cbKey, user))
                        nodeHit = 1;
                }
            }
            if (nodeHit) {
                any = 1;
                end2.q = out->pos.q;
            }
        }
        if (any) {
            out->pos.q = end2.q;
            hit = 1;
            goto done;
        }
    miss:
        hit = 0;
    done:
        if (hit) {
            found = 1;
            end.q = out->pos.q;
        }
    }
    if (obj != 0)
        isysGroupForExit(obj, 0);
    return found;
}

static inline float invMatrix(Vec4 *a, Vec4 *b, Vec4 *c, Vec4 *d)
{
    return GetArbitraryDirectionInverseMatrix(a, b, c, d);
}

int ClipCollisionDirectCallBack(Hit *out, Vec4 *p0, Vec4 *p1, void *group, ObjCb cbObj, NodeCb cbNode,
    BoundCb cbBound, KeyCb cbKey, void *user)
{
    Vec4 tmp[4];
    Vec4 inv[4];
    float len = invMatrix(inv, tmp, p0, p1);

    return clipGroup(out, p0, p1, group, inv, len, tmp, cbObj, cbNode, cbBound, cbKey, user);
}
#endif
