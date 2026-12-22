/* Characters standing on a point of an edge: edgepoint is the per-frame root update, the rest puts
 * a character onto an edge and finds its rotation there. */
#include "manager/edgepoint.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) F4;

typedef struct {
    int a;
    int b;
} Pair;

typedef struct {
    char pad0[0xC];
    int size;
} DldType;

typedef struct {
    char pad0[0x8];
    DldType *type;
    int count;
    char *data;
} DldTable;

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
extern void charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit_X(void *, void *, void *,
                                                                       float, float, float, void *,
                                                                       void *, void *, void *);
extern int charrootdyn_getCyclicCollisionDetectZYOneWayComplexCB(void *, void *, void *, float,
                                                                 float, int, void *, int, int);
extern void CompletePlaneD(void *, void *);
extern void iosGetStabXZVector(void *, void *);
extern void GetYRotQuaternionFromDir(void *, void *);
extern float iosGetASinfExact(float);
extern float GetPlaneSlopeDegree(void *);
extern int DldSysUndefSymbol;
extern void SetLayoutClassRootQuaternion(char *, void *);
extern s128 ZeroPoint;
extern s128 ZeroVector;
extern char *GetCharacterClass(void *);
extern int charrootdyn_updateCharacterClassParentGeometry(char *, s128 *, char *);
extern void charrootdyn_getRegularColFinderPosition(void *, void *, void *, void *);
extern void charrootdyn_getCollisionDB(void *, void *, void *, void *, void *, int, float);
extern void charrootdyn_getInterpVector(void *, void *, void *, float);
extern int charrootdyn_slidecollision(void *, void *, void *, void *, void *, int, int, float,
                                      float);
extern void charrootdyn_setkeepcolhitstatus(char *, void *, void *, void *, void *, float);
extern int *GetGeometryPointerCollisionDB(void *);
extern char *GetLayoutClass(int);
extern void ForceUnparentLayoutObj(void *);
extern void charrootdyn_getLocalOffsetFromParentGP(void *, void *, void *, void *);
extern void charrootdyn_getGPPlaneInfoWithVPlane(char *, void *, void *);
extern int charrootdyn_detectCharClimbableWall(void *, float, float, void *, int, void *, void *,
                                               float, float, void *);
extern float iosGetACosfExact(float);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern void GetCollisionDBSurfBoundary(void *, void *);
extern void GetPlaneFittingPoint(void *, void *, void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern void charrootdyn_getParentedEdgeInfo(char *, void *);
extern int charrootdyn_checkZplane(void *, char *, float);
extern void charrootdyn_setHColFindStatus(char *, void *, float);
extern int charrootdyn_getLandingSurface(void *, void *, void *, void *, float);
extern void charrootdyn_getWaterStatus(char *, void *, void *, void *, void *, float);
extern void charrootdyn_getvelocity(void *, void *, void *, float);
extern int charrootdyn_isParentToEdge(char *);
extern void ExchangeGeometryPointerCollisionEdgeOtherSideInfo(void *, void *);
extern int charrootdyn_getCompleteFittingYQFromYDir(void *, void *, void *);
extern void ParentLayoutObj(void *, void *);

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

static inline void cross(void *d, void *a, void *b)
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

/* A macro: as an inline function its parameter changes func_000677B8's registers. */
#define NORMALIZE(v)                                  \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"        \
                         "vmul.xyz vf7, vf5, vf5\n"   \
                         "vmulax.w ACC, vf0, vf7x\n"  \
                         "vmadday.w ACC, vf0, vf7y\n" \
                         "vmaddz.w vf7, vf0, vf7z\n"  \
                         "vrsqrt Q, vf0w, vf7w\n"     \
                         "vwaitq\n"                   \
                         "vmulq.xyz vf5, vf5, Q\n"    \
                         "sqc2 vf5, 0x0(%0)\n"        \
                         :                            \
                         : "r"(v), "r"(v)             \
                         : "memory")

static inline void normalize4(void *d, void *a)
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

static inline void scaleXYZ(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(s)
                         : "memory");
}

static inline void scale4(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(s)
                         : "memory");
}

static inline void rotatePoint(void *out, void *point, void *quaternion)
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

static inline void quatAxisY(void *out, void *q)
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

static inline void quatAxisX(void *out, void *q)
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

static inline void quatMul(void *d, void *a, void *b)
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
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

/* quatMul with d listed twice: the extra use lets the angle < 0 arm of func_00067068 keep the
 * Original's registers. */
static inline void quatMulFit(void *d, void *a, void *b)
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

static inline float dot4(void *a, void *b)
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

