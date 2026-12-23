/* Tests a segment against the collision of layout objects. The segment is first turned into its own space (segmentInv:
 * z runs along it from 0 to its length), so a bounding sphere is rejected by its distance from the z axis and by its z
 * before the surface itself is tested. Per object, the nodes are tested in turn; a node's own surfaces are listed, or
 * put in a tree for a big object, and the surfaces skinned to several nodes get their boundary worked out on demand.
 * Every hit shortens the segment, so the nearest one is left in out. */
#include "port.h"
#include "vu0.h"
#include "manager/clip_collision_direct.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

extern float GetArbitraryDirectionInverseMatrix(Vec4 *, Vec4 *, Vec4 *, Vec4 *);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern LayoutClass *GetLayoutClass(void *);
extern Vec4 *getLayoutClassCollisionIndepSurfBoundary(LayoutClass *, int, int);
extern int ClipCollisionDB(ClipHit *, Vec4 *, Vec4 *, SurfaceKey *);
extern void GetCollisionDBVertexPoint(Vec4 **, SurfaceKey *);
extern long long *GetCollisionDBAttributeAdr(SurfaceKey *);
extern void iosAbsVector(Vec4 *, Vec4 *);
extern void _CalcCollisionMultiDepSurfBoundary(Vec4 *, BoundaryCache *, void *, void *, Vec4 *, CollisionNode *,
    void *, char *);
extern void EntryModifiedManager(BoundaryCache *, int);

static int func_000AFA40(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, WideNode *node, TreeWalk *walk);
static int func_000B0600(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, PackedNode *node, TreeWalk *walk);
static inline int func_000B69F0(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, PackedNode *node,
    TreeWalk *walk);

/* The low and high children of a PackedNode. */
#define LOW_CHILD(flags) (((flags) >> 2) & 0x3FFF)
#define HIGH_CHILD(flags) (((flags) >> 17) & 0x3FFF)

/* With a node filter the Original's node loop has two more instructions than this C. They come to nothing in the end,
 * but gcc counts them when it decides what to hoist out of the loop. */
#define NODE_LOOP_PADDING() \
    ASM_BARRIER(""); \
    ASM_BARRIER("")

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

static inline int inSphere(Vec4 *c, Vec4 *segmentInv, float r, float length)
{
    Vec4 loc;

    vu0_apply(&loc, segmentInv, c);
    return inCylinder(&loc, r, length);
}

/* xform with its arguments the other way round, as the leaf tests take them. */
static inline void localize(Vec4 *v, Vec4 *m, Vec4 *out)
{
    vu0_apply(out, m, v);
}

/* Clips the segment, in the object's space, against the surfaces of one leaf. TEST is the clip itself and TEMP the
 * key's temporary, one per use. KEEP_TEST and CMP are the loop's own test of n, which gcc would merge with
 * the one above in two of the three leaf types. */
#define CLIP_LEAF(KEEP_TEST, CMP, TEST, TEMP) \
    n = leaf->count; \
    found = 0; \
    if (n == 0) \
        break; \
    vu0_apply(&q0, walk->toWorld, p0); \
    vu0_apply(&q1, walk->toWorld, p1); \
    KEEP_TEST; \
    if (n CMP 0) { \
        ASM_BARRIER(""); \
        i = n; \
        do { \
            Vec4 *b = getLayoutClassCollisionIndepSurfBoundary(walk->layout, 0, *idx); \
\
            bound.q = b->q; \
            bound.f[3] = 1.0f; \
            m = walk->segmentInv; \
            length = walk->length; \
            r = b->f[3]; \
            localize(&bound, m, &local); \
            if (!inCylinder(&local, r, length)) \
                continue; \
            if (walk->boundaryFilter && !walk->boundaryFilter(&bound, walk->segmentInv, walk->user)) \
                continue; \
            { \
                int word = (int)walk->obj; \
\
                TEMP.obj = word; \
                word = *idx | 0x80000000; \
                TEMP.id = word; \
            } \
            key = TEMP; \
            if (walk->surfaceFilter && !walk->surfaceFilter(&key, walk->user)) \
                continue; \
            if (TEST) { \
                found = 1; \
                out->key.obj = key.obj; \
                out->key.id = key.id; \
                q1.q = out->pos.q; \
            } \
        } while (idx++, --i); \
    } \
    break

/* Tests the surfaces of a WideLeaf. */
static int func_000AF400(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, int leafNo, TreeWalk *walk)
{
    Vec4 q0, q1, bound, local;
    SurfaceKey key;
    SurfaceKey t0, t1, t2;
    WideLeaf *leaf = &((WideLeaf *)tree->leaves)[leafNo];
    int *idx = &((int *)tree->idx)[leaf->start];
    int found;
    int i;
    Vec4 *m;
    float length, r;
    int n;

    switch (walk->mode) {
    case CLIP_FORWARD:
    default:
        CLIP_LEAF(, >, ClipCollisionDB(out, &q0, &q1, &key), t0);
    case CLIP_BOTH:
        CLIP_LEAF(, >, ClipCollisionDB(out, &q0, &q1, &key) || ClipCollisionDB(out, &q1, &q0, &key), t1);
    case CLIP_BACKWARD:
        CLIP_LEAF(, >, ClipCollisionDB(out, &q1, &q0, &key), t2);
    }
    return found;
}

