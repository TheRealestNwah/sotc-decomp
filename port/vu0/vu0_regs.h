/* VU0 macro mode on the port: the register file and the operations the port's
 * versions of Game code's inline asm are written with. One call per
 * instruction, in the Original's order, so registers, the accumulator and Q
 * carry over between helpers as they do on the PS2.
 *
 * Floats are native IEEE (ADR 0018). Unlike VU0, results can be infinite, NaN
 * or denormal, rounding is to nearest and nothing saturates. Only Q follows
 * VU0 where the difference would break code: division by zero gives +-FLT_MAX,
 * so normalizing a zero vector gives zero, and square roots take |x|.
 *
 * Source operands are passed by value, so a destination may also be a source.
 * vf0 is (0, 0, 0, 1); don't write it. */
#ifndef VU0_REGS_H
#define VU0_REGS_H

/* Builtins rather than <math.h> and <string.h>: some Game files declare
 * memcpy, strlen and others with their own types. */
#include <float.h>

typedef struct {
    float f[4];
} Vu0Reg;

extern Vu0Reg vu0_vf[32];
extern Vu0Reg vu0_acc;
extern float vu0_q;
extern int vu0_clip;  /* vi18, the clipping flags */
extern unsigned vu0_r; /* R, the random number register */

/* Field masks (the .xyzw suffix). */
enum { VU0_X = 1, VU0_Y = 2, VU0_Z = 4, VU0_W = 8, VU0_XYZ = 7, VU0_XYZW = 15 };

#define VF(n) vu0_vf[n]

/* A broadcast operand: vf6x is vu0_bc(VF(6), 0). */
static inline Vu0Reg vu0_bc(Vu0Reg v, int c)
{
    Vu0Reg r = {{v.f[c], v.f[c], v.f[c], v.f[c]}};
    return r;
}

#define VU0_OP(name, expr)                                               \
    static inline void name(Vu0Reg *d, int mask, Vu0Reg s, Vu0Reg t)     \
    {                                                                    \
        for (int i = 0; i < 4; i++)                                      \
            if (mask & (1 << i))                                         \
                d->f[i] = (expr);                                        \
    }

/* vadd, vsub, vmul; with d = &vu0_acc: vadda, vmula. */
VU0_OP(vu0_add, s.f[i] + t.f[i])
VU0_OP(vu0_sub, s.f[i] - t.f[i])
VU0_OP(vu0_mul, s.f[i] * t.f[i])
/* vmadd, vmsub; with d = &vu0_acc: vmadda, vmsuba. */
VU0_OP(vu0_madd, vu0_acc.f[i] + s.f[i] * t.f[i])
VU0_OP(vu0_msub, vu0_acc.f[i] - s.f[i] * t.f[i])

/* vopmula.xyz ACC, s, t */
static inline void vu0_opmula(Vu0Reg s, Vu0Reg t)
{
    vu0_acc.f[0] = s.f[1] * t.f[2];
    vu0_acc.f[1] = s.f[2] * t.f[0];
    vu0_acc.f[2] = s.f[0] * t.f[1];
}

/* vopmsub.xyz d, s, t */
static inline void vu0_opmsub(Vu0Reg *d, Vu0Reg s, Vu0Reg t)
{
    d->f[0] = vu0_acc.f[0] - s.f[1] * t.f[2];
    d->f[1] = vu0_acc.f[1] - s.f[2] * t.f[0];
    d->f[2] = vu0_acc.f[2] - s.f[0] * t.f[1];
}

static inline void vu0_move(Vu0Reg *d, int mask, Vu0Reg s)
{
    for (int i = 0; i < 4; i++)
        if (mask & (1 << i))
            d->f[i] = s.f[i];
}

/* vmr32: the fields rotated down one (x takes y, w takes x). */
static inline void vu0_mr32(Vu0Reg *d, int mask, Vu0Reg s)
{
    Vu0Reg r = {{s.f[1], s.f[2], s.f[3], s.f[0]}};
    vu0_move(d, mask, r);
}

