#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Horse bridle and creature cloth: the script calls that set the horse's bridle type and terminal parent points,
   the horse bridle and horse cloth updates, the Minotaur A/C and Guard A cloth updates, and the static
   getClothDynamics callbacks that keep their cloth points clear of the collision volumes. */

#include "port.h"
#include "cloth_class.h"
#include "gamecore/horse_work.h"
#include "object_class.h"
#include "vu0.h"

typedef struct {
    float mat[16];
    float inv[16];
    float lim;
    float ofs;
    int sign;
} BridleParam;

typedef struct { char data[0x40]; } GeometryPointer;
typedef union { s128 q; struct { float x, y, z, w; } v; } Vec4;

/* A cylinder that cloth points are kept out of. */
typedef struct {
    float matrix[16];
    float inverse[16];
    float radiusSq;
    float end; /* where it ends along z */
    float pad88[2];
} ClothCollider;

typedef struct {
    ClothCollider colliders[2];
    int count;
} ClothColliders;

typedef struct {
    struct {
        float matrix[16];
        float inverse[16];
    } anchors[3];
    float radiusSq[4];
} HorseClothColliders;

/* Reading layout pointers through a union with a float keeps each load after the preceding float stores, like the
   Original. */
typedef union { char *p; float f; } PU;

extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern HorseWork *GetSCRCharaAIWorkPtr(void *);
extern ObjCharacter *GetCharacterClass(void *character);
extern ObjLayout *GetLayoutClass();
extern void gStatUnloadHorseChara(void);
extern void GetGeometryPointerPosition(float *, void *);
extern int GetGeometryPointerObject(void *);
extern void clothmath_doubleTensionMove(float *, float *, float *, float, float, float);
extern void iosTransMatrixF(void *, void *, float, float, float);
extern void iosMulRotMatrixYInt16(void *, void *, int);
extern void iosMulRotMatrixXInt16(void *, void *, int);
extern int getClothDynamics(void *, void *, float, float, int, void *, void *);
#ifdef TARGET_PC
#define getClothDynamics(a0, a1, a2, a3, a4, a5, a6) \
    ((int (*)(int, int, int, int, int, float, float))getClothDynamics)(a0, a1, a4, a5, a6, a2, a3)
#endif
extern void SetGeometryPointerNodePosState(GeometryPointer *, void *, int, float *, void *);
extern void SetClothSingleFixedChainLeafFixGeometryPointer(Cloth *, GeometryPointer *);
#ifdef TARGET_PC
#define SetClothSingleFixedChainLeafFixGeometryPointer(a, b) \
    ((void (*)(void *, void *, int, int))SetClothSingleFixedChainLeafFixGeometryPointer)(a, b, 0, 0)
#endif
extern void SetClothSingleFixedChainLeafFixNodeOffset(void *, int);
extern void SetClothWorkDispFlag(void *, int, int);
extern void ParentLayoutObj(void *, GeometryPointer *);

extern const unsigned char RO_0017D4F0[][4];
extern const signed char RO_0017D500[];
extern Vec4 RO_0017D510;
extern float IdentityQuaternion[4];

static void unloadHorseShiftCallBack(void *character);

/* The same block as mulMat4, as a statement macro: minotaurClothCallBack needs it written out in the loop body so that
   loop invariant motion hoists the delta buffer pointer as in the Original. */
#ifdef TARGET_PC
#define MUL_MAT4(dst, vec, mat)                \
    { EeReg o0 = EE_REG(dst); \
        EeReg o1 = EE_REG(vec); \
        EeReg o2 = EE_REG(mat); \
        vu0_load(8, EE_ADDR(o1, 0x0)); \
        vu0_load(14, EE_ADDR(o2, 0x0)); \
        vu0_load(15, EE_ADDR(o2, 0x10)); \
        vu0_load(16, EE_ADDR(o2, 0x20)); \
        vu0_load(17, EE_ADDR(o2, 0x30)); \
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0)); \
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1)); \
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2)); \
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3)); \
        vu0_store(EE_ADDR(o0, 0x0), 10); }
#else
#define MUL_MAT4(dst, vec, mat)                \
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n" \
    "lqc2 vf14, 0x0(%2)\n"                     \
    "lqc2 vf15, 0x10(%2)\n"                    \
    "lqc2 vf16, 0x20(%2)\n"                    \
    "lqc2 vf17, 0x30(%2)\n"                    \
    "vmulax.xyzw ACC, vf14, vf8x\n"            \
    "vmadday.xyzw ACC, vf15, vf8y\n"           \
    "vmaddaz.xyzw ACC, vf16, vf8z\n"           \
    "vmaddw.xyzw vf10, vf17, vf8w\n"           \
    "sqc2 vf10, 0x0(%0)\n"                     \
    : : "r"(dst), "r"(vec), "r"(mat) : "memory")
#endif

