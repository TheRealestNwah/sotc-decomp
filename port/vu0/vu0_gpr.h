/* The EE's side of Game code's own inline asm on the port: 128-bit general
 * registers, loads and stores, moves to and from VU0, and the parallel (MMI)
 * operations. VU0's own operations are in vu0_regs.h. */
#ifndef VU0_GPR_H
#define VU0_GPR_H

#include <stdint.h>

#include "vu0_regs.h"

typedef union {
    uint32_t w[4];
    uint16_t h[8];
    uint8_t b[16];
    float f[4];
} EeReg;

/* A register holding a C value's bits, as an asm input operand would. */
#define EE_REG(x)                                                        \
    __extension__({                                                      \
        __typeof__(0 ? (x) : (x)) ee_v_ = (x);                           \
        EeReg ee_r_ = {{0}};                                             \
        __builtin_memcpy(&ee_r_, &ee_v_, sizeof ee_v_);                            \
        ee_r_;                                                           \
    })

/* Writes an asm output operand. No address of dst is taken: it may be a
 * register variable. */
#define EE_OUT(dst, r)                                                   \
    do {                                                                 \
        __typeof__(dst) ee_o_;                                           \
        __builtin_memcpy(&ee_o_, &(r), sizeof ee_o_);                              \
        (dst) = ee_o_;                                                   \
    } while (0)

/* The address in a base register plus an offset. */
#define EE_ADDR(r, off) ((void *)((uintptr_t)(r).w[0] + (off)))

/* lq, ld, lw, lwc1 and sq, sd, sw, swc1; size is in bytes. */
static inline void ee_load(EeReg *d, const void *p, int size)
{
    EeReg r = {{0}};
    __builtin_memcpy(&r, p, size);
    *d = r;
}

static inline void ee_store(void *p, EeReg s, int size)
{
    __builtin_memcpy(p, &s, size);
}

static inline void vu0_qmtc2(int n, EeReg s)
{
    __builtin_memcpy(&vu0_vf[n], &s, 16);
}

static inline EeReg vu0_qmfc2(int n)
{
    EeReg r;
    __builtin_memcpy(&r, &vu0_vf[n], 16);
    return r;
}

/* cfc2 from $vi22, which reads Q. */
static inline EeReg vu0_cfc2q(void)
{
    EeReg r = {{0}};
    r.f[0] = vu0_q;
    return r;
}

/* The MMI operations, with the operands in instruction order (rs, rt). */
static inline EeReg ee_pextlw(EeReg s, EeReg t)
{
    EeReg r = {{t.w[0], s.w[0], t.w[1], s.w[1]}};
    return r;
}

static inline EeReg ee_pextuw(EeReg s, EeReg t)
{
    EeReg r = {{t.w[2], s.w[2], t.w[3], s.w[3]}};
    return r;
}

static inline EeReg ee_pcpyld(EeReg s, EeReg t)
{
    EeReg r = {{t.w[0], t.w[1], s.w[0], s.w[1]}};
    return r;
}

static inline EeReg ee_pcpyud(EeReg s, EeReg t)
{
    EeReg r = {{s.w[2], s.w[3], t.w[2], t.w[3]}};
    return r;
}

static inline EeReg ee_pextlh(EeReg s, EeReg t)
{
    EeReg r;
    for (int i = 0; i < 4; i++) {
        r.h[2 * i] = t.h[i];
        r.h[2 * i + 1] = s.h[i];
    }
    return r;
}

static inline EeReg ee_pextlb(EeReg s, EeReg t)
{
    EeReg r;
    for (int i = 0; i < 8; i++) {
        r.b[2 * i] = t.b[i];
        r.b[2 * i + 1] = s.b[i];
    }
    return r;
}

static inline EeReg ee_ppach(EeReg s, EeReg t)
{
    EeReg r;
    for (int i = 0; i < 4; i++) {
        r.h[i] = t.h[2 * i];
        r.h[i + 4] = s.h[2 * i];
    }
    return r;
}

static inline EeReg ee_ppacb(EeReg s, EeReg t)
{
    EeReg r;
    for (int i = 0; i < 8; i++) {
        r.b[i] = t.b[2 * i];
        r.b[i + 8] = s.b[2 * i];
    }
    return r;
}

static inline EeReg ee_pceqw(EeReg s, EeReg t)
{
    EeReg r;
    for (int i = 0; i < 4; i++)
        r.w[i] = s.w[i] == t.w[i] ? 0xFFFFFFFFu : 0;
    return r;
}

static inline EeReg ee_psrlw(EeReg t, int shift)
{
    for (int i = 0; i < 4; i++)
        t.w[i] >>= shift;
    return t;
}

#endif
