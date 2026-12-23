#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The cloth dynamics of the player's mantle and fringe, and the demo cloth collision functions. */

#include "port.h"
#include "cloth_class.h"
#include "gc_global.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/player_operation.h"
#ifdef TARGET_PC
#define getClothDynamics(a0, a1, a2, a3, a4, a5, a6) \
    ((int (*)(int, int, int, int, int, float, float))getClothDynamics)(a0, a1, a4, a5, a6, a2, a3)
#endif

#define ALIGNED __attribute__((aligned(16)))
/* Pushes the point p out of a cylinder of radius 0.2 around the z axis of world; local is p in its space. */
#define PUSH_OUT(world)                                              \
    {                                                                \
        float d = len2xy(&local);                                    \
                                                                     \
        if (d < 0.2f * 0.2f) {                                       \
            FVec4 *point;                                             \
                                                                     \
            scaleXY(&local, 0.2f / vu0_sqrt(d));                        \
            vu0_apply(p, &(world), &local);                            \
            point = p;                                               \
            clampLength(point, point, prev, length, limit);          \
        }                                                            \
    }
static void mantleClothCallBack(Cloth *cloth, ObjLayout *layout, ClothParam *param);
static void bodyChainClothCallBack(Cloth *c, ObjLayout *lc);
static void headChainClothCallBack(Cloth *c, ObjLayout *lay);
static int demoClothColFloorTable(float *pos);
static int demoClothColRightArm(float *pos, Collider *c);
static int demoClothColRightHandSword(float *pos, Collider *c);
static int demoClothColFloorTable2(float *pos);
static int demoClothColHomeBaseFloor(Item *it);
static int demoClothColRightFoot(float *p, int layout);
static int demoClothColEvisFloor(float *v);
static int demoClothColRightHand(void *out, int layout);
static int demoClothColRightHandY(float *p, int layout);
static int demoClothColHand(float *pos, void *obj);
static int demoClothColLeftHandY(void *out, int layout);

static inline void quatToMatrix(void *m, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(q);
        EeReg o1 = EE_REG(m);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o0, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o1, 0x0), 14);
        vu0_store(EE_ADDR(o1, 0x10), 15);
        vu0_store(EE_ADDR(o1, 0x20), 16);
    }
#else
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
#endif
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    vu0_quatToRotation(out, quat);
    vu0_setTrans(out, pos);
}

static inline int ok(float *s, float *t)
{
    float m = -0.00002f;
    return *s > m && *t > m && *s + *t - 1.0f < 0.00002f;
}

static inline float len2xy(void *v)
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

static inline void scaleXY(void *v, float s)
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

static inline void placementMatrixAny(void *m, void *q, void *position)
{
    quatToMatrix(m, q);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(position);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(position)
                         : "memory");
#endif
}

static inline float inverseLength(void *delta, void *a, void *b)
{
    float r;
    int bits;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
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
        EE_OUT(bits, o0);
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
                         : "=r"(bits) : "r"(a), "r"(b), "r"(delta) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(bits);
        o0 = o1;
        EE_OUT(r, o0);
    }
#else
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(bits));
#endif
    return r;
}

static inline void addScaled(void *out, void *base, void *delta, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(base);
        EeReg o1 = EE_REG(delta);
        EeReg o2 = EE_REG((float)(s));
        EeReg o3 = EE_REG(out);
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
                         : : "r"(base), "r"(delta), "f"(s), "r"(out) : "$8", "memory");
#endif
}

/* Pulls a cloth point back to its rest distance from the previous one when it has stretched. */
static inline void clampLength(FVec4 *out, FVec4 *p, FVec4 *prev, float length, float limit)
{
    FVec4 delta ALIGNED;
    float q = inverseLength(&delta, p, prev);

    if (q < limit)
        addScaled(out, prev, &delta, length * q);
}

static inline float rsqrtDist(float *dst, float *a, float *b)
{
    float r;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(dst);
        EeReg o2 = EE_REG(a);
        EeReg o3 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_load(6, EE_ADDR(o3, 0x0));
        vu0_sub(&VF(8), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(8), VF(8));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[0]);
        vu0_store(EE_ADDR(o1, 0x0), 8);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vsub.xyzw vf8, vf5, vf6\n"
                         "vmul.xyz vf7, vf8, vf8\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vrsqrt Q, vf0w, vf7x\n"
                         "sqc2 vf8, 0x0(%1)\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(dst), "r"(a), "r"(b) : "$2", "memory");
#endif
    return r;
}

static inline void pushOut(float *p0, float *p1, float *d, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(p0);
        EeReg o1 = EE_REG(p1);
        EeReg o2 = EE_REG(d);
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
                         : : "r"(p0), "r"(p1), "r"(d), "f"(s) : "$8", "memory");
#endif
}

static inline void execMantleCloth(Cloth *cloth, ObjLayout *lay, float x, float y, int arg, float f8, float fC,
                                   float f0, float f4, short s10, short s12, short s14, ClothParam *param)
{
    param->f0 = f0;
    param->s10 = s10;
    param->f4 = f4;
    param->f8 = f8;
    param->fC = fC;
    param->s12 = s12;
    param->s14 = s14;
    getClothDynamics(cloth, lay, x, y, arg, mantleClothCallBack, param);
}

static inline float diffRsqrt(float *out, float *a, float *b)
{
    float r;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(out);
        EeReg o2 = EE_REG(a);
        EeReg o3 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_load(6, EE_ADDR(o3, 0x0));
        vu0_sub(&VF(8), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(8), VF(8));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[0]);
        vu0_store(EE_ADDR(o1, 0x0), 8);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vsub.xyzw vf8, vf5, vf6\n"
                         "vmul.xyz vf7, vf8, vf8\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vrsqrt Q, vf0w, vf7x\n"
                         "sqc2 vf8, 0x0(%1)\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(out), "r"(a), "r"(b) : "$2", "memory");
#endif
    return r;
}

static inline void addScaledFloat(float *out, float *base, float *v, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(base);
        EeReg o2 = EE_REG(v);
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
                         "qmtc2 $8, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "vadd.xyz vf7, vf7, vf5\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(base), "r"(v), "f"(s) : "$8", "memory");
#endif
}

static inline float lenSqXY(float *v)
{
    float r;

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
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2 $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
#endif
    return r;
}

