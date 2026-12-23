/* MANAGER character sub geometries: option node and addition motions posed onto a character, their skeleton
 * passes, and the gaze additions. */
#include "vu0.h"
#include "manager/character_subgeometry.h"

typedef float Vec[4] __attribute__((aligned(16)));
typedef float Mtx[4][4] __attribute__((aligned(16)));
typedef struct {
    char x0[0xC];
    int size;
} DldType;
typedef struct {
    char x0[8];
    DldType *type;
    char xC[4];
    char *data;
} DldTable;

extern int DldSysUndefSymbol;
extern int _BlendMotionDef;
extern Vec4 All1Vector, IdentityQuaternion, XUnitVector, YUnitVector, ZUnitVector, ZUnitVectorInv, ZeroPoint;

extern int GetMotionVersion(void *);
extern int GetMotionNbOptionNodes(void *);
extern int GetMotionOptionNodePhysicalId(void *, int);
extern void GetMotionOptionNodeIntFrame(void *, void *, void *, void *, int, int);
extern void GetMotionOptionNodeFloatFrame(void *, void *, void *, void *, int, float);
extern int GetMotionNodeIntFrameDirectResource(Vec4 *, char *, int, int);
extern int GetMotionRootIntFrame(void *, void *, int);
extern void GetMotionRootInfo(void *, void *, void *, float, float, float);
extern int GetMotionResourceRotAngle(int);
extern void GetMotionIntFrame(void *, void *, int, int);
extern void GetMotionFloatFrame(void *, void *, void *, float);
extern void GetMotionMatrix(void *, void *, void *, void *, void *, void *);
extern void GetMultiLocalizeMatrix(void *, void *, int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void MultiGlobalQuaternionToRootSkeleton(void *, void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern float iosGetACosfExact(float);
extern float iosGetATan2fExact(float, float);
extern void iosCopyMatrix(void *, void *);
extern void iosUnitCurrentMatrix(void);
extern void iosPushCurrentMatrix(void);
extern void iosPopCurrentMatrix(void);
extern void iosTransCurrentMatrix(float *);
extern void iosMulCurrentMatrixR(float *);
extern void iosGetCurrentMatrix(float *);

static int func_0004B668(Matrix *mats, char *dirty, Skeleton *tree, int i, Matrix *from, Matrix *to);

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol)
               ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size
               : 0;
}

static inline int *dldObj(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != (int *)DldSysUndefSymbol) ? t : 0;
}

static inline void zero(Vec4 *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v) : "memory");
}

/* Two asm blocks: the Original shares the stores between two branches. */
static inline void quatToMatrix(void *m, void *q)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         :
                         : "r"(q));
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         :
                         : "r"(m)
                         : "memory");
}

static inline void quatMatrix(Matrix *m, void *q)
{
    quatToMatrix(m, q);
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&m->row[3]) : "memory");
}

static inline void mul3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void lerp3(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static inline void lerp4(void *out, void *a, void *b, float t)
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
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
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

static inline void blendQuaternion(void *out, void *a, void *b, float t)
{
    Vec4 tmp;
    union {
        float f;
        int i;
    } dot;

    tmp.q = ((Vec4 *)b)->q;
    dot.f = dot4(a, &tmp);
    if (dot.i < 0)
        vu0_scale4(&tmp, &tmp, -1.0f);
    lerp4(out, a, &tmp, t);
}

static inline void normalize4(void *out, void *in)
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
                         : "r"(out), "r"(in)
                         : "memory");
}

static inline void conjugate(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in)
                         : "memory");
}

static inline void zeroQuad(Vec4 *v)
{
    __asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(v) : "memory");
}

#define VU_INVERSE_MATRIX(dst, src)                        \
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"           \
                         "vsubw.x vf25, vf0, vf0w\n"       \
                         "vmulx.xyz vf28, vf24, vf25x\n"   \
                         "vsub.w vf28, vf28, vf28\n"       \
                         "lq $8, 0x0(%1)\n"                \
                         "lq $9, 0x10(%1)\n"               \
                         "lq $10, 0x20(%1)\n"              \
                         "qmfc2 $11, vf0\n"                \
                         "pextlw $12, $9, $8\n"            \
                         "pextuw $13, $9, $8\n"            \
                         "pextlw $14, $11, $10\n"          \
                         "pextuw $15, $11, $10\n"          \
                         "pcpyld $8, $14, $12\n"           \
                         "pcpyud $9, $12, $14\n"           \
                         "pcpyld $10, $15, $13\n"          \
                         "pcpyud $11, $13, $15\n"          \
                         "qmtc2 $8, vf24\n"                \
                         "qmtc2 $9, vf25\n"                \
                         "qmtc2 $10, vf26\n"               \
                         "vmulax.xyzw ACC, vf24, vf28x\n"  \
                         "vmadday.xyzw ACC, vf25, vf28y\n" \
                         "vmaddaz.xyzw ACC, vf26, vf28z\n" \
                         "vmaddw.xyzw vf29, vf0, vf28w\n"  \
                         "vsub.w vf29, vf29, vf29\n"       \
                         "vadd.w vf29, vf29, vf0\n"        \
                         "sqc2 vf24, 0x0(%0)\n"            \
                         "sqc2 vf25, 0x10(%0)\n"           \
                         "sqc2 vf26, 0x20(%0)\n"           \
                         "sqc2 vf29, 0x30(%0)\n"           \
                         :                                 \
                         : "r"(dst), "r"(src)              \
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory")