static inline int visitWideHigh(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, WideNode *node, TreeWalk *walk)
{
    int hit = 0;
    Vec4 q1, q0;
    float s = node->split * walk->scale;
    float a = (&p0->f[0])[node->axis];
    float b = (&p1->f[0])[node->axis];
    int in0 = s <= a;
    int in1 = s <= b;

    if (in0 || in1) {
        int child = node->high;

        if (child < 0) {
            hit = func_000AF400(out, p0, p1, tree, (child << 1) >> 1, walk);
        } else if (in0) {
            if (in1) {
                hit = func_000AFA40(out, p0, p1, tree, &((WideNode *)tree->nodes)[child], walk);
            } else {
                vu0_lerp3(&q1, p0, p1, (s - b) / (a - b) - 0.0f);
                hit = func_000AFA40(out, p0, &q1, tree, &((WideNode *)tree->nodes)[child], walk);
            }
        } else {
            vu0_lerp3(&q0, p1, p0, (s - a) / (b - a) - 0.0f);
            hit = func_000AFA40(out, &q0, p1, tree, &((WideNode *)tree->nodes)[child], walk);
        }
    }
    return hit;
}

static inline int visitWideLow(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, WideNode *node, TreeWalk *walk)
{
    int hit = 0;
    Vec4 q1, q0;
    float s = node->split * walk->scale;
    float a = (&p0->f[0])[node->axis];
    float b = (&p1->f[0])[node->axis];
    int in0 = a <= s;
    int in1 = b <= s;

    if (in0 || in1) {
        int child = node->low;

        if (child < 0) {
            hit = func_000AF400(out, p0, p1, tree, (child << 1) >> 1, walk);
        } else if (in0) {
            if (in1) {
                hit = func_000AFA40(out, p0, p1, tree, &((WideNode *)tree->nodes)[child], walk);
            } else {
                vu0_lerp3(&q1, p1, p0, (s - a) / (b - a) + 0.0f);
                hit = func_000AFA40(out, p0, &q1, tree, &((WideNode *)tree->nodes)[child], walk);
            }
        } else {
            vu0_lerp3(&q0, p0, p1, (s - b) / (a - b) + 0.0f);
            hit = func_000AFA40(out, &q0, p1, tree, &((WideNode *)tree->nodes)[child], walk);
        }
    }
    return hit;
}

/* Walks a tree of WideNodes with the segment, near side first. */
static int func_000AFA40(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, WideNode *node, TreeWalk *walk)
{
    if ((&p0->f[0])[node->axis] >= (&p1->f[0])[node->axis])
        return visitWideHigh(out, p0, p1, tree, node, walk) || visitWideLow(out, p0, p1, tree, node, walk);
    return visitWideLow(out, p0, p1, tree, node, walk) || visitWideHigh(out, p0, p1, tree, node, walk);
}

/* Tests the surfaces of a ShortLeaf. */
static int func_000AFFC0(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, int leafNo, TreeWalk *walk)
{
    Vec4 q0, q1, bound, local;
    SurfaceKey key;
    SurfaceKey t0, t1, t2;
    ShortLeaf *leaf = &((ShortLeaf *)tree->leaves)[leafNo];
    unsigned short *idx = &((unsigned short *)tree->idx)[leaf->start];
    int found;
    int i;
    Vec4 *m;
    float length, r;
    int n;

    switch (walk->mode) {
    case CLIP_FORWARD:
    default:
        CLIP_LEAF(ASM_BARRIER("" : "+r"(n)), !=, ClipCollisionDB(out, &q0, &q1, &key), t0);
    case CLIP_BOTH:
        CLIP_LEAF(ASM_BARRIER("" : "+r"(n)), !=,
            ClipCollisionDB(out, &q0, &q1, &key) || ClipCollisionDB(out, &q1, &q0, &key), t1);
    case CLIP_BACKWARD:
        CLIP_LEAF(ASM_BARRIER("" : "+r"(n)), !=, ClipCollisionDB(out, &q1, &q0, &key), t2);
    }
    return found;
}

static inline int visitShortHigh(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, PackedNode *node,
    TreeWalk *walk)
{
    int hit = 0;
    Vec4 q1, q0;
    float s = node->split * walk->scale;
    unsigned int flags = node->flags;
    float a = (&p0->f[0])[flags & 3];
    float b = (&p1->f[0])[flags & 3];
    int in0 = s <= a;
    int in1 = s <= b;

    if (in0 || in1) {
        if ((int)flags < 0) {
            hit = func_000AFFC0(out, p0, p1, tree, HIGH_CHILD(flags), walk);
        } else if (in0) {
            if (in1) {
                hit = func_000B0600(out, p0, p1, tree, &((PackedNode *)tree->nodes)[HIGH_CHILD(flags)], walk);
            } else {
                vu0_lerp3(&q1, p0, p1, (s - b) / (a - b) - 0.0f);
                hit = func_000B0600(out, p0, &q1, tree, &((PackedNode *)tree->nodes)[HIGH_CHILD(flags)], walk);
            }
        } else {
            vu0_lerp3(&q0, p1, p0, (s - a) / (b - a) - 0.0f);
            hit = func_000B0600(out, &q0, p1, tree, &((PackedNode *)tree->nodes)[HIGH_CHILD(flags)], walk);
        }
    }
    return hit;
}