/* vsqrt Q, t */
static inline void vu0_sqrtq(float t)
{
    vu0_q = __builtin_sqrtf(__builtin_fabsf(t));
}

/* vrsqrt Q, s, t */
static inline void vu0_rsqrtq(float s, float t)
{
    vu0_q = t == 0.0f ? __builtin_copysignf(FLT_MAX, s) : s / __builtin_sqrtf(__builtin_fabsf(t));
}

/* lqc2 and sqc2 */
static inline void vu0_load(int n, const void *p)
{
    __builtin_memcpy(&vu0_vf[n], p, 16);
}

static inline void vu0_store(void *p, int n)
{
    __builtin_memcpy(p, &vu0_vf[n], 16);
}

/* qmtc2 of one float: the upper fields are never read, so they are zeroed. */
static inline void vu0_mtc(int n, float x)
{
    Vu0Reg r = {{x, 0.0f, 0.0f, 0.0f}};
    vu0_vf[n] = r;
}

/* qmtc2: the value's bytes in the low fields, the rest zero. */
static inline Vu0Reg vu0_bits(const void *p, unsigned size)
{
    Vu0Reg r = {{0.0f, 0.0f, 0.0f, 0.0f}};
    __builtin_memcpy(&r, p, size < 16 ? size : 16);
    return r;
}

/* Q as an operand (vmulq and the rest). */
static inline Vu0Reg vu0_qreg(void)
{
    Vu0Reg r = {{vu0_q, vu0_q, vu0_q, vu0_q}};
    return r;
}

VU0_OP(vu0_max, s.f[i] > t.f[i] ? s.f[i] : t.f[i])
VU0_OP(vu0_mini, s.f[i] < t.f[i] ? s.f[i] : t.f[i])

/* vdiv Q, s, t */
static inline void vu0_divq(float s, float t)
{
    vu0_q = t == 0.0f ? (__builtin_signbit(s) != __builtin_signbit(t) ? -FLT_MAX : FLT_MAX) : s / t;
}

/* vftoi0/4/12/15: to fixed point, rounding toward zero and saturating. */
static inline void vu0_ftoi(Vu0Reg *d, int mask, Vu0Reg s, int frac)
{
    for (int i = 0; i < 4; i++)
        if (mask & (1 << i)) {
            float x = s.f[i] * (float)(1 << frac);
            int v = x >= 2147483648.0f ? 0x7FFFFFFF : x > -2147483648.0f ? (int)x : -0x7FFFFFFF - 1;
            __builtin_memcpy(&d->f[i], &v, 4);
        }
}

/* vitof0/4/12/15 */
static inline void vu0_itof(Vu0Reg *d, int mask, Vu0Reg s, int frac)
{
    for (int i = 0; i < 4; i++)
        if (mask & (1 << i)) {
            int v;
            __builtin_memcpy(&v, &s.f[i], 4);
            d->f[i] = (float)v / (float)(1 << frac);
        }
}

/* vclipw.xyz s, t: shifts in x > |w|, x < -|w|, then y and z. */
static inline void vu0_clipw(Vu0Reg s, Vu0Reg t)
{
    float w = __builtin_fabsf(t.f[3]);
    int flags = 0;
    for (int i = 0; i < 3; i++)
        flags |= ((s.f[i] > w) | (s.f[i] < -w) << 1) << (2 * i);
    vu0_clip = (vu0_clip << 6 | flags) & 0xFFFFFF;
}

/* vrnext: steps R and writes it, a float in [1, 2), to the masked fields. */
static inline void vu0_rnext(Vu0Reg *d, int mask)
{
    unsigned bit = ((vu0_r >> 4) ^ (vu0_r >> 22)) & 1;
    vu0_r = (((vu0_r << 1) ^ bit) & 0x7FFFFF) | 0x3F800000;
    for (int i = 0; i < 4; i++)
        if (mask & (1 << i))
            __builtin_memcpy(&d->f[i], &vu0_r, 4);
}

#endif
