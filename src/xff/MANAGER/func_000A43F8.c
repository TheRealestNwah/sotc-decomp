/* Continues a slide after a first hit: projects the target onto the hit plane and clips the new segment; if that hits
 * too, slides along the line where the two planes meet (or along the second plane) and clips once more. Returns 2 when
 * it followed the line between the planes, else 1. Keeps the first hit whose collision attribute has bit 0 set.
 * Needs -fno-strict-aliasing. The slope stands before the entry in the func_000A2B30 and func_000A0DE8 prototypes only
 * for the Original's argument setup order (the EABI registers are the same). */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { void *object; unsigned int packed; } CollisionReference;
typedef struct { Vec4 position; Vec4 auxiliary; CollisionReference geometry; } KeepResult;
typedef struct { Vec4 geometry[4]; Vec4 position; } CollisionPoint;
typedef struct { KeepResult hit; int have; } HitSlot;
typedef struct {
    KeepResult hit;
    HitSlot best;
    int lowest;
    int highest;
} SlideResult;

extern int func_000A2B30(void *, void *, void *, void *, float, void *, void *);
extern int func_000A0DE8(void *, void *, void *, void *, float, void *);
extern int func_000A1580(void *, void *, void *, void *, void *, float);

static inline void copyReference(CollisionReference *destination, CollisionReference *source)
{
    destination->object = source->object;
    destination->packed = source->packed;
}

/* ClipCollisionFinderWithKeepSlopeLimitCB without its callback. pe holds e's address across the two calls. */
static inline int clipKeepCB(KeepResult *out, Vec4 *start, Vec4 *end, int *finder, int *keep,
                             int (*filter)(void *, void *), void *user, float slope)
{
    Vec4 e;
    Vec4 *pe;
    Vec4 aux;
    CollisionPoint pt;
    int ret = 0;
    CollisionReference *cur;
    int n;
    CollisionReference *cur2;
    int n2;
    int r;
    int r2;
    int ok;

    out->position.q = end->q;
    if (keep != 0) {
        n = keep[0x20 / 4];
        if (n != 0) {
            n--;
            cur = (CollisionReference *)keep[0x24 / 4];
            e.q = start->q;
            while (n != -1) {
                if (filter(cur, user) != 0) {
                    r = func_000A2B30(&pt, &aux, &e, out, slope, cur, keep);
                    if (r != 0) {
                        if (r - 5 < 2U)
                            e.q = pt.position.q;
                        ret = r;
                        out->position.q = pt.position.q;
                        out->auxiliary.q = aux.q;
                        copyReference(&out->geometry, cur);
                    }
                }
                n--;
                cur = (CollisionReference *)((char *)cur + 0x14);
            }
        }
    }
    n2 = finder[0];
    if (finder[1] < n2)
        n2 = finder[1];
    if (n2 != 0) {
        n2--;
        cur2 = (CollisionReference *)finder[3];
        while (n2 != -1) {
            if (cur2->object != 0 && filter(cur2, user) != 0) {
                pe = &e;
                pt.position.q = out->position.q;
                r2 = func_000A0DE8(&aux, pe, start, &pt.position, slope, cur2);
                ok = 0;
                if (r2 == 1) {
                    ok = 1;
                    pt.position.q = pt.geometry[3].q;
                }
                if (r2 == 0) {
                    if (func_000A1580(&aux, pe, start, &pt.position, cur2, slope) != 0)
                        ok = 1;
                }
                if (ok != 0) {
                    ret = ok;
                    out->position.q = pt.geometry[3].q;
                    out->auxiliary.q = e.q;
                    copyReference(&out->geometry, cur2);
                }
            }
            n2--;
            cur2++;
        }
    }
    return ret;
}