static inline float len2xz(float *v)
{
    float d;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(v);
        EeReg r2 = {{0}};
        vu0_load(7, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(7), VU0_X | VU0_Z, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        r2 = vu0_qmfc2(7);
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
#endif
    return d;
}

static inline float len2xy(float *v)
{
    float d;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(v);
        EeReg r2 = {{0}};
        vu0_load(7, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(7), VU0_X | VU0_Y, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        r2 = vu0_qmfc2(7);
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
#endif
    return d;
}

static inline void scaleXZ(float *v, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG((float)(s));
        EeReg r8 = {{0}};
        vu0_load(5, EE_ADDR(o0, 0x0));
        r8 = o1;
        vu0_qmtc2(6, r8);
        vu0_mul(&VF(5), VU0_X | VU0_Z, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "mfc1 $8, %1\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "f"(s) : "$8", "memory");
#endif
}

static inline void scaleXY(float *v, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG((float)(s));
        EeReg r8 = {{0}};
        vu0_load(5, EE_ADDR(o0, 0x0));
        r8 = o1;
        vu0_qmtc2(6, r8);
        vu0_mul(&VF(5), VU0_X | VU0_Y, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "mfc1 $8, %1\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xy vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "f"(s) : "$8", "memory");
#endif
}

static inline int checkClothSurface(ObjCharacter *characterClass, float limit)
{
    int result = 1;

    if (characterClass->underwater) {
        if (characterClass->waterDepth > limit) {
            return 0;
        }
        return result;
    }
    return 1;
}

void SCRHorseUnLoad(void *character)
{
    RequestCharacterMotionShiftFunc(character, &unloadHorseShiftCallBack);
}

void nico_setHorseBridleObjToHorseWork(void *actor, void *bridle)
{
    GetSCRCharaAIWorkPtr(actor)->bridle = bridle;
}

int nico_horseClothOverSurfDetectFunc(void *character)
{
    return checkClothSurface(GetCharacterClass(character), 1.2f);
}

static void unloadHorseShiftCallBack(void *character)
{
    gStatUnloadHorseChara();
}

/* Cloth callback for the horse bridle strips: keeps each point beside the bridle frame (x limited by side, then a
   0.38-radius cylinder around the offset y/z and the xy plane), relaxes the strip toward the two geometry anchor
   points with clothmath_doubleTensionMove, and holds the last segment's length. */
static void bridleClothCallBack(Cloth *cloth, ObjLayout *lay, BridleParam *bp)
{
    float tmp[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    int i;
    float *tbuf;
    float *inv = bp->inv;
    /* Only inv is taken from the parameter itself; every other access goes
       through this copy, so inv is computed from the incoming $a2. */
    register BridleParam *b REGPIN("$20") = bp;
    float *tp;

    tbuf = tmp; /* taking tmp's address before the loop (permuter find) */
    for (i = 0; i < 1; i++) {
        ClothDef *desc = cloth->def;
        ClothStrand *strand = cloth->strands;
        float *params = desc->param;
        int cols = desc->n;
        float f20 = params[1];
        float f21 = params[2];
        float f22 = f20 * f20;
        float *p = strand->pts->f + 4;
        int j = cols - 3;
        int c;
        float lim = b->lim;
        float ofs = b->ofs;
        int n;
        int k;
        char *geo;
        int m;
        float *q;

        int last = cols - 1;
        int isign = b->sign;

        if (j != -1) {
            tp = tbuf;

            do {
                float off;
                float d;

                vu0_apply(tp, inv, p);
                if (tmp[0] * (float)isign < lim * (float)isign)
                    tmp[0] = lim;
                off = ofs + tp[1];
                tmp[2] = tmp[2] - off;
                d = len2xz(tmp);
                if (d < 0.1444f)
                    scaleXZ(tp, vu0_sqrt(0.1444f / d));
                tmp[2] = tmp[2] + off;
                if (ofs < tmp[2]) {
                    if (0.0f < tmp[1]) {
                        tmp[0] = (float)isign * 0.38f;
                        vu0_apply(p, b->mat, tp);
                    } else {
                        d = len2xy(tmp);
                        if (d < 0.1444f)
                            scaleXY(tp, vu0_sqrt(0.1444f / d));
                    }
                }
                vu0_apply(p, b->mat, tp);
                p += 4;
            } while (--j != -1);
        }
        geo = (char *)&cloth->fix;
        k = *(unsigned char *)&((ClothFix *)geo)->nodeOffset;
        n = last - k;
        GetGeometryPointerPosition(strand->pts->f + n * 4, geo);
        c = n - 2;
        m = n - 1;
        q = strand->pts->f + 4;
        if (c != -1) {
            do {
                clothmath_doubleTensionMove(q, q + 4, q - 4, f22, f20, f21);
                q += 4;
            } while (--c != -1);
        }
        q = strand->pts->f + m * 4;
        c = m - 1;
        if (c != -1) {
            do {
                clothmath_doubleTensionMove(q, q - 4, q + 4, f22, f20, f21);
                q -= 4;
            } while (--c != -1);
        }
        if (k != 0) {
            float *r;
            GetGeometryPointerPosition(strand->pts->f + last * 4, &cloth->fix);
            r = strand->pts->f + desc->n * 4 - k * 4;
            c = k - 1;
            if (c != -1) do {
                float *nx;
                if (c != 0) {
                    nx = r + 4;
                    clothmath_doubleTensionMove(r, nx, r - 4, f22, f20, f21);
                } else {
                    float qq;
                    int qi;
#ifdef TARGET_PC
                    {
                        EeReg o0 = {{0}};
                        EeReg o1 = EE_REG(r);
                        EeReg o2 = EE_REG(r - 4);
                        EeReg o3 = EE_REG(delta);
                        vu0_load(5, EE_ADDR(o1, 0x0));
                        vu0_load(6, EE_ADDR(o2, 0x0));
                        vu0_sub(&VF(8), VU0_XYZW, VF(5), VF(6));
                        vu0_mul(&VF(7), VU0_XYZ, VF(8), VF(8));
                        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
                        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
                        vu0_rsqrtq(VF(0).f[3], VF(7).f[0]);
                        vu0_store(EE_ADDR(o3, 0x0), 8);
                        o0 = vu0_cfc2q();
                        EE_OUT(qi, o0);
                    }
#else
                    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                         "lqc2 vf6, 0x0(%2)\n"
                                         "vsub.xyzw vf8, vf5, vf6\n"
                                         "vmul.xyz vf7, vf8, vf8\n"
                                         "vaddy.x vf7, vf7, vf7y\n"
                                         "vaddz.x vf7, vf7, vf7z\n"
                                         "vrsqrt Q, vf0w, vf7x\n"
                                         "sqc2 vf8, 0x0(%3)\n"
                                         "vwaitq\n"
                                         "cfc2.ni %0, $vi22\n"
                                         : "=r"(qi) : "r"(r), "r"(r - 4), "r"(delta) : "memory");
#endif
#ifdef TARGET_PC
                    {
                        EeReg o0 = {{0}};
                        EeReg o1 = EE_REG(qi);
                        o0 = o1;
                        EE_OUT(qq, o0);
                    }
#else
                    __asm__("mtc1 %1, %0" : "=f"(qq) : "r"(qi));
#endif
                    nx = r + 4;
                    if (qq < f21) {
                        float s = f20 * qq;
#ifdef TARGET_PC
                        {
                            EeReg o0 = EE_REG(r - 4);
                            EeReg o1 = EE_REG(delta);
                            EeReg o2 = EE_REG((float)(s));
                            EeReg o3 = EE_REG(r);
                            EeReg r8 = {{0}};
                            vu0_load(7, EE_ADDR(o0, 0x0));
                            vu0_load(5, EE_ADDR(o1, 0x0));
                            r8 = o2;
                            vu0_qmtc2(6, r8);
                            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
                            vu0_add(&VF(7), VU0_XYZ, VF(7), VF(5));
                            vu0_store(EE_ADDR(o3, 0x0), 7);
                        }
#else
                        __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                             "lqc2 vf5, 0x0(%1)\n"
                                             "mfc1 $8, %2\n"
                                             "qmtc2.ni $8, vf6\n"
                                             "vmulx.xyz vf5, vf5, vf6x\n"
                                             "vadd.xyz vf7, vf7, vf5\n"
                                             "sqc2 vf7, 0x0(%3)\n"
                                             : : "r"(r - 4), "r"(delta), "f"(s), "r"(r) : "$8", "memory");
#endif
                    }
                }
                r = nx;
            } while (--c != -1);
        }
    }
}

/* Inlined copy of nico_setHorseBridleTerminalParentPoint, used by nico_resetHorseBridleTerminalParentPoint. */
static inline void inl_setHorseBridleTerminalParentPoint(void *obj, void *target, int node, Vec4 *pos, float ofs)
{
    GeometryPointer pointer[2];
    Vec4 p;
    GeometryPointer *first, *second;
    ClothWork *list;
    Cloth *chain;
    int i, count;

    p.q = pos->q;
    p.v.x = pos->v.x - ofs;
    SetGeometryPointerNodePosState(&pointer[0], target, node, IdentityQuaternion, &p);
    p.v.x = pos->v.x + ofs;
    SetGeometryPointerNodePosState(&pointer[1], target, node, IdentityQuaternion, &p);
    first = &pointer[0];
    list = GetLayoutClass(obj)->clothWork;
    count = list->count;
    chain = list->cloths;
    for (i = 0; i < count; i++, chain++)
        SetClothSingleFixedChainLeafFixGeometryPointer(chain, (i & 1) ? first : &pointer[1]);
    ParentLayoutObj(obj, &pointer[0]);
}

void nico_resetHorseBridleTerminalParentPoint(void *obj)
{
    ClothWork *list = GetLayoutClass(obj)->clothWork;
    int count = list->count;
    const unsigned char *base = &RO_0017D4F0[0][0];
    const unsigned char *tbl;
    Cloth *chain = list->cloths;
    int i;

    tbl = base + 0xC;
    for (i = 0; i < count; i++, chain++) {
        SetClothSingleFixedChainLeafFixNodeOffset(chain, *tbl++);
        SetClothWorkDispFlag(list, i, RO_0017D500[i]);
    }
    inl_setHorseBridleTerminalParentPoint(obj, GetLayoutClass(obj)->source, 0, &RO_0017D510, 0.0f);
}

/* Cloth callback for the horse strips past the first two: keeps each point out of a 0.5-radius cylinder around
   the bone at layout +0x158 (offset -0.43 in z and rotated about X), then pulls it back toward the previous point
   when the segment gets too long. */
static void horseStripClothCallBack(Cloth *cloth, ObjLayout *lay)
{
    float m[16] __attribute__((aligned(16)));
    float im[16] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    ClothDef *desc;
    ClothStrand *strand;
    int r;
    int cols;
    float *params;
    float f3;
    float f4;
    int c;

    iosTransMatrixF(m, lay->matrices, 0.0f, 0.0f, -0.43f);
    iosMulRotMatrixXInt16(m, m, -0x4800);
    vu0_invert(im, m);
    desc = cloth->def;
    strand = cloth->strands;
    r = desc->count;
    cols = desc->n;
    params = desc->param;
    f3 = params[1];
    f4 = params[2];
    if (--r != -1) do {
        float *prev = strand->pts->f;
        c = cols - 2;
        if (c != -1) do {
            float *p = prev + 4;
            float d;

            vu0_apply(tmp, im, p);
            d = len2xy(tmp);
            if (d < 0.25f) {
                scaleXY(tmp, vu0_sqrt(0.25f / d));
                vu0_apply(p, m, tmp);
            }
            {
                float q;
                int qi;
#ifdef TARGET_PC
                {
                    EeReg o0 = {{0}};
                    EeReg o1 = EE_REG(p);
                    EeReg o2 = EE_REG(prev);
                    EeReg o3 = EE_REG(delta);
                    vu0_load(5, EE_ADDR(o1, 0x0));
                    vu0_load(6, EE_ADDR(o2, 0x0));
                    vu0_sub(&VF(8), VU0_XYZW, VF(5), VF(6));
                    vu0_mul(&VF(7), VU0_XYZ, VF(8), VF(8));
                    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
                    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
                    vu0_rsqrtq(VF(0).f[3], VF(7).f[0]);
                    vu0_store(EE_ADDR(o3, 0x0), 8);
                    o0 = vu0_cfc2q();
                    EE_OUT(qi, o0);
                }
#else
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf8, vf5, vf6\n"
                                     "vmul.xyz vf7, vf8, vf8\n"
                                     "vaddy.x vf7, vf7, vf7y\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     "vrsqrt Q, vf0w, vf7x\n"
                                     "sqc2 vf8, 0x0(%3)\n"
                                     "vwaitq\n"
                                     "cfc2.ni %0, $vi22\n"
                                     : "=r"(qi) : "r"(p), "r"(prev), "r"(delta) : "memory");
#endif
#ifdef TARGET_PC
                {
                    EeReg o0 = {{0}};
                    EeReg o1 = EE_REG(qi);
                    o0 = o1;
                    EE_OUT(q, o0);
                }
#else
                __asm__("mtc1 %1, %0" : "=f"(q) : "r"(qi));
#endif
                if (q < f4) {
                    float s = f3 * q;
#ifdef TARGET_PC
                    {
                        EeReg o0 = EE_REG(prev);
                        EeReg o1 = EE_REG(delta);
                        EeReg o2 = EE_REG((float)(s));
                        EeReg o3 = EE_REG(p);
                        EeReg r8 = {{0}};
                        vu0_load(7, EE_ADDR(o0, 0x0));
                        vu0_load(5, EE_ADDR(o1, 0x0));
                        r8 = o2;
                        vu0_qmtc2(6, r8);
                        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
                        vu0_add(&VF(7), VU0_XYZ, VF(7), VF(5));
                        vu0_store(EE_ADDR(o3, 0x0), 7);
                    }
#else
                    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                         "lqc2 vf5, 0x0(%1)\n"
                                         "mfc1 $8, %2\n"
                                         "qmtc2.ni $8, vf6\n"
                                         "vmulx.xyz vf5, vf5, vf6x\n"
                                         "vadd.xyz vf7, vf7, vf5\n"
                                         "sqc2 vf7, 0x0(%3)\n"
                                         : : "r"(prev), "r"(delta), "f"(s), "r"(p) : "$8", "memory");
#endif
                }
            }
            prev = p;
        } while (--c != -1);
        strand++;
    } while (--r != -1);
}

/* Cloth callback for the first two horse strips: keeps each point out of the three anchor cylinders built by
   nico_execHorseCloth, then pulls it back toward the previous point when the segment gets too long. */
static void horseFrontStripClothCallBack(Cloth *cloth, int unused, HorseClothColliders *body)
{
    ClothDef *desc = cloth->def;
    float tmp[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    ClothStrand *strand = cloth->strands;
    int r = desc->count;
    int cols = desc->n;
    float *params = desc->param;
    float f3 = params[1];
    float f4 = params[2];
    int c;

    if (--r != -1) do {
        float *prev = strand->pts->f;
        c = cols - 2;
        if (c != -1) do {
            float *p = prev + 4;
            float d;
            float lim;

            vu0_apply(tmp, body->anchors[0].inverse, p);
            if (tmp[2] < 0.0f) {
                d = len2xy(tmp);
                if (d < (lim = body->radiusSq[0])) {
                    scaleXY(tmp, vu0_sqrt(lim / d));
                    vu0_apply(p, body->anchors[0].matrix, tmp);
                }
            } else {
                vu0_apply(tmp, body->anchors[1].inverse, p);
                if (tmp[2] < 0.0f) {
                    d = len2xy(tmp);
                    if (d < (lim = body->radiusSq[1])) {
                        scaleXY(tmp, vu0_sqrt(lim / d));
                        vu0_apply(p, body->anchors[1].matrix, tmp);
                    }
                } else {
                    vu0_apply(tmp, body->anchors[2].inverse, p);
                    d = len2xy(tmp);
                    if (d < (lim = body->radiusSq[2])) {
                        scaleXY(tmp, vu0_sqrt(lim / d));
                        vu0_apply(p, body->anchors[2].matrix, tmp);
                    }
                }
            }
            {
                float q;
                int qi;
#ifdef TARGET_PC
                {
                    EeReg o0 = {{0}};
                    EeReg o1 = EE_REG(p);
                    EeReg o2 = EE_REG(prev);
                    EeReg o3 = EE_REG(delta);
                    vu0_load(5, EE_ADDR(o1, 0x0));
                    vu0_load(6, EE_ADDR(o2, 0x0));
                    vu0_sub(&VF(8), VU0_XYZW, VF(5), VF(6));
                    vu0_mul(&VF(7), VU0_XYZ, VF(8), VF(8));
                    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
                    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
                    vu0_rsqrtq(VF(0).f[3], VF(7).f[0]);
                    vu0_store(EE_ADDR(o3, 0x0), 8);
                    o0 = vu0_cfc2q();
                    EE_OUT(qi, o0);
                }
#else
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf8, vf5, vf6\n"
                                     "vmul.xyz vf7, vf8, vf8\n"
                                     "vaddy.x vf7, vf7, vf7y\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     "vrsqrt Q, vf0w, vf7x\n"
                                     "sqc2 vf8, 0x0(%3)\n"
                                     "vwaitq\n"
                                     "cfc2.ni %0, $vi22\n"
                                     : "=r"(qi) : "r"(p), "r"(prev), "r"(delta) : "memory");
#endif
#ifdef TARGET_PC
                {
                    EeReg o0 = {{0}};
                    EeReg o1 = EE_REG(qi);
                    o0 = o1;
                    EE_OUT(q, o0);
                }
#else
                __asm__("mtc1 %1, %0" : "=f"(q) : "r"(qi));
#endif
                if (q < f4) {
                    float s = f3 * q;
#ifdef TARGET_PC
                    {
                        EeReg o0 = EE_REG(prev);
                        EeReg o1 = EE_REG(delta);
                        EeReg o2 = EE_REG((float)(s));
                        EeReg o3 = EE_REG(p);
                        EeReg r8 = {{0}};
                        vu0_load(7, EE_ADDR(o0, 0x0));
                        vu0_load(5, EE_ADDR(o1, 0x0));
                        r8 = o2;
                        vu0_qmtc2(6, r8);
                        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
                        vu0_add(&VF(7), VU0_XYZ, VF(7), VF(5));
                        vu0_store(EE_ADDR(o3, 0x0), 7);
                    }
#else
                    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                         "lqc2 vf5, 0x0(%1)\n"
                                         "mfc1 $8, %2\n"
                                         "qmtc2.ni $8, vf6\n"
                                         "vmulx.xyz vf5, vf5, vf6x\n"
                                         "vadd.xyz vf7, vf7, vf5\n"
                                         "sqc2 vf7, 0x0(%3)\n"
                                         : : "r"(prev), "r"(delta), "f"(s), "r"(p) : "$8", "memory");
#endif
                }
            }
            prev = p;
        } while (--c != -1);
        strand++;
    } while (--r != -1);
}

