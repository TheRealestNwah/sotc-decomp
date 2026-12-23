/* KERNEL Bezier curves. */
#include "vu0.h"
#include "kernel/iosbezier.h"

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
    vu0_lerp3(out, a, b, alpha);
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
