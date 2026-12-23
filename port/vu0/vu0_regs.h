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

#include <float.h>
#include <math.h>
#include <string.h>

typedef struct {
    float f[4];
} Vu0Reg;

extern Vu0Reg vu0_vf[32];
extern Vu0Reg vu0_acc;
extern float vu0_q;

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
    vu0_q = sqrtf(fabsf(t));
}

/* vrsqrt Q, s, t */
static inline void vu0_rsqrtq(float s, float t)
{
    vu0_q = t == 0.0f ? copysignf(FLT_MAX, s) : s / sqrtf(fabsf(t));
}

/* lqc2 and sqc2 */
static inline void vu0_load(int n, const void *p)
{
    memcpy(&vu0_vf[n], p, 16);
}

static inline void vu0_store(void *p, int n)
{
    memcpy(p, &vu0_vf[n], 16);
}

/* qmtc2 of one float: the upper fields are never read, so they are zeroed. */
static inline void vu0_mtc(int n, float x)
{
    Vu0Reg r = {{x, 0.0f, 0.0f, 0.0f}};
    vu0_vf[n] = r;
}

#endif