/* Horse cloth update: builds three anchor matrices (layout +0x158 plus 0x5C0, 0x580 and 0x40, rotated about X) and
   their inverses with three parameters, then runs getClothDynamics for every cloth in the list at +0x178 (stride
   0x90): the first two with horseFrontStripClothCallBack and the anchor data, the rest with horseStripClothCallBack. */
void nico_execHorseCloth(int unused, int a1, float f23, float f22)
{
    HorseClothColliders L __attribute__((aligned(16)));
    ObjLayout *lay;
    ClothWork *cl;
    Cloth *p;
    int n;
    int i;

    lay = GetLayoutClass(PS2_IMPLICIT(unused));
    iosTransMatrixF(L.anchors[0].matrix, ((PU *)&lay->matrices)->p + 0x5C0, 0.0f, 0x1.47ae1p-5f, 0x1.999998p-5f);
    iosMulRotMatrixXInt16(L.anchors[0].matrix, L.anchors[0].matrix, 0xB00);
    vu0_invert(L.anchors[0].inverse, L.anchors[0].matrix);
    L.radiusSq[0] = 0x1.47ae1p-5f;
    iosTransMatrixF(L.anchors[1].matrix, ((PU *)&lay->matrices)->p + 0x580, 0.0f, -0x1.47ae1p-4f, 0.0f);
    iosMulRotMatrixXInt16(L.anchors[1].matrix, L.anchors[1].matrix, 0xF00);
    vu0_invert(L.anchors[1].inverse, L.anchors[1].matrix);
    L.radiusSq[1] = 0x1.8c7e26p-5f;
    iosTransMatrixF(L.anchors[2].matrix, ((PU *)&lay->matrices)->p + 0x40, 0.0f, 0x1.d70a3cp-3f, 0.0f);
    iosMulRotMatrixXInt16(L.anchors[2].matrix, L.anchors[2].matrix, -0xC00);
    vu0_invert(L.anchors[2].inverse, L.anchors[2].matrix);
    L.radiusSq[2] = 0x1.be0deap-4f;
    cl = (ClothWork *)((PU *)&lay->clothWork)->p;
    n = cl->count;
    p = cl->cloths;
    i = 0;
    if (n > 0) {
        do {
            int t = i < 2;
            i++;
            if (t) {
                getClothDynamics(p, lay, f23, f22, a1, (void *)horseFrontStripClothCallBack, &L);
            } else {
                getClothDynamics(p, lay, f23, f22, a1, (void *)horseStripClothCallBack, 0);
            }
            p++;
        } while (i < n);
    }
}