static inline int visitShortLow(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, PackedNode *node, TreeWalk *walk)
{
    int hit = 0;
    Vec4 q1, q0;
    float s = node->split * walk->scale;
    unsigned int flags = node->flags;
    float a = (&p0->f[0])[flags & 3];
    float b = (&p1->f[0])[flags & 3];
    int in0 = a <= s;
    int in1 = b <= s;

    if (in0 || in1) {
        if ((flags >> 16) & 1) {
            hit = func_000AFFC0(out, p0, p1, tree, LOW_CHILD(flags), walk);
        } else if (in0) {
            if (in1) {
                hit = func_000B0600(out, p0, p1, tree, &((PackedNode *)tree->nodes)[LOW_CHILD(flags)], walk);
            } else {
                vu0_lerp3(&q1, p1, p0, (s - a) / (b - a) + 0.0f);
                hit = func_000B0600(out, p0, &q1, tree, &((PackedNode *)tree->nodes)[LOW_CHILD(flags)], walk);
            }
        } else {
            vu0_lerp3(&q0, p0, p1, (s - b) / (a - b) + 0.0f);
            hit = func_000B0600(out, &q0, p1, tree, &((PackedNode *)tree->nodes)[LOW_CHILD(flags)], walk);
        }
    }
    return hit;
}

/* Walks a tree of PackedNodes with ShortLeaf leaves, near side first. */
static int func_000B0600(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, PackedNode *node, TreeWalk *walk)
{
    if ((&p0->f[0])[node->flags & 3] >= (&p1->f[0])[node->flags & 3])
        return visitShortHigh(out, p0, p1, tree, node, walk) || visitShortLow(out, p0, p1, tree, node, walk);
    return visitShortLow(out, p0, p1, tree, node, walk) || visitShortHigh(out, p0, p1, tree, node, walk);
}

/* Tests the surfaces of a ByteLeaf. */
static int func_000B0BC8(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, int leafNo, TreeWalk *walk)
{
    Vec4 q0, q1, bound, local;
    SurfaceKey key;
    SurfaceKey t0, t1, t2;
    ByteLeaf *leaf = &((ByteLeaf *)tree->leaves)[leafNo];
    unsigned short *idx = &((unsigned short *)tree->idx)[leaf->start];
    int found;
    int i;
    Vec4 *m;
    float length, r;
    int n;

    switch (walk->mode) {
    case CLIP_FORWARD:
    default:
        CLIP_LEAF(ASM_BARRIER("" : "+r"(n)), !=, ClipCollisionDB(out, &q0, &q1, &key), t0);
    case CLIP_BOTH:
        CLIP_LEAF(ASM_BARRIER("" : "+r"(n)), !=,
            ClipCollisionDB(out, &q0, &q1, &key) || ClipCollisionDB(out, &q1, &q0, &key), t1);
    case CLIP_BACKWARD:
        CLIP_LEAF(ASM_BARRIER("" : "+r"(n)), !=, ClipCollisionDB(out, &q1, &q0, &key), t2);
    }
    return found;
}

/* The low side of a node, for func_000B69F0. */
static int func_000B1208(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, PackedNode *node, TreeWalk *walk)
{
    int hit = 0;
    Vec4 q1, q0;
    unsigned int flags = node->flags;
    int axis = flags & 3;
    float s = node->split * walk->scale;
    float a = *(p0->f + axis);
    float b = *(p1->f + axis);
    int in0 = a <= s;
    int in1 = b <= s;

    if (in0 || in1) {
        if ((flags >> 16) & 1) {
            hit = func_000B0BC8(out, p0, p1, tree, LOW_CHILD(flags), walk);
        } else if (in0) {
            if (in1) {
                hit = func_000B69F0(out, p0, p1, tree, &((PackedNode *)tree->nodes)[LOW_CHILD(flags)], walk);
            } else {
                vu0_lerp3(&q1, p1, p0, (s - a) / (b - a) + 0.0f);
                hit = func_000B69F0(out, p0, &q1, tree, &((PackedNode *)tree->nodes)[LOW_CHILD(flags)], walk);
            }
        } else {
            vu0_lerp3(&q0, p0, p1, (s - b) / (a - b) + 0.0f);
            hit = func_000B69F0(out, &q0, p1, tree, &((PackedNode *)tree->nodes)[LOW_CHILD(flags)], walk);
        }
    }
    return hit;
}

/* The high side of a node, for func_000B69F0. */
static int func_000B1380(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, PackedNode *node, TreeWalk *walk)
{
    int hit = 0;
    Vec4 q1, q0;
    unsigned int flags = node->flags;
    int axis = flags & 3;
    float s = node->split * walk->scale;
    float a = *(p0->f + axis);
    float b = *(p1->f + axis);
    int in0 = s <= a;
    int in1 = s <= b;

    if (in0 || in1) {
        if ((int)flags < 0) {
            hit = func_000B0BC8(out, p0, p1, tree, HIGH_CHILD(flags), walk);
        } else if (in0) {
            if (in1) {
                hit = func_000B69F0(out, p0, p1, tree, &((PackedNode *)tree->nodes)[HIGH_CHILD(flags)], walk);
            } else {
                vu0_lerp3(&q1, p0, p1, (s - b) / (a - b) - 0.0f);
                hit = func_000B69F0(out, p0, &q1, tree, &((PackedNode *)tree->nodes)[HIGH_CHILD(flags)], walk);
            }
        } else {
            vu0_lerp3(&q0, p1, p0, (s - a) / (b - a) - 0.0f);
            hit = func_000B69F0(out, &q0, p1, tree, &((PackedNode *)tree->nodes)[HIGH_CHILD(flags)], walk);
        }
    }
    return hit;
}

