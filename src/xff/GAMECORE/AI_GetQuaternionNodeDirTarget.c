typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

#define ROTATE_VECTOR(out, vec, quat) \
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n" \
                         "vaddw.xyz vf12, vf0, vf0w\n" \
                         "lqc2 vf11, 0x0(%2)\n" \
                         "vmr32.w vf14, vf0\n" \
                         "vmr32.w vf15, vf0\n" \
                         "vmr32.w vf16, vf0\n" \
                         "vopmula.xyz ACC, vf11, vf12\n" \
                         "vmadd.xyz vf11, vf0, vf0\n" \
                         "vmadd.xyz vf10, vf11, vf12\n" \
                         "vmul.xyz vf13, vf11, vf10\n" \
                         "vopmula.xyz ACC, vf11, vf10\n" \
                         "vmaddw.xyz vf15, vf10, vf11w\n" \
                         "vmsubw.xyz vf16, vf10, vf11w\n" \
                         "vopmula.xyz ACC, vf13, vf12\n" \
                         "vmadd.xyz vf17, vf13, vf12\n" \
                         "vopmula.xyz ACC, vf15, vf12\n" \
                         "vmadd.xyz vf15, vf0, vf0\n" \
                         "vsub.xyz vf14, vf12, vf17\n" \
                         "vmove.yz vf17, vf14\n" \
                         "vmove.y vf14, vf16\n" \
                         "vmove.y vf16, vf15\n" \
                         "vmove.y vf15, vf17\n" \
                         "vmove.z vf14, vf15\n" \
                         "vmove.z vf15, vf16\n" \
                         "vmove.z vf16, vf17\n" \
                         "vmulax.xyzw ACC, vf14, vf8x\n" \
                         "vmadday.xyzw ACC, vf15, vf8y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf8z\n" \
                         "vmaddw.xyzw vf10, vf0, vf8w\n" \
                         "sqc2 vf10, 0x0(%0)\n" \
                         : : "r"(out), "r"(vec), "r"(quat) : "memory")

static inline void rotateToTemp(Vec4 *dest, float *quat, Vec4 *vec)
{
    register Vec4 *out asm("$2") = dest;
    ROTATE_VECTOR(out, vec, quat);
}

extern char XUnitVector[];
extern char YUnitVector[];
extern char ZUnitVector[];
extern int AI_CheckNoAngleVec(float *, float *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularizeRadian(void *, void *, float);
extern float iosGetACosfExact(float);
extern void iosAbsVector(void *, void *);

static inline void vecSub(void *o, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(o), "r"(a), "r"(b));
}

static inline void vecNormalize(void *o, void *a)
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
                         : : "r"(o), "r"(a) : "memory");
}

static inline void vecCross(void *o, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(o), "r"(a), "r"(b) : "memory");
}

static inline float vecDot(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline float lengthSquared(void *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void quatMul(void *a, void *o)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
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
                         "sqc2 vf13, 0x0(%1)\n"
                         : : "r"(a), "r"(o) : "memory");
}

int AI_GetQuaternionNodeDirTarget(Vec4 *out0, Vec4 *pos, Vec4 *offset, Vec4 *direction, Vec4 *target)
{
    register Vec4 *outq asm("$19") = out0;
    Vec4 projected;
    Vec4 delta;
    Vec4 axis;
    Vec4 q1;
    Vec4 q2;
    Vec4 q3;
    Vec4 targetUnit;
    Vec4 offsetUnit;
    Vec4 rotatedUnit;
    Vec4 residualUnit;
    Vec4 forwardAxis;
    Vec4 unitDirection;
    Vec4 unitDelta;
    Vec4 reference;
    Vec4 absolute;

    vecSub(&delta, target, pos);
    if (AI_CheckNoAngleVec(offset->f, direction->f) != 0) {
        register int result asm("$2");
        float angleBetween, remainingSq, distance;
        register float offsetSq asm("$f12");
        register float distanceSq asm("$f3");
        register float offsetLength asm("$f0");
        {
            register Vec4 *first asm("$4") = &q1;
            register char *forward asm("$5") = ZUnitVector;

            GetDifferencialQuaternionWithNoRegularize(first, forward, direction, YUnitVector);
        }
        rotateToTemp(&projected, q1.f, offset);
        projected.f[2] = 0;
        vecNormalize(&targetUnit, &delta);
        vecNormalize(&offsetUnit, &projected);
        vecCross(&axis, &targetUnit, &offsetUnit);
        vecNormalize(&axis, &axis);
        angleBetween = iosGetACosfExact(vecDot(&offsetUnit, &targetUnit));
        offsetSq = lengthSquared(&projected);
        distanceSq = lengthSquared(&delta);
        /* The length difference fills the failure branch delay slot. */
        result = 0;
        __asm__("" : "+f"(offsetSq), "+f"(distanceSq), "+r"(result));
        remainingSq = distanceSq - offsetSq;
        if (distanceSq < offsetSq)
            return result;
        offsetLength = fsqrt(offsetSq);
        distance = fsqrt(distanceSq);
        {
            float angle = angleBetween - iosGetACosfExact((remainingSq - offsetSq - distanceSq) / (offsetLength * -2.0f * distance));
            Vec4 *second = &q2;
            SetQuaternionByAxisRotateVWithNoRegularizeRadian(second, &axis, angle);
            /* The next rotation forms a fresh address for q2. */
            __asm__("" : "+r"(second) : : "memory");
            rotateToTemp(&projected, second->f, &projected);
        }
        {
            register Vec4 *vec asm("$3") = (Vec4 *)ZUnitVector;
            register Vec4 *out asm("$4") = &forwardAxis;
            register float *quat asm("$2") = q2.f;
            ROTATE_VECTOR(out, vec, quat);
        }
        {
            Vec4 *rotated = &rotatedUnit;
            Vec4 *residual;

            rotatedUnit.q = projected.q;
            vecNormalize(rotated, rotated);
            residual = &residualUnit;
            vecSub(residual, &delta, &projected);
            vecNormalize(residual, residual);
            GetDifferencialQuaternionWithNoRegularize(&q3, residual, &forwardAxis, rotated);
        }
        {
            Vec4 *dest = outq;
            dest->q = q1.q;
            quatMul(&q2, dest);
            quatMul(&q3, dest);
        }
        return 1;
    } else {
        int i;
        iosAbsVector(&absolute, &delta);
        vecNormalize(&unitDirection, direction);
        vecNormalize(&unitDelta, &delta);
        /* Pick a perpendicular reference axis from the dominant component. */
        if (absolute.f[0] > absolute.f[1] && absolute.f[2] < absolute.f[0])
            i = 0;
        else if (!(absolute.f[2] < absolute.f[1]))
            i = 2;
        else
            i = 1;
        switch (i) {
        case 0:
            reference.q = ((Vec4 *)YUnitVector)->q;
            break;
        case 1:
            reference.q = ((Vec4 *)ZUnitVector)->q;
            break;
        case 2:
            reference.q = ((Vec4 *)XUnitVector)->q;
            break;
        }
        GetDifferencialQuaternionWithNoRegularize(outq, &unitDelta, &unitDirection, &reference);
        return 1;
    }
}