#ifdef TARGET_PC
#define COLLIDE(p, col)                                           \
    do {                                                          \
        MUL_MAT4(tmp, p, (col)->inverse);                         \
        if ((col)->end < tmp[2] && tmp[2] < 0.0f) {               \
            float d;                                              \
            { EeReg o0 = {{0}}; \
        EeReg o1 = EE_REG(tmp); \
        EeReg r2 = {{0}}; \
        vu0_load(7, EE_ADDR(o1, 0x0)); \
        vu0_mul(&VF(7), VU0_X | VU0_Y, VF(7), VF(7)); \
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1)); \
        r2 = vu0_qmfc2(7); \
        o0 = r2; \
        EE_OUT(d, o0); };                     \
            if (d < (col)->radiusSq) {                            \
                float s = (col)->radiusSq / d;                    \
                { EeReg o0 = {{0}}; \
        EeReg o1 = EE_REG((float)(s)); \
        o0.f[0] = __builtin_sqrtf(__builtin_fabsf(o1.f[0])); \
        EE_OUT(s, o0); };      \
                { EeReg o0 = EE_REG(tmp); \
        EeReg o1 = EE_REG((float)(s)); \
        EeReg r8 = {{0}}; \
        vu0_load(5, EE_ADDR(o0, 0x0)); \
        r8 = o1; \
        vu0_qmtc2(6, r8); \
        vu0_mul(&VF(5), VU0_X | VU0_Y, VF(5), vu0_bc(VF(6), 0)); \
        vu0_store(EE_ADDR(o0, 0x0), 5); };       \
                MUL_MAT4(p, tmp, (col)->matrix);                  \
            }                                                     \
        }                                                         \
    } while (0)