/* Walks a tree of PackedNodes with ByteLeaf leaves, near side first. Inlined where the walk starts; the copy its two
 * children call comes out at the end of the file. */
static inline int func_000B69F0(ClipHit *out, Vec4 *p0, Vec4 *p1, CollisionTree *tree, PackedNode *node, TreeWalk *walk)
{
    int hit;
    int axis = node->flags & 3;

    if ((&p0->f[0])[axis] >= (&p1->f[0])[axis]) {
        hit = 0;
        if (func_000B1380(out, p0, p1, tree, node, walk) || func_000B1208(out, p0, p1, tree, node, walk))
            hit = 1;
    } else {
        hit = 0;
        if (func_000B1208(out, p0, p1, tree, node, walk) || func_000B1380(out, p0, p1, tree, node, walk))
            hit = 1;
    }
    return hit;
}

/* The object filter of ClipCollisionDirectExceptObj, also emitted at the end of the file. */
static inline int func_000B6AE0(void *obj, void *except)
{
    return obj != except;
}

/* The dot product of vf9 and VF, moved to FPR through $2. */
#define DOT_TO_FPR(VF, FPR) \
    "vaddw.x vf10, vf0, vf0w\n" \
    "vmul.xyz vf11, vf9, " VF "\n" \
    "vaddax.x ACC, vf0, vf11x\n" \
    "vmadday.x ACC, vf10, vf11y\n" \
    "vmaddz.x vf10, vf10, vf11z\n" \
    "qmfc2.ni $2, vf10\n" \
    "mtc1 $2, " FPR "\n"

/* Whether pos is over (or under) one of the triangles of obj's first node, seen from above. If so, *attribute gets the
 * triangle's attribute. */
int CheckCollisionInsideOfSurfaceXZ(long long *attribute, void *obj, Vec4 *pos)
{
    SurfaceKey key;
    Vec4 *vertices[4];
    Vec4 edge1;
    Vec4 edge2;
    Vec4 offset;
    volatile float s_; /* Never read back, like t_: the Original stores both. */
    volatile float t_;
    register float s REGPIN("$f0");
    register float t REGPIN("$f1");
    float distance, radius;
    LayoutClass *layout;
    CollisionNode *node;
    Vec4 *b;
    int i;
    Vec4 *e1, *e2, *d;

    layout = GetLayoutClass(obj);
    if (layout->active != 0 && layout->enabled != 0) {
        node = layout->collision->resource->nodes;
        for (i = 0; i < node->indepCount; i++) {
            e1 = &edge1;
            e2 = &edge2;
            d = &offset;
            b = getLayoutClassCollisionIndepSurfBoundary(layout, 0, i);
            radius = b->f[3];
            /* Squared distance from the bounding sphere's centre, without y. */
#ifdef TARGET_PC
            {
                int g2[4] = {0};
                vu0_load(5, (char *)(b));
                vu0_load(6, (char *)(pos));
                vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
                vu0_mul(&VF(7), 5, VF(7), VF(7));
                vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
                __builtin_memcpy(g2, &VF(7), 16);
                { int t_ = (int)(g2[0]);
                { __typeof__((distance) + 0) d_; __builtin_memcpy(&d_, &t_, 4); distance = d_; }
                }
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsub.xyzw vf7, vf5, vf6\n"
                                 "vmul.xz vf7, vf7, vf7\n"
                                 "vaddz.x vf7, vf7, vf7z\n"
                                 "qmfc2.ni $2, vf7\n"
                                 "mtc1 $2, %0\n"
                                 : "=f"(distance) : "r"(b), "r"(pos) : "$2", "memory");
#endif
            if (distance < radius * radius) {
                key.obj = (int)obj;
                key.id = i | 0x80000000;
                GetCollisionDBVertexPoint(vertices, &key);
                vu0_sub3(e1, vertices[1], vertices[0]);
                vu0_sub3(e2, vertices[2], vertices[0]);
                vu0_sub3(d, pos, vertices[0]);
                edge1.f[1] = edge2.f[1] = offset.f[1] = 0.0f;
                /* offset = s * edge1 + t * edge2. The divisions are in the asm because gcc puts two nops before its
                 * own, which the Original doesn't have. */
#ifdef TARGET_PC
                {
                    int g2[4] = {0};
                    float gf2;
                    float gf3;
                    vu0_load(5, (char *)(e1));
                    vu0_load(6, (char *)(e2));
                    vu0_load(7, (char *)(d));
                    vu0_opmula(VF(5), VF(6));
                    vu0_opmsub(&VF(8), VF(6), VF(5));
                    vu0_sub(&VF(8), VU0_W, VF(8), VF(8));
                    vu0_opmula(VF(8), VF(6));
                    vu0_opmsub(&VF(9), VF(6), VF(8));
                    vu0_sub(&VF(9), VU0_W, VF(9), VF(9));
                    vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
                    vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(7));
                    vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
                    vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
                    vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
                    __builtin_memcpy(g2, &VF(10), 16);
                    { int t_ = (int)(g2[0]);
                    __builtin_memcpy(&gf2, &t_, 4);
                    }
                    vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
                    vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(5));
                    vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
                    vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
                    vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
                    __builtin_memcpy(g2, &VF(10), 16);
                    { int t_ = (int)(g2[0]);
                    __builtin_memcpy(&gf3, &t_, 4);
                    }
                    s = (gf2) / (gf3);
                }
#else
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "lqc2 vf7, 0x0(%3)\n"
                                     "vopmula.xyz ACC, vf5, vf6\n"
                                     "vopmsub.xyz vf8, vf6, vf5\n"
                                     "vsub.w vf8, vf8, vf8\n"
                                     "vopmula.xyz ACC, vf8, vf6\n"
                                     "vopmsub.xyz vf9, vf6, vf8\n"
                                     "vsub.w vf9, vf9, vf9\n"
                                     DOT_TO_FPR("vf7", "$f2")
                                     DOT_TO_FPR("vf5", "$f3")
                                     "div.s %0, $f2, $f3\n"
                                     : "=f"(s) : "r"(e1), "r"(e2), "r"(d) : "$2", "$f2", "$f3", "memory");
#endif
#ifdef TARGET_PC
                {
                    int g2[4] = {0};
                    float gf2;
                    float gf3;
                    vu0_opmula(VF(8), VF(5));
                    vu0_opmsub(&VF(9), VF(5), VF(8));
                    vu0_sub(&VF(9), VU0_W, VF(9), VF(9));
                    vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
                    vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(7));
                    vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
                    vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
                    vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
                    __builtin_memcpy(g2, &VF(10), 16);
                    { int t_ = (int)(g2[0]);
                    __builtin_memcpy(&gf2, &t_, 4);
                    }
                    vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
                    vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(6));
                    vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
                    vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
                    vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
                    __builtin_memcpy(g2, &VF(10), 16);
                    { int t_ = (int)(g2[0]);
                    __builtin_memcpy(&gf3, &t_, 4);
                    }
                    t = (gf2) / (gf3);
                }
