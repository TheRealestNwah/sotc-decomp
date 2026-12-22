#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 pad[4];
    Vec4 pos;
} Hit;

extern Vec4 ZeroPoint;
extern Vec4 ZeroVector;
extern int ClipCollisionFinder(void *, Vec4 *, Vec4 *, char *);
extern Vec4 *GetGeometryPointerSurfacePlane(void *);
extern void GetPlaneFittingVector(Vec4 *, void *, Vec4 *);
extern int DeleteTwoWayLink(void *);
extern int AddTwoWayLinkNext(void *, void *);
extern void *GetGeometryPointerObject(void *);
extern char *GetLayoutClass(void *);
extern void CopyGeometryPointer(void *, void *);
extern void GetGeometryPointerSurfaceAttribute(long *, void *);
extern float GetGeometryPointerSurfaceSlopeDegree(void *, Vec4 *);
extern void GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(Vec4 *, void *);
extern float GetTurnYAngleFromGlobalDir(Vec4 *, Vec4 *);
static int func_000599B8(void *, void *, int, void *, void *, float, float, void *);
static void *func_00059EA0(void *, void *);

static inline void quatPosToMatrix(Vec4 *m, Vec4 *qp, Vec4 *pos)
{
    /* Pinned like the Original: m in $v0, pos in $a1, the quaternion in $v1. */
    register Vec4 *mm asm("$2") = m;
    register Vec4 *q asm("$3") = qp;
    register Vec4 *pp asm("$5") = pos;
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(mm), "r"(pp), "r"(q));
}

static inline void matrixApply(Vec4 *out, Vec4 *m, Vec4 *v)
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
                         :
                         : "r"(out), "r"(m), "r"(v)
                         : "memory");
}

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void quatDirZ(Vec4 *out, Vec4 *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

/* quatDirZ that also hands c back, so gcc stops assuming that c cannot point into the stack.
 * The Original keeps the stores through c ordered against the stack copy that follows. */
static inline char *quatDirZSelf(Vec4 *out, Vec4 *q, char *c)
{
    char *self;

    __asm__ __volatile__("lqc2 vf4, 0x0(%2)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%1)\n"
                         : "=r"(self)
                         : "r"(out), "r"(q), "0"(c)
                         : "memory");
    return self;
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

static inline void transformPoint(Vec4 *out, Vec4 *q, Vec4 *v, Vec4 *pos)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf18, 0x0(%3)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q), "r"(v), "r"(pos));
}

static inline float distanceXZ(Vec4 *a, Vec4 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(a), "r"(b)
                         : "$2");
    return d;
}

/* charrootdyn_checkParentGPPlaneDir, inlined. */
static inline int checkParentPlaneDir(void *hit, char *c, float y)
{
    Vec4 dir;
    Vec4 from;
    Vec4 to;
    Vec4 v;

    if (*(int *)(c + 0x124) != 0) {
        quatDirZ(&dir, *(Vec4 **)(c + 0x13C));
        GetPlaneFittingVector(&dir, GetGeometryPointerSurfacePlane(c + 0xC0), &dir);
        normalizeXYZ(&dir);
        scaleXYZ(&dir, *(float *)(c + 0xE34));
        v.q = ZeroPoint.q;
        v.f[1] = y;
        transformPoint(&from, *(Vec4 **)(c + 0x13C), &v, *(Vec4 **)(c + 0x134));
        addXYZ(&to, &from, &dir);
        return ClipCollisionFinder(hit, &from, &to, c + 0xE20);
    }
    return 0;
}

/* charrootdyn_checkZplane, inlined. */
static inline int checkZplane(void *hit, char *c, float height)
{
    register char *o __asm__("$8") = c;
    Vec4 v;
    Vec4 from;
    Vec4 to;
    Vec4 m[4];
    Vec4 off;

    quatPosToMatrix(m, *(Vec4 **)(c + 0x13C), *(Vec4 **)(c + 0x134));
    {
        register Vec4 *zero __asm__("$3") = &ZeroPoint;

        v.q = zero->q;
    }
    v.f[2] = *(float *)(c + 0xE34);
    matrixApply(&to, m, &v);
    off.q = ZeroVector.q;
    off.f[1] = height;
    matrixApply(&off, m, &off);
    addXYZ(&to, &to, &off);
    addXYZ(&from, *(Vec4 **)(o + 0x138), &off);
    return ClipCollisionFinder(hit, &from, &to, c + 0xE20);
}