#else
#define COLLIDE(p, col)                                           \
    do {                                                          \
        MUL_MAT4(tmp, p, (col)->inverse);                         \
        if ((col)->end < tmp[2] && tmp[2] < 0.0f) {               \
            float d;                                              \
            __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"            \
                "vmul.xy vf7, vf7, vf7\n"                         \
                "vaddy.x vf7, vf7, vf7y\n"                        \
                "qmfc2.ni $2, vf7\n"                              \
                "mtc1 $2, %0\n"                                   \
                : "=f"(d) : "r"(tmp) : "$2");                     \
            if (d < (col)->radiusSq) {                            \
                float s = (col)->radiusSq / d;                    \
                __asm__("sqrt.s %0, %1" : "=f"(s) : "f"(s));      \
                __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"        \
                    "mfc1 $8, %1\n"                               \
                    "qmtc2.ni $8, vf6\n"                          \
                    "vmulx.xy vf5, vf5, vf6x\n"                   \
                    "sqc2 vf5, 0x0(%0)\n"                         \
                    : : "r"(tmp), "f"(s) : "$8", "memory");       \
                MUL_MAT4(p, tmp, (col)->matrix);                  \
            }                                                     \
        }                                                         \
    } while (0)
#endif

/* Cloth constraint pass for the Minotaur cloth: for each row, pushes each point out of the collision volumes
   (COLLIDE), then pulls it back toward the previous point through VU0 inline asm. */
static void minotaurClothCallBack(Cloth *cloth, int unused, ClothColliders *body)
{
    ClothDef *desc = cloth->def;
    ClothStrand *strand = cloth->strands;
    int r = desc->count;
    float *params = desc->param;
    int cols = desc->n;
    float f3 = params[1];
    float f4 = params[2];
    float tmp[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));

    while (r-- != 0) {
        float *prev = strand->pts->f;
        int c = cols - 1;

        if (c-- != 0) {
            do {
                float *p = prev + 4;
                ClothCollider *col;
                int k = body->count;

                col = body->colliders;
                while (k-- != 0) {
                    COLLIDE(p, col);
                    col++;
                }
                {
                    float q;

#ifdef TARGET_PC
                    {
                        EeReg o0 = {{0}};
                        EeReg o1 = EE_REG(p);
                        EeReg o2 = EE_REG(prev);
                        EeReg o3 = EE_REG(delta);
                        EeReg r2 = {{0}};
                        vu0_load(5, EE_ADDR(o1, 0x0));
                        vu0_load(6, EE_ADDR(o2, 0x0));
                        vu0_sub(&VF(8), VU0_XYZW, VF(5), VF(6));
                        vu0_mul(&VF(7), VU0_XYZ, VF(8), VF(8));
                        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
                        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
                        vu0_rsqrtq(VF(0).f[3], VF(7).f[0]);
                        vu0_store(EE_ADDR(o3, 0x0), 8);
                        r2 = vu0_cfc2q();
                        o0 = r2;
                        EE_OUT(q, o0);
                    }
#else
                    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                         "lqc2 vf6, 0x0(%2)\n"
                                         "vsub.xyzw vf8, vf5, vf6\n"
                                         "vmul.xyz vf7, vf8, vf8\n"
                                         "vaddy.x vf7, vf7, vf7y\n"
                                         "vaddz.x vf7, vf7, vf7z\n"
                                         "vrsqrt Q, vf0w, vf7x\n"
                                         "sqc2 vf8, 0x0(%3)\n"
                                         "vwaitq\n"
                                         "cfc2.ni $2, $vi22\n"
                                         "mtc1 $2, %0\n"
                                         : "=f"(q) : "r"(p), "r"(prev), "r"(delta) : "$2", "memory");
#endif
                    if (q < f4) {
                        float s = f3 * q;

#ifdef TARGET_PC
                        {
                            EeReg o0 = EE_REG(p);
                            EeReg o1 = EE_REG(prev);
                            EeReg o2 = EE_REG(delta);
                            EeReg o3 = EE_REG((float)(s));
                            EeReg r8 = {{0}};
                            vu0_load(7, EE_ADDR(o1, 0x0));
                            vu0_load(5, EE_ADDR(o2, 0x0));
                            r8 = o3;
                            vu0_qmtc2(6, r8);
                            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
                            vu0_add(&VF(7), VU0_XYZ, VF(7), VF(5));
                            vu0_store(EE_ADDR(o0, 0x0), 7);
                        }
#else
                        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                                             "lqc2 vf5, 0x0(%2)\n"
                                             "mfc1 $8, %3\n"
                                             "qmtc2.ni $8, vf6\n"
                                             "vmulx.xyz vf5, vf5, vf6x\n"
                                             "vadd.xyz vf7, vf7, vf5\n"
                                             "sqc2 vf7, 0x0(%0)\n"
                                             : : "r"(p), "r"(prev), "r"(delta), "f"(s) : "$8", "memory");
#endif
                    }
                }
                prev = p;
            } while (c-- != 0);
        }
        strand++;
    }
}

