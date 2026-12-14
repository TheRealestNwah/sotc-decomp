/*
 * VU arithmetic that differs from plain C floats, shared by the VU1
 * reference interpreter (vu1.c) and the C translations of the microprograms
 * (vu1_mc_*.c), so both give the same bits for the same operations.
 *
 * Ordinary add, subtract and multiply are plain C float operations (the
 * port builds with -ffp-contract=off, so a*b+c is never fused). What VU
 * hardware does differently is kept here: MAX/MINI compare the bit
 * patterns as sign-magnitude integers, FTOI saturates, and division by zero
 * gives the largest float with the quotient's sign instead of infinity.
 */
#ifndef SOTC_PORT_RENDER_VU1_OPS_H
#define SOTC_PORT_RENDER_VU1_OPS_H

#include <float.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

static inline uint32_t vu1_bits(float f)
{
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}

static inline float vu1_float(uint32_t u)
{
    float f;
    memcpy(&f, &u, 4);
    return f;
}

/* Orders floats as the VU's MAX/MINI do: as sign-magnitude integers. */
static inline int32_t vu1_order_key(float f)
{
    uint32_t u = vu1_bits(f);
    return (u & 0x80000000u) ? -(int32_t)(u & 0x7FFFFFFFu) - 1 : (int32_t)u;
}

static inline float vu1_max(float a, float b)
{
    return vu1_order_key(a) >= vu1_order_key(b) ? a : b;
}

static inline float vu1_min(float a, float b)
{
    return vu1_order_key(a) < vu1_order_key(b) ? a : b;
}

/* FTOI0/4/12/15: float * 2^shift truncated toward zero, saturating. */
static inline int32_t vu1_ftoi(float f, int shift)
{
    double d = (double)f * (double)(1u << shift);
    if (d != d)
        return 0;
    if (d >= 2147483647.0)
        return INT32_MAX;
    if (d <= -2147483648.0)
        return INT32_MIN;
    return (int32_t)d;
}

/* ITOF0/4/12/15. */
static inline float vu1_itof(int32_t i, int shift)
{
    return (float)((double)i / (double)(1u << shift));
}

/* DIV: x / y, with the VU's answer (largest float, quotient's sign) for y == 0. */
static inline float vu1_div(float x, float y)
{
    if (y == 0.0f) {
        uint32_t sign = (vu1_bits(x) ^ vu1_bits(y)) & 0x80000000u;
        return vu1_float(sign | 0x7F7FFFFFu);
    }
    return x / y;
}

/* SQRT: sqrt(|y|). */
static inline float vu1_sqrt(float y)
{
    return sqrtf(fabsf(y));
}

/* RSQRT: x / sqrt(|y|), with the DIV rule for y == 0. */
static inline float vu1_rsqrt(float x, float y)
{
    return vu1_div(x, sqrtf(fabsf(y)));
}

/* CLIP's judgement of (x, y, z) against |w|: +x -x +y -y +z -z in bits 0-5. */
static inline uint32_t vu1_clip_bits(float x, float y, float z, float w)
{
    float lim = fabsf(w);
    return (uint32_t)(x > lim) | (uint32_t)(x < -lim) << 1 | (uint32_t)(y > lim) << 2 | (uint32_t)(y < -lim) << 3 |
           (uint32_t)(z > lim) << 4 | (uint32_t)(z < -lim) << 5;
}

#endif
