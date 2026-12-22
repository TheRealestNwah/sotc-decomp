typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) F4;

extern s128 YUnitVector;
extern s128 XUnitVector;
extern int GetCollisionEdgePointerHVPlane(int, int, int, int, void *);
extern void charrootdyn_getNoLimitMode(void *, char *);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetCollisionEdgePointerVertexPoint(void *, void *);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern int GetCollisionEdgePointerOtherSideDBData(void *, void *);
extern s128 *GetCollisionDBPlane(void *);
extern void SetQuaternionByAxisRotateV(void *, short, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit_X(void *, int, int, float, float, float,
                                                                       void *, void *, void *, void *);
extern int charrootdyn_getCyclicCollisionDetectZYOneWayComplexCB(void *, void *, void *, float, float, int,
                                                                 void *, int, int);
extern void CompletePlaneD(void *, void *);
extern void iosGetStabXZVector(void *, void *);
extern void GetYRotQuaternionFromDir(void *, void *);
extern float iosGetASinfExact(float);
extern float GetPlaneSlopeDegree(void *);

static inline void subXYZ(s128 *d, s128 *a, s128 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline void cross(s128 *d, s128 *a, s128 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline void normalize(s128 *d, s128 *a)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a)
                         : "memory");
}

static inline void normalize4(s128 *d, s128 *a)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a)
                         : "memory");
}

static inline void scaleXYZ(s128 *d, s128 *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(s)
                         : "memory");
}

static inline void scale4(s128 *d, s128 *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(s)
                         : "memory");
}

static inline void rotatePoint(s128 *out, s128 *point, s128 *quaternion)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)" : : "r"(point));
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(quaternion)
                         : "memory");
}

static inline void quatAxisY(s128 *out, s128 *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline void quatAxisX(s128 *out, s128 *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubz.x vf6, vf7, vf7z\n"
                         "vaddx.y vf6, vf0, vf6x\n"
                         "vsuby.x vf6, vf0, vf5y\n"
                         "vsubz.x vf6, vf6, vf5z\n"
                         "vaddw.z vf6, vf8, vf8w\n"
                         "vsub.w vf6, vf6, vf6\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.x vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

/* d is listed twice: the extra use lets the angle < 0 arm of func_00067068 keep the Original's registers. */
static inline void quatMul(s128 *d, s128 *a, s128 *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b), "r"(d)
                         : "memory");
}

