#include "vu0.h"
#include "manager/pendulum.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    Vec4 q;
    Vec4 pos;
} QuatPos;

typedef struct {
    int db[2];
} CollisionRef;

typedef struct {
    int x0[16];
    Vec4 pos;
} Hit;

typedef struct {
    Vec4 pos;
    Vec4 plane;
    int x20[21];
    int kind;
    int x78[2];
} SlideResult;

typedef struct {
    char pad0[8];
    int *type;
    int count;
    char *data;
} DldSym;

#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))
#define I(o) FIELD(c, int, o)
#define F(o) FIELD(c, float, o)
#define B(o) FIELD(c, char, o)
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

extern DldSym *DldSysUndefSymbol;
extern Vec4 ZeroVector, YUnitVector, ZUnitVectorInv;
extern Vec4 D_00136BC0;

extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(int);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetGeometryPointerQuatPos(void *, void *);
extern float *GetGeometryPointerSurfacePlane(void *);
extern int GetGeometryPointerVirtualSurfacePlane(void *, void *);
extern int *GetGeometryPointerCollisionDB(void *);
extern int CheckLegalCollisionGP(void *);
extern void CopyGeometryPointer(void *, void *);
extern int charrootdyn_isParentToEdge(void *);
extern float *GetCollisionDBPlane(void *);
extern void *GetCollisionEdgePointerOtherSideDBData(void *, void *);
extern void GetCollisionEdgePointerVertexPoint(void *, void *);
extern void GetCollisionEdgePointerVertexPoint3(void *, void *);
extern int ExchangeGeometryPointerCollisionEdgeOtherSideInfo(void *, void *);
extern void CompletePlaneD(void *, void *);
extern int charrootdyn_checkHangableEdgeWall(void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern void GetPlaneFittingPoint(void *, void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern int charrootdyn_checkUnderWater(void *, void *, void *, void *, float);
extern void charrootdyn_getRegularColFinderPosition(void *, void *, void *, void *);
extern int charrootdyn_getCollisionDB(void *, void *, void *, void *, void *, void *, float);
extern int ClipCollisionFinder(void *, void *, void *, void *);
extern int ClipCollisionFinderWithKeep(void *, void *, void *, void *, float);
extern int *charrootdyn_getSlideCollisionJudgeCBArg(void *, void *, int);
extern int charrootdyn_slideExceptionJudgeCB(void *, int *);
extern int SlideCollisionFinder4DCB(void *, void *, void *, void *, float, float, int, void *,
                                    void *);
#ifdef TARGET_PC
#define SlideCollisionFinder4DCB(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((int (*)(int, int, int, float, float, int, int, int, int))SlideCollisionFinder4DCB)(a0, a1, a2, a4, a5, a3, a6, a7, a8)
#endif
extern void ForceUnparentLayoutObj(void *);
extern float GetCharSuspension1D(void *, float, float, float, float, float, float, float, float,
                                 float, float);
extern void iosGetStabXZVector(void *, void *);
extern void charrootdyn_getGPPlaneInfoByCollisionDBData(void *, void *);
extern void charrootdyn_getGPPlaneInfo(void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void SetLayoutClassRootQuaternion(void *, void *);
extern void charrootdyn_getInterpVector(void *, void *, void *, float);
extern void charrootdyn_getParentedEdgeInfo(void *, void *);
extern int charrootdyn_getLandingSurface(void *, void *, void *, void *, float);
extern void charrootdyn_setHColFindStatus(void *, void *, float);
extern int charrootdyn_getNipPlaneStatus(void *, void *, void *);
extern char charrootdyn_getWaterStatus(void *, void *, void *, void *, void *, float);
extern void charrootdyn_getvelocity(void *, void *, void *, float);
extern int ParentLayoutObj(void *, char *);
extern int motrootdyn_startparentpointxzfit(int, int, int);

static inline DldSym *dldSym(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;

    return off != 0 ? *(DldSym **)((char *)h - off) : 0;
}

static inline void *dldElem(unsigned int *h)
{
    DldSym *t = dldSym(h);

    return t != 0 && t != DldSysUndefSymbol ? t->data + ((*h >> 18) & 0xFFF) * t->type[3] : 0;
}

static inline void clearVec(void *v)
{
#ifdef TARGET_PC
    {
        __builtin_memset((char *)(v), 0, 16);
    }
#else
    __asm__ __volatile__("sq $0, 0x0(%0)\n" : : "r"(v) : "memory");
#endif
}

static inline void rotate(void *d, void *q, void *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" : : "r"(v));
#endif
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store((char *)(d), 10);
    }
#else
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
                         : "r"(d), "r"(q));
#endif
}

static inline void rotateAndMove(void *d, void *v, void *q, void *p)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(18, (char *)(p));
        vu0_move(&VF(18), VU0_W, VF(0));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf18, 0x0(%1)\n"
                         "vmove.w vf18, vf0\n"
                         :
                         : "r"(v), "r"(p));
