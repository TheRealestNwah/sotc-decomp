#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The gecko tail: the quaternion update and the start and stop of its collision process. */
#include "port.h"
#include "common.h"

typedef union { s128 q; float f[4]; } Vec4;

extern char *GetScriptCharacterClass(int);
extern char *GetLayoutClass(int);
extern char *GetCollisionDBPlane(char *);
extern void AI_GetNegaVector(void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void SetCharacterObjCollisionProcFlag(void *, int);
extern char XUnitVector[];
extern char YUnitVector[];

static inline void quatRotateVector(Vec4 *out0, float *quat0, Vec4 *vec0)
{
    register Vec4 *vec = vec0;
    register Vec4 *out = out0;
    register float *quat REGPIN("$3") = quat0; /* pinned to match */
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(vec);
        EeReg o1 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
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
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

static void gextailUpdateQuat(int obj)
{
    char sp[0x40] __attribute__((aligned(16)));
    char *s1;
    char *lc;
    float dot;
    char *n;

    s1 = *(char **)(GetScriptCharacterClass(obj) + 0x1200);
    lc = GetLayoutClass(obj);
    if (*(int *)(lc + 0x124) != 0) {
        n = GetCollisionDBPlane(lc + 0xC0);
        *(s128 *)sp = *(s128 *)n;
    } else {
        if (*(int *)(s1 + 0x2C) == 0)
            return;
        *(s128 *)sp = *(s128 *)(s1 + 0x40);
    }
    quatRotateVector((Vec4 *)(sp + 0x20), (float *)(s1 + 0x70), (Vec4 *)XUnitVector);
    do {
        quatRotateVector((Vec4 *)(sp + 0x30), (float *)(s1 + 0x70), (Vec4 *)YUnitVector);
    } while (0);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(sp + 0x10);
        EeReg o1 = EE_REG(sp + 0x20);
        EeReg o2 = EE_REG(sp);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_opmula(VF(5), VF(6));
        vu0_opmsub(&VF(7), VF(6), VF(5));
        vu0_sub(&VF(7), VU0_W, VF(7), VF(7));
        vu0_store(EE_ADDR(o0, 0x0), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vopmula.xyz ACC, vf5, vf6
"
                         "vopmsub.xyz vf7, vf6, vf5
"
                         "vsub.w vf7, vf7, vf7
"
                         "sqc2 vf7, 0x0(%0)
"
                         : : "r"(sp + 0x10), "r"(sp + 0x20), "r"(sp) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(sp + 0x10);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "vmul.xyz vf7, vf5, vf5
"
                         "vmulax.w ACC, vf0, vf7x
"
                         "vmadday.w ACC, vf0, vf7y
"
                         "vmaddz.w vf7, vf0, vf7z
"
                         "vrsqrt Q, vf0w, vf7w
"
                         "vwaitq
"
                         "vmulq.xyz vf5, vf5, Q
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(sp + 0x10) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(sp);
        EeReg o2 = EE_REG(sp + 0x30);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        r2 = vu0_qmfc2(6);
        o0 = r2;
        EE_OUT(dot, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vaddw.x vf7, vf0, vf0w
"
                         "vmul.xyz vf6, vf5, vf6
"
                         "vaddax.x ACC, vf0, vf6x
"
                         "vmadday.x ACC, vf7, vf6y
"
                         "vmaddz.x vf6, vf7, vf6z
"
                         "qmfc2.ni $2, vf6
"
                         "mtc1 $2, %0
"
                         : "=f"(dot) : "r"(sp), "r"(sp + 0x30) : "$2");
#endif
    if (dot < 0.0f) {
        AI_GetNegaVector(sp + 0x10, sp + 0x10);
        AI_GetNegaVector(sp, sp);
    }
    GetQuaternionByAxisDirZY(s1 + 0x60, sp + 0x10, sp);
}

void gextailStopColProc(void *actor)
{
    SetCharacterObjCollisionProcFlag(actor, 0);
}

void gextailStartColProc(void *actor)
{
    SetCharacterObjCollisionProcFlag(actor, 1);
}