static inline void lerp4(void *d, void *a, void *b, float t)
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
static inline void quatLerp(void *d, void *a, void *b, float t)
{
    Vector e;

    *(s128 *)e = *(s128 *)b;
    if (isNegative(dot4(a, e))) {
        scale4(e, e, -1.0f);
    }
    lerp4(d, a, e, t);
    normalize4(d, d);
}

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

static inline float vecDot(void *a, void *b)
{
    float dot;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot)
                         : "r"(a), "r"(b)
                         : "$2");
    return dot;
}

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol)
               ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size
               : 0;
}

void SetCharacterObjForceNoExpressionInterp(void *actor)
{
    *(GetCharacterClass(actor) + 0x528) = 1;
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

/* The rotation a character takes on when standing on a ledge: from the edge's own plane (or both
 * sides' planes), fitted to the wall, then blended with the edge's stable rotation on gentle
 * slopes. */
static void func_00067068(void *quat, s128 *plane, void *a2, void *a3, char *c, float s0, float s1,
                          float s2, int keepDown, int otherSide, int noBlend)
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
    NORMALIZE(&side.q);
    GetQuaternionByAxisDirZY(&fit, &side, &normal);
    charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit_X(&fit, a2, a3, s0, s1, s2, c + 0xC0,
                                                               c + 0xE20, &fit, &limit);
    quatAxisY(&normal.q, &fit.q);
    if (otherSide == 0) {
        int sign = *(float *)(c + 0x6D8) < 0.0f ? -1 : 1;

        if (sign <= 0) {
            DetectResult r;
            float len = (float)sign * fsqrt(SQ(*(float *)(c + 0x6D4)) + SQ(*(float *)(c + 0x6D8)));

            quatAxisX(&tmp.q, &fit.q);
            if (charrootdyn_getCyclicCollisionDetectZYOneWayComplexCB(
                    &r, &pos, &fit, len, 2.3561943f, 4, c + 0xE20, 0, 0) != 0) {
                subXYZ(&side.q, &pos.q, &r.pos);
                cross(&normal.q, &side.q, &tmp.q);
            }
            if (keepDown == 0 && normal.f[1] < 0.0f) {
                cross(&normal.q, &YUnitVector, &tmp.q);
            }
            NORMALIZE(&normal.q);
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
            scaleXYZ(neg, &normal.q, -1.0f);
            iosGetStabXZVector(xz, neg);
            GetYRotQuaternionFromDir(&stab, xz);
            rotateX(rx, RAD_TO_SHORT(iosGetASinfExact(normal.f[1])));
            quatMulFit(&stab.q, &stab.q, rx);
            rotateX(r90, -0x4000);
            quatMulFit(&stab.q, &stab.q, r90);
        } else if (hv < 0) {
            iosGetStabXZVector(rx, &normal);
            GetYRotQuaternionFromDir(&stab, rx);
            rotateX(r90, 0x4000 - RAD_TO_SHORT(iosGetASinfExact(normal.f[1])));
            quatMulFit(&stab.q, &stab.q, r90);
        } else {
            stab.q = **(s128 **)(c + 0x13C);
        }
    }
    cross(&side.q, &dir.q, &normal.q);
    NORMALIZE(&side.q);
    GetQuaternionByAxisDirZY(&tmp, &side, &normal);
    if (noBlend != 0) {
        *(s128 *)quat = tmp.q;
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
            *(s128 *)quat = stab.q;
        }
    }
}

static inline int edgepointstab(void *q, s128 *plane, void *a2, void *a3, char *obj, float f0,
                                float f1, float f2, int t1, int t2, int useEdge, int exchange,
                                int t3)
{
    Vector side;
    Vector dir;
    s128 *pts[2];
    char *edge = obj + 0xC0;

    if (*(int *)(edge + 0x30) != 4)
        return 0;
    if (plane != 0)
        *plane = *GetCollisionDBPlane(edge);
    if (useEdge != 0) {
        GetCollisionEdgePointerVertexPoint(pts, edge);
        subXYZ(dir, pts[1], pts[0]);
        cross(side, dir, &YUnitVector);
        NORMALIZE(side);
        GetQuaternionByAxisDirZY(q, side, &YUnitVector);
    } else {
        func_00067068(q, plane, a2, a3, obj, f0, f1, f2, t1, t2, t3);
    }
    if (exchange != 0) {
        SetQuaternionByAxisRotateVWithNoRegularize(side, -0x8000, &YUnitVector);
        quatMul(q, q, side);
    }
    return 1;
}