#else
                __asm__ __volatile__("vopmula.xyz ACC, vf8, vf5\n"
                                     "vopmsub.xyz vf9, vf5, vf8\n"
                                     "vsub.w vf9, vf9, vf9\n"
                                     DOT_TO_FPR("vf7", "$f2")
                                     DOT_TO_FPR("vf6", "$f3")
                                     "div.s %0, $f2, $f3\n"
                                     : "=f"(t) : : "$2", "$f2", "$f3");
#endif
                s_ = s;
                t_ = t;
                if (s > -0.00002f && t > -0.00002f && s + t - 1.0f < 0.00002f) {
                    *attribute = *GetCollisionDBAttributeAdr(&key);
                    return 1;
                }
            }
        }
    }
    return 0;
}

static inline int walkTree(ClipHit *out, Vec4 *p0, Vec4 *p1, void *obj, CollisionResource *res, Vec4 *toWorld,
    Vec4 *inverse, Vec4 *segmentInv, float length, float scale, ClipBoundaryFilter boundaryFilter,
    ClipSurfaceFilter surfaceFilter, void *user, int mode)
{
    LayoutClass *layout = GetLayoutClass(obj);
    TreeWalk walk;
    Vec4 save;
    Vec4 abs;
    Vec4 d;
    Vec4 q0;
    Vec4 q1;
    CollisionTree *tree;

    walk.obj = obj;
    walk.layout = layout;
    walk.length = length;
    walk.toWorld = toWorld;
    walk.segmentInv = segmentInv;
    walk.scale = scale;
    walk.mode = mode;
    walk.boundaryFilter = boundaryFilter;
    walk.surfaceFilter = surfaceFilter;
    walk.user = user;
    tree = res->tree;
    vu0_apply(&q0, inverse, p0);
    vu0_apply(&q1, inverse, p1);
    /* The Original works these out and never uses them. */
    save.q = q0.q;
    vu0_sub4(&d, &q1, &q0);
    iosAbsVector(&abs, &d);
    if (tree->wide != 0) {
        return func_000AFA40(out, &q0, &q1, tree, (WideNode *)tree->nodes + tree->root, &walk);
    }
    if (layout->collision->resource->version >= 3) {
        return func_000B69F0(out, &q0, &q1, tree, (PackedNode *)tree->nodes + tree->root, &walk);
    } else {
        return func_000B0600(out, &q0, &q1, tree, (PackedNode *)tree->nodes + tree->root, &walk);
    }
}

/* Tests the surfaces that follow this node alone. */
static inline int scanIndep(ClipHit *out, Vec4 *p0, Vec4 *p1, void *obj, CollisionNode *node, int nodeNo,
    Vec4 *segmentInv, Vec4 *rows, float length, ClipBoundaryFilter boundaryFilter, ClipSurfaceFilter surfaceFilter,
    void *user, int mode)
{
    int j;
    int hit = 0;
    LayoutClass *layout = GetLayoutClass(obj);
    Vec4 end;
    Vec4 bound;
    Vec4 local;
    SurfaceKey key;

    end.q = p1->q;
    for (j = 0; j < node->indepCount; j++) {
        Vec4 *b = getLayoutClassCollisionIndepSurfBoundary(layout, nodeNo, j);
        float r;
        Vec4 *pbound = &bound;

        pbound->q = b->q;
        pbound->f[3] = 1.0f;
        r = b->f[3];
        vu0_apply(&local, rows, pbound);
        if (inCylinder(&local, r, length)) {
            if (boundaryFilter != 0 && !boundaryFilter(&bound, segmentInv, user))
                continue;
            key = (SurfaceKey){(int)obj, (nodeNo << 24) | j | 0x80000000};
            if (surfaceFilter != 0 && !surfaceFilter(&key, user))
                continue;
            if ((mode != CLIP_BACKWARD && ClipCollisionDB(out, p0, &end, &key))
                || (mode != CLIP_FORWARD && ClipCollisionDB(out, &end, p0, &key))) {
                hit = 1;
                out->key.obj = key.obj;
                out->key.id = key.id;
                end.q = out->pos.q;
            }
        }
    }
    return hit != 0;
}