#define MUL4(m, a, d)                                      \
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"            \
                         "lqc2 vf15, 0x10(%1)\n"           \
                         "lqc2 vf16, 0x20(%1)\n"           \
                         "lqc2 vf17, 0x30(%1)\n"           \
                         "lqc2 vf24, 0x0(%0)\n"            \
                         "lqc2 vf25, 0x10(%0)\n"           \
                         "lqc2 vf26, 0x20(%0)\n"           \
                         "lqc2 vf27, 0x30(%0)\n"           \
                         "vmulax.xyzw ACC, vf14, vf24x\n"  \
                         "vmadday.xyzw ACC, vf15, vf24y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf24z\n" \
                         "vmaddw.xyzw vf24, vf17, vf24w\n" \
                         "vmulax.xyzw ACC, vf14, vf25x\n"  \
                         "vmadday.xyzw ACC, vf15, vf25y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf25z\n" \
                         "vmaddw.xyzw vf25, vf17, vf25w\n" \
                         "vmulax.xyzw ACC, vf14, vf26x\n"  \
                         "vmadday.xyzw ACC, vf15, vf26y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf26z\n" \
                         "vmaddw.xyzw vf26, vf17, vf26w\n" \
                         "vmulax.xyzw ACC, vf14, vf27x\n"  \
                         "vmadday.xyzw ACC, vf15, vf27y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf27z\n" \
                         "vmaddw.xyzw vf27, vf17, vf27w\n" \
                         "sqc2 vf24, 0x0(%2)\n"            \
                         "sqc2 vf25, 0x10(%2)\n"           \
                         "sqc2 vf26, 0x20(%2)\n"           \
                         "sqc2 vf27, 0x30(%2)\n"           \
                         :                                 \
                         : "r"(m), "r"(a), "r"(d)          \
                         : "memory")

/* quatToMatrix in one asm block. */
static inline void quatToMatrixOne(void *m, void *q)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         :
                         : "r"(q), "r"(m));
}

static inline void placementMatrix(void *m, void *q, void *position)
{
    quatToMatrixOne(m, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(position)
                         : "memory");
}

static inline void localDirZ(void *out, void *q)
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

/* quatToMatrix plus a zero translation row. */
static inline void quat2mtx(Vec *m, float *q)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
        "lqc2 vf11, 0x0(%0)\n"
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
        "sqc2 vf14, 0x0(%1)\n"
        "sqc2 vf15, 0x10(%1)\n"
        "sqc2 vf16, 0x20(%1)\n"
        : : "r"(q), "r"(m));
    m += 3;
    __asm__ __volatile__("sqc2 vf0, 0(%0)" : : "r"(m) : "memory");
}

#define XFORM(v, m, d)                                          \
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"                  \
                         "lqc2 vf14, 0x0(%1)\n"                 \
                         "lqc2 vf15, 0x10(%1)\n"                \
                         "lqc2 vf16, 0x20(%1)\n"                \
                         "lqc2 vf17, 0x30(%1)\n"                \
                         "vmulax.xyzw ACC, vf14, vf8x\n"        \
                         "vmadday.xyzw ACC, vf15, vf8y\n"       \
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"       \
                         "vmaddw.xyzw vf10, vf17, vf8w\n"       \
                         "sqc2 vf10, 0x0(%2)\n"                 \
                         :                                      \
                         : "r"(v), "r"(m), "r"(d)               \
                         : "memory")

/* The Original computes element addresses as index offset + base. */
#define VEC_AT(arr, i) ((void *)((i) * 16 + (int)(arr)))
#define MTX_AT(arr, i) ((void *)((i) * 64 + (int)(arr)))

static inline void lerp4Out(Vec4 *out, Vec4 *a, Vec4 *b, float t)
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
                         : "r"(out), "r"(a), "r"(b), "f"(t), "r"(out)
                         : "$8", "memory");
}

static inline void quatInterp(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    Vec4 tmp;
    union {
        float f;
        int i;
    } d;

    Vec4 *tp = &tmp;

    tmp.q = b->q;
    d.f = dot4(a, tp);
    if (d.i < 0)
        vu0_scale4(&tmp, &tmp, -1.0f);
    lerp4Out(out, a, tp, t);
    normalize4(out, out);
}