/* ClipCollisionFinderWithKeepSlopeLimit. */
static inline int clipKeep(KeepResult *out, Vec4 *start, Vec4 *end, int *finder, int *keep, float slope)
{
    Vec4 e;
    Vec4 *pe;
    Vec4 aux;
    CollisionPoint pt;
    int ret = 0;
    CollisionReference *cur;
    int n;
    CollisionReference *cur2;
    int n2;
    int r;
    int r2;
    int ok;

    out->position.q = end->q;
    if (keep != 0) {
        n = keep[0x20 / 4];
        if (n != 0) {
            e.q = start->q;
            n--;
            cur = (CollisionReference *)keep[0x24 / 4];
            while (n != -1) {
                r = func_000A2B30(&pt, &aux, &e, out, slope, cur, keep);
                if (r != 0) {
                    if (r - 5 < 2U)
                        e.q = pt.position.q;
                    ret = r;
                    out->position.q = pt.position.q;
                    out->auxiliary.q = aux.q;
                    copyReference(&out->geometry, cur);
                }
                n--;
                cur = (CollisionReference *)((char *)cur + 0x14);
            }
        }
    }
    n2 = finder[0];
    if (finder[1] < n2)
        n2 = finder[1];
    if (n2 != 0) {
        n2--;
        cur2 = (CollisionReference *)finder[3];
        while (n2 != -1) {
            if (cur2->object != 0) {
                pe = &e;
                pt.position.q = out->position.q;
                r2 = func_000A0DE8(&aux, pe, start, &pt.position, slope, cur2);
                ok = 0;
                if (r2 == 1) {
                    ok = 1;
                    pt.position.q = pt.geometry[3].q;
                }
                if (r2 == 0) {
                    if (func_000A1580(&aux, pe, start, &pt.position, cur2, slope) != 0)
                        ok = 1;
                }
                if (ok != 0) {
                    ret = ok;
                    out->position.q = pt.geometry[3].q;
                    out->auxiliary.q = e.q;
                    copyReference(&out->geometry, cur2);
                }
            }
            n2--;
            cur2++;
        }
    }
    return ret;
}

typedef struct { char pad0[0x30]; int attribute; } FullCollisionShape;
typedef struct { unsigned short attribute; char pad2[0x12]; } PackedCollisionShape;
typedef struct { char pad0[0x3C]; int attribute; } CollisionPlane;
typedef struct {
    char pad0[8];
    unsigned char packed;
    char pad9[0xB];
    void *shapes;
    char pad18[0x3C];
    int *planeIndices;
    char pad58[0x38];
} CollisionNode;
typedef struct {
    char pad0[8]; CollisionNode *nodes;
    char padC[0xC]; CollisionPlane *planes;
    char pad1C[0x18]; char *attributes;
} CollisionResource;
typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;
typedef struct { char pad0[0x20]; int level; } LayoutLevel;
typedef struct { char pad0[0x174]; LayoutLevel *level; char pad178[0xC]; CollisionFile *collision; } LayoutClass;
extern LayoutClass *GetLayoutClass(void *);
static inline int collisionAttributeIndex(CollisionReference *reference)
{
    int nodeIndex;
    int shapeIndex;
    CollisionResource *resource;
    shapeIndex = reference->packed & 0xFFFFFF;
    nodeIndex = (reference->packed >> 24) & 0x7F;
    resource = GetLayoutClass(reference->object)->collision->resource;
    if ((int)reference->packed < 0) {
        CollisionNode *node = &resource->nodes[nodeIndex];
        if (node->packed != 0)
            return ((PackedCollisionShape *)node->shapes)[shapeIndex].attribute;
        return ((FullCollisionShape *)node->shapes)[shapeIndex].attribute;
    }
    return resource->planes[resource->nodes[nodeIndex].planeIndices[shapeIndex]].attribute;
}
static inline void *attributeAddress(void *obj, CollisionReference *reference)
{
    CollisionResource *resource = GetLayoutClass(obj)->collision->resource;
    int index = collisionAttributeIndex(reference);
    return resource->attributes + index * 16;
}

extern void GetPlaneFittingPointForUnnormalizedPlane(Vec4 *, Vec4 *, Vec4 *);
extern int GetVirtualVerticalPlane(Vec4 *, Vec4 *, Vec4 *, Vec4 *, int);

static inline void addXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\nlqc2 vf6, 0x0(%2)\nvadd.xyz vf5, vf5, vf6\nsqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scaleXYZ(void *out, void *in, float f)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\nqmtc2.ni %2, vf6\nvmulx.xyz vf5, vf5, vf6x\nsqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(f) : "memory");
}

static inline void normalizeXYZ(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\nvmul.xyz vf7, vf5, vf5\nvmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\nvmaddz.w vf7, vf0, vf7z\nvrsqrt Q, vf0w, vf7w\nvwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\nsqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in) : "memory");
}