/* Sibling of nico_execMinotaurA_Cloth with different anchor offsets (layout +0x158 directly, then +0x280), offsets
   scaled by 3.0 / -1.1 and -1.67, and size parameters -5 / 36 and -5 / 49. */
void nico_execMinotaurC_Cloth(int unused, int a1, float f25, float f24)
{
    ClothColliders L __attribute__((aligned(16)));
    ObjLayout *lay;
    float f20;
    float nz;
    float z;
    ClothWork *cl;
    Cloth *p;
    char *m;
    float h;
    int n;

    lay = GetLayoutClass(PS2_IMPLICIT(unused));
    L.count = 2;
    z = 0.0f;
    nz = -z;
    f20 = ((PU *)(lay->scale))->f;
    m = (char *)L.colliders[0].matrix;
    iosTransMatrixF(L.colliders[0].matrix, ((PU *)&lay->matrices)->p, f20 * nz, f20 * -1.1f, f20 * 3.0f);
    iosMulRotMatrixYInt16(L.colliders[0].matrix, L.colliders[0].matrix, 0);
    iosMulRotMatrixXInt16(L.colliders[0].matrix, L.colliders[0].matrix, 0);
    vu0_invert(L.colliders[0].inverse, (float *)m);
    L.colliders[0].end = f20 * -5.0f;
    L.colliders[0].radiusSq = f20 * 36.0f * f20 * 0.25f;
    h = ((PU *)(lay->scale))->f;
    m = (char *)L.colliders[1].matrix;
    iosTransMatrixF(L.colliders[1].matrix, ((PU *)&lay->matrices)->p + 0x280, h * nz, h * -1.67f, 2.0f * h);
    iosMulRotMatrixYInt16(L.colliders[1].matrix, L.colliders[1].matrix, 0);
    iosMulRotMatrixXInt16(L.colliders[1].matrix, L.colliders[1].matrix, 0xE38);
    vu0_invert(L.colliders[1].inverse, (float *)m);
    L.colliders[1].end = h * -5.0f;
    L.colliders[1].radiusSq = h * 49.0f * h * 0.25f;
    cl = (ClothWork *)((PU *)&lay->clothWork)->p;
    n = cl->count;
    p = cl->cloths;
    if (n > 0) {
        int i = n;
        do {
            getClothDynamics(p, lay, f25, f24, a1, (p->def->type != 0) ? 0 : (void *)minotaurClothCallBack, &L);
            p++;
        } while (--i != 0);
    }
}

/* Minotaur A cloth update: for two cloth anchor matrices (layout +0x158 plus 0x240 / 0x280, scaled by the layout
   size at +0x90, the second rotated 0xE38 about X) builds the matrix with iosTransMatrixF and the two rotate calls,
   inverts it into the next slot, stores two size-scaled parameters beside each, then runs getClothDynamics for
   every cloth in the list at +0x178 (stride 0x90), passing minotaurClothCallBack unless the first entry's flag is
   nonzero.
   The matrices and the int 2 sit in one frame struct. */
void nico_execMinotaurA_Cloth(int unused, int a1, float f25, float f24)
{
    ClothColliders L __attribute__((aligned(16)));
    ObjLayout *lay;
    float f20;
    float nz;
    float z;
    ClothWork *cl;
    Cloth *p;
    char *m;
    float h;
    int n;

    lay = GetLayoutClass(PS2_IMPLICIT(unused));
    L.count = 2;
    z = 0.0f;
    nz = -z;
    f20 = ((PU *)(lay->scale))->f;
    m = (char *)L.colliders[0].matrix;
    iosTransMatrixF(L.colliders[0].matrix, ((PU *)&lay->matrices)->p + 0x240, f20 * nz, f20 * z, 2.0f * f20);
    iosMulRotMatrixYInt16(L.colliders[0].matrix, L.colliders[0].matrix, 0);
    iosMulRotMatrixXInt16(L.colliders[0].matrix, L.colliders[0].matrix, 0);
    vu0_invert(L.colliders[0].inverse, (float *)m);
    L.colliders[0].end = f20 * -6.0f;
    L.colliders[0].radiusSq = f20 * 20.25f * f20 * 0.25f;
    h = ((PU *)(lay->scale))->f;
    m = (char *)L.colliders[1].matrix;
    iosTransMatrixF(L.colliders[1].matrix, ((PU *)&lay->matrices)->p + 0x280, h * nz, h * -0.6f, h * 1.8f);
    iosMulRotMatrixYInt16(L.colliders[1].matrix, L.colliders[1].matrix, 0);
    iosMulRotMatrixXInt16(L.colliders[1].matrix, L.colliders[1].matrix, 0xE38);
    vu0_invert(L.colliders[1].inverse, (float *)m);
    L.colliders[1].end = h * -6.0f;
    L.colliders[1].radiusSq = h * 31.36f * h * 0.25f;
    cl = (ClothWork *)((PU *)&lay->clothWork)->p;
    n = cl->count;
    p = cl->cloths;
    if (n > 0) {
        int i = n;
        do {
            getClothDynamics(p, lay, f25, f24, a1, (p->def->type != 0) ? 0 : (void *)minotaurClothCallBack, &L);
            p++;
        } while (--i != 0);
    }
}

static inline void collide(float *p, ClothCollider *col, float *tmp)
{
    vu0_apply(tmp, col->inverse, p);
    if (col->end < tmp[2] && tmp[2] < 0.0f) {
        float d;

#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(tmp);
            EeReg r2 = {{0}};
            vu0_load(7, EE_ADDR(o1, 0x0));
            vu0_mul(&VF(7), VU0_X | VU0_Y, VF(7), VF(7));
            vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
            r2 = vu0_qmfc2(7);
            o0 = r2;
            EE_OUT(d, o0);
        }
#else
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xy vf7, vf7, vf7\n"
                             "vaddy.x vf7, vf7, vf7y\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0\n"
                             : "=f"(d) : "r"(tmp) : "$2");
#endif
        if (d < col->radiusSq) {
            float s = col->radiusSq / d;

            s = vu0_sqrt(s);
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(tmp);
                EeReg o1 = EE_REG((float)(s));
                EeReg r8 = {{0}};
                vu0_load(5, EE_ADDR(o0, 0x0));
                r8 = o1;
                vu0_qmtc2(6, r8);
                vu0_mul(&VF(5), VU0_X | VU0_Y, VF(5), vu0_bc(VF(6), 0));
                vu0_store(EE_ADDR(o0, 0x0), 5);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "mfc1 $8, %1\n"
                                 "qmtc2.ni $8, vf6\n"
                                 "vmulx.xy vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(tmp), "f"(s) : "$8", "memory");
#endif
            vu0_apply(p, col->matrix, tmp);
        }
    }
}