#endif
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store((char *)(d), 10);
    }
#else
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
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(q));
#endif
}

static inline void quatPosMatrix(void *m, void *q, void *p)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store((char *)(m), 14);
        vu0_store((char *)(m) + 0x10, 15);
        vu0_store((char *)(m) + 0x20, 16);
    }
#else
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         :
                         : "r"(m), "r"(q));
#endif
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(p));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(p));
#endif
}

static inline float inverseDistance(void *d, void *a, void *b)
{
    float r;

#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(15, (char *)(a));
        vu0_load(16, (char *)(b));
        vu0_sub(&VF(18), VU0_XYZW, VF(15), VF(16));
        vu0_mul(&VF(17), VU0_XYZ, VF(18), VF(18));
        vu0_add(&VF(17), VU0_X, VF(17), vu0_bc(VF(17), 1));
        vu0_add(&VF(17), VU0_X, VF(17), vu0_bc(VF(17), 2));
        vu0_rsqrtq(VF(0).f[3], VF(17).f[0]);
        vu0_store((char *)(d), 18);
        __builtin_memcpy(g2, &vu0_q, 4);
        { int t_ = (int)(g2[0]);
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &t_, 4); r = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf15, 0x0(%2)\n"
                         "lqc2 vf16, 0x0(%3)\n"
                         "vsub.xyzw vf18, vf15, vf16\n"
                         "vmul.xyz vf17, vf18, vf18\n"
                         "vaddy.x vf17, vf17, vf17y\n"
                         "vaddz.x vf17, vf17, vf17z\n"
                         "vrsqrt Q, vf0w, vf17x\n"
                         "sqc2 vf18, 0x0(%1)\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(d), "r"(a), "r"(b)
                         : "$2", "memory");
#endif
    return r;
}

static inline void addScaled(void *d, void *a, void *b, float s)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        vu0_load(17, (char *)(a));
        vu0_load(15, (char *)(b));
        { float t_ = (s);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(16) = vu0_bits(g8, 16);
        vu0_mul(&VF(15), VU0_XYZ, VF(15), vu0_bc(VF(16), 0));
        vu0_add(&VF(17), VU0_XYZ, VF(17), VF(15));
        vu0_store((char *)(d), 17);
    }
#else
    __asm__ __volatile__("lqc2 vf17, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf16\n"
                         "vmulx.xyz vf15, vf15, vf16x\n"
                         "vadd.xyz vf17, vf17, vf15\n"
                         "sqc2 vf17, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b), "f"(s)
                         : "$8");
#endif
}

/* Keeps a point between ratio * length and length away from its anchor. */
static inline void limitDistance(void *out, void *point, void *anchor, float length, float ratio,
                                 void *d)
{
    float target = length;
    float longest = 1.0f / length;
    int limited = -1;
    float inverse = inverseDistance(d, point, anchor);

    if (inverse < longest) {
        limited = 1;
    } else {
        float shortest = length * ratio;

        if (1.0f / shortest < inverse) {
            target = shortest;
            limited = 1;
        }
    }
    if (limited > 0)
        addScaled(out, anchor, d, target * inverse);
}

static inline void setDistance(void *out, void *point, void *anchor, float length, void *d)
{
    float inverse = inverseDistance(d, point, anchor);

    addScaled(out, anchor, d, length * inverse);
}

/* Looks for a surface behind the point along a plane's normal and remembers the contact. */
static inline int findContact(void *contact, void *local, void *point, float *plane, void *finder,
                              float depth)
{
    Vec4 back;
    Vec4 to;
    Hit hit;
    QuatPos at;
    Matrix m;
    Matrix inverse;

    vu0_scale3(&back, plane, -depth);
    vu0_add3(&to, point, &back);
    if (ClipCollisionFinder(&hit, point, &to, finder)) {
        CopyGeometryPointer(contact, &hit);
        GetGeometryPointerQuatPos(&at, contact);
        quatPosMatrix(&m, &at.q, &at.pos);
        vu0_invert(&inverse, &m);
        vu0_apply(local, &inverse, point);
        return 1;
    }
    return 0;
}

