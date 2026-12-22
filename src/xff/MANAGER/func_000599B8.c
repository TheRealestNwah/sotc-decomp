#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    int id;
    int index;
} SurfaceKey;

typedef struct {
    SurfaceKey key;
    int pad[2];
} __attribute__((aligned(16))) EdgePointer;

extern int GetCollisionDBNext3(SurfaceKey *, void *);
extern int GetCollisionDBEdgeInfoNext3(EdgePointer *, void *);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern Vec4 *GetCollisionDBPlane(void *);
extern void *GetCollisionEdgePointerHVPlane(Vec4 *, Vec4 *, Vec4 *, Vec4 *, EdgePointer *);
extern void GetCollisionEdgePointerVertexPoint(Vec4 **, void *);
extern int GetCollisionEdgePointerOtherSideDBData(void *, void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern void GetGeometryPointerPosition(Vec4 *, void *);
extern int ClipCollisionFinder(void *, Vec4 *, Vec4 *, void *);
extern int func_00059628(void *, EdgePointer *, void *, Vec4 *, Vec4 *, void *, Vec4 *, void *,
                         void *);

static inline void addXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void subXYZ(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline void normalizeXYZ(Vec4 *d)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d)
                         : "memory");
}

static inline void scaleXYZ(Vec4 *d, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(s)
                         : "memory");
}

static inline void scaleVector(Vec4 *out, Vec4 *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(s)
                         : "memory");
}

static inline float distanceSquare(Vec4 *a, Vec4 *b)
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
                         : "=f"(d)
                         : "r"(a), "r"(b)
                         : "$2");
    return d;
}

/* Collects the edges of the three neighbours of a surface, or of the surface itself. */
static inline int collectEdges(EdgePointer *edges, void *surface)
{
    SurfaceKey next[4];
    SurfaceKey *k;
    int n = GetCollisionDBNext3(next, surface);
    int count;

    if (n != 0) {
        count = 0;
        for (n--, k = next; n != -1; n--, k++) {
            count += GetCollisionDBEdgeInfoNext3(&edges[count], k);
        }
    } else {
        count = GetCollisionDBEdgeInfoNext3(edges, surface);
    }
    return count;
}

static inline int isEdgeSurface(void *surface)
{
    unsigned long a = *GetCollisionDBAttributeAdr(surface);
    unsigned long kind = a & 0x7C000000;
    unsigned long edge = a & 0x003F800000000000;

    return kind != 0x18000000 && edge != 0x0027800000000000;
}

/* Tries every sample point against one edge. */
static inline int tryEdge(char *out, void *surface, EdgePointer *e, int n, Vec4 *pt, void *to,
                          void *finder, float slope, float reach)
{
    Vec4 h;
    Vec4 v;
    Vec4 side0;
    Vec4 side1;
    int hit = 0;
    void *plane = GetCollisionEdgePointerHVPlane(&h, &v, &side0, &side1, e);

    if (plane != 0 && h.f[1] > slope) {
        for (n--; n != -1; n--, pt++) {
            if (GetPointDistanceFromPlane(&side0, pt) >= reach &&
                GetPointDistanceFromPlane(&side1, pt) >= reach &&
                func_00059628(out, e, surface, &h, &v, plane, pt, to, finder)) {
                hit = 1;
                break;
            }
        }
    }
    return hit;
}

/* Looks for an edge that one of the n points can grab, and checks that nothing is in the way. */
static int func_000599B8(char *out, void *surface, int n, Vec4 *pt, void *to, void *finder,
                         float slope, float reach)
{
    EdgePointer edges[27];
    EdgePointer *e;
    int count = collectEdges(edges, surface);
    int found = 0;

    e = edges;
    while (count--) {
        if (isEdgeSurface(e)) {
            found |= tryEdge(out, surface, e, n, pt, to, finder, slope, reach);
        }
        e++;
    }
    if (found) {
        Vec4 *ends[2];
        Vec4 normal;
        Vec4 offset;
        Vec4 p0;
        Vec4 p1;
        Vec4 left;
        Vec4 right;
        Vec4 dir;
        Vec4 pos;
        Vec4 hit[5];
        void *edge = out + 0x24;
        int haveDir;

        GetCollisionEdgePointerVertexPoint(ends, edge);
        normal.q = GetCollisionDBPlane(edge)->q;
        if (GetCollisionEdgePointerOtherSideDBData(&offset, edge)) {
            p0.q = GetCollisionDBPlane(&offset)->q;
            if (p0.f[1] < 0.0f) {
                addXYZ(&normal, &normal, &p0);
                normalizeXYZ(&normal);
            }
        }
        haveDir = 0;
        GetGeometryPointerPosition(&pos, out + 0x40);
        scaleVector(&offset, &normal, 0.1f);
        addXYZ(&p0, ends[0], &offset);
        addXYZ(&p1, ends[1], &offset);
        addXYZ(&pos, &pos, &offset);
        if (distanceSquare(&pos, &p0) > 0.25f) {
            subXYZ(&dir, &p1, &p0);
            normalizeXYZ(&dir);
            scaleXYZ(&dir, 0.5f);
            subXYZ(&left, &pos, &dir);
            haveDir = 1;
        } else {
            left.q = p0.q;
        }
        if (distanceSquare(&pos, &p1) > 0.25f) {
            if (haveDir == 0) {
                subXYZ(&dir, &p1, &p0);
                normalizeXYZ(&dir);
                scaleXYZ(&dir, 0.5f);
            }
            addXYZ(&right, &pos, &dir);
        } else {
            right.q = p1.q;
        }
        if (ClipCollisionFinder(hit, &left, &pos, finder)) {
            found = 0;
        } else if (ClipCollisionFinder(hit, &right, &pos, finder)) {
            found = 0;
        }
    }
    return found;
}