/* Tests the surfaces skinned to several nodes. */
static inline int scanDep(ClipHit *out, Vec4 *p0, Vec4 *p1, void *obj, LayoutClass *layout, CollisionResource *res,
    CollisionNode *node, int nodeNo, void *nodes, char *geometry, Vec4 *matrices, Vec4 *toSegment, Vec4 *segmentInv,
    Vec4 *rows, float length, float scale, ClipBoundaryFilter boundaryFilter, ClipSurfaceFilter surfaceFilter,
    void *user, int mode)
{
    Vec4 end;
    Vec4 rest;
    Vec4 bound;
    Vec4 inSegment;
    SurfaceKey key;
    int k;
    int hit;
    CollisionNode *allNodes;
    void *vertices;
    int n;
    BoundaryCache *cache = (BoundaryCache *)(geometry + 0x48);
    Vec4 *bounds;
    int *idx;

    n = node->depCount;
    k = 0;
    bounds = node->depBounds;
    hit = 0;
    idx = node->depIndices;
    allNodes = res->nodes;
    vertices = res->vertices;
    end.q = p1->q;
    for (; k < n; k++, bounds++, idx++) {
        int surface = *idx;
        char *plane = res->planes + surface * 0x40;
        Vec4 *entry = &cache->values[surface];

        if (cache->flags[surface] == 0) {
            float r;

            rest.q = bounds->q;
            rest.f[3] = 1.0f;
            r = bounds->f[3] * scale;
            vu0_apply(&bound, toSegment, &rest);
            if (!inCylinder(&bound, r, length))
                continue;
            _CalcCollisionMultiDepSurfBoundary(entry, cache, geometry, nodes, matrices, allNodes, vertices, plane);
            EntryModifiedManager(cache, surface);
        }
        bound.q = entry->q;
        bound.f[3] = 1.0f;
        {
            float radius = entry->f[3];

            vu0_apply(&inSegment, rows, &bound);
            if (inCapsule(&inSegment, radius, length)) {
                if (boundaryFilter != 0 && !boundaryFilter(entry, 0, user))
                    continue;
                key = (SurfaceKey){(int)obj, (nodeNo << 24) | k};
                if (surfaceFilter != 0 && !surfaceFilter(&key, user))
                    continue;
                if ((mode != CLIP_BACKWARD && ClipCollisionDB(out, p0, &end, &key))
                    || (mode != CLIP_FORWARD && ClipCollisionDB(out, &end, p0, &key))) {
                    hit = 1;
                    out->key.obj = key.obj;
                    out->key.id = key.id;
                    end.q = out->pos.q;
                }
            }
        }
    }
    return hit;
}

/* Tests every node of one object. rows is segmentInv again, for the VU0 code: see clipGroupHeld. */
static inline int clipNodes(ClipHit *out, Vec4 *p0, Vec4 *p1, void *obj, LayoutClass *layout, CollisionResource *res,
    Vec4 *segmentInv, Vec4 *rows, float length, float scale, Vec4 *segment, ClipNodeFilter nodeFilter,
    ClipBoundaryFilter boundaryFilter, ClipSurfaceFilter surfaceFilter, void *user, int mode)
{
    Vec4 end;
    Vec4 center;
    CollisionModel *model;
    void *nodes;
    char *geometry;
    Vec4 *toWorld;
    Vec4 *matrix;
    Vec4 *inverse;
    int i;
    int any;
    CollisionNode *node;

    model = layout->model;
    i = 0;
    any = 0;
    nodes = model->nodes;
    geometry = model->geometry;
    node = res->nodes;
    toWorld = layout->nodeToWorld;
    matrix = layout->nodeMatrices;
    inverse = layout->nodeInverses;
    end.q = p1->q;
    for (; i < res->nodeCount; i++, node++, matrix += 4, inverse += 4, toWorld += 4) {
        int nodeHit;

        if (node->used == 0)
            continue;
        nodeHit = 0;
        if (node->indepCount != 0) {
            float r = node->indepRadius * scale;

            vu0_apply(&center, matrix, &node->indepCenter);
            if (inSphere(&center, rows, r, length)
                && (nodeFilter == 0 || PS2_CALL(nodeFilter, &center, r, segment, segmentInv, user))) {
                if (res->tree != 0) {
                    if (walkTree(out, p0, &end, obj, res, toWorld, inverse, segmentInv, length, scale, boundaryFilter,
                            surfaceFilter, user, mode))
                        nodeHit = 1;
                } else {
                    nodeHit = scanIndep(out, p0, &end, obj, node, i, segmentInv, rows, length, boundaryFilter,
                        surfaceFilter, user, mode);
                }
            }
        }
        if (node->depCount != 0) {
            Vec4 depCenter;
            float r = node->depRadius * scale;

            vu0_apply(&depCenter, matrix, &node->depCenter);
            if (inSphere(&depCenter, rows, r, length)
                && (nodeFilter == 0 || PS2_CALL(nodeFilter, &depCenter, r, segment, segmentInv, user))) {
                Vec4 toSegment[4];

                if (nodeFilter != 0) {
                    NODE_LOOP_PADDING();
                }
                vu0_mulMatrix(toSegment, rows, matrix);
                if (scanDep(out, p0, &end, obj, layout, res, node, i, nodes, geometry, layout->nodeMatrices, toSegment,
                        segmentInv, rows, length, scale, boundaryFilter, surfaceFilter, user, mode))
                    nodeHit = 1;
            }
        }
        if (nodeHit) {
            any = 1;
            end.q = out->pos.q;
        }
    }
    if (any) {
        out->pos.q = end.q;
        return 1;
    }
    return 0;
}