static inline void resetFindFlag(char *c)
{
    if (*(int *)(c + 0xF3C) != 0) {
        *(int *)(c + 0xF3C) = 0;
        DeleteTwoWayLink(c + 0xF30);
    }
}

static inline void linkToHitObject(void *hit, void *link)
{
    AddTwoWayLinkNext(GetLayoutClass(GetGeometryPointerObject(hit)) + 0x118, link);
}

/* charrootdyn_setVColFindFlag, inlined. */
static inline void setFindFlag(char *c, void *hit)
{
    void *link = c + 0xF30;

    if (*(int *)(c + 0xF3C) != 0) {
        *(int *)(c + 0xF3C) = 0;
        DeleteTwoWayLink(link);
    }
    linkToHitObject(hit, link);
    CopyGeometryPointer(c + 0xEF0, hit);
    *(int *)(c + 0xF3C) = 1;
}

/* Looks for a climbable edge above the hit; b is the step direction. */
static inline int findEdge(char *p, void *a, int b, void *from, void *to, void *finder, float x,
                           float y, float r, float h)
{
    int found;
    void *other;

    *(float *)(p + 0x38) = y;
    *(float *)(p + 0x3C) = x;
    *(int *)(p + 0x20) = 0;
    *(int *)(p + 0x80) = 0;
    *(float *)(p + 0x8C) = h;
    found = func_000599B8(p, a, b, from, to, r, h, finder);
    if (found == 0) {
        other = func_00059EA0(a, finder);
        if (other != 0) {
            found = func_000599B8(p, other, b, from, to, r, h, finder);
        }
    }
    return found;
}

/* Checks for a wall in front of the character, records what it hit and looks for an edge to grab.
 */
int GetCharaVCollisionStatus(char *c)
{
    Hit hit;
    int found = 0;
    char *def = *(char **)(c + 0x1C0);
    Vec4 *pos = *(Vec4 **)(c + 0x134);

    resetFindFlag(c);
    if (*(int *)(c + 0xE70) != 0) {
        *(int *)(c + 0xE70) = 0;
        DeleteTwoWayLink(c + 0xF60);
    }
    if ((*(unsigned int *)(def + 0x68) >> 22) & 1) {
        if ((*(int *)(*(char **)(c + 0x1140) + 0x9C) & 1) && *(int *)(c + 0x124) != 0) {
            found = checkParentPlaneDir(&hit, c, *(float *)(c + 0x3D0));
        } else {
            found = checkZplane(&hit, c, *(float *)(c + 0x3D0));
        }
        if (found != 0) {
            float dist = distanceXZ(&hit.pos, pos);
            float slope;
            long attr;
            char *self;
            Vec4 q;
            Vec4 dir;

            setFindFlag(c, &hit);
            GetGeometryPointerSurfaceAttribute(&attr, &hit);
            *(long *)(c + 0xF40) = attr;
            slope = GetGeometryPointerSurfaceSlopeDegree(&hit, &ZeroVector);
            *(float *)(c + 0xF48) = dist;
            *(float *)(c + 0xF4C) = slope;
            GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(&q, &hit);
            self = quatDirZSelf(&dir, *(Vec4 **)(c + 0x13C), c);
            *(float *)(self + 0xF50) = GetTurnYAngleFromGlobalDir(&q, &dir);
            if ((*(unsigned int *)(def + 0x68) >> 23) & 1) {
                char *edge = self + 0xE50;
                Vec4 p;
                float size = *(float *)(self + 0xE34);

                p.q = pos->q;
                if (findEdge(edge, &hit, 1, &p, pos, c + 0xE20, 100.0f, size, 0.5f, 0.0f)) {
                    AddTwoWayLinkNext(GetLayoutClass(GetGeometryPointerObject(&hit)) + 0x118,
                                      self + 0xF60);
                    *(float *)(self + 0xF48) = *(float *)(self + 0xE8C);
                    if (*(float *)(self + 0xE88) > 0.1f) {
                        *(int *)(edge + 0x98) = 0;
                    } else {
                        *(int *)(self + 0xEE8) = 0;
                    }
                }
            }
        }
    }
    return found;
}