/* Same as quatInterp, with the pointers copied in the Original's order. */
static inline void quatInterpTo(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    Vec4 tmp;
    union {
        float f;
        int i;
    } d;

    Vec4 *tp = &tmp;
    Vec4 *o = out;
    Vec4 *s = a;

    tmp.q = b->q;
    d.f = dot4(s, tp);
    if (d.i < 0)
        vu0_scale4(&tmp, &tmp, -1.0f);
    lerp4Out(o, s, tp, t);
    normalize4(o, o);
}

static inline float squareRoot(float v)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(v));
    return r;
}

#define CLAMP1(v) ((v) < -1.0f ? -1.0f : (1.0f < (v) ? 1.0f : (v)))

static inline int physId(Skeleton *options, void *motion, int node)
{
    int result = -1;
    if (options->x0 <= 0 || GetMotionVersion(motion) < 5) {
        if (node < GetMotionNbOptionNodes(motion))
            result = node;
    } else {
        result = GetMotionOptionNodePhysicalId(motion, node);
    }
    return result;
}

void AddCharacterClassOptionNodeSubGeometry(Vec4 *rot, Vec4 *pos, SubCharacter *chr, MotionReference *node,
                                            int index)
{
    Vec4 v[5];
    SubMotion *res = node->motion;
    if (res != 0) {
        Skeleton *options = chr->skeleton;
        char *motion = res->resource;
        int id = physId(options, motion, index);
        SubMotion *e;
        Vec4 *iq, *fv, *iv, *w;
        if (id < 0)
            return;
        e = dldElement(&res->source);
        if (e != 0) {
            char *m2 = e->resource;
            int id2 = physId(options, m2, index);
            if (id2 < 0)
                return;
            iq = &v[1];
            iv = &v[3];
            w = &v[4];
            GetMotionOptionNodeIntFrame(iq, iv, w, m2, id2, 0);
        } else {
            iq = &v[1];
            iv = &v[3];
            w = &v[4];
            GetMotionOptionNodeIntFrame(iq, iv, w, motion, id, 0);
        }
        fv = &v[2];
        GetMotionOptionNodeFloatFrame(&v[0], fv, w, motion, id, node->frame);
        vu0_sub3(fv, fv, iv);
        conjugate(iq, iq);
        vu0_quatMul(rot, rot, iq);
        vu0_add3(pos, pos, fv);
        vu0_quatMul(rot, rot, &v[0]);
    }
}

/* Turns each node of the branch at i toward its added bone direction, depth first. */
static void func_00048658(Vec *q, Vec *a, Vec *b, Skeleton *sk, Vec *rq, int i)
{
    Vec m[4];
    Mtx inv;
    Vec va;
    Vec vb;
    Vec dir;
    Vec yax;
    int sib;
    int child;
    BoneNode *n;
    float *qi;

    sib = ((BoneNode *)(i * 64 + (int)sk->nodes))->sibling;
    iosPushCurrentMatrix();
    n = (BoneNode *)(i * 64 + (int)sk->nodes);
    child = n->child;
    iosTransCurrentMatrix(n->offset.f);
    quat2mtx(m, VEC_AT(rq, i));
    iosMulCurrentMatrixR((float *)m);
    iosGetCurrentMatrix((float *)m);
    VU_INVERSE_MATRIX((float *)inv, (float *)m);
    vu0_apply(va, (float *)inv, VEC_AT(a, i));
    vu0_apply(vb, (float *)inv, VEC_AT(b, i));
    vu0_normalize3(va, va);
    if (child < 0) {
        *(s128 *)dir = ZUnitVector.q;
    } else {
        vu0_normalize3(dir, sk->nodes[child].offset.f);
    }
    qi = *(q + i);
    GetDifferencialQuaternionWithNoRegularize(qi, va, dir, &YUnitVector);
    localDirZ(yax, qi);
    GetQuaternionByAxisDirZY(qi, yax, vb);
    vu0_normalize4(qi);
    quat2mtx(m, qi);
    iosMulCurrentMatrixR((float *)m);
    if (child != -1) {
        func_00048658(q, a, b, sk, rq, child);
    }
    iosPopCurrentMatrix();
    if (sib != -1) {
        func_00048658(q, a, b, sk, rq, sib);
    }
}

