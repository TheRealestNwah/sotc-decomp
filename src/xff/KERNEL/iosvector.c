/* KERNEL vectors: fixed point conversions, random vectors, projections. */
#include "vu0.h"
#include "kernel/iosvector.h"

typedef int s128 __attribute__((mode(TI)));

typedef union { s128 q; float f[4]; int i[4]; } Vec4;

typedef float Vector[4] __attribute__((aligned(16)));

extern char RO_00042F70[];
extern int RO_00042F80[];
extern Vec4 YUnitVector;
extern Vec4 ZUnitVector;
extern Vec4 ZUnitVectorInv;

void iosFTOI15Vector(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vftoi15.xyzw vf6, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

void iosFTOI12Vector(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vftoi12.xyzw vf6, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

void iosFTOI4Vector(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vftoi4.xyzw vf6, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

void iosFTOI0Vector(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vftoi0.xyzw vf6, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

void iosITOF15Vector(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vitof15.xyzw vf6, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

void iosITOF12Vector(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vitof12.xyzw vf6, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

void iosITOF4Vector(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vitof4.xyzw vf6, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

void iosITOF0Vector(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vitof0.xyzw vf6, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

void iosGetStabXZVector(int *out, int *v)
{
    typedef int qword __attribute__((mode(TI)));
    *(volatile qword *)out = *(qword *)v;
    ((volatile int *)out)[1] = 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

void iosInitRandom(float a0)
{
    __asm__ __volatile__("mfc1 $6, %0\n"
                         "qmtc2.ni $6, vf5\n"
                         "vaddw.x vf6, vf5, vf0w\n"
                         "vadd.x vf5, vf5, vf5\n"
                         "vrinit R, vf5x\n"
                         "vrxor R, vf6x\n"
                         : : "f"(a0) : "$6");
}

float iosGetRandom(void)
{
    float r;
    __asm__ __volatile__("vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vrinit R, vf05x\n"
                         "vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vrnext.x vf05x, R\n"
                         "vsubw.x vf05, vf05, vf00w\n"
                         "qmfc2 $7, vf05\n"
                         "mtc1 $7, %0\n"
                         : "=f"(r) : : "$7");
    return r;
}

void iosGetRandomVector(void *a0)
{
    __asm__ __volatile__("vrnext.x vf5, R\n"
                         "vrnext.y vf5, R\n"
                         "vrnext.z vf5, R\n"
                         "vsubw.xyz vf5, vf5, vf0w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(a0) : "memory");
}

void iosGetDRandomVector(void *a0)
{
    __asm__ __volatile__("vrnext.x vf5, R\n"
                         "vrnext.y vf5, R\n"
                         "vrnext.z vf5, R\n"
                         "vsubw.xyz vf5, vf5, vf0w\n"
                         "vadd.xyz vf5, vf5, vf5\n"
                         "vsubw.xyz vf5, vf5, vf0w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(a0) : "memory");
}

void iosGetRandomVector0(void *a0)
{
    __asm__ __volatile__("vrnext.xyz vf5, R\n"
                         "vsubw.xyz vf5, vf5, vf0w\n"
                         "vrxor R, vf5x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(a0) : "memory");
}

void iosAbsVector(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vabs.xyzw vf6, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

void iosGetReflectVector(void *a0, void *a1, void *a2)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "vmul.xyz vf7, vf4, vf5\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vadd.xyzw vf6, vf0, vf0\n"
                         "vmulx.xyz vf5, vf5, vf7x\n"
                         "vmulw.xyz vf5, vf5, vf6w\n"
                         "vsub.xyz vf4, vf4, vf5\n"
                         "sqc2 vf4, 0x0(%0)\n"
                         : : "r"(a0), "r"(a1), "r"(a2) : "memory");
}

void iosDumpFVector(void)
{
}

void iosDumpIVector(void)
{
}

void iosGetArbitraryUpVectorElement(float *out, float *v)
{
    Vec4 t;
    float *axis;

    if (v[1] > 0.70699996f)
        axis = ZUnitVectorInv.f;
    else if (v[1] < -0.70699996f)
        axis = ZUnitVector.f;
    else
        axis = YUnitVector.f;
    vu0_cross(&t, v, axis);
    vu0_cross(out, &t, v);
}

void iosGetScaleInverseVector(float *out, float *scale)
{
    out[0] = 1.0f / scale[0];
    out[1] = 1.0f / scale[1];
    out[2] = 1.0f / scale[2];
    out[3] = 1.0f / scale[3];
}

void iosGetStabXYVector(int *out, int *v)
{
    typedef int qword __attribute__((mode(TI)));
    *(volatile qword *)out = *(qword *)v;
    ((volatile int *)out)[2] = 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

void iosGetStabYZVector(int *out, int *v)
{
    typedef int qword __attribute__((mode(TI)));
    *(volatile qword *)out = *(qword *)v;
    ((volatile int *)out)[0] = 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

float iosGetLengthPointToLine(float *out, float *start, float *end, float *point)
{
    Vec4 direction;
    float length, baseDot, pointDot;
    vu0_sub4(direction.f, end, start);
    length = vu0_length3(direction.f);
    baseDot = vu0_dot3(start, direction.f);
    pointDot = vu0_dot3(point, direction.f);
    baseDot = -baseDot;
    length *= length;
    baseDot += pointDot;
    baseDot /= length;
    vu0_scale4(out, direction.f, baseDot);
    return baseDot;
}

void iosGetInverseVectorXYZ(void *dst, void *src)
{
    vu0_scale3(dst, src, -1.0f);
}

void iosGetExceptAxisVector(float *out, float *v, float *axis)
{
    Vector t;
    float d;

    d = vu0_dot3(v, axis);
    __asm__ __volatile__("mfc1 $2, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(t), "r"(axis), "f"(d) : "$2", "memory");
    vu0_sub3(out, v, t);
}

float iosCalcFColorToBrightness(float *c)
{
    float t[4] __attribute__((aligned(16)));
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "lqc2 vf06, 0(%2)\n"
                         "vmul.xyzw vf05, vf05, vf06\n"
                         "sqc2 vf05, 0(%0)\n"
                         : : "r"(t), "r"(c), "r"(RO_00042F70) : "memory");
    return t[0] + t[1] + t[2];
}

void iosITOF15VectorXYZ(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vitof15.xyz vf6, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

void iosScaleColorTo255(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "vmul.xyzw vf5, vf4, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(RO_00042F80) : "memory");
}
