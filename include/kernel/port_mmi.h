/* The EE multimedia (128-bit integer) instructions KERNEL's asm uses, in C for
 * the Native port. Operands point at 16 bytes and may overlap the result. */
#ifndef KERNEL_PORT_MMI_H
#define KERNEL_PORT_MMI_H

#include <stdint.h>

#define MMI_OP(name, type, lanes, expr)                                 \
    static inline void name(void *d, const void *s, const void *t)      \
    {                                                                   \
        type a[lanes], b[lanes], r[lanes];                              \
        int i;                                                          \
        __builtin_memcpy(a, s, 16);                                     \
        __builtin_memcpy(b, t, 16);                                     \
        for (i = 0; i < lanes; i++)                                     \
            r[i] = (expr);                                              \
        __builtin_memcpy(d, r, 16);                                     \
    }

static inline int32_t mmi_clampw(int64_t v)
{
    return v > INT32_MAX ? INT32_MAX : v < INT32_MIN ? INT32_MIN : (int32_t)v;
}

MMI_OP(mmi_paddub, uint8_t, 16, a[i] + b[i] > 0xFF ? 0xFF : a[i] + b[i])
MMI_OP(mmi_paddw, uint32_t, 4, a[i] + b[i])
MMI_OP(mmi_psubw, uint32_t, 4, a[i] - b[i])
MMI_OP(mmi_paddsw, int32_t, 4, mmi_clampw((int64_t)a[i] + b[i]))
MMI_OP(mmi_psubsw, int32_t, 4, mmi_clampw((int64_t)a[i] - b[i]))
MMI_OP(mmi_padduw, uint32_t, 4, a[i] + b[i] < a[i] ? 0xFFFFFFFFu : a[i] + b[i])

/* The shifts by an immediate, per word. */
static inline void mmi_psllw(void *d, const void *s, int n)
{
    uint32_t a[4];
    int i;
    __builtin_memcpy(a, s, 16);
    for (i = 0; i < 4; i++)
        a[i] <<= n;
    __builtin_memcpy(d, a, 16);
}

static inline void mmi_psrlw(void *d, const void *s, int n)
{
    uint32_t a[4];
    int i;
    __builtin_memcpy(a, s, 16);
    for (i = 0; i < 4; i++)
        a[i] >>= n;
    __builtin_memcpy(d, a, 16);
}

#undef MMI_OP

#endif /* KERNEL_PORT_MMI_H */