static inline void scaleXYFloat(float *v, float s)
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
                         "qmtc2 $8, vf6\n"
                         "vmulx.xy vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "f"(s) : "$8", "memory");
#endif
}

static inline float fsqrtc(float x)
{
    float r;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG((float)(x));
        o0.f[0] = __builtin_sqrtf(__builtin_fabsf(o1.f[0]));
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x) : "$f12");
#endif
    return r;
}

static inline float sqrtF(float x)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG((float)(x));
        o0.f[0] = __builtin_sqrtf(__builtin_fabsf(o0.f[0]));
        EE_OUT(x, o0);
    }
#else
    __asm__ __volatile__("sqrt.s %0, %0" : "+f"(x));
#endif
    return x;
}

/* Mantle cloth callback: keeps neighbouring points together, then pushes them out of the cylinders around the
   player's two legs and the one between them. */
static void mantleClothCallBack(Cloth *cloth, ObjLayout *layout, ClothParam *param)
{
    {
        ClothDef *desc = cloth->def;
        ClothStrand *rows = cloth->strands;
        int n = desc->count;
        int last = desc->n - 1;
        int i;

        for (i = 1; i < n; i++) {
            int j = i - 1;
            int k = n - 1 - i;
            FVec4 *prev = (FVec4 *)rows[j].pts + 1;
            FVec4 *cur = (FVec4 *)rows[i].pts + 1;
            FVec4 *prev2 = (FVec4 *)rows[n - i].pts + 1;
            FVec4 *cur2 = (FVec4 *)rows[k].pts + 1;
            float *up = ((ClothDefStrand *)desc->param)[j].side;
            float *down = ((ClothDefStrand *)desc->param)[k].side;
            float length = up[0], length2 = down[0];
            float limit = up[1], limit2 = down[1];
            int c = last;

            while (--c != -1) {
                FVec4 *point = cur;
                FVec4 *point2 = cur2;

                clampLength(point, point, prev, length, limit);
                /* These two weigh the point pointers and the loop counter as the Original does. */
                ASM_BARRIER("" : : "r"(cur));
                ASM_BARRIER("" : : "r"(cur));
                clampLength(point2, point2, prev2, length2, limit2);
                prev++;
                cur++;
                prev2++;
                cur2++;
            }
        }
    }
    {
        FVec4 posB ALIGNED;
        FVec4 posA ALIGNED;
        FMatrix mid ALIGNED;
        FMatrix invMid ALIGNED;
        FMatrix a ALIGNED;
        FMatrix b ALIGNED;
        float dist;
        float w, heightA, heightB;
        void (*callback)(FVec4 *, int, FVec4 *);
        int arg;

        dist = 0.0f;
        w = param->s10 * 0.2f;
        heightA = param->f8;
        heightB = param->fC;
        iosTransMatrixF(&a, layout->matrices + 0x280, dist, dist, param->f0);
        iosTransMatrixF(&b, layout->matrices, dist, dist, param->f4);
        iosMulRotMatrixXInt16(&a, &a, param->s12);
        iosMulRotMatrixXInt16(&b, &b, param->s14);
        D_0017AEB0.f[1] = heightA;
        vu0_apply(&posA, &a, &D_0017AEB0);
        D_0017AEB0.f[1] = heightB;
        vu0_apply(&posB, &b, &D_0017AEB0);
        {
            FMatrix inv ALIGNED;
            FVec4 local ALIGNED;
            FVec4 dir ALIGNED, axis ALIGNED, sideB ALIGNED, sideA ALIGNED, quat ALIGNED;

            { vu0_invert(&inv, &a); }
            { vu0_apply(&local, &inv, &posB); }
            if (!(local.f[2] < dist)) {
                vu0_apply(&sideB, &b, &XUnitVectorInv);
                vu0_apply(&sideA, &a, &XUnitVector);
                vu0_add3(&sideB, &sideB, &sideA);
                vu0_sub3(&dir, &posA, &posB);
                vu0_cross(&axis, &sideB, &dir);
                vu0_cross(&dir, &sideB, &axis);
                vu0_unit3(&dir);
                vu0_unit3(&axis);
                dist = vu0_dist3(&posB, &posA);
                GetQuaternionByAxisDirZY(&quat, &dir, &axis);
                placementMatrixAny(&mid, &quat, &posA);
                D_0017AEB0.f[1] = -w;
                vu0_apply(&mid.row[3], &mid, &D_0017AEB0);
            }
        }
        {
            FVec4 offsetA ALIGNED, offsetB ALIGNED;
            FMatrix invA ALIGNED, invB ALIGNED;

            offsetA.f[0] = 0.0f;
            offsetA.f[1] = -(w - heightA);
            offsetA.f[2] = 0.0f;
            offsetA.f[3] = 1.0f;
            vu0_apply(&a.row[3], &a, &offsetA);
            {
                float drop = w - heightB;
                FVec4 *end = &b.row[3];
                FVec4 *offset;

                offsetB.f[3] = 1.0f;
                ASM_BARRIER("");
                offsetB.f[0] = 0.0f;
                offset = &offsetB;
                ASM_BARRIER("" : "+f"(drop) : "m"(offsetB.f[0]), "r"(offset), "r"(cloth));
                offsetB.f[2] = 0.0f;
                offsetB.f[1] = -drop;
                vu0_apply(end, &b, offset);
            }
            vu0_invert(&invA, &a);
            vu0_invert(&invB, &b);
            vu0_invert(&invMid, &mid);
            callback = 0;
            arg = 0;
            if (D_0017AEA0 != 0 && param->s10 > 0) {
                callback = (void (*)(FVec4 *, int, FVec4 *))D_0017AEA0;
                arg = D_0017AEA4;
            }
            if (D_0017AEA8 != 0 && param->s10 < 0) {
                callback = (void (*)(FVec4 *, int, FVec4 *))D_0017AEA8;
                arg = D_0017AEAC;
            }
            if (callback != 0) {
                ClothDef *desc = cloth->def;
                ClothStrand *row = cloth->strands;
                int r = desc->count;
                int cols = desc->n;
                ClothDefStrand *lengths = (ClothDefStrand *)desc->param;
                float length = lengths->length;
                float limit = lengths->limit;

                while (--r != -1) {
                    FVec4 *prev = (FVec4 *)row->pts;
                    int c = cols - 1;

                    while (--c != -1) {
                        FVec4 *p = prev + 1;

                        clampLength(p, p, prev, length, limit);
                        {
                            FVec4 local ALIGNED;

                            vu0_apply(&local, &invA, p);
                            if (local.f[2] < 0.0f || dist == 0.0f) {
                                PUSH_OUT(a)
                                vu0_apply(&local, &invB, p);
                                if (local.f[2] < 0.0f || dist == 0.0f) {
                                    PUSH_OUT(b)
                                }
                            } else {
                                vu0_apply(&local, &invB, p);
                                if (local.f[2] < 0.0f) {
                                    PUSH_OUT(b)
                                } else {
                                    vu0_apply(&local, &invMid, p);
                                    PUSH_OUT(mid)
                                }
                            }
                        }
                        callback(p, arg, prev);
                        prev = p;
                    }
                    row++;
                }
            } else {
                ClothDef *desc = cloth->def;
                ClothStrand *row = cloth->strands;
                register int r REGPIN("$13") = desc->count;
                int cols = desc->n;
                ClothDefStrand *lengths = (ClothDefStrand *)desc->param;
                float length = lengths->length;
                float limit = lengths->limit;

                while (--r != -1) {
                    FVec4 *prev = (FVec4 *)row->pts;
                    int c = cols - 1;

                    while (--c != -1) {
                        FVec4 *p = prev + 1;

                        clampLength(p, p, prev, length, limit);
                        {
                            FVec4 local ALIGNED;

                            vu0_apply(&local, &invA, p);
                            if (local.f[2] < 0.0f || dist == 0.0f) {
                                PUSH_OUT(a)
                                vu0_apply(&local, &invB, p);
                                if (local.f[2] < 0.0f || dist == 0.0f) {
                                    PUSH_OUT(b)
                                }
                            } else {
                                vu0_apply(&local, &invB, p);
                                if (local.f[2] < 0.0f) {
                                    PUSH_OUT(b)
                                } else {
                                    vu0_apply(&local, &invMid, p);
                                    PUSH_OUT(mid)
                                }
                            }
                        }
                        prev = p;
                    }
                    row++;
                }
            }
        }
    }
}