/* Cloth constraint pass for the Guard A cloth: pulls each point toward the previous one, pushes it out of the
   collision volumes, then pulls it back again. */
static void guardAClothCallBack(Cloth *cloth, int unused, ClothColliders *body)
{
    ClothDef *desc = cloth->def;
    ClothStrand *strand = cloth->strands;
    register int r REGPIN("$11") = desc->count;
    float *params = desc->param;
    int cols = desc->n;
    float f3 = params[1];
    float f4 = params[2];
    int c, k;
    float d1[4] __attribute__((aligned(16)));
    float d2[4] __attribute__((aligned(16)));

    while (r-- != 0) {
        register float *prev REGPIN("$9") = strand->pts->f;

        c = cols - 1;
        while (c-- != 0) {
            float *p = prev + 4;
            ClothCollider *col;

            {
                float q;

#ifdef TARGET_PC
                {
                    EeReg o0 = {{0}};
                    EeReg o1 = EE_REG(p);
                    EeReg o2 = EE_REG(prev);
                    EeReg o3 = EE_REG(d1);
                    EeReg r2 = {{0}};
                    vu0_load(5, EE_ADDR(o1, 0x0));
                    vu0_load(6, EE_ADDR(o2, 0x0));
                    vu0_sub(&VF(8), VU0_XYZW, VF(5), VF(6));
                    vu0_mul(&VF(7), VU0_XYZ, VF(8), VF(8));
                    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
                    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
                    vu0_rsqrtq(VF(0).f[3], VF(7).f[0]);
                    vu0_store(EE_ADDR(o3, 0x0), 8);
                    r2 = vu0_cfc2q();
                    o0 = r2;
                    EE_OUT(q, o0);
                }
#else
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf8, vf5, vf6\n"
                                     "vmul.xyz vf7, vf8, vf8\n"
                                     "vaddy.x vf7, vf7, vf7y\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     "vrsqrt Q, vf0w, vf7x\n"
                                     "sqc2 vf8, 0x0(%3)\n"
                                     "vwaitq\n"
                                     "cfc2.ni $2, $vi22\n"
                                     "mtc1 $2, %0\n"
                                     : "=f"(q) : "r"(p), "r"(prev), "r"(d1) : "$2", "memory");
#endif
                if (q < f4) {
                    float s = f3 * q;

#ifdef TARGET_PC
                    {
                        EeReg o0 = EE_REG(p);
                        EeReg o1 = EE_REG(prev);
                        EeReg o2 = EE_REG(d1);
                        EeReg o3 = EE_REG((float)(s));
                        EeReg r8 = {{0}};
                        vu0_load(7, EE_ADDR(o1, 0x0));
                        vu0_load(5, EE_ADDR(o2, 0x0));
                        r8 = o3;
                        vu0_qmtc2(6, r8);
                        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
                        vu0_add(&VF(7), VU0_XYZ, VF(7), VF(5));
                        vu0_store(EE_ADDR(o0, 0x0), 7);
                    }
#else
                    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                                         "lqc2 vf5, 0x0(%2)\n"
                                         "mfc1 $8, %3\n"
                                         "qmtc2.ni $8, vf6\n"
                                         "vmulx.xyz vf5, vf5, vf6x\n"
                                         "vadd.xyz vf7, vf7, vf5\n"
                                         "sqc2 vf7, 0x0(%0)\n"
                                         : : "r"(p), "r"(prev), "r"(d1), "f"(s) : "$8", "memory");
#endif
                }
            }
            k = body->count;
            col = body->colliders;
            while (k-- != 0) {
                collide(p, col, d2);
                col++;
            }
            {
                float q;

#ifdef TARGET_PC
                {
                    EeReg o0 = {{0}};
                    EeReg o1 = EE_REG(p);
                    EeReg o2 = EE_REG(prev);
                    EeReg o3 = EE_REG(d2);
                    EeReg r2 = {{0}};
                    vu0_load(5, EE_ADDR(o1, 0x0));
                    vu0_load(6, EE_ADDR(o2, 0x0));
                    vu0_sub(&VF(8), VU0_XYZW, VF(5), VF(6));
                    vu0_mul(&VF(7), VU0_XYZ, VF(8), VF(8));
                    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
                    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
                    vu0_rsqrtq(VF(0).f[3], VF(7).f[0]);
                    vu0_store(EE_ADDR(o3, 0x0), 8);
                    r2 = vu0_cfc2q();
                    o0 = r2;
                    EE_OUT(q, o0);
                }
#else
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf8, vf5, vf6\n"
                                     "vmul.xyz vf7, vf8, vf8\n"
                                     "vaddy.x vf7, vf7, vf7y\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     "vrsqrt Q, vf0w, vf7x\n"
                                     "sqc2 vf8, 0x0(%3)\n"
                                     "vwaitq\n"
                                     "cfc2.ni $2, $vi22\n"
                                     "mtc1 $2, %0\n"
                                     : "=f"(q) : "r"(p), "r"(prev), "r"(d2) : "$2", "memory");
#endif
                if (q < f4) {
                    float s = f3 * q;

#ifdef TARGET_PC
                    {
                        EeReg o0 = EE_REG(p);
                        EeReg o1 = EE_REG(prev);
                        EeReg o2 = EE_REG(d2);
                        EeReg o3 = EE_REG((float)(s));
                        EeReg r8 = {{0}};
                        vu0_load(7, EE_ADDR(o1, 0x0));
                        vu0_load(5, EE_ADDR(o2, 0x0));
                        r8 = o3;
                        vu0_qmtc2(6, r8);
                        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
                        vu0_add(&VF(7), VU0_XYZ, VF(7), VF(5));
                        vu0_store(EE_ADDR(o0, 0x0), 7);
                    }
#else
                    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                                         "lqc2 vf5, 0x0(%2)\n"
                                         "mfc1 $8, %3\n"
                                         "qmtc2.ni $8, vf6\n"
                                         "vmulx.xyz vf5, vf5, vf6x\n"
                                         "vadd.xyz vf7, vf7, vf5\n"
                                         "sqc2 vf7, 0x0(%0)\n"
                                         : : "r"(p), "r"(prev), "r"(d2), "f"(s) : "$8", "memory");
#endif
                }
            }
            prev = p;
        }
        strand++;
    }
}

/* Runs the Guard A cloth: when the layout has a geometry object, builds two collision frames (and inverses) from its
   bones at 0x300 and 0x280, scaled by its size, then steps every cloth strip with getClothDynamics. The geometry
   layout and strip pointer are pinned to $s1, as in the Original. */