/* Tests one object. */
static inline int clipObj(ClipHit *out, Vec4 *p0, Vec4 *p1, void *obj, Vec4 *segmentInv, float length, Vec4 *segment,
    ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter, ClipSurfaceFilter surfaceFilter, void *user, int mode)
{
    Vec4 local;
    LayoutClass *layout;
    CollisionResource *res;
    float scale;
    int hit;
    Vec4 *center;

    center = &local;
    layout = GetLayoutClass(obj);
    if (!layout->active || !layout->enabled)
        goto miss;
    res = layout->collision->resource;
    scale = layout->scale;
    if (res->radius != 0.0f) {
        float r = res->radius * scale;

        vu0_apply(center, segmentInv, layout->center);
        if (!inCylinder(&local, r, length))
            goto miss;
    }
    hit = clipNodes(out, p0, p1, obj, layout, res, segmentInv, segmentInv, length, scale, segment, nodeFilter,
        boundaryFilter, surfaceFilter, user, mode);
    goto done;
miss:
    hit = 0;
done:
    return hit;
}

static inline float invMatrix(Vec4 *a, Vec4 *b, Vec4 *c, Vec4 *d)
{
    return GetArbitraryDirectionInverseMatrix(a, b, c, d);
}

static inline int clipOne(ClipHit *out, Vec4 *p0, Vec4 *p1, void *obj, Vec4 *segmentInv, float length, Vec4 *segment,
    ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter, ClipSurfaceFilter surfaceFilter, void *user)
{
    if (length < 0.0f)
        return 0;
    return clipObj(out, p0, p1, obj, segmentInv, length, segment, nodeFilter, boundaryFilter, surfaceFilter,
        user, CLIP_FORWARD) != 0;
}

int ClipCollisionDirectCallBackOneObj(ClipHit *out, Vec4 *p0, Vec4 *p1, void *obj, ClipNodeFilter nodeFilter,
    ClipBoundaryFilter boundaryFilter, ClipSurfaceFilter surfaceFilter, void *user)
{
    Vec4 segment[4];
    Vec4 segmentInv[4];
    float length = invMatrix(segmentInv, segment, p0, p1);

    return clipOne(out, p0, p1, obj, segmentInv, length, segment, nodeFilter, boundaryFilter, surfaceFilter, user);
}