static inline float planeDistance(void *plane, void *p)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\nlqc2 vf6, 0x0(%2)\nvaddw.x vf7, vf0, vf0w\nvmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\nvmadday.x ACC, vf7, vf6y\nvmaddz.x vf6, vf7, vf6z\n"
                         "vaddw.x vf6, vf6, vf5w\nqmfc2.ni $2, vf6\nmtc1 $2, %0\n"
                         : "=f"(r) : "r"(plane), "r"(p) : "$2");
    return r;
}

/* The next segment: target projected onto the plane, and both ends moved off the plane by keep. */
static inline void slideSegment(Vec4 *end, Vec4 *start, Vec4 *plane, Vec4 *target, Vec4 *position, float keep)
{
    Vec4 push;
    GetPlaneFittingPointForUnnormalizedPlane(end, plane, target);
    normalizeXYZ(&push, plane);
    scaleXYZ(&push, &push, keep);
    addXYZ(end, end, &push);
    addXYZ(start, position, &push);
}

static inline int layoutLevel(void *object)
{
    return GetLayoutClass(object)->level->level;
}

static inline void keepHit(HitSlot *best, KeepResult *hit)
{
    if (best->have == 0) {
        void *object = hit->geometry.object;
        CollisionReference *ref = &hit->geometry;
        if ((int)(*(unsigned long *)attributeAddress(object, ref) & 1) != 0) {
            /* Copied in doublewords, the second before the first. */
            unsigned long *d = (unsigned long *)best, *s = (unsigned long *)hit;
            unsigned long x1 = s[1], x0 = s[0];
            d[1] = x1;
            d[0] = x0;
            d[2] = s[2];
            d[3] = s[3];
            d[4] = s[4];
            d[5] = s[5];
            best->have = 1;
        }
    }
}

static inline void noteLevel(SlideResult *out, void *object)
{
    int level = layoutLevel(object);
    out->lowest = level < out->lowest ? level : out->lowest;
    out->highest = out->highest < level ? level : out->highest;
}

static int func_000A43F8(SlideResult *out, KeepResult *first, Vec4 *target, int *finder, int *keep, float slope,
                         float push, int (*filter)(void *, void *), void *user)
{
    Vec4 start;
    Vec4 end;
    KeepResult hit;
    int result = 1;
    int found;
    int level = layoutLevel(first->geometry.object);

    out->highest = level;
    out->lowest = level;
    out->hit.auxiliary.q = first->auxiliary.q;
    copyReference(&out->hit.geometry, &first->geometry);
    slideSegment(&end, &start, &first->auxiliary, target, &first->position, push);
    found = filter != 0 ? clipKeepCB(&hit, &start, &end, finder, keep, filter, user, slope)
                        : clipKeep(&hit, &start, &end, finder, keep, slope);
    if (found != 0) {
        Vec4 start2;
        Vec4 end2;
        Vec4 plane;

        /* &out->best spelled at both calls: through one shared pointer gcc reorders keepHit's copy. */
        keepHit(&out->best, &hit);
        noteLevel(out, hit.geometry.object);
        if (GetVirtualVerticalPlane(&plane, &hit.auxiliary, &first->auxiliary, &hit.position, 0) == 0
            && planeDistance(&plane, target) < 0.0f
            && GetVirtualVerticalPlane(&plane, &first->auxiliary, &hit.auxiliary, &hit.position, 0) == 0) {
            slideSegment(&end2, &start2, &plane, &end, &hit.position, push);
            result = 2;
        }
        if (result != 2) {
            slideSegment(&end2, &start2, &hit.auxiliary, target, &hit.position, push);
        }
        {
            KeepResult next;
            found = filter != 0 ? clipKeepCB(&next, &start2, &end2, finder, keep, filter, user, slope)
                                : clipKeep(&next, &start2, &end2, finder, keep, slope);
            if (found != 0) {
                out->hit.position.q = next.position.q;
                keepHit(&out->best, &next);
                noteLevel(out, next.geometry.object);
            } else {
                out->hit.position.q = end2.q;
            }
        }
    } else {
        out->hit.position.q = end.q;
    }
    return result;
}
