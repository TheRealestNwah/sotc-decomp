/* Fits a plane to the ground around a geometry pointer: the average of the four normals found there, moved so that the
 * pointer and all four points lie on or behind it. out gets the offset from the pointer to the plane. */
typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

extern Vec4 ZeroVector;
extern void GetGeometryPointerPosition(void *, void *);
extern void *GetGeometryPointerSurfacePlane(void *);
extern int getAverageNormal(void *, float, void *, int, void *, float, float, int, int, void *);
extern void CompletePlaneD(void *, void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern void GetPlaneFittingDiffVector(void *, void *, void *);

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scaleXYZ(Vec4 *out, Vec4 *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

static inline int groundNormals(void *plane, Vec4 *points, int p2, Vec4 *pos, float lim0, float lim1, int p6, int p7,
                                void *gp)
{
    return getAverageNormal(plane, lim0, points, p2, pos, lim0, lim1, p6, p7, GetGeometryPointerSurfacePlane(gp));
}

int charrootdyn_getCompleteFittingPlaneFromStabGPWithSlopeLimit(void *plane, Vec4 *out, void *gp, int p3, int p4,
                                                                int p5, float lim0, float lim1)
{
    Vec4 pos;
    Vec4 points[4];
    Vec4 sum;
    int ret;
    int i;

    GetGeometryPointerPosition(&pos, gp);
    ret = groundNormals(plane, points, p4, &pos, lim0, lim1, p3, p5, gp);
    sum.q = points[0].q;
    for (i = 1; i < 4; i++)
        addXYZ(&sum, &sum, &points[i]);
    scaleXYZ(&sum, &sum, 0.25f);
    CompletePlaneD(plane, &sum);
    if (GetPointDistanceFromPlane(plane, &pos) > 0.0f) {
        out->q = ZeroVector.q;
    } else {
        for (i = 0; i < 4; i++) {
            Vec4 *point = &points[i];

            if (GetPointDistanceFromPlane(plane, point) > 0.0f)
                CompletePlaneD(plane, point);
        }
        GetPlaneFittingDiffVector(out, plane, &pos);
    }
    return ret;
}