static void func_00048A30(Skeleton *skel, Vec4 *rest, Vec4 *pose, float *pos, Vec4 *quats)
{
    int n = skel->count;
    Vec a[n];
    Vec b[n];
    int i;
    {
        Mtx m[n];
        Mtx *mm = m;
        GetMotionMatrix(m, 0, skel, pose, pos, &All1Vector);
        for (i = 0; i < n; i++) {
            static const Vec dflt = { 0.0f, 0.0f, 100.0f, 1.0f };
            const float *v;
            BoneNode *nd = MTX_AT(skel->nodes, i);
            if (nd->child >= 0) {
                v = skel->nodes[nd->child].offset.f;
            } else {
                v = dflt;
            }
            XFORM(v, MTX_AT(mm, i), VEC_AT(a, i));
            XFORM(&YUnitVector, MTX_AT(mm, i), VEC_AT(b, i));
        }
        GetMotionMatrix(m, 0, skel, rest, &ZeroPoint, &All1Vector);
        GetMultiLocalizeMatrix(m, m, n);
        for (i = 0; i < n; i++) {
            XFORM(VEC_AT(a, i), MTX_AT(m, i), VEC_AT(a, i));
            XFORM(VEC_AT(b, i), MTX_AT(m, i), VEC_AT(b, i));
        }
        GetMotionMatrix(m, 0, skel, quats, &ZeroPoint, &All1Vector);
        for (i = 0; i < n; i++) {
            XFORM(VEC_AT(a, i), MTX_AT(m, i), VEC_AT(a, i));
        }
        XFORM(VEC_AT(b, i), MTX_AT(m, i), VEC_AT(b, i));
        pos[3] = 1.0f;
    }
    iosUnitCurrentMatrix();
    iosTransCurrentMatrix(pos);
    func_00048658((Vec *)pose, a, b, skel, (Vec *)quats, 0);
}

static inline void rotateX(Vec4 *out, Vec4 *a, int rot)
{
    Vec4 r;

    SetQuaternionByAxisRotateVWithNoRegularize(&r, -(rot << 16) >> 16, &XUnitVector);
    vu0_quatMul(out, a, &r);
}

static inline void fixPose(void *pose, void *skeleton, int type)
{
    int rot = GetMotionResourceRotAngle(type);

    if (type != 0) {
        Vec4 q;

        zero(&q);
        rotateX(&q, &q, rot);
        MultiGlobalQuaternionToRootSkeleton(pose, &q, skeleton);
    }
}

/* The rest pose: from the source motion's resource when there is one, else from the motion's own. */
static void func_00048D48(void *root, unsigned int *h1, SubMotion *c1, unsigned int *h2, SubMotion *c2, void *sel,
                          int t)
{
    if (h1 != 0) {
        if (dldObj(h1)[2] == (int)&_BlendMotionDef)
            GetMotionFloatFrame(root, h1, sel, 0.0f);
        else
            GetMotionIntFrame(root, h1, 0, t);
        fixPose(root, sel, c1->x34);
    } else {
        if (dldObj(h2)[2] == (int)&_BlendMotionDef) {
            GetMotionFloatFrame(root, h2, sel, 0.0f);
        } else {
            GetMotionIntFrame(root, h2, 0, t);
        }
        fixPose(root, sel, c2->x34);
    }
}

static inline void copyVec(Vec4 *to, Vec4 *from) { to->q = from->q; }

static inline void fixPosition(Vec4 *position, int type)
{
    int rot = GetMotionResourceRotAngle(type);

    if (type != 0) {
        Vec4 q;
        Matrix m;

        zero(&q);
        rotateX(&q, &q, rot);
        quatMatrix(&m, &q);
        vu0_apply(position, &m, position);
    }
}

static inline void fixPositions(Vec4 *position, Vec4 *delta, int type)
{
    int rot = GetMotionResourceRotAngle(type);

    if (type != 0) {
        Vec4 q;
        Matrix m;

        zero(&q);
        rotateX(&q, &q, rot);
        quatMatrix(&m, &q);
        vu0_apply(position, &m, position);
        vu0_apply(delta, &m, delta);
    }
}

/* Leaves in pose what it adds to the rest pose. */
static inline void subtractPose(Skeleton *skeleton, Vec4 *rest, Vec4 *pose)
{
    int count = skeleton->count;
    int i;

    for (i = 0; i < count; i++) {
        Vec4 inverse;

        conjugate(&inverse, &rest[i]);
        vu0_quatMul(&pose[i], &inverse, &pose[i]);
    }
}

/* Adds a sub geometry's motion to a character: its root movement to position and delta, and its
 * pose to quats, both blended from the last ones and weighted. */