/* Cloth callback: keeps the chain's segments at length and out of the body. */
static void bodyChainClothCallBack(Cloth *c, ObjLayout *lc)
{
    float tmp[4] __attribute__((aligned(16)));
    float tmp2[4] __attribute__((aligned(16)));
    float tmp3[4] __attribute__((aligned(16)));
    int ok = 0;
    ClothDef *def = c->def;
    ClothStrand *strand = c->strands;
    float *param = def->param;
    char *s1 = (char *)strand->pts;
    char *s0 = s1 + 0x10;
    float k = param[1];
    float lo = param[2];
    float r;
    float d;

    r = rsqrtDist(tmp, (float *)s0, (float *)s1);
    if (r < lo)
        pushOut((float *)s0, (float *)s1, tmp, k * r);
    vu0_apply(tmp2, lc->inverseMatrices, s0);
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(tmp2);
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
                         : "=f"(d) : "r"(tmp2) : "$2");
#endif
    if (d < 0.0224999972f) {
        register float sq REGPIN("$f0");
        sq = vu0_sqrt(d);
        d = 0.15f / sq;
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG((float)(d));
            EeReg o1 = EE_REG(tmp2);
            EeReg r8 = {{0}};
            vu0_load(5, EE_ADDR(o1, 0x0));
            r8 = o0;
            vu0_qmtc2(6, r8);
            vu0_mul(&VF(5), VU0_X | VU0_Y, VF(5), vu0_bc(VF(6), 0));
            vu0_store(EE_ADDR(o1, 0x0), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "mfc1 $8, %0\n"
                             "qmtc2.ni $8, vf6\n"
                             "vmulx.xy vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             : : "f"(d), "r"(tmp2) : "$8", "memory");
#endif
        vu0_apply(s0, lc->matrices, tmp2);
        ok = 1;
    }
    ok |= ((int (*)(void *, int, void *))D_0017AEC0)(s0, D_0017AEC4, s1);
    if (ok != 0) {
        r = rsqrtDist(tmp3, (float *)s0, (float *)s1);
        if (r < lo)
            pushOut((float *)s0, (float *)s1, tmp3, k * r);
    }
}

/* Runs the cloth dynamics for the player's mantle. The first two cloths each get their own parameter block. The
   helper's parameter and store orders give the Original's constant order (f8 and fC first, s10 stored right after
   f0). Two blocks, so that each call keeps its own stack slot. The empty asm keeps i++ from counting as a dependent
   of the s10 store, which would otherwise schedule that store before f0. */
void nico_execPlayerMantle(void *obj, int arg, float x, float y)
{
    ObjLayout *lay = GetLayoutClass(obj);
    ClothWork *t = lay->clothWork;
    Cloth *cloth = t->cloths;
    int n = t->count;
    ObjCharacter *cc;
    int i;
    ClothParam first;
    ClothParam second;

    if (lay->source != 0 && (cc = GetCharacterClass(lay->source)) != 0 &&
        cc->demoMode != 1) {
        D_0017AEA0 = D_0017AEA8 = 0;
    }
    for (i = 0; i < n; i++, cloth++) {
        if (i == 0) {
            execMantleCloth(cloth, lay, x, y, arg, -0.08f, -0.1f, -0.03f, -0.05f, -1, 0, -0x1000, &first);
        } else if (i == 1) {
            execMantleCloth(cloth, lay, x, y, arg, 0.14f, 0.12f, 0.0f, -0.05f, 1, -0x800, 0xC00, &second);
            ASM_BARRIER("");
        }
    }
}

/* Runs the cloth dynamics for the player's fringe. */
void nico_execPlayerFringe(void *obj, int arg, float x, float y)
{
    ObjLayout *lay = GetLayoutClass(obj);
    ClothWork *t = lay->clothWork;
    Cloth *p = t->cloths;
    int n = t->count;
    ObjCharacter *cc = GetCharacterClass(obj);
    int i;

    if (cc != 0 && cc->demoMode != 1)
        D_0017AEC0 = (void *)(D_0017AEC4 = 0);
    if (D_0017AEC0 != 0) {
        for (i = 0; i < n; i++) {
            getClothDynamics(p, lay, x, y, arg, bodyChainClothCallBack, 0);
            p++;
        }
    } else {
        for (i = 0; i < n; i++) {
            getClothDynamics(p, lay, x, y, arg, headChainClothCallBack, 0);
            p++;
        }
    }
}