static inline float dot4(s128 *a, s128 *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

static inline void lerp4(s128 *d, s128 *a, s128 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static inline int isNegative(float f)
{
    union {
        float f;
        int i;
    } u;

    u.f = f;
    return u.i < 0;
}

static inline float fsqrt(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* Blends a to b by t, taking the short way round. */
static inline void quatLerp(s128 *d, s128 *a, s128 *b, float t)
{
    Vector e;

    *(s128 *)e = *b;
    if (isNegative(dot4(a, (s128 *)e))) {
        scale4((s128 *)e, (s128 *)e, -1.0f);
    }
    lerp4(d, a, (s128 *)e, t);
    normalize4(d, d);
}

typedef struct {
    s128 pad0[4];
    s128 pos;
    char pad50[0x60];
} DetectResult;

#define SQ(x) ((x) * (x))
#define RAD_TO_SHORT(r) ((int)((r) * 32768.0f / 3.1415927f))

static inline void rotateX(void *q, short angle)
{
    SetQuaternionByAxisRotateVWithNoRegularize(q, -angle, &XUnitVector);
}

/* The rotation a character takes on when standing on a ledge: from the edge's own plane (or both sides'
 * planes), fitted to the wall, then blended with the edge's stable rotation on gentle slopes. */
static void func_00067068(s128 *quat, s128 *plane, int a2, int a3, char *c, float s0, float s1, float s2,
                          int keepDown, int otherSide, int noBlend)
{
    Vec4 side;
    Vec4 normal;
    Vec4 dir;
    Vec4 pos;
    Vec4 limit;
    s128 *pts[2] __attribute__((aligned(16)));
    Vec4 fit;
    Vec4 tmp;
    Vec4 stab;
    char *edge = c + 0xC0;
    int hv;

    hv = GetCollisionEdgePointerHVPlane(0, 0, 0, 0, edge);
    charrootdyn_getNoLimitMode(&limit, c);
    __asm__("" : "+r"(c)); /* so that c + 0xC0 is computed again below, as in the Original */
    GetGeometryPointerPosition(&pos, edge);
    GetCollisionEdgePointerVertexPoint(pts, edge);
    subXYZ(&dir.q, pts[1], pts[0]);
    normal.q = *GetGeometryPointerSurfacePlane(edge);
    if (otherSide != 0) {
        if (GetCollisionEdgePointerOtherSideDBData(&fit, edge) != 0) {
            s128 *p = GetCollisionDBPlane(&fit);

            cross(&tmp.q, &normal.q, p);
            SetQuaternionByAxisRotateV(&stab, 0x4000, &tmp);
            rotatePoint(&normal.q, p, &stab.q);
        }
    }
    cross(&side.q, &dir.q, &normal.q);
    normalize(&side.q, &side.q);
    GetQuaternionByAxisDirZY(&fit, &side, &normal);
    charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit_X(&fit, a2, a3, s0, s1, s2, c + 0xC0, c + 0xE20,
                                                               &fit, &limit);
    quatAxisY(&normal.q, &fit.q);
    if (otherSide == 0) {
        int sign = *(float *)(c + 0x6D8) < 0.0f ? -1 : 1;

        if (sign <= 0) {
            DetectResult r;
            float len = (float)sign * fsqrt(SQ(*(float *)(c + 0x6D4)) + SQ(*(float *)(c + 0x6D8)));

            quatAxisX(&tmp.q, &fit.q);
            if (charrootdyn_getCyclicCollisionDetectZYOneWayComplexCB(&r, &pos, &fit, len, 2.3561943f, 4,
                                                                      c + 0xE20, 0, 0) != 0) {
                subXYZ(&side.q, &pos.q, &r.pos);
                cross(&normal.q, &side.q, &tmp.q);
            }
            if (keepDown == 0 && normal.f[1] < 0.0f) {
                cross(&normal.q, &YUnitVector, &tmp.q);
            }
            normalize(&normal.q, &normal.q);
        }
    }
    if (plane != 0) {
        *plane = normal.q;
        CompletePlaneD(plane, &pos);
    }
    {
        Vector xz;
        Vector neg;
        Vector rx;
        Vector r90;

        if (hv > 0) {
            scaleXYZ((s128 *)neg, &normal.q, -1.0f);
            iosGetStabXZVector(xz, neg);
            GetYRotQuaternionFromDir(&stab, xz);
            rotateX(rx, RAD_TO_SHORT(iosGetASinfExact(normal.f[1])));
            quatMul(&stab.q, &stab.q, (s128 *)rx);
            rotateX(r90, -0x4000);
            quatMul(&stab.q, &stab.q, (s128 *)r90);
        } else if (hv < 0) {
            iosGetStabXZVector(rx, &normal);
            GetYRotQuaternionFromDir(&stab, rx);
            rotateX(r90, 0x4000 - RAD_TO_SHORT(iosGetASinfExact(normal.f[1])));
            quatMul(&stab.q, &stab.q, (s128 *)r90);
        } else {
            stab.q = **(s128 **)(c + 0x13C);
        }
    }
    cross(&side.q, &dir.q, &normal.q);
    normalize(&side.q, &side.q);
    GetQuaternionByAxisDirZY(&tmp, &side, &normal);
    if (noBlend != 0) {
        *quat = tmp.q;
    } else {
        F4 slope;
        float deg;

        {
            F4 v;

            v.x = 0.0f;
            v.y = fsqrt(1.0f - side.f[1] * side.f[1]);
            v.z = side.f[1];
            v.w = 0.0f;
            slope = v;
        }
        deg = GetPlaneSlopeDegree(&slope);
        if (deg < 45.0f) {
            quatLerp(quat, &tmp.q, &stab.q, 1.0f - deg / 45.0f);
        } else {
            *quat = stab.q;
        }
    }
}