static int func_00048F90(Vec4 *position, Vec4 *delta, Vec4 *quats, MotionReference *reference,
                         Skeleton *skeleton, void *scale, void *rotation,
                         SubMotion *motion, SubMotion *source, Vec4 *lastMove, Vec4 *lastDelta,
                         Vec4 *lastPose, int adjust,
                         float rootScale, float weight, float blend)
{
    void *resource = motion != 0 ? motion->resource : 0;
    void *sourceResource = source != 0 ? source->resource : 0;
    Vec4 move;

    if (position != 0 || delta != 0 || adjust != 0) {
        {
            Vec4 moved;

            if (resource != 0) {
                Vec4 start;

                if (sourceResource != 0) {
                    GetMotionRootIntFrame(&start, sourceResource, 0);
                    fixPosition(&start, source->x34);
                } else {
                    GetMotionRootIntFrame(&start, resource, 0);
                    fixPosition(&start, motion->x34);
                }
                {
                    Vec4 now;

                    GetMotionRootInfo(&now, &moved, resource, reference->frame,
                                      reference->previousFrame, rootScale);
                    fixPositions(&now, &moved, motion->x34);
                    vu0_sub4(&move, &now, &start);
                }
            } else {
                zeroQuad(&move);
                zeroQuad(&moved);
            }
            if (blend < 1.0f) {
                lerp3(lastMove, &move, lastMove, blend);
                move.q = lastMove->q;
            } else {
                lastMove->q = move.q;
            }
            lastDelta->q = moved.q;
            if (weight < 1.0f) {
                vu0_scale3(&move, lastMove, weight);
                mul3(&move, &move, scale);
                vu0_scale3(&moved, lastDelta, weight);
                mul3(&moved, &moved, scale);
            }
            {
                Matrix m;
                Vec4 turned;

                quatMatrix(&m, rotation);
                if (position != 0) {
                    vu0_apply(&turned, &m, &move);
                    vu0_add3(position, position, &turned);
                }
                if (delta != 0) {
                    vu0_apply(&turned, &m, &moved);
                    vu0_add3(delta, delta, &turned);
                }
            }
        }
    }
    if (quats != 0) {
        int count = skeleton->count;
        Vec4 pose[count];
        int i;

        if (resource != 0) {
            Vec4 rest[count];

            func_00048D48(rest, sourceResource, source, resource, motion, skeleton, count);
            GetMotionFloatFrame(pose, resource, skeleton, reference->frame);
            fixPose(pose, skeleton, motion->x34);
            if (adjust != 0) {
                func_00048A30(skeleton, rest, pose, move.f, quats);
            } else {
                subtractPose(skeleton, rest, pose);
            }
        } else {
            int j;

            for (j = 0; j < count; j++)
                zero(&pose[j]);
        }
        if (blend < 1.0f) {
            for (i = 0; i < count; i++) {
                blendQuaternion(&lastPose[i], &pose[i], &lastPose[i], blend);
                normalize4(&lastPose[i], &lastPose[i]);
                pose[i].q = lastPose[i].q;
            }
        } else {
            for (i = 0; i < count; i++)
                copyVec(&lastPose[i], &pose[i]);
        }
        if (weight < 1.0f) {
            for (i = 0; i < count; i++) {
                blendQuaternion(&pose[i], &lastPose[i], &IdentityQuaternion, weight);
                normalize4(&pose[i], &pose[i]);
            }
        }
        for (i = 0; i < count; i++)
            vu0_quatMul(&quats[i], &quats[i], &pose[i]);
    }
}

void AddCharacterClassSubGeometries(Vec4 *position, Vec4 *delta, Vec4 *quats, SubCharacter *cls, void *rotation,
                                    SubTarget *target, float scale)
{
    int n = cls->subCount;
    SubSlot *arr;
    int count = 0;
    int i;
    int k;
    SubSlot *e;
    SubSlot *node;
    float inv;

    e = cls->subs;
    arr = e;
    k = n;
    while (k-- != 0) {
        if (e->state != -2)
            count++;
        e++;
    }
    if (count == 0)
        return;
    inv = 1.0f;
    e = arr;
    if (cls->x418 != 0)
        inv = 1.0f / (float)count;
    for (i = 0; i < n; i++, e++) {
        SubMotion *geom;
        MotionReference *ref;

        if (e->state < 0)
            continue;
        ref = &e->anim;
        geom = ref->motion;
        if (dldElement(&geom->target) != target)
            continue;
        {
            void *flag = (void *)(target->flags & 1);
            void *p304 = (void *)cls->lastPose[i];
            float f54;
            void *d;
            Skeleton *g358;
            Vec4 *cls90;
            Vec4 *n60;
            Vec4 *n70;

            node = (SubSlot *)(i * 0x80 + (int)cls->subs);
            g358 = cls->skeleton;
            cls90 = &cls->scale;
            n60 = &node->lastMove;
            n70 = &node->lastDelta;
            f54 = node->blend;
            d = geom != 0 ? dldElement(&geom->source) : 0;
            func_00048F90(position, delta, quats, ref, g358, cls90, rotation, geom, d, n60, n70, p304, (int)flag,
                          scale, inv, f54);
        }
    }
}

static inline void copyMatrix(Matrix *out, Matrix *in) { iosCopyMatrix(out, in); }