void nico_execGuardACloth(int unused, int a1, float f24, float f23)
{
    ClothColliders L __attribute__((aligned(16)));
    ObjLayout *lay;
    register ObjLayout *g REGPIN("$17");
    float f20;
    float f21;
    ClothWork *cl;
    char *m;
    float h;
    register Cloth *p REGPIN("$17");
    int n;

    lay = GetLayoutClass(PS2_IMPLICIT(unused));
    L.count = -1;
    if (lay->hasParent != 0) {
        int geo = GetGeometryPointerObject(lay->parentPoint);
        if (geo != 0) {
            g = GetLayoutClass(geo);
            L.count = 2;
            f20 = ((PU *)(g->scale))->f;
            m = (char *)L.colliders[0].matrix;
            {
                float y = f20 * 0.088f;
                iosTransMatrixF(L.colliders[0].matrix, ((PU *)&g->matrices)->p + 0x300, f20 * 0.149999997f, y,
                                f20 * 0.036f);
            }
            iosMulRotMatrixYInt16(L.colliders[0].matrix, L.colliders[0].matrix, 0x4000);
            iosMulRotMatrixXInt16(L.colliders[0].matrix, L.colliders[0].matrix, 0);
            vu0_invert(L.colliders[0].inverse, (float *)m);
            L.colliders[0].end = f20 * -0.29999998211860657f;
            L.colliders[0].radiusSq = f20 * 0.089999995f * f20 * 0.25f;
            h = ((PU *)(g->scale))->f;
            m = (char *)L.colliders[1].matrix;
            f21 = h * 0.25f;
            iosTransMatrixF(L.colliders[1].matrix, ((PU *)&g->matrices)->p + 0x280, f21, h * 0.12f,
                            h * -0.17999999225139618f);
            iosMulRotMatrixYInt16(L.colliders[1].matrix, L.colliders[1].matrix, 0x4000);
            iosMulRotMatrixXInt16(L.colliders[1].matrix, L.colliders[1].matrix, 0);
            vu0_invert(L.colliders[1].inverse, (float *)m);
            L.colliders[1].end = h * -0.5f;
            L.colliders[1].radiusSq = f21 * h * 0.25f;
        }
    }
    if (L.count >= 0) {
        cl = (ClothWork *)((PU *)&lay->clothWork)->p;
        n = cl->count;
        p = cl->cloths;
        if (n > 0) {
            int i = n;
            do {
                getClothDynamics(p, lay, f24, f23, a1, (void *)guardAClothCallBack, &L);
                p++;
            } while (--i != 0);
        }
    }
}

void nico_setHorseBridleType(void *obj, int type)
{
    ObjLayout *layout;
    const unsigned char *t;
    ClothWork *work;
    Cloth *cloth;
    int n;
    int i;

    layout = GetLayoutClass(obj);
    i = type * 4;
    t = &RO_0017D4F0[0][0] + i;
    work = layout->clothWork;
    n = work->count;
    cloth = work->cloths;
    for (i = 0; i < n; i++) {
        SetClothSingleFixedChainLeafFixNodeOffset(cloth, *t++);
        cloth++;
        SetClothWorkDispFlag(work, i, RO_0017D500[i]);
    }
}

void nico_setHorseBridleTerminalParentPoint(void *obj, void *target, int node, Vec4 *pos, float ofs)
{
    GeometryPointer pointer[2];
    Vec4 p;
    GeometryPointer *first, *second;
    ClothWork *list;
    Cloth *chain;
    int i, count;

    p.q = pos->q;
    p.v.x = pos->v.x - ofs;
    SetGeometryPointerNodePosState(&pointer[0], target, node, IdentityQuaternion, &p);
    p.v.x = pos->v.x + ofs;
    SetGeometryPointerNodePosState(&pointer[1], target, node, IdentityQuaternion, &p);
    first = &pointer[0];
    second = &pointer[1];
    list = GetLayoutClass(obj)->clothWork;
    count = list->count;
    chain = list->cloths;
    for (i = 0; i < count; i++, chain++)
        SetClothSingleFixedChainLeafFixGeometryPointer(chain, (i & 1) ? first : second);
    ParentLayoutObj(obj, &pointer[0]);
}

void nico_setHorseBridleTerminalParentPointIndep(void *obj, void *target, int node0, void *pos0, int node1,
                                                 void *pos1)
{
    GeometryPointer pointer[2];
    GeometryPointer *first, *second;
    ClothWork *list;
    Cloth *chain;
    int i, count;

    SetGeometryPointerNodePosState(&pointer[0], target, node0, IdentityQuaternion, pos0);
    SetGeometryPointerNodePosState(&pointer[1], target, node1, IdentityQuaternion, pos1);
    first = &pointer[0];
    second = &pointer[1];
    list = GetLayoutClass(obj)->clothWork;
    count = list->count;
    chain = list->cloths;
    for (i = 0; i < count; i++, chain++)
        SetClothSingleFixedChainLeafFixGeometryPointer(chain, (i & 1) ? first : second);
    ParentLayoutObj(obj, &pointer[0]);
}

/* Horse bridle cloth step: builds the bridle matrix (translate 0.23 up the bone at layout+0x158, rotate -0x800
   about X), inverts it with one VU0 block, then steps every cloth strip with getClothDynamics and bridleClothCallBack,
   alternating side sign per strip. The matrices and params share one stack block, passed as the last argument. */
void nico_execHorseBriddle(int arg0, int arg1, float f0, float f1)
{
    struct {
        float mat[16];
        float inv[16];
        float params[4];
    } w __attribute__((aligned(16)));
    ObjLayout *lay = GetLayoutClass(PS2_IMPLICIT(arg0));
    ClothWork *list;
    Cloth *cloth;
    int i;
    int n;

    iosTransMatrixF(w.mat, (void *)((int)lay->matrices + 0x40), 0.0f, 0.23f, 0.0f);
    iosMulRotMatrixXInt16(w.mat, w.mat, -0x800);
    vu0_invert(w.inv, w.mat);
    list = lay->clothWork;
    cloth = list->cloths;
    n = list->count;
    for (i = 0; i < n; ) {
        if (!(i & 1)) {
            w.params[0] = -0.01f;
            *(int *)&w.params[2] = -1;
            w.params[1] = -0.6f;
        } else {
            w.params[0] = 0.01f;
            *(int *)&w.params[2] = 1;
            w.params[1] = -0.6f;
        }
        i++;
        getClothDynamics(cloth, lay, f0, f1, arg1, (void *)bridleClothCallBack, &w);
        cloth++;
    }
}

void nico_initHorseBriddle(void *obj)
{
    nico_resetHorseBridleTerminalParentPoint(obj);
}