#define SURFACE FIELD(c, char *, 0xE38) + FIELD(c, short, 0x370) * 4

/* The edge the character hangs from: its other side, end points and planes. */
typedef struct {
    CollisionRef other;
    int pad8[2];
    float *v[4];
    Vec4 n;
    Vec4 edge;
    Vec4 plane;
    float *v3[4];
    Vec4 side;
    Vec4 toPos;
    Vec4 out;
    int info[16];
} EdgeWork;

typedef struct {
    Vec4 q;
    Vec4 ofs;
    Vec4 wind;
    Vec4 dir;
    Vec4 swing;
    Vec4 push;
    Vec4 step;
    Vec4 motion;
    Vec4 water;
    Vec4 n;
    Vec4 from;
    Vec4 d;
    Vec4 to;
} SwingWork;

typedef struct {
    union {
        Hit hit;
        struct {
            Vec4 step;
            Vec4 old;
            Vec4 water;
        } t;
    } u;
    SlideResult r;
} SlideWork;

typedef union {
    Hit hit;
    struct {
        Vec4 a;
        Vec4 b;
        Vec4 c;
        Vec4 water;
    } v;
    struct {
        Vec4 pad[3];
        Matrix m;
    } m;
} Work2;

typedef union {
    EdgeWork e;
    SwingWork s;
    struct {
        Vec4 water[3];
        Hit hit;
    } land;
} Work;

/* Finds where the remembered contact point is now, pushed out along its surface by the motion. */
static inline void pullToContact(SwingWork *w, char *c)
{
    QuatPos at;
    Vec4 v;
    float *plane;
    float d;

    GetGeometryPointerQuatPos(&at, c + 0xBC0);
    rotateAndMove(&w->n, c + 0xBB0, &at.q, &at.pos);
    plane = GetGeometryPointerSurfacePlane(c + 0xBC0);
    d = vu0_dot3(&w->motion, plane);
    if (0.0f < d) {
        vu0_scale3(&v, plane, d);
        vu0_add3(&w->n, &w->n, &v);
    }
}

/* Puts the character's swing state in its start position, with the speed limited to 1. */
static void func_00069B70(void *object, char *c, void *params)
{
    Vec4 pos;
    Vec4 *vel = &FIELD(c, Vec4, 0x30);
    Vec4 *b40 = &FIELD(c, Vec4, 0xB40);
    Vec4 *b60 = &FIELD(c, Vec4, 0xB60);
    Vec4 *b80 = &FIELD(c, Vec4, 0xB80);
    Vec4 *b50 = &FIELD(c, Vec4, 0xB50);
    float *o = dldElem((unsigned int *)(FIELD(c, char *, 0x1C0) + 0xC));
    float lim;
    float len2;

    if (o == 0)
        o = FIELD(c, float *, 0x408);
    lim = o[2] < ((float *)params)[1] ? ((float *)params)[1] : o[2];
    vu0_axisY(c + 0xBA0, FIELD(c, Vec4 *, 0x13C));
    len2 = vu0_lengthSq3(vel);
    if (1.0f < len2) {
        float k = 1.0f / vu0_sqrt(len2);

        vu0_mulBy3(vel, k);
    }
    b50->q = vel->q;
    b40->q = FIELD(c, Vec4 *, 0x138)->q;
    GetGeometryPointerPosition(&pos, c + 0xC0);
    b80->q = vel->q;
    b60->q = b40->q;
    b80[1].q = vel->q;
    vu0_lerp3(b60 + 1, &pos, b40, 0.5f);
    F(0xC20) = lim;
    B(0xC28) = 1;
    I(0xC24) = 0;
    I(0xC00) = 0;
}

/* Root dynamics of a character hanging and swinging from its parent surface or edge. The grip point
 * swings on a rope of the character's length: gravity, wind and water move it, collisions stop it
 * and it remembers the wall it touches. A second point below follows the same way and gives the
 * body its direction. When the parent is lost, only the tail of the update runs. */
