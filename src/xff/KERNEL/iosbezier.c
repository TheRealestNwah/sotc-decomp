/* KERNEL Bezier curves. */
#include "vu0.h"
#include "kernel/iosbezier.h"

/* out = b + (a - b) * t */
static inline void lerpXYZ(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

float iosCubicBezier(float *coefficients, float t)
{
    float u = 1.0f - t;

    return u * u * coefficients[0] + 2.0f * u * t * coefficients[1] + t * t * coefficients[2];
}

static inline float cubicBezier(float *coefficients, float t)
{
    float u = 1.0f - t;
    return u * u * coefficients[0] + 2.0f * u * t * coefficients[1] + t * t * coefficients[2];
}

void iosCubicInterVectorXYZ(float *out, float *a, float *b, float *coefficients, float t)
{
    float alpha = cubicBezier(coefficients, t);
    lerpXYZ(out, a, b, alpha);
}

float iosFourthBezier(float *coefficients, float t)
{
    float t2 = t * t;
    float u = 1.0f - t;
    float u2 = u * u;

    return u2 * u * coefficients[0] + u2 * 3.0f * t * coefficients[1] + u * 3.0f * t2 * coefficients[2] + t2 * t * coefficients[3];
}

void iosCubicBezierVectorXYZ(float *out, Vector *p, float t)
{
    Vector tmp;
    float u = 1.0f - t;

    vu0_scale3(out, p[0], u * u);
    vu0_scale3(tmp, p[1], (u + u) * t);
    vu0_add3(out, out, tmp);
    vu0_scale3(tmp, p[2], t * t);
    vu0_add3(out, out, tmp);
}