static inline void turnBetween(Vec4 *out, Vec4 *to, Vec4 *from)
{
    GetDifferencialQuaternionWithNoRegularize(out, to, from, &YUnitVector);
}

/* Moves a node and everything below it from one parent matrix to another. */
static inline void moveBranch(Matrix *mats, char *dirty, Skeleton *skeleton, int index,
                              Matrix *from, Matrix *to)
{
    int offset = index * sizeof(Matrix);
    BoneNode *node = (BoneNode *)(offset + (int)skeleton->nodes);
    Matrix *m = (Matrix *)(offset + (int)mats);
    int sibling = node->sibling;
    int child = node->child;
    Matrix local;

    MUL4(m, from, &local);
    MUL4(&local, to, m);
    dirty[index] = 0;
    if (sibling >= 0)
        func_0004B668(mats, dirty, skeleton, sibling, from, to);
    if (child >= 0)
        func_0004B668(mats, dirty, skeleton, child, from, to);
}

/* Turns each node that has to follow toward its main child or, at a branch's end, toward its
 * target, and rebuilds its matrix. */
static void func_00049C60(Skeleton *skeleton, int index, Matrix *mats, char *dirty, Vec4 *quats,
                          Vec4 *positions, Vec4 *fronts, Vec4 *bases, Vec4 *targets, Vec4 *rests,
                          int moveOthers)
{
    Vec4 to;
    Vec4 from;
    Vec4 turn;
    Matrix now;
    Matrix before;
    int best = -1;
    int child = skeleton->nodes[index].child;

    /* The main child is the one whose bone points most nearly along -Z. */
    if (child >= 0) {
        float least = 3.14159265f;
        int nearest = child;

        do {
            float angle;

            vu0_normalize3(&turn, &skeleton->nodes[child].offset);
            angle = iosGetACosfExact(vu0_dot3(&ZUnitVectorInv, &turn));
            if (angle < least) {
                least = angle;
                nearest = child;
            }
            child = skeleton->nodes[child].sibling;
        } while (child >= 0);
        best = nearest;
    }

    {
        Matrix *m = mats; /* two steps, for the Original's operand order */

        m += index;
        copyMatrix(&before, m);
        copyMatrix(&now, m);
    }
    if (dirty[index] != 0)
        vu0_apply(&now.row[3], &now, &positions[index]);
    if (best >= 0) {
        if (dirty[index] != 0) {
            Matrix inverse;
            Vec4 front;
            Matrix *toNode = &inverse;

            VU_INVERSE_MATRIX(toNode, &now);
            vu0_apply(&to, &mats[best], &positions[best]);
            vu0_apply(&to, toNode, &to);
            vu0_normalize3(&to, &to);
            vu0_normalize3(&from, &skeleton->nodes[best].offset);
            turnBetween(&turn, &to, &from);
            localDirZ(&front, &turn);
            GetQuaternionByAxisDirZY(&turn, &front, &fronts[index]);
            normalize4(&turn, &turn);
            vu0_quatMul(&quats[index], &quats[index], &turn);
            placementMatrix(&mats[index], &quats[index], &now.row[3]);
            if (moveOthers) {
                int child = skeleton->nodes[index].child;

                VU_INVERSE_MATRIX(toNode, &before);
                for (; child >= 0; child = skeleton->nodes[child].sibling) {
                    if (child != best) {
                        Matrix *to = (Matrix *)(index * sizeof(Matrix) + (int)mats);
                        int offset = child * sizeof(Matrix);
                        Matrix *m = (Matrix *)(offset + (int)mats);
                        int grandchild = ((BoneNode *)(offset + (int)skeleton->nodes))->child;
                        Matrix local;

                        MUL4(m, toNode, &local);
                        MUL4(&local, to, m);
                        dirty[child] = 0;
                        if (grandchild >= 0)
                            moveBranch(mats, dirty, skeleton, grandchild, toNode, &mats[index]);
                    }
                }
            }
        }
    } else {
        if (dirty[index] != 0) {
            conjugate(&turn, &bases[index]);
            vu0_quatMul(&turn, &turn, &targets[index]);
            normalize4(&turn, &turn);
            vu0_quatMul(&turn, &rests[index], &turn);
            vu0_quatMul(&quats[index], &quats[skeleton->nodes[index].parent], &turn);
            placementMatrix(&mats[index], &quats[index], &now.row[3]);
        }
    }
    if (skeleton->nodes[index].child >= 0)
        func_00049C60(skeleton, skeleton->nodes[index].child, mats, dirty, quats, positions, fronts,
                      bases, targets, rests, moveOthers);
    if (skeleton->nodes[index].sibling >= 0)
        func_00049C60(skeleton, skeleton->nodes[index].sibling, mats, dirty, quats, positions,
                      fronts, bases, targets, rests, moveOthers);
}