static int func_000677B8(char *o, s128 *plane)
{
    Vector q;
    char work[0xA0] __attribute__((aligned(16)));
    Vector aux;
    unsigned int *flags;
    float s;
    int ok;

    flags = dldElement((int *)(*(char **)(o + 0x1C0) + 0xC));
    s = *(float *)(*(char **)(o + 0x1140) + 0xC4);
    ok = flags != 0 ? edgepointstab(q, plane, work, aux, o, s, s, -s, (*flags >> 1) & 1, *flags & 1,
                                    (*flags >> 2) & 1, (*flags >> 3) & 1, (*flags >> 4) & 1)
                    : edgepointstab(q, plane, work, aux, o, s, s, -s, 1, 0, 0, 0, 0);
    if (ok != 0) {
        SetLayoutClassRootQuaternion(o, q);
        return 1;
    }
    return 0;
}

/* gp is set after the c copy and pinned to $22. The unused result of
 * charrootdyn_updateCharacterClassParentGeometry has its real int type: the call then sets $v0,
 * which changes how many later instructions depend on the address add before
 * charrootdyn_getCollisionDB and so the order the scheduler picks for it. */
void edgepoint(void *id, float *vel, float t, float unused, float dt)
{
    struct {
        SlideResult r;
        s128 a;
        s128 b;
        s128 off;
    } L;
    char *c;
    s128 *pos;
    char *finder;
    s128 *quat;
    float radius;
    int parent;
    char *db;
    s128 *prev;
    char *geom;
    register char *gp asm("$22");
    char *c2;
    char *wall;

    c = GetCharacterClass(id);
    pos = *(s128 **)(c + 0x134);
    finder = c + 0x4C0;
    quat = *(s128 **)(c + 0x13C);
    radius = *(float *)(c + 0xE34);
    parent = *(int *)(c + 0x1C0);
    db = c + 0xE20;
    prev = *(s128 **)(c + 0x138);
    charrootdyn_getRegularColFinderPosition(finder, c, quat, pos);
    charrootdyn_getCollisionDB(db, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, id, finder,
                               c + 0x4D0, parent, radius);
    geom = c + 0x6D0;
    charrootdyn_getInterpVector(geom, vel, geom, t);
    c2 = c;
    gp = c + 0xC0;
    charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, geom);
    rotatePoint(&L.off, c + 0xE00, quat);
    addXYZ(&L.a, prev, &L.off);
    addXYZ(&L.b, pos, &L.off);
    if (charrootdyn_slidecollision(&L.r, &L.a, &L.b, &ZeroVector, db, 0, parent,
                                   *(float *)(c2 + 0xE0C), 0.01f) != 0) {
        charrootdyn_setkeepcolhitstatus(c, &L.r.q20, &L.r, &L.r.q30, &L.r.q40,
                                        *(float *)(c + 0x3E4));
        subXYZ(prev, &L.r.q10, &L.off);
        subXYZ(pos, &L.r, &L.off);
        if (*(int *)(c + 0x124) != 0 &&
            *(int *)(*(char **)(GetLayoutClass(*GetGeometryPointerCollisionDB(gp)) + 0x174) +
                     0x20) < L.r.x80) {
            ForceUnparentLayoutObj(id);
            goto unparent;
        }
    }
    charrootdyn_getLocalOffsetFromParentGP(geom, *(void **)(c + 0x13C), *(void **)(c + 0x134), gp);
    if (*(int *)(c + 0x124) != 0) {
        if (func_000677B8(c, &L.r.q0) != 0) {
            wall = c + 0x5F0;

            charrootdyn_getGPPlaneInfoWithVPlane(c, gp, &L.r);
            GetGeometryPointerPosition(&L.r.q10, gp);
            if (charrootdyn_detectCharClimbableWall(wall, 100.0f, radius, gp, 1, &L.r.q10, pos,
                                                    0.5f, 0.0f, db) != 0 &&
                *(int *)(wall + 0x80) != 0) {
                float *ang = (float *)(c + 0x67C);
                void *pl = GetCollisionDBPlane(c + 0x674);

                *ang = iosGetACosfExact(vecDot(&L.r, pl)) * 57.29578f;
                *(unsigned long *)(wall + 0x90) = *GetCollisionDBAttributeAdr(c + 0x674);
                GetCollisionDBSurfBoundary(&L.r.q20, GetGeometryPointerCollisionDB(gp));
                GetPlaneFittingPoint(&L.r.q20, &L.r, &L.r.q20);
                if (0.0f <= GetPointDistanceFromPlane(pl, &L.r.q20))
                    *ang = 6.2831853f - *ang;
                *ang = -(*ang - 90.0f);
            }
            charrootdyn_getParentedEdgeInfo(c, &L.r);
        } else {
            *(char *)(c + 0x35F) = 1;
        }
    } else {
    unparent:
        *(char *)(c + 0x35F) = 1;
        *(char *)(c + 0x531) = 1;
    }
    if (charrootdyn_checkZplane(&L.r, c, 0.0f) != 0)
        charrootdyn_setHColFindStatus(c, &L.r, 0.0f);
    if (charrootdyn_getLandingSurface(&L.r, db, prev, pos, -vel[2] - *(float *)(c + 0x3E4)) != 0)
        charrootdyn_setHColFindStatus(c, &L.r, 0.0f);
    if (*(char *)(*(char **)(c + 0x1C0) + 0x6B) & 1)
        charrootdyn_getWaterStatus(c, &L.r, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, db,
                                   pos, -*(float *)(c + 0x3DC));
    charrootdyn_getvelocity(c + 0x30, pos, prev, dt);
}