/* Tests every object of a group. */
static inline int clipGroup(ClipHit *out, Vec4 *p0, Vec4 *p1, void *group, Vec4 *segmentInv, float length,
    Vec4 *segment, ClipObjectFilter objectFilter, ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter,
    ClipSurfaceFilter surfaceFilter, void *user, int mode)
{
    Vec4 end;
    Vec4 local;
    int found = 0;
    void *obj;
    void **it;

    if (length < 0.0f)
        return 0;
    end.q = p1->q;
    obj = 0;
    for (it = isysGroupForFirst(group, 0); it != 0; it = isysGroupForNext(it, 0)) {
        LayoutClass *layout;
        CollisionResource *res;
        float scale;
        int hit;
        Vec4 *center;

        obj = *it;
        if (objectFilter != 0 && !objectFilter(obj, user))
            continue;
        center = &local;
        layout = GetLayoutClass(obj);
        if (!layout->active || !layout->enabled)
            goto miss;
        res = layout->collision->resource;
        scale = layout->scale;
        if (res->radius != 0.0f) {
            float r = res->radius * scale;

            vu0_apply(center, segmentInv, layout->center);
            if (!inCylinder(&local, r, length))
                goto miss;
        }
        hit = clipNodes(out, p0, &end, obj, layout, res, segmentInv, segmentInv, length, scale, segment, nodeFilter,
            boundaryFilter, surfaceFilter, user, mode);
        goto done;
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

int ClipCollisionDirectCallBack(ClipHit *out, Vec4 *p0, Vec4 *p1, void *group, ClipObjectFilter objectFilter,
    ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter, ClipSurfaceFilter surfaceFilter, void *user)
{
    Vec4 segment[4];
    Vec4 segmentInv[4];
    float length = invMatrix(segmentInv, segment, p0, p1);

    return clipGroup(out, p0, p1, group, segmentInv, length, segment, objectFilter, nodeFilter, boundaryFilter,
        surfaceFilter, user, CLIP_FORWARD);
}

static inline int clipAry(ClipHit *out, Vec4 *p0, Vec4 *p1, void **objs, int count, int mode,
    ClipObjectFilter objectFilter, ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter,
    ClipSurfaceFilter surfaceFilter, void *user)
{
    Vec4 segment[4];
    Vec4 segmentInv[4];
    Vec4 end;
    int found = 0;
    float length = invMatrix(segmentInv, segment, p0, p1);

    if (length < 0.0f)
        return 0;
    end.q = p1->q;
    for (; count--; objs++) {
        if (objectFilter != 0 && !objectFilter(*objs, user))
            continue;
        if (clipObj(out, p0, &end, *objs, segmentInv, length, segment, nodeFilter, boundaryFilter, surfaceFilter, user,
                mode)) {
            found = 1;
            end.q = out->pos.q;
        }
    }
    return found;
}

int ClipCollisionDirectCallBackObjAry(ClipHit *out, Vec4 *p0, Vec4 *p1, void **objs, int count,
    ClipObjectFilter objectFilter, ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter,
    ClipSurfaceFilter surfaceFilter, void *user)
{
    return clipAry(out, p0, p1, objs, count, CLIP_FORWARD, objectFilter, nodeFilter, boundaryFilter, surfaceFilter,
        user);
}

int ClipCollisionDirect(ClipHit *out, Vec4 *p0, Vec4 *p1, void *group)
{
    Vec4 segment[4];
    Vec4 segmentInv[4];
    float length = invMatrix(segmentInv, segment, p0, p1);

    return clipGroup(out, p0, p1, group, segmentInv, length, segment, 0, 0, 0, 0, 0, CLIP_FORWARD);
}

int ClipCollisionDirectCallBackObjAryDoubleSide(ClipHit *out, Vec4 *p0, Vec4 *p1, void **objs, int count, int mode,
    ClipObjectFilter objectFilter, ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter,
    ClipSurfaceFilter surfaceFilter, void *user)
{
    Vec4 segment[4];
    Vec4 segmentInv[4];
    Vec4 end;
    int found = 0;
    float length = GetArbitraryDirectionInverseMatrix(segmentInv, segment, p0, p1);

    if (length < 0.0f)
        return 0;
    end.q = p1->q;
    for (; count--; objs++) {
        if (objectFilter != 0 && !objectFilter(*objs, user))
            continue;
        if (clipObj(out, p0, &end, *objs, segmentInv, length, segment, nodeFilter, boundaryFilter, surfaceFilter, user,
                mode)) {
            found = 1;
            end.q = out->pos.q;
        }
    }
    return found;
}

/* clipGroup, but the Original keeps the inverse matrix in a register here, set again for every object. */
static inline int clipGroupHeld(ClipHit *out, Vec4 *p0, Vec4 *p1, void *group, Vec4 *segmentInv, float length,
    Vec4 *segment, ClipObjectFilter objectFilter, ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter,
    ClipSurfaceFilter surfaceFilter, void *user, int mode)
{
    Vec4 end;
    Vec4 local;
    int found = 0;
    void *obj;
    void **it;

    if (length < 0.0f)
        return 0;
    end.q = p1->q;
    obj = 0;
    for (it = isysGroupForFirst(group, 0); it != 0; it = isysGroupForNext(it, 0)) {
        LayoutClass *layout;
        CollisionResource *res;
        float scale;
        int hit;
        Vec4 *center;
        Vec4 *rows;

        obj = *it;
        if (objectFilter != 0 && !objectFilter(obj, user))
            continue;
        center = &local;
        rows = segmentInv;
        layout = GetLayoutClass(obj);
        if (!layout->active || !layout->enabled)
            goto miss;
        res = layout->collision->resource;
        scale = layout->scale;
        if (res->radius != 0.0f) {
            float r = res->radius * scale;

            vu0_apply(center, rows, layout->center);
            if (!inCylinder(&local, r, length))
                goto miss;
        }
        hit = clipNodes(out, p0, &end, obj, layout, res, segmentInv, rows, length, scale, segment, nodeFilter,
            boundaryFilter, surfaceFilter, user, mode);
        goto done;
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

int ClipCollisionDirectCallBackDoubleSide(ClipHit *out, Vec4 *p0, Vec4 *p1, void *group, int mode,
    ClipObjectFilter objectFilter, ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter,
    ClipSurfaceFilter surfaceFilter, void *user)
{
    Vec4 segment[4];
    Vec4 segmentInv[4];
    float length = GetArbitraryDirectionInverseMatrix(segmentInv, segment, p0, p1);

    return clipGroupHeld(out, p0, p1, group, segmentInv, length, segment, objectFilter, nodeFilter, boundaryFilter,
        surfaceFilter, user, mode);
}

/* Never reads mode, so it only tests forward. */
int ClipCollisionDirectCallBackOneObjDoubleSide(ClipHit *out, Vec4 *p0, Vec4 *p1, void *obj, int mode,
    ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter, ClipSurfaceFilter surfaceFilter, void *user)
{
    Vec4 segment[4];
    Vec4 segmentInv[4];
    float length = GetArbitraryDirectionInverseMatrix(segmentInv, segment, p0, p1);

    return clipOne(out, p0, p1, obj, segmentInv, length, segment, nodeFilter, boundaryFilter, surfaceFilter, user);
}

/* ClipCollisionDirect without the object except. */
int ClipCollisionDirectExceptObj(ClipHit *out, Vec4 *p0, Vec4 *p1, void *group, void *except)
{
    return ClipCollisionDirectCallBack(out, p0, p1, group, func_000B6AE0, 0, 0, 0, except);
}