/* Poses a character's sub geometry from its motion: moves and blends it from the last pose, and
 * lets the skeleton follow. */
static int func_0004A5F8(void *mats, void *quats, Skeleton *skeleton, void *scale, void *unused,
                         void *rests, MotionReference *reference, Vec4 *lastMove, float moveScale,
                         float blend, float boneScale, void *unused2, Vec4 *lastPose,
                         int moveOthers)
{
    SubMotion *motion = reference->motion;
    SubMotion *source = dldElement(&motion->source);
    void *sourceResource = source != 0 ? source->resource : 0;
    void *resource = motion->resource;
    Vec4 move;
    {
        Vec4 start;

        if (sourceResource != 0) {
            GetMotionRootIntFrame(&start, sourceResource, 0);
            fixPosition(&start, source->x34);
        } else {
            GetMotionRootIntFrame(&start, resource, 0);
            fixPosition(&start, motion->x34);
        }
        {
            Vec4 now;
            Vec4 delta;

            GetMotionRootInfo(&now, &delta, resource, reference->frame, reference->previousFrame,
                              1.0f);
            fixPositions(&now, &delta, motion->x34);
            vu0_sub4(&move, &now, &start);
        }
    }
    if (blend < 1.0f) {
        lerp3(lastMove, &move, lastMove, blend);
        move.q = lastMove->q;
    } else {
        lastMove->q = move.q;
    }
    if (moveScale < 1.0f)
        vu0_scale3(&move, lastMove, moveScale);
    mul3(&move, &move, scale);
    if (motion->resource != 0) /* always true; the Original tests it */ {
        int count = skeleton->count;
        Vec4 rest[count];

        func_00048D48(rest, sourceResource, source, resource, motion, skeleton, count);
        {
            Vec4 pose[count];

            GetMotionFloatFrame(pose, resource, skeleton, reference->frame);
            fixPose(pose, skeleton, motion->x34);
            if (blend < 1.0f) {
                Vec4 *from = lastPose;
                Vec4 *to = pose;
                int n = count;

                while (n-- != 0) {
                    blendQuaternion(from, to, from, blend);
                    normalize4(from, from);
                    to->q = from->q;
                    from++;
                    to++;
                }
            } else {
                int n = count;
                Vec4 *to = lastPose;
                Vec4 *from = pose;

                while (n-- != 0) {
                    to->q = from->q;
                    from++;
                    to++;
                }
            }
            {
                int count = skeleton->count;
                Vec4 positions[count];
                Vec4 fronts[count];

                {
                    Matrix local[count];
                    Vec4 bone;

                    vu0_scale3(&bone, scale, boneScale);
                    GetMotionMatrix(local, 0, skeleton, pose, &move, &bone);
                    {
                        Vec4 *front = fronts;
                        Vec4 *position = positions;
                        Matrix *m = local;
                        int n = count;

                        while (n-- != 0) {
                            vu0_apply(position, m, &ZeroPoint);
                            vu0_apply(front, m, &YUnitVector);
                            front++;
                            position++;
                            m++;
                        }
                    }
                    GetMotionMatrix(local, 0, skeleton, rest, &ZeroPoint, &bone);
                    GetMultiLocalizeMatrix(local, local, count);
                    {
                        Vec4 *position = positions;
                        Vec4 *front = fronts;
                        Matrix *m = local;
                        int n = count;

                        while (n-- != 0) {
                            vu0_apply(position, m, position);
                            vu0_apply(front, m, front);
                            position++;
                            front++;
                            m++;
                        }
                    }
                    {
                        char dirty[count];
                        int i;

                        for (i = 0; i < count; i++)
                            dirty[i] = 1;
                        func_00049C60(skeleton, 0, mats, dirty, quats, positions, fronts, rest,
                                      pose, rests, moveOthers);
                    }
                }
            }
        }
    }
}

/* Adds a gaze motion to a pose. Frame 0 of the motion looks straight ahead, frames 1 to 8 look
 * around a circle, so the two frames next to the gaze direction are blended. */
