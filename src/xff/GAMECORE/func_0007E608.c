typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    int id;
    int face;
} Surface;
typedef struct {
    int f0[3];
    int valid;
} Edge;
typedef struct {
    int count;
    int max;
    int f8;
    Surface *surface;
} Collision;

extern unsigned long *GetCollisionDBAttributeAdr(Surface *);
extern void GetCollisionDBLastPointOnCurrentPlane(Vec4 *, Surface *, Vec4 *);
extern void GetCollisionDBEdgeInfo(Edge *, Surface *);
extern void GetCollisionDBEdgeVertexPoint(Vec4 **, Surface *, int);
extern void CompletePlaneD(Vec4 *, Vec4 *);
extern float GetPointDistanceFromPlane(Vec4 *, Vec4 *);
extern int GetPlaneCrossPos(Vec4 *, Vec4 *, Vec4 *, Vec4 *);
extern int GetCollisionEdgePointerOtherSideCollisionEdge(void *, Edge *);
extern Vec4 *GetCollisionDBPlane(void *);
extern void charrootdyn_getEdgeEffectivityCheckRayPosition(Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, float);
extern int ClipCollisionFinder(void *, Vec4 *, Vec4 *, Collision *);
extern void MakeGeometryPointerCollisionEdgeInfo(void *, Edge *, int, float);
extern Vec4 YUnitVector;
extern Vec4 RO_0017E260;

static inline void subXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void crossXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void normalize(Vec4 *out, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(v), "r"(out), "r"(out) : "memory");
}

static inline void lerpXYZ(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         : : "r"(a), "r"(b), "f"(t), "r"(out) : "$8", "memory");
}

static inline float distXZ2(Vec4 *a, Vec4 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline float squareRoot(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void bary(Vec4 *a, Vec4 *b, Vec4 *p, float *s, float *t)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "lqc2 vf7, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf8, vf6, vf5\n"
                         "vsub.w vf8, vf8, vf8\n"
                         "vopmula.xyz ACC, vf8, vf6\n"
                         "vopmsub.xyz vf9, vf6, vf8\n"
                         "vsub.w vf9, vf9, vf9\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf7\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf5\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s $f0, $f2, $f3\n"
                         "vopmula.xyz ACC, vf8, vf5\n"
                         "vopmsub.xyz vf9, vf5, vf8\n"
                         "vsub.w vf9, vf9, vf9\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf7\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf6\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s $f1, $f2, $f3\n"
                         "swc1 $f0, 0x0(%3)\n"
                         "swc1 $f1, 0x0(%4)\n"
                         : : "r"(a), "r"(b), "r"(p), "r"(s), "r"(t), "r"(s), "r"(t), "r"(s) : "$f0", "$f1", "$f2", "$f3", "memory");
}

static inline int inside(float *s, float *t)
{
    float m = -0.00002f;

    __asm__ __volatile__("" : : : "memory");
    return *s > m && *t > m && *s + *t - 1.0f < 0.00002f;
}

static inline int hitEdge(Vec4 **vp, Surface *p, int i, Vec4 *hit, Vec4 *last, Vec4 *a, Vec4 *b)
{
    Vec4 v0;
    Vec4 e;
    Vec4 e2;
    Vec4 plane;
    Vec4 cross;
    Vec4 d;
    float s;
    float t;

    GetCollisionDBEdgeVertexPoint(vp, p, i);
    v0.q = vp[0]->q;
    subXYZ(&e, vp[1], &v0);
    crossXYZ(&plane, &e, &YUnitVector);
    addXYZ(&e2, &e, &RO_0017E260);
    CompletePlaneD(&plane, &v0);
    if (GetPointDistanceFromPlane(&plane, b) > 0.0f) {
        if (GetPlaneCrossPos(&cross, &plane, b, last) || (a != 0 && GetPlaneCrossPos(&cross, &plane, b, a))) {
            int r;

            subXYZ(&d, &cross, &v0);
            bary(&e, &e2, &d, &s, &t);
            r = inside(&s, &t);
            if (!r) {
                bary(&e2, &RO_0017E260, &d, &s, &t);
                r = inside(&s, &t);
            }
            if (r) {
                hit->q = cross.q;
                return 1;
            }
        }
    }
    return 0;
}

/* Looks for a grabbable or climbable edge crossed by the way from last to b: tests the three edges of each
 * such surface, checks that nothing blocks either side of the edge, and stores the edge and the position
 * along it in geom. */
static int func_0007E608(void *geom, Collision *col, Vec4 *a, Vec4 *b)
{
    Edge edge[3];
    Vec4 last;
    Vec4 hit;
    Vec4 *vp[2];
    int n = col->count;
    Surface *p;
    Edge *e;
    int i;

    if (col->max < n)
        n = col->max;
    if (n != 0) {
        for (p = col->surface; n-- != 0; p++) {
            /* The empty asm rank n and e for the saved registers, like the repeated operands above. */
            __asm__("" : : "r"(n));
            if (p->id != 0) {
                unsigned long attr = *GetCollisionDBAttributeAdr(p);
                unsigned long m1 = attr & (0xF800UL << 20);
                unsigned long m2 = attr & (0xFE00UL << 38);

                if (m1 == (0xA000UL << 20) || m2 == (0x8C00UL << 38)) {
                    e = edge;
                    GetCollisionDBLastPointOnCurrentPlane(&last, p, a);
                    GetCollisionDBEdgeInfo(edge, p);
                    for (i = 0; i < 3; i++, e++) {
                        __asm__("" : : "r"(e));
                        if (e->valid != 0 && hitEdge(vp, p, i, &hit, &last, a, b) != 0) {
                            Vec4 other;
                            Vec4 dir;
                            Vec4 r0;
                            Vec4 r1;
                            Vec4 r2;
                            char clip[0x50] __attribute__((aligned(16)));
                            Vec4 *p0 = vp[0];
                            Vec4 *p1 = vp[1];
                            float f = 1.0f - squareRoot(distXZ2(&hit, p0) / distXZ2(p1, p0));

                            if (GetCollisionEdgePointerOtherSideCollisionEdge(&other, e)) {
                                Vec4 *plane = GetCollisionDBPlane(p);
                                Vec4 *side = GetCollisionDBPlane(&other);

                                subXYZ(&dir, p1, p0);
                                normalize(&dir, &dir);
                                lerpXYZ(&hit, p0, p1, f);
                                charrootdyn_getEdgeEffectivityCheckRayPosition(&r0, &r1, &r2, plane, side, &hit, &dir, 0.1f);
                                if (ClipCollisionFinder(clip, &r1, &r0, col))
                                    continue;
                                if (ClipCollisionFinder(clip, &r0, &r2, col))
                                    continue;
                            }
                            MakeGeometryPointerCollisionEdgeInfo(geom, e, 0, f);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