int charrootdyn_edgepointstab(void *q, s128 *plane, void *a2, void *a3, char *obj, float f0,
                              float f1, float f2, int t1, int t2, int useEdge, int exchange, int a9)
{
    Vector side;
    Vector dir;
    s128 *pts[2];
    s128 **pp;
    register int ue __asm__("$19") = useEdge;
    char *edge = obj + 0xC0;

    if (*(int *)(edge + 0x30) != 4)
        return 0;
    if (plane != 0)
        *plane = *GetCollisionDBPlane(edge);
    pp = pts;
    if (ue != 0) {
        GetCollisionEdgePointerVertexPoint(pp, edge);
        subXYZ(dir, pts[1], pts[0]);
        cross(side, dir, &YUnitVector);
        NORMALIZE(side);
        GetQuaternionByAxisDirZY(q, side, &YUnitVector);
    } else {
        func_00067068(q, plane, a2, a3, obj, f0, f1, f2, t1, t2, a9);
    }
    if (exchange != 0) {
        SetQuaternionByAxisRotateVWithNoRegularize(side, -0x8000, &YUnitVector);
        quatMul(q, q, side);
    }
    return 1;
}

void motrootdyn_startedgepoint_from_pendulum_with_edge(void *self, char *p)
{
    char *geometry = p + 0xC0;
    void *quat = *(void **)(p + 0x13C);

    charrootdyn_updateCharacterClassParentGeometry(p, &ZeroPoint, p + 0xC10);
    if (charrootdyn_isParentToEdge(p) != 0) {
        if (*(char *)(p + 0xC2A) != 0) {
            ExchangeGeometryPointerCollisionEdgeOtherSideInfo(geometry, geometry);
            SetLayoutClassRootQuaternion(p, *(void **)(p + 0x13C));
        }
        charrootdyn_getCompleteFittingYQFromYDir(quat, GetGeometryPointerSurfacePlane(geometry),
                                                 quat);
        func_000677B8(p, 0);
        charrootdyn_getLocalOffsetFromParentGP(p + 0x6D0, quat, *(void **)(p + 0x134), geometry);
    } else {
        ForceUnparentLayoutObj(self);
    }
}

void motrootdyn_setupedgepoint(char *m)
{
    func_000677B8(m, 0);
    charrootdyn_getLocalOffsetFromParentGP(m + 0x6D0, *(void **)(m + 0x13C), *(void **)(m + 0x134),
                                           m + 0xC0);
}

void motrootdyn_startedgepoint(void *self, char *p)
{
    char *q;
    Pair *src;
    Pair *dst;
    if (*(int *)(p + 0xF3C) != 0 && *(int *)(p + 0xE70) != 0) {
        ParentLayoutObj(self, p + 0xE90);
        func_000677B8(p, 0);
        charrootdyn_getLocalOffsetFromParentGP(p + 0x6D0, *(void **)(p + 0x13C),
                                               *(void **)(p + 0x134), p + 0xC0);
        dst = (Pair *)(p + 0x674);
        if (*(int *)(p + 0xED0) != 0) {
            src = (Pair *)(p + 0xED4);
            *(int *)(p + 0x670) = 1;
            dst->a = src->a;
            dst->b = src->b;
        } else {
            *(int *)(p + 0x670) = 0;
        }
    } else if (*(int *)(p + 0x610) != 0) {
        ParentLayoutObj(self, p + 0x630);
        func_000677B8(p, 0);
        charrootdyn_getLocalOffsetFromParentGP(p + 0x6D0, *(void **)(p + 0x13C),
                                               *(void **)(p + 0x134), p + 0xC0);
    }
    q = *(char **)(p + 0x19C);
    *(char *)(q + 0x8E) = 0;
    *(char *)(q + 0x8D) = 0;
}