static void func_0004AFA8(Vec4 *pose, Skeleton *node, Gaze *gaze)
{
    int i = node->count;
    Vec4 *dst = pose + i - 1;
    char *motion = gaze->motion;
    float gy = gaze->y;
    float gx = gaze->x;
    float y = CLAMP1(gy);
    float x = CLAMP1(gx);
    float angle = iosGetATan2fExact(x, y);
    float r;
    float w;
    float t;
    float turn;
    float full;
    int index;
    int dir;
    int next;

    full = angle < 0.0f ? angle + 6.2831853f : angle + 0.0f;
    {
        register float len __asm__("$f0");

        len = squareRoot(y * y + x * x);
        turn = full * 8.0f / 6.2831853f;
        r = len;
        i--;
    }
    index = (int)turn;
    dir = index & 7;
    next = (index + 1) & 7;
    t = turn - (float)index;
    w = r;
    for (; i != -1; i--, dst--) {
        Vec4 rest;
        Vec4 a;
        Vec4 b;
        Vec4 inv;

        GetMotionNodeIntFrameDirectResource(&rest, motion, i, 0);
        GetMotionNodeIntFrameDirectResource(&a, motion, i, dir + 1);
        GetMotionNodeIntFrameDirectResource(&b, motion, i, next + 1);
        conjugate(&inv, &rest);
        vu0_quatMul(&a, &inv, &a);
        vu0_quatMul(&b, &inv, &b);
        quatInterp(&a, &a, &IdentityQuaternion, w);
        quatInterp(&b, &b, &IdentityQuaternion, r);
        {
            Vec4 q;

            quatInterpTo(&q, &b, &a, t);
            normalize4(&q, &q);
            vu0_quatMul(dst, dst, &q);
        }
    }
}

void SetCharacterClassGazeAdditionChannelInfo(SubCharacter *chr, unsigned int *channel, float x, float y)
{
    /* Index offset + base, for the Original's operand order. */
    Gaze *gaze = (Gaze *)(((*channel >> 18) & 0xFFF) * sizeof(Gaze) + (int)chr->gazes);

    gaze->y = y;
    gaze->x = x;
}

int GetOptionNodePhysicalNodeId(Skeleton *options, void *motion, int node)
{
    return physId(options, motion, node);
}

void AddCharacterClassOptionNodeSubGeometries(Vec4 *rot, Vec4 *pos, SubCharacter *character, int index)
{
    int i;
    SubSlot *node = character->subs;
    for (i = 0; i < character->subCount; i++, node++) {
        if (node->state != -2)
            AddCharacterClassOptionNodeSubGeometry(rot, pos, character, &node->anim, index);
    }
}

int AddSubGeometry(Vec4 *position, Vec4 *delta, Vec4 *quats, MotionReference *reference, Skeleton *skeleton,
                   void *scale, void *rotation, Vec4 *lastMove, Vec4 *lastDelta, Vec4 *lastPose, int adjust,
                   float rootScale, float weight, float blend)
{
    SubMotion *motion = reference->motion;
    return func_00048F90(position, delta, quats, reference, skeleton, scale, rotation, motion,
                         motion != 0 ? dldElement(&motion->source) : 0, lastMove, lastDelta, lastPose, adjust,
                         rootScale, weight, blend);
}

static int func_0004B668(Matrix *mats, char *flags, Skeleton *tree, int i, Matrix *m0, Matrix *m1)
{
    int off = i * 64;
    BoneNode *node = (BoneNode *)(off + (int)tree->nodes);
    Matrix *m = (Matrix *)(off + (int)mats);
    int sibling = node->sibling;
    int child = node->child;
    Matrix tmp;

    MUL4(m, m0, &tmp);
    MUL4(&tmp, m1, m);
    flags[i] = 0;
    if (sibling >= 0)
        func_0004B668(mats, flags, tree, sibling, m0, m1);
    if (child >= 0)
        return func_0004B668(mats, flags, tree, child, m0, m1);
}

void AddCharacterClassSubGeometriesOfMatrix(void *mats, void *quats, SubCharacter *cls, Skeleton *skeleton,
                                            void *unused,
                                            void *rests, SubTarget *target, float scale)
{
    int n = cls->subCount;
    SubSlot *arr;
    int count = 0;
    int i;
    int k;
    SubSlot *e;
    SubSlot *node;
    float inv;

    e = cls->subs;
    arr = e;
    k = n;
    while (k-- != 0) {
        if (e->state != -2)
            count++;
        e++;
    }
    if (count == 0)
        return;
    inv = 1.0f;
    e = arr;
    if (cls->x418 != 0)
        inv = 1.0f / (float)count;
    for (i = 0; i < n; i++, e++) {
        SubMotion *geom;
        MotionReference *ref;

        if (e->state < 0)
            continue;
        ref = &e->anim;
        geom = ref->motion;
        if (dldElement(&geom->target) != target)
            continue;
        node = cls->subs + i;
        func_0004A5F8(mats, quats, skeleton, &cls->scale, unused, rests, ref, &node->lastMove, inv, node->blend,
                      scale, &node->lastDelta, cls->lastPose[i], target->flags & 1);
    }
}

void GetCharacterClassGazeAddMotions(Vec4 *pose, SubCharacter *c)
{
    int n = c->gazeCount;
    Gaze *e;
    Skeleton *m;

    if (n != 0) {
        m = c->skeleton;
        e = c->gazes;
        do {
            func_0004AFA8(pose, m, e);
            e++;
        } while (--n);
    }
}