void pendulum(void *obj, float *vel, float rate, float dt, float dt2)
{
    char *c = GetCharacterClass(obj);
    Vec4 *pos = FIELD(c, Vec4 *, 0x134);
    void *rot = FIELD(c, void *, 0x13C);
    float *off = (float *)(c + 0x6D0);
    void *finder = c + 0xE20;
    void *prev = FIELD(c, void *, 0x138);
    void *col = c + 0x4C0;
    char *def = FIELD(c, char *, 0x1C0);
    char *gp = c + 0xC0;
    Vec4 *tip = (Vec4 *)(c + 0xB40);
    float radius = F(0xE34);
    void *velOut = c + 0x30;
    Vec4 *tipVel = (Vec4 *)(c + 0xB50);
    Vec4 *end = (Vec4 *)(c + 0xB60);
    Vec4 *endVel = (Vec4 *)(c + 0xB80);
    float *prm = dldElem((unsigned int *)(def + 0xC));
    Vec4 *old;
    int hang;
    float len;
    float max;
    CollisionRef ref;
    Vec4 edgePlane;
    Vec4 wallPlane;
    Vec4 surface;
    Vec4 base;
    Work w;

    if (prm == 0)
        prm = FIELD(c, float *, 0x408);
    max = vel[1];
    max = prm[2] < max ? max : prm[2];
    len = vu0_length3(vel);
    old = (Vec4 *)(c + 0xB30);
    B(0xC29) = 0;
    B(0xC2A) = 0;
    B(0xA24) = 0;
    old->q = tip->q;
    B(0xC2B) = 0;
    if (I(0x124) != 0) {
        float dist;

        D_00136BC0.f[0] = off[0];
        GetGeometryPointerPosition(&base, gp);
        hang = 0;
        if (charrootdyn_isParentToEdge(c)) {
            float *plane = GetCollisionDBPlane(gp);
            int single;
            int behind;
            char flip;

            single = GetCollisionEdgePointerOtherSideDBData(&w.e.other, gp) == 0;
            if (single)
                w.e.n.q = *(s128 *)plane;
            else
                vu0_add3(&w.e.n, plane, GetCollisionDBPlane(&w.e.other));
            GetCollisionEdgePointerVertexPoint(w.e.v, gp);
            vu0_sub3(&w.e.edge, w.e.v[1], w.e.v[0]);
            vu0_cross(&edgePlane, &w.e.edge, &w.e.n);
            vu0_normalize3(&edgePlane, &edgePlane);
            CompletePlaneD(&edgePlane, w.e.v[0]);
            if (!single && !charrootdyn_checkHangableEdgeWall(&w.e.other)) {
                hang = 1;
                surface.q = *(s128 *)plane;
                vu0_normalize3(&wallPlane, &w.e.n);
                CompletePlaneD(&wallPlane, w.e.v[0]);
            }
            behind = 0;
            if (hang == 0 && 0.0f < GetPointDistanceFromPlane(&edgePlane, pos))
                behind = 1;
            B(0xC2A) = behind;
            flip = behind;
            if (flip) {
                if (single) {
                    ref.db[0] = ((int *)gp)[0];
                    ref.db[1] = ((int *)gp)[1];
                    B(0xC29) = 1;
                } else {
                    ref.db[0] = w.e.other.db[0];
                    ref.db[1] = w.e.other.db[1];
                }
            } else {
                ref.db[0] = ((int *)gp)[0];
                ref.db[1] = ((int *)gp)[1];
            }
            if (flip) {
                ExchangeGeometryPointerCollisionEdgeOtherSideInfo(w.e.info, gp);
                GetCollisionEdgePointerVertexPoint3(w.e.v3, w.e.info);
            } else {
                GetCollisionEdgePointerVertexPoint3(w.e.v3, gp);
            }
            vu0_sub3(&w.e.side, w.e.v3[0], w.e.v3[1]);
            vu0_sub3(&w.e.toPos, pos, &base);
            vu0_cross(&w.e.out, &w.e.side, &w.e.toPos);
            vu0_cross(&w.e.plane, &w.e.out, &w.e.side);
            CompletePlaneD(&w.e.plane, &base);
            B(0xC2B) = GetPointDistanceFromPlane(&w.e.plane, w.e.v3[2]) < 0.0f;
        } else if (CheckLegalCollisionGP(gp)) {
            int *db = GetGeometryPointerCollisionDB(gp);

            ref.db[0] = db[0];
            ref.db[1] = db[1];
        }
        {
            vu0_scale3(&w.s.wind, FIELD(c, char *, 0x19C) + 0x70, prm[5] * dt);
            w.s.dir.q = *(s128 *)vel;
            w.s.dir.f[0] = 0.0f;
            vu0_normalize3(&w.s.dir, &w.s.dir);
            GetDifferencialQuaternionWithNoRegularize(&w.s.q, &ZUnitVectorInv, &w.s.dir,
                                                      &YUnitVector);
            rotate(&w.s.ofs, &w.s.q, vel);
            w.s.ofs.f[3] = 1.0f;
            clearVec(&w.s.push);
            vu0_scale3(&w.s.motion, tipVel, dt);
            w.s.motion.f[1] += dt * -14.699999f * dt;
            vu0_mulBy3(&w.s.motion, 0.95f);
            vu0_add3(&w.s.motion, &w.s.motion, &w.s.wind);
            if (charrootdyn_checkUnderWater(&w.s.water, tip, SURFACE, finder, F(0x3E4)) == 0) {
                if (!(0.0f < F(0xC00))) {
                    w.s.step.q = w.s.motion.q;
                } else {
                    pullToContact(&w.s, c);
                    vu0_sub3(&w.s.from, &w.s.n, old);
                    vu0_lerp3(&w.s.step, &w.s.from, &w.s.motion, F(0xC00));
                }
            } else {
                vu0_scale3(&w.s.step, &w.s.motion, prm[6]);
            }
            w.s.step.f[3] = 0.0f;
            {
                Vec4 slideTo;
                Vec4 slideFrom;
                Vec4 offset;
                SlideWork sl;

                vu0_add3(tip, old, &w.s.step);
                charrootdyn_getRegularColFinderPosition(col, c, rot, tip);
                charrootdyn_getCollisionDB(finder, SURFACE, obj, col, c + 0x4D0, def, radius);
                vu0_scale3(&w.s.n, GetGeometryPointerSurfacePlane(gp), 0.01f);
                vu0_add3(&w.s.from, &base, &w.s.n);
                if (ClipCollisionFinder(&sl.u.hit, &w.s.from, tip, finder)) {
                    float *plane;

                    vu0_sub3(&w.s.d, tip, &w.s.from);
                    dist = vu0_length3(&w.s.d);
                    vu0_mulBy3(&w.s.d, 0.3f / dist);
                    vu0_add3(&w.s.to, &base, &w.s.d);
                    plane = GetGeometryPointerSurfacePlane(&sl.u.hit);
                    GetPlaneFittingPoint(&w.s.from, plane, &w.s.to);
                    vu0_scale3(&w.s.n, plane, 0.01f);
                    vu0_add3(&w.s.from, &w.s.from, &w.s.n);
                    if (ClipCollisionFinder(&sl.u.hit, &w.s.from, &w.s.to, finder)) {
                        vu0_sub3(&w.s.d, &sl.u.hit.pos, &base);
                        vu0_normalize3(&w.s.d, &w.s.d);
                        vu0_mulBy3(&w.s.d, dist);
                        vu0_add3(&slideTo, &base, &w.s.d);
                        vu0_sub3(&w.s.push, &slideTo, tip);
                        vu0_mulBy3(&w.s.push, 0.5f);
                        vu0_add3(tip, tip, &w.s.push);
                    }
                }
                {
                    Vec4 *anchor = &base;
                    float target = len;
                    float longest = 1.0f / len;
                    float ratio = prm[1];
                    int limited = -1;
                    float inverse = inverseDistance(&w.s.d, tip, anchor);

                    if (inverse < longest) {
                        limited = 1;
                    } else {
                        float shortest = len * ratio;

                        if (1.0f / shortest < inverse) {
                            target = shortest;
                            limited = 1;
                        }
                    }
                    if (limited > 0)
                        addScaled(tip, anchor, &w.s.d, target * inverse);
                }
                {
                    float rest = 0.0f;
                    float reach;
                    Vec4 *slid = &sl.r.pos;

                    F(0xC00) = 0.0f;
                    reach = ABS(D_00136BC0.f[0]) <= F(0xC20) ? F(0xC20) : ABS(D_00136BC0.f[0]);
                    rotate(&offset, rot, &D_00136BC0);
                    vu0_add3(&slideFrom, old, &offset);
                    vu0_add3(&slideTo, tip, &offset);
                    if (SlideCollisionFinder4DCB(
                            slid, &slideFrom, &slideTo, finder, reach, 0.01f, 0,
                            charrootdyn_slideExceptionJudgeCB,
                            charrootdyn_getSlideCollisionJudgeCBArg(
                                &sl.u.hit, def,
                                ((FIELD(FIELD(c, char *, 0x1140), unsigned int, 0x9C) >> 1) & 1) &&
                                    ((FIELD(def, unsigned int, 0x68) >> 11) & 1)))) {
                        float depth;
                        float speed;

                        vu0_sub3(slid, slid, &offset);
                        if (!CheckLegalCollisionGP(gp)) {
                            tip->q = slid->q;
                            goto unparent;
                        }
                        if (FIELD(FIELD(GetLayoutClass(*GetGeometryPointerCollisionDB(gp)), char *,
                                        0x174),
                                  int, 0x20) < sl.r.kind) {
                            ForceUnparentLayoutObj(obj);
                            tip->q = slid->q;
                            goto unparent;
                        }
                        depth = -GetPointDistanceFromPlane(&sl.r.plane, tip);
                        speed = depth * dt2 * dt2;
                        if (findContact(c + 0xBC0, c + 0xBB0, tip, sl.r.plane.f, finder,
                                        F(0xC20) + 0.1f)) {
                            float high = prm[9] * 14.699999f;
                            float low = prm[7] * 14.699999f;
                            float full = prm[10];
                            float none = prm[8];

                            if (high <= speed)
                                F(0xC00) = full;
                            else if (speed <= low)
                                F(0xC00) = none;
                            else
                                F(0xC00) = (full - none) * (speed - low) / (high - low) + none;
                        }
                        tip->q = slid->q;
                        if (!B(0xC28))
                            rest = depth;
                        B(0xC28) = 1;
                    } else {
                        if (findContact(c + 0xBC0, c + 0xBB0, tip,
                                        GetGeometryPointerSurfacePlane(gp), finder,
                                        F(0xC20) + 0.1f))
                            F(0xC00) = prm[3];
                        B(0xC28) = 0;
                    }
                    if (hang != 0 && 0.0f < GetPointDistanceFromPlane(&edgePlane, tip))
                        GetPlaneFittingPoint(tip, &edgePlane, tip);
                    {
                        Vec4 apart;
                        Vec4 dir;
                        Work2 t;

                        vu0_sub4(&w.s.to, tip, &base);
                        vu0_normalize3(&w.s.to, &w.s.to);
                        {
                            Vec4 *p = end;
                            Vec4 *v = endVel;

                            sl.u.t.old.q = end->q;
                            vu0_scale3(&sl.u.t.step, v, dt);
                            sl.u.t.step.f[1] += dt * -14.699999f * dt;
                            if (charrootdyn_checkUnderWater(&sl.u.t.water, end, SURFACE, finder,
                                                            F(0x3E4)))
                                vu0_scale3(&sl.u.t.step, &sl.u.t.step, prm[6]);
                            vu0_add3(&sl.u.t.step, &sl.u.t.step, &w.s.wind);
                            vu0_add3(p, p, &sl.u.t.step);
                            vu0_sub3(&apart, p, tip);
                            vu0_normalize3(&apart, &apart);
                            vu0_scale3(&dir, &w.s.to, -(vu0_dot3(&w.s.to, &apart) - 1.0f) * 0.5f * len * prm[4]);
                            vu0_add3(p, p, &dir);
                            addScaled(p, tip, &dir, len * inverseDistance(&dir, end, tip));
                            {
                                float damp = 0.95f;

                                if (ClipCollisionFinderWithKeep(&t.hit, &sl.u.t.old, end, finder,
                                                                F(0xC20))) {
                                    damp = 0.9f;
                                    GetPlaneFittingPoint(end, &t.v.b, end);
                                }
                                vu0_sub3(v, p, &sl.u.t.old);
                                vu0_mulBy3(v, damp * dt2);
                            }
                            vu0_scale3(&w.s.swing, v, 0.03f);
                        }
                        F(0xC20) = GetCharSuspension1D(c + 0xC24, max - rest, F(0xC20), max,
                                                       max - 0.1f, 0.0f, 1.0f, 0.1f, 0.8f, dt, dt2);
                        vu0_sub3(tipVel, tip, old);
                        vu0_sub3(tipVel, tipVel, &w.s.push);
                        vu0_mulBy3(tipVel, dt2);
                        vu0_add3(tipVel, tipVel, &w.s.swing);
                        {
                            Vec4 *middle = end + 1;
                            Vec4 *middleVel = endVel + 1;

                            t.v.b.q = middle->q;
                            vu0_lerp3(middle, tip, &base, 0.5f);
                            t.v.c.q = middleVel->q;
                            vu0_sub3(middleVel, middle, &t.v.b);
                            vu0_mulBy3(middleVel, dt2);
                            vu0_scale3(&t.v.a, &t.v.c, dt);
                            if (charrootdyn_checkUnderWater(&t.v.water, middle, SURFACE, finder,
                                                            F(0x3E4)))
                                vu0_mulBy3(&t.v.a, prm[6]);
                            vu0_add3(&dir, middle, &t.v.a);
                        }
                        {
                            int isVirtual = GetGeometryPointerVirtualSurfacePlane(&t.v.a, gp);
                            Vec4 *up;

                            vu0_scale3(&t.v.b, &w.s.to, -1.0f);
                            if (isVirtual) {
                                t.v.a.q = *(s128 *)GetCollisionDBPlane(&ref);
                                if (!(0.0f <= t.v.a.f[1]))
                                    iosGetStabXZVector(&t.v.a, &t.v.a);
                                charrootdyn_getGPPlaneInfoByCollisionDBData(c, &ref);
                            } else {
                                charrootdyn_getGPPlaneInfo(c, gp);
                                B(0xC2B) = 1;
                            }
                            up = (Vec4 *)(c + 0xBA0);
                            vu0_lerp3(up, &t.v.a, up, 0.2f);
                            vu0_normalize3(up, up);
                            GetQuaternionByAxisDirZY(&dir, &t.v.b, up);
                        }
                        pos->q = tip->q;
                        {
                            int n;

                            /* The Original forms &dir again after this, as after a loop. */
                            for (n = 0; n < 1; n++) {
                                vu0_quatMul(&dir, &dir, &w.s.q);
                            }
                        }
                        rotate(&t.v.c, &dir, &D_00136BC0);
                        vu0_add3(pos, pos, &t.v.c);
                        SetLayoutClassRootQuaternion(c, &dir);
                        charrootdyn_getInterpVector(off, &w.s.ofs, off, rate);
                        charrootdyn_getInterpVector(c + 0x6E0, &ZeroVector, c + 0x6E0, rate);
                        quatPosMatrix(&t.m.m, rot, &base);
                        vu0_invert(&t.m.m, &t.m.m);
                        vu0_apply(c + 0xC10, &t.m.m, pos);
                        charrootdyn_getParentedEdgeInfo(c, 0);
                    }
                }
            }
        }
    } else {
    unparent:
        B(0x531) = 1;
    }
    {
        if (charrootdyn_getLandingSurface(&w.land.hit, finder, prev, pos, -F(0x394))) {
            charrootdyn_setHColFindStatus(c, &w.land.hit, 0.0f);
            charrootdyn_getNipPlaneStatus(c + 0xFD0, c, &w.land.hit);
        }
        charrootdyn_getWaterStatus(c, w.land.water, SURFACE, finder, pos, -F(0x3DC));
    }
    charrootdyn_getvelocity(velOut, pos, prev, dt2);
    B(0xA24) = 1;
}

void motrootdyn_startpendulum_nochange_parent(void *object, char *character, void *params)
{
    func_00069B70(object, character, params);
    FIELD(character, int, 0x6D0) = 0;
}

void motrootdyn_startpendulum(void *object, char *character, void *params)
{
    motrootdyn_startparentpointxzfit((int)object, (int)character, (int)params);
    func_00069B70(object, character, params);
}

void motrootdyn_startchainhang(void *object, char *character, void *params)
{
    if (FIELD(character, int, 0xDEC) != 0) {
        ParentLayoutObj(object, character + 0xDA0);
        clearVec(character + 0x6D0);
    }
    func_00069B70(object, character, params);
}

void motrootdyn_startpendulum_with_VCOL(void *object, char *character, void *params)
{
    if (FIELD(character, int, 0xF3C) != 0) {
        ParentLayoutObj(object, character + 0xEF0);
        func_00069B70(object, character, params);
        FIELD(character, int, 0x6D0) = 0;
    } else {
        motrootdyn_startparentpointxzfit((int)object, (int)character, (int)params);
        func_00069B70(object, character, params);
    }
}
