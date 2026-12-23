#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The foot of a perpendicular (from a point to a plane or line) and point distances to a line or segment. */

typedef float Vector[4] __attribute__((aligned(16)));

/* Like subtract, for the foot points' argument (no widening of the output address). */
static inline void subtractPtr(float *out, float *a, float *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(4, EE_ADDR(o1, 0));
        vu0_load(5, EE_ADDR(o2, 0));
        vu0_sub(&VF(6), VU0_XYZW, VF(4), VF(5));
        vu0_store(EE_ADDR(o0, 0), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0(%1)\n"
                         "lqc2 vf5, 0(%2)\n"
                         "vsub.xyzw vf6, vf4, vf5\n"
                         "sqc2 vf6, 0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
#endif
}

static inline void subtract(Vector out, Vector a, Vector b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG((unsigned long)out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(4, EE_ADDR(o1, 0));
        vu0_load(5, EE_ADDR(o2, 0));
        vu0_sub(&VF(6), VU0_XYZW, VF(4), VF(5));
        vu0_store(EE_ADDR(o0, 0), 6);
    }
#else
    __asm__ __volatile__(
        "lqc2 vf4, 0(%1)\n" "lqc2 vf5, 0(%2)\n"
        "vsub.xyzw vf6, vf4, vf5\n" "sqc2 vf6, 0(%0)\n"
        : : "r"((unsigned long)out), "r"(a), "r"(b) : "memory");
#endif
}

static inline float dotXYZ(Vector a, Vector b)
{
    float result;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(4, EE_ADDR(o1, 0));
        vu0_load(5, EE_ADDR(o2, 0));
        vu0_mul(&VF(5), VU0_XYZ, VF(4), VF(5));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        r2 = vu0_qmfc2(5);
        o0 = r2;
        EE_OUT(result, o0);
    }
#else
    __asm__ __volatile__(
        "lqc2 vf4, 0(%1)\n" "lqc2 vf5, 0(%2)\n"
        "vmul.xyz vf5, vf4, vf5\n"
        "vaddy.x vf5, vf5, vf5y\n" "vaddz.x vf5, vf5, vf5z\n"
        "qmfc2 $2, vf5\n" "mtc1 $2, %0\n"
        : "=f"(result) : "r"(a), "r"(b) : "$2");
#endif
    return result;
}

static inline float squareLengthXYZ(Vector a)
{
    float result;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg r2 = {{0}};
        vu0_load(4, EE_ADDR(o1, 0));
        vu0_mul(&VF(5), VU0_XYZ, VF(4), VF(4));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        r2 = vu0_qmfc2(5);
        o0 = r2;
        EE_OUT(result, o0);
    }
#else
    __asm__ __volatile__(
        "lqc2 vf4, 0(%1)\n" "vmul.xyz vf5, vf4, vf4\n"
        "vaddy.x vf5, vf5, vf5y\n" "vaddz.x vf5, vf5, vf5z\n"
        "qmfc2 $2, vf5\n" "mtc1 $2, %0\n"
        : "=f"(result) : "r"(a) : "$2");
#endif
    return result;
}

static inline void scaleAdd(Vector out, Vector direction, float t, Vector offset)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(direction);
        EeReg o2 = EE_REG((float)(t));
        EeReg o3 = EE_REG(offset);
        EeReg r8 = {{0}};
        vu0_load(7, EE_ADDR(o3, 0));
        vu0_load(4, EE_ADDR(o1, 0));
        r8 = o2;
        vu0_qmtc2(5, r8);
        vu0_mul(&VF(6), VU0_XYZW, VF(4), vu0_bc(VF(5), 0));
        vu0_add(&VF(5), VU0_XYZW, VF(6), VF(7));
        vu0_store(EE_ADDR(o0, 0), 5);
    }
#else
    __asm__ __volatile__(
        "lqc2 vf7, 0(%3)\n" "lqc2 vf4, 0(%1)\n"
        "mfc1 $8, %2\n" "qmtc2 $8, vf5\n"
        "vmulx.xyzw vf6, vf4, vf5x\n"
        "vadd.xyzw vf5, vf6, vf7\n" "sqc2 vf5, 0(%0)\n"
        : : "r"(out), "r"(direction), "f"(t), "r"(offset) : "$8", "memory");
#endif
}

static inline float lengthXYZ(Vector a)
{
    float result;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg r2 = {{0}};
        vu0_load(4, EE_ADDR(o1, 0));
        vu0_mul(&VF(5), VU0_XYZ, VF(4), VF(4));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        vu0_sqrtq(VF(5).f[0]);
        vu0_add(&VF(5), VU0_X, VF(0), vu0_qreg());
        r2 = vu0_qmfc2(5);
        o0 = r2;
        EE_OUT(result, o0);
    }
#else
    __asm__ __volatile__(
        "lqc2 vf4, 0(%1)\n" "vmul.xyz vf5, vf4, vf4\n"
        "vaddy.x vf5, vf5, vf5y\n" "vaddz.x vf5, vf5, vf5z\n"
        "vsqrt Q, vf5x\n" "vwaitq\n" "vaddq.x vf5, vf0, Q\n"
        "qmfc2 $2, vf5\n" "mtc1 $2, %0\n"
        : "=f"(result) : "r"(a) : "$2");
#endif
    return result;
}

/* CalcFootVec gives the offset from the segment a-b, CalcFootPos the point itself; n is the normal. */
void CalcFootVec(float *out, float *a, float *b, float *n)
{
    float tmp[4] __attribute__((aligned(16)));
    float d;
    float nn;
    float s;

    subtractPtr(tmp, b, a);
    d = dotXYZ(tmp, n);
    nn = squareLengthXYZ(n);
    s = -d / nn;
    scaleAdd(out, n, s, tmp);
}

void CalcFootPos(float *out, float *a, float *b, float *n)
{
    float tmp[4] __attribute__((aligned(16)));
    float d;
    float nn;
    float s;

    subtractPtr(tmp, b, a);
    d = dotXYZ(tmp, n);
    nn = squareLengthXYZ(n);
    s = -d / nn;
    scaleAdd(out, n, s, b);
}

float CalcDistancePointAnd2Point(Vector point, Vector a, Vector b)
{
    Vector perpendicular;
    Vector direction;
    Vector offset;
    float dot;
    float squareLength;
    float t;
    subtract(direction, b, a);
    subtract(offset, a, point);
    dot = dotXYZ(offset, direction);
    squareLength = squareLengthXYZ(direction);
    t = -dot / squareLength;
    if (t < 0.0f || t > 1.0f)
        return -1.0f;
    scaleAdd(perpendicular, direction, t, offset);
    return lengthXYZ(perpendicular);
}

float CalcDistancePointAndLine(Vector point, Vector origin, Vector direction)
{
    Vector perpendicular;
    Vector offset;
    float dot;
    float squareLength;
    float t;
    subtract(offset, origin, point);
    dot = dotXYZ(offset, direction);
    squareLength = squareLengthXYZ(direction);
    t = -dot / squareLength;
    scaleAdd(perpendicular, direction, t, offset);
    return lengthXYZ(perpendicular);
}