/* Demo cloth collision: selects demoClothColFloorTable. */
void nico_setPlayerDemoAdditionClothCollisionFloorTable1(void)
{
    D_0017AEA0 = &demoClothColFloorTable;
    D_0017AEA4 = 0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = &demoClothColFloorTable;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects demoClothColRightArm. */
void nico_setPlayerDemoAdditionClothCollisionRightArm(int arg0)
{
    *(int *)B_0018B740 = arg0;
    *(float *)(B_0018B740 + 4) = 0.1f;
    D_0017AEA0 = &demoClothColRightArm;
    D_0017AEA4 = &B_0018B740;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects demoClothColRightHandSword. */
void nico_setPlayerDemoAdditionClothCollisionRightHandAndSwordDeep(int arg0)
{
    *(int *)B_0018B740 = arg0;
    *(float *)(B_0018B740 + 4) = 0.07f;
    D_0017AEA0 = &demoClothColRightHandSword;
    D_0017AEA4 = &B_0018B740;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects demoClothColRightHandSword. */
void nico_setPlayerDemoAdditionClothCollisionRightHandAndSword(int arg0)
{
    *(int *)B_0018B740 = arg0;
    *(float *)(B_0018B740 + 4) = 0.03f;
    D_0017AEA0 = &demoClothColRightHandSword;
    D_0017AEA4 = &B_0018B740;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects demoClothColFloorTable2. */
void nico_setPlayerDemoAdditionClothCollisionFloorTable(void)
{
    D_0017AEA0 = &demoClothColFloorTable2;
    D_0017AEA4 = 0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = &demoClothColFloorTable2;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects demoClothColHomeBaseFloor. */
void nico_setPlayerDemoAdditionClothCollisionHomeBaseFloor(void)
{
    D_0017AEA0 = &demoClothColHomeBaseFloor;
    D_0017AEA4 = 0;
    D_0017AEA8 = &demoClothColHomeBaseFloor;
    D_0017AEAC = 0;
    D_0017AEC0 = &demoClothColHomeBaseFloor;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects demoClothColRightFoot. */
void nico_setPlayerDemoAdditionClothCollisionRightFootAndHomeBaseFloor(int arg0)
{
    D_0017AEA0 = &demoClothColRightFoot;
    D_0017AEA4 = arg0;
    D_0017AEA8 = &demoClothColHomeBaseFloor;
    D_0017AEAC = 0;
    D_0017AEC0 = &demoClothColHomeBaseFloor;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects demoClothColEvisFloor. */
void nico_setPlayerDemoAdditionClothCollisionEvisFloor(void)
{
    D_0017AEA0 = &demoClothColEvisFloor;
    D_0017AEA4 = 0;
    D_0017AEA8 = &demoClothColEvisFloor;
    D_0017AEAC = 0;
    D_0017AEC0 = &demoClothColEvisFloor;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects demoClothColRightHand. */
void nico_setPlayerDemoAdditionClothCollisionRightHand(int arg0)
{
    D_0017AEA0 = &demoClothColRightHand;
    D_0017AEA4 = arg0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects demoClothColRightHandY. */
void nico_setPlayerDemoAdditionClothCollisionRightHandY(int arg0)
{
    D_0017AEA0 = &demoClothColRightHandY;
    D_0017AEA4 = arg0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects demoClothColHand. */
void nico_setPlayerDemoAdditionClothCollisionHand(int arg0)
{
    D_0017AEA0 = &demoClothColHand;
    D_0017AEA4 = arg0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Demo cloth collision: selects demoClothColLeftHandY. */
void nico_setPlayerDemoAdditionClothCollisionLeftHandY(int arg0)
{
    D_0017AEA0 = &demoClothColLeftHandY;
    D_0017AEA4 = arg0;
    D_0017AEA8 = 0;
    D_0017AEAC = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Removes the demo cloth collision functions. */
void nico_resetPlayerDemoAdditionClothCollision(void)
{
    D_0017AEA0 = D_0017AEA8 = 0;
    D_0017AEC0 = 0;
    D_0017AEC4 = 0;
}

/* Cloth callback: keeps the chain at length and out of the head. */
static void headChainClothCallBack(Cloth *c, ObjLayout *lay)
{
    Quad t[3];
    float *p0, *p1;
    float limit, scale, d, inv;
    ClothDefStrand *prm;

    prm = (ClothDefStrand *)c->def->param;
    p0 = c->strands->pts[0].f;
    p1 = c->strands->pts[1].f;
    scale = prm->length;
    limit = prm->limit;
    inv = diffRsqrt(t[0], p1, p0);
    if (inv < limit)
        addScaledFloat(p1, p0, t[0], scale * inv);
    vu0_apply(t[1], (float *)lay->inverseMatrices, p1);
    d = lenSqXY(t[1]);
    if (d < 0.15f * 0.15f) {
        scaleXYFloat(t[1], 0.15f / vu0_sqrt(d));
        vu0_apply(p1, (float *)lay->matrices, t[1]);
        inv = diffRsqrt(t[2], p1, p0);
        if (inv < limit)
            addScaledFloat(p1, p0, t[2], scale * inv);
    }
}

/* Demo cloth collision: the floor table. */
static int demoClothColFloorTable(float *pos)
{
    Quad inv[4];
    Quad m[4];
    Quad local;
    float d;
    int ret;

    iosTransMatrixF(m, UnitMatrix, -300.0f, 11.3f, -277.25f);
    iosMulRotMatrixYInt16(m, m, 0x4000);
    ret = 0;
    vu0_invert(inv[0], m[0]);
    vu0_apply(local, inv[0], pos);
    d = lenSqXY(local);
    if (d < 0.3f * 0.3f) {
        scaleXYFloat(local, 0.3f / vu0_sqrt(d));
        vu0_apply(pos, m[0], local);
        ret = 1;
    }
    return ret;
}

/* Demo cloth collision: the right arm. */
static int demoClothColRightArm(float *pos, Collider *c)
{
    Quad inv[4];
    Quad m[4];
    Quad local;
    float d, r, top;
    ObjLayout *lay;
    int ret;

    ret = 0;
    top = 0.3f;
    lay = GetLayoutClass(c->obj);
    iosMulRotMatrixZInt16(m, lay->matrices + 0x5C0, -0x2000);
    iosMulRotMatrixXInt16(m, m, 0xE38);
    iosTransMatrixF(m, m, 0.0f, top, 0.0f);
    vu0_invert(inv[0], m[0]);
    vu0_apply(local, inv[0], pos);
    if (local[2] < top) {
        d = lenSqXY(local);
        r = c->radius + top;
        if (d < r * r) {
            scaleXYFloat(local, r / vu0_sqrt(d));
            vu0_apply(pos, m[0], local);
            ret = 1;
        }
    }
    return ret;
}

/* Demo cloth collision: the right hand and sword. */
static int demoClothColRightHandSword(float *pos, Collider *c)
{
    Quad inv[4];
    Quad m[4];
    Quad local;
    Quad inv2[4];
    Quad m2[4];
    Quad npos;
    Quad local2;
    float d, r, top;
    ObjLayout *lay;
    int ret;

    ret = 0;
    top = 0.3f;
    lay = GetLayoutClass(c->obj);
    iosMulRotMatrixZInt16(m, lay->matrices + 0x5C0, -0x2000);
    iosMulRotMatrixXInt16(m, m, 0xE38);
    iosTransMatrixF(m, m, 0.0f, top, 0.0f);
    vu0_invert(inv[0], m[0]);
    vu0_apply(local, inv[0], pos);
    if (local[2] < top) {
        d = lenSqXY(local);
        r = c->radius + top;
        if (d < r * r) {
            scaleXYFloat(local, r / fsqrtc(d));
            vu0_apply(pos, m[0], local);
            ret = 1;
        }
    }
    GetMotionNodeQuaternionPos(local, npos, c->obj, 0x10000, 1);
    { float *mp = m2[0]; ASM_COPY(mp, mp); quatPosToMatrix(mp, local, npos); }
    {
        Quad *pm = m2;
        int a2 = 0x238E;
        ASM_BARRIER_VOLATILE("" : "+r"(a2) : "r"(pm));
        top = 0.0f;
        iosMulRotMatrixZInt16(pm, pm, a2);
    }
    r = 0.3f;
    iosTransMatrixF(m2, m2, top, r, top);
    vu0_invert(inv2[0], m2[0]);
    vu0_apply(local2, inv2[0], pos);
    if (top < local2[2]) {
        d = lenSqXY(local2);
        if (d < 0.31f * 0.31f) {
            scaleXYFloat(local2, 0.31f / vu0_sqrt(d));
            vu0_apply(pos, m2[0], local2);
            ret |= 1;
        }
    }
    return ret;
}

/* Demo cloth collision: the second floor table. */
static int demoClothColFloorTable2(float *pos)
{
    Quad inv[4];
    Quad m[4];
    Quad local;
    float d;
    int ret;

    iosTransMatrixF(m, UnitMatrix, -300.0f, 11.2f, -277.37f);
    iosMulRotMatrixYInt16(m, m, 0x4000);
    ret = 0;
    vu0_invert(inv[0], m[0]);
    vu0_apply(local, inv[0], pos);
    d = lenSqXY(local);
    if (d < 0.2f * 0.2f) {
        scaleXYFloat(local, 0.2f / vu0_sqrt(d));
        vu0_apply(pos, m[0], local);
        ret = 1;
    }
    return ret;
}

/* Demo cloth collision: the home base floor. */
static int demoClothColHomeBaseFloor(Item *it)
{
    int r = 0;

    if (it->val < 9.01) {
        it->val = 9.01f;
        r = 1;
    }
    return r;
}

/* Demo cloth collision: the right foot. */
static int demoClothColRightFoot(float *p, int layout)
{
    register double k REGPIN("$5");
    float *q;
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    ObjLayout *lc = GetLayoutClass(layout);
    int ok = 0;
    int ok2;
    float d;
    register float sq REGPIN("$f0");
    register EE_LONG dp REGPIN("$4");

    vu0_apply(v, lc->inverseMatrices + 0x180, p);
    if (v[2] < 0.0f && v[0] > -0.07f) {
        v[0] = -0.07f;
        ASM_BARRIER_VOLATILE("" : : : "memory");
        vu0_apply(p, lc->matrices + 0x180, v);
        ok = 1;
    }
    q = w;
    vu0_apply(q, lc->inverseMatrices + 0x140, p);
    if (0.0f > w[2]) {
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(q);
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
                             : "=f"(d) : "r"(q) : "$2");
#endif
        if (d < 0.0048999987f) {
            sq = vu0_sqrt(d);
            d = 0.07f / sq;
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG((float)(d));
                EeReg o1 = EE_REG(q);
                EeReg r8 = {{0}};
                vu0_load(5, EE_ADDR(o1, 0x0));
                r8 = o0;
                vu0_qmtc2(6, r8);
                vu0_mul(&VF(5), VU0_X | VU0_Y, VF(5), vu0_bc(VF(6), 0));
                vu0_store(EE_ADDR(o1, 0x0), 5);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "mfc1 $8, %0\n"
                                 "qmtc2.ni $8, vf6\n"
                                 "vmulx.xy vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%1)\n"
                                 : : "f"(d), "r"(q) : "$8", "memory");
#endif
            vu0_apply(p, lc->matrices + 0x140, q);
            ok |= 1;
        }
    }
    ok2 = 0;
    dp = fptodp(p[1]);
    k = 9.01;
    ASM_BARRIER_VOLATILE("" : "+r"(dp));
    if (dpcmp(dp, k) < 0) {
        p[1] = 9.01f;
        ok2 = 1;
    }
    return ok | ok2;
}

/* Demo cloth collision: the Evis floor. */
static int demoClothColEvisFloor(float *v)
{
    int ret;

    ret = 0;
    if (v[1] < -10.82f) {
        v[1] = -10.82f;
        ret = 1;
    }
    return ret;
}

/* Demo cloth collision: the right hand. */
static int demoClothColRightHand(void *out, int layout)
{
    char inv[0x40] __attribute__((aligned(16)));
    char mtx0[0x40] __attribute__((aligned(16)));
    char res[0x10] __attribute__((aligned(16)));
    register char *mtx REGPIN("$17");
    register int ok REGPIN("$18");
    float d2;
    float scale;

    register int t0 REGPIN("$8"), t1 REGPIN("$9"), t2 REGPIN("$10"), t3 REGPIN("$11"), t4 REGPIN("$12"),
        t5 REGPIN("$13"), t6 REGPIN("$14"), t7 REGPIN("$15");

    {
        ObjLayout *lc = GetLayoutClass(layout);
        ok = 0;
        mtx = mtx0;
        iosTransMatrixF(mtx, (int)lc->matrices + 0x600, 0.15f, 0.0f, 0.0f);
    }
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = {{0}};
        EeReg o2 = {{0}};
        EeReg o3 = {{0}};
        EeReg o4 = {{0}};
        EeReg o5 = {{0}};
        EeReg o6 = {{0}};
        EeReg o7 = {{0}};
        EeReg o8 = EE_REG(mtx);
        EeReg o9 = EE_REG(inv);
        vu0_load(24, EE_ADDR(o8, 0x30));
        vu0_sub(&VF(25), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(28), VU0_XYZ, VF(24), vu0_bc(VF(25), 0));
        vu0_sub(&VF(28), VU0_W, VF(28), VF(28));
        ee_load(&o0, EE_ADDR(o8, 0x0), 16);
        ee_load(&o1, EE_ADDR(o8, 0x10), 16);
        ee_load(&o2, EE_ADDR(o8, 0x20), 16);
        o3 = vu0_qmfc2(0);
        o4 = ee_pextlw(o1, o0);
        o5 = ee_pextuw(o1, o0);
        o6 = ee_pextlw(o3, o2);
        o7 = ee_pextuw(o3, o2);
        o0 = ee_pcpyld(o6, o4);
        o1 = ee_pcpyud(o4, o6);
        o2 = ee_pcpyld(o7, o5);
        o3 = ee_pcpyud(o5, o7);
        vu0_qmtc2(24, o0);
        vu0_qmtc2(25, o1);
        vu0_qmtc2(26, o2);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(24), vu0_bc(VF(28), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(25), vu0_bc(VF(28), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(28), 2));
        vu0_madd(&VF(29), VU0_XYZW, VF(0), vu0_bc(VF(28), 3));
        vu0_sub(&VF(29), VU0_W, VF(29), VF(29));
        vu0_add(&VF(29), VU0_W, VF(29), VF(0));
        vu0_store(EE_ADDR(o9, 0x0), 24);
        vu0_store(EE_ADDR(o9, 0x10), 25);
        vu0_store(EE_ADDR(o9, 0x20), 26);
        vu0_store(EE_ADDR(o9, 0x30), 29);
        EE_OUT(t0, o0);
        EE_OUT(t1, o1);
        EE_OUT(t2, o2);
        EE_OUT(t3, o3);
        EE_OUT(t4, o4);
        EE_OUT(t5, o5);
        EE_OUT(t6, o6);
        EE_OUT(t7, o7);
    }
#else
    __asm__ __volatile__("lqc2 vf24, 0x30(%8)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq %0, 0x0(%8)\n"
                         "lq %1, 0x10(%8)\n"
                         "lq %2, 0x20(%8)\n"
                         "qmfc2.ni %3, vf0\n"
                         "pextlw %4, %1, %0\n"
                         "pextuw %5, %1, %0\n"
                         "pextlw %6, %3, %2\n"
                         "pextuw %7, %3, %2\n"
                         "pcpyld %0, %6, %4\n"
                         "pcpyud %1, %4, %6\n"
                         "pcpyld %2, %7, %5\n"
                         "pcpyud %3, %5, %7\n"
                         "qmtc2.ni %0, vf24\n"
                         "qmtc2.ni %1, vf25\n"
                         "qmtc2.ni %2, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%9)\n"
                         "sqc2 vf25, 0x10(%9)\n"
                         "sqc2 vf26, 0x20(%9)\n"
                         "sqc2 vf29, 0x30(%9)\n"
                         : "=&r"(t0), "=&r"(t1), "=&r"(t2), "=&r"(t3), "=&r"(t4), "=&r"(t5), "=&r"(t6), "=&r"(t7)
                         : "r"(mtx), "r"(inv) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(out);
        EeReg o2 = EE_REG(inv);
        EeReg o3 = EE_REG(res);
        EeReg r2 = {{0}};
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_load(14, EE_ADDR(o2, 0x0));
        vu0_load(15, EE_ADDR(o2, 0x10));
        vu0_load(16, EE_ADDR(o2, 0x20));
        vu0_load(17, EE_ADDR(o2, 0x30));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o3, 0x0), 10);
        vu0_load(7, EE_ADDR(o3, 0x0));
        vu0_mul(&VF(7), VU0_X | VU0_Y, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        r2 = vu0_qmfc2(7);
        o0 = r2;
        EE_OUT(d2, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%3)\n"
                         "lqc2 vf7, 0x0(%3)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d2) : "r"(out), "r"(inv), "r"(res) : "$2", "memory");
#endif
    if (d2 < 0.03239999f) {
        scale = 0.17999998f / sqrtF(d2);
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(res);
            EeReg o2 = EE_REG(mtx);
            EeReg o3 = EE_REG(out);
            EeReg o4 = EE_REG((float)(scale));
            vu0_load(5, EE_ADDR(o1, 0x0));
            o0 = o4;
            vu0_qmtc2(6, o0);
            vu0_mul(&VF(5), VU0_X | VU0_Y, VF(5), vu0_bc(VF(6), 0));
            vu0_store(EE_ADDR(o1, 0x0), 5);
            vu0_load(8, EE_ADDR(o1, 0x0));
            vu0_load(14, EE_ADDR(o2, 0x0));
            vu0_load(15, EE_ADDR(o2, 0x10));
            vu0_load(16, EE_ADDR(o2, 0x20));
            vu0_load(17, EE_ADDR(o2, 0x30));
            vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
            vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
            vu0_store(EE_ADDR(o3, 0x0), 10);
            EE_OUT(t0, o0);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "mfc1 %0, %4\n"
                             "qmtc2.ni %0, vf6\n"
                             "vmulx.xy vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf8, 0x0(%1)\n"
                             "lqc2 vf14, 0x0(%2)\n"
                             "lqc2 vf15, 0x10(%2)\n"
                             "lqc2 vf16, 0x20(%2)\n"
                             "lqc2 vf17, 0x30(%2)\n"
                             "vmulax.xyzw ACC, vf14, vf8x\n"
                             "vmadday.xyzw ACC, vf15, vf8y\n"
                             "vmaddaz.xyzw ACC, vf16, vf8z\n"
                             "vmaddw.xyzw vf10, vf17, vf8w\n"
                             "sqc2 vf10, 0x0(%3)\n"
                             : "=&r"(t0) : "r"(res), "r"(mtx), "r"(out), "f"(scale) : "memory");
#endif
        ok = 1;
    }
    return ok;
}

/* Demo cloth collision: the right hand, Y variant. */
static int demoClothColRightHandY(float *p, int layout)
{
    register double k REGPIN("$5");
    float *q;
    float inv[16] __attribute__((aligned(16)));
    float m[16] __attribute__((aligned(16)));
    float u[4] __attribute__((aligned(16)));
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    ObjLayout *lc;
    int ok3 = 0;
    int ok;
    int ok2;
    float d;
    register float sq REGPIN("$f0");
    register float sq1 REGPIN("$f1");
    register float e REGPIN("$f0");
    register EE_LONG dp REGPIN("$4");

    iosTransMatrixF(m, ((ObjLayout *)GetLayoutClass(layout))->matrices + 0x600, 0.0f, 0.15f, 0.0f);
    vu0_invert(inv, m);
    q = u;
    vu0_apply(q, inv, p);
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(q);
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
                         : "=f"(d) : "r"(q) : "$2");
#endif
    if (d < 0.032399989664554596f) {
        sq1 = vu0_sqrt(d);
        e = 0.17999997735023499f / sq1;
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG((float)(e));
            EeReg o1 = EE_REG(q);
            EeReg r8 = {{0}};
            vu0_load(5, EE_ADDR(o1, 0x0));
            r8 = o0;
            vu0_qmtc2(6, r8);
            vu0_mul(&VF(5), VU0_X | VU0_Y, VF(5), vu0_bc(VF(6), 0));
            vu0_store(EE_ADDR(o1, 0x0), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "mfc1 $8, %0\n"
                             "qmtc2.ni $8, vf6\n"
                             "vmulx.xy vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             : : "f"(e), "r"(q) : "$8", "memory");
#endif
        vu0_apply(p, m, q);
        ok3 = 1;
    }
    ok = 0;
    lc = GetLayoutClass(layout);
    vu0_apply(v, lc->inverseMatrices + 0x180, p);
    if (v[2] < 0.0f && v[0] > -0.07f) {
        v[0] = -0.07f;
        ASM_BARRIER_VOLATILE("" : : : "memory");
        vu0_apply(p, lc->matrices + 0x180, v);
        ok = 1;
    }
    q = w;
    vu0_apply(q, lc->inverseMatrices + 0x140, p);
    if (0.0f > w[2]) {
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(q);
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
                             : "=f"(d) : "r"(q) : "$2");
#endif
        if (d < 0.0048999987f) {
            sq = vu0_sqrt(d);
            d = 0.07f / sq;
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG((float)(d));
                EeReg o1 = EE_REG(q);
                EeReg r8 = {{0}};
                vu0_load(5, EE_ADDR(o1, 0x0));
                r8 = o0;
                vu0_qmtc2(6, r8);
                vu0_mul(&VF(5), VU0_X | VU0_Y, VF(5), vu0_bc(VF(6), 0));
                vu0_store(EE_ADDR(o1, 0x0), 5);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "mfc1 $8, %0\n"
                                 "qmtc2.ni $8, vf6\n"
                                 "vmulx.xy vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%1)\n"
                                 : : "f"(d), "r"(q) : "$8", "memory");
#endif
            vu0_apply(p, lc->matrices + 0x140, q);
            ok |= 1;
        }
    }
    ok2 = 0;
    dp = fptodp(p[1]);
    k = 9.01;
    ASM_BARRIER_VOLATILE("" : "+r"(dp));
    if (dpcmp(dp, k) < 0) {
        p[1] = 9.01f;
        ok2 = 1;
    }
    ok |= ok2;
    return ok3 | ok;
}

/* Demo cloth collision: the hand. */
static int demoClothColHand(float *pos, void *obj)
{
    Quad inv[4];
    Quad m[4];
    Quad local;
    float d;
    ObjLayout *lay;
    int ret;

    ret = 0;
    lay = GetLayoutClass(obj);
    iosTransMatrixF(m, (Quad *)(lay->matrices + 0x600), 0.15f, 0.0f, 0.0f);
    vu0_invert(inv[0], m[0]);
    vu0_apply(local, inv[0], pos);
    d = lenSqXY(local);
    if (d < (0.15f * 1.2f) * (0.15f * 1.2f)) {
        scaleXYFloat(local, (0.15f * 1.2f) / vu0_sqrt(d));
        vu0_apply(pos, m[0], local);
        ret = 1;
    }
    iosTransMatrixF(m, (Quad *)(lay->matrices + 0x400), -0.15f, 0.0f, 0.0f);
    vu0_invert(inv[0], m[0]);
    vu0_apply(local, inv[0], pos);
    d = lenSqXY(local);
    if (d < (0.15f * 1.2f) * (0.15f * 1.2f)) {
        scaleXYFloat(local, (0.15f * 1.2f) / vu0_sqrt(d));
        vu0_apply(pos, m[0], local);
        ret |= 1;
    }
    return ret;
}

/* Demo cloth collision: the left hand, Y variant. */
static int demoClothColLeftHandY(void *out, int layout)
{
    char inv[0x40] __attribute__((aligned(16)));
    char mtx0[0x40] __attribute__((aligned(16)));
    char res[0x10] __attribute__((aligned(16)));
    register char *mtx REGPIN("$17");
    register int ok REGPIN("$18");
    float d2;
    float scale;

    register int t0 REGPIN("$8"), t1 REGPIN("$9"), t2 REGPIN("$10"), t3 REGPIN("$11"), t4 REGPIN("$12"),
        t5 REGPIN("$13"), t6 REGPIN("$14"), t7 REGPIN("$15");

    {
        ObjLayout *lc = GetLayoutClass(layout);
        ok = 0;
        mtx = mtx0;
        iosTransMatrixF(mtx, (int)lc->matrices + 0x400, -0.15f, 0.0f, 0.0f);
    }
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = {{0}};
        EeReg o2 = {{0}};
        EeReg o3 = {{0}};
        EeReg o4 = {{0}};
        EeReg o5 = {{0}};
        EeReg o6 = {{0}};
        EeReg o7 = {{0}};
        EeReg o8 = EE_REG(mtx);
        EeReg o9 = EE_REG(inv);
        vu0_load(24, EE_ADDR(o8, 0x30));
        vu0_sub(&VF(25), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(28), VU0_XYZ, VF(24), vu0_bc(VF(25), 0));
        vu0_sub(&VF(28), VU0_W, VF(28), VF(28));
        ee_load(&o0, EE_ADDR(o8, 0x0), 16);
        ee_load(&o1, EE_ADDR(o8, 0x10), 16);
        ee_load(&o2, EE_ADDR(o8, 0x20), 16);
        o3 = vu0_qmfc2(0);
        o4 = ee_pextlw(o1, o0);
        o5 = ee_pextuw(o1, o0);
        o6 = ee_pextlw(o3, o2);
        o7 = ee_pextuw(o3, o2);
        o0 = ee_pcpyld(o6, o4);
        o1 = ee_pcpyud(o4, o6);
        o2 = ee_pcpyld(o7, o5);
        o3 = ee_pcpyud(o5, o7);
        vu0_qmtc2(24, o0);
        vu0_qmtc2(25, o1);
        vu0_qmtc2(26, o2);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(24), vu0_bc(VF(28), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(25), vu0_bc(VF(28), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(28), 2));
        vu0_madd(&VF(29), VU0_XYZW, VF(0), vu0_bc(VF(28), 3));
        vu0_sub(&VF(29), VU0_W, VF(29), VF(29));
        vu0_add(&VF(29), VU0_W, VF(29), VF(0));
        vu0_store(EE_ADDR(o9, 0x0), 24);
        vu0_store(EE_ADDR(o9, 0x10), 25);
        vu0_store(EE_ADDR(o9, 0x20), 26);
        vu0_store(EE_ADDR(o9, 0x30), 29);
        EE_OUT(t0, o0);
        EE_OUT(t1, o1);
        EE_OUT(t2, o2);
        EE_OUT(t3, o3);
        EE_OUT(t4, o4);
        EE_OUT(t5, o5);
        EE_OUT(t6, o6);
        EE_OUT(t7, o7);
    }
#else
    __asm__ __volatile__("lqc2 vf24, 0x30(%8)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq %0, 0x0(%8)\n"
                         "lq %1, 0x10(%8)\n"
                         "lq %2, 0x20(%8)\n"
                         "qmfc2.ni %3, vf0\n"
                         "pextlw %4, %1, %0\n"
                         "pextuw %5, %1, %0\n"
                         "pextlw %6, %3, %2\n"
                         "pextuw %7, %3, %2\n"
                         "pcpyld %0, %6, %4\n"
                         "pcpyud %1, %4, %6\n"
                         "pcpyld %2, %7, %5\n"
                         "pcpyud %3, %5, %7\n"
                         "qmtc2.ni %0, vf24\n"
                         "qmtc2.ni %1, vf25\n"
                         "qmtc2.ni %2, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%9)\n"
                         "sqc2 vf25, 0x10(%9)\n"
                         "sqc2 vf26, 0x20(%9)\n"
                         "sqc2 vf29, 0x30(%9)\n"
                         : "=&r"(t0), "=&r"(t1), "=&r"(t2), "=&r"(t3), "=&r"(t4), "=&r"(t5), "=&r"(t6), "=&r"(t7)
                         : "r"(mtx), "r"(inv) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(out);
        EeReg o2 = EE_REG(inv);
        EeReg o3 = EE_REG(res);
        EeReg r2 = {{0}};
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_load(14, EE_ADDR(o2, 0x0));
        vu0_load(15, EE_ADDR(o2, 0x10));
        vu0_load(16, EE_ADDR(o2, 0x20));
        vu0_load(17, EE_ADDR(o2, 0x30));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o3, 0x0), 10);
        vu0_load(7, EE_ADDR(o3, 0x0));
        vu0_mul(&VF(7), VU0_X | VU0_Y, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        r2 = vu0_qmfc2(7);
        o0 = r2;
        EE_OUT(d2, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%3)\n"
                         "lqc2 vf7, 0x0(%3)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d2) : "r"(out), "r"(inv), "r"(res) : "$2", "memory");
#endif
    if (d2 < 0.039999995f) {
        scale = 0.17999998f / sqrtF(d2);
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(res);
            EeReg o2 = EE_REG(mtx);
            EeReg o3 = EE_REG(out);
            EeReg o4 = EE_REG((float)(scale));
            vu0_load(5, EE_ADDR(o1, 0x0));
            o0 = o4;
            vu0_qmtc2(6, o0);
            vu0_mul(&VF(5), VU0_X | VU0_Y, VF(5), vu0_bc(VF(6), 0));
            vu0_store(EE_ADDR(o1, 0x0), 5);
            vu0_load(8, EE_ADDR(o1, 0x0));
            vu0_load(14, EE_ADDR(o2, 0x0));
            vu0_load(15, EE_ADDR(o2, 0x10));
            vu0_load(16, EE_ADDR(o2, 0x20));
            vu0_load(17, EE_ADDR(o2, 0x30));
            vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
            vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
            vu0_store(EE_ADDR(o3, 0x0), 10);
            EE_OUT(t0, o0);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "mfc1 %0, %4\n"
                             "qmtc2.ni %0, vf6\n"
                             "vmulx.xy vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf8, 0x0(%1)\n"
                             "lqc2 vf14, 0x0(%2)\n"
                             "lqc2 vf15, 0x10(%2)\n"
                             "lqc2 vf16, 0x20(%2)\n"
                             "lqc2 vf17, 0x30(%2)\n"
                             "vmulax.xyzw ACC, vf14, vf8x\n"
                             "vmadday.xyzw ACC, vf15, vf8y\n"
                             "vmaddaz.xyzw ACC, vf16, vf8z\n"
                             "vmaddw.xyzw vf10, vf17, vf8w\n"
                             "sqc2 vf10, 0x0(%3)\n"
                             : "=&r"(t0) : "r"(res), "r"(mtx), "r"(out), "f"(scale) : "memory");
#endif
        ok = 1;
    }
    return ok;
}
