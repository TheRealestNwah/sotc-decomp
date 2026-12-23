/* VU0 idioms only KERNEL's asm uses, on the port's register file. The current
 * matrix lives in vf1-vf4. */
#ifndef KERNEL_PORT_VU0K_H
#define KERNEL_PORT_VU0K_H

#include "vu0_regs.h"

#define VU0K_BC(n, c) vu0_bc(VF(n), c)

/* vmulax/vmadday/vmaddaz ACC, then vmaddw.xyzw vd: vd = the matrix in
 * c0-c3 times v. */
static inline void vu0_transform(int d, int c0, int c1, int c2, int c3, int v)
{
    Vu0Reg s = VF(v);
    vu0_mul(&vu0_acc, VU0_XYZW, VF(c0), vu0_bc(s, 0));
    vu0_madd(&vu0_acc, VU0_XYZW, VF(c1), vu0_bc(s, 1));
    vu0_madd(&vu0_acc, VU0_XYZW, VF(c2), vu0_bc(s, 2));
    vu0_madd(&VF(d), VU0_XYZW, VF(c3), vu0_bc(s, 3));
}

/* vmove r3, vf0, then r2, r1 and r0 by vmr32: the identity's rows. */
static inline void vu0_identity(int r0, int r1, int r2, int r3)
{
    VF(r3) = VF(0);
    vu0_mr32(&VF(r2), VU0_XYZW, VF(r3));
    vu0_mr32(&VF(r1), VU0_XYZW, VF(r2));
    vu0_mr32(&VF(r0), VU0_XYZW, VF(r1));
}

/* A float register's bits, as R takes them. */
static inline unsigned vu0k_word(float f)
{
    unsigned u;
    __builtin_memcpy(&u, &f, 4);
    return u;
}

static inline void vu0k_load4(int first, const void *p)
{
    int i;
    for (i = 0; i < 4; i++)
        vu0_load(first + i, (const char *)p + 16 * i);
}

static inline void vu0k_store4(void *p, int first)
{
    int i;
    for (i = 0; i < 4; i++)
        vu0_store((char *)p + 16 * i, first + i);
}

/* vf14-vf17 = current matrix * vf14-vf17, which becomes the current matrix. */
static inline void vu0k_mulCurrent(void)
{
    int i;
    for (i = 14; i < 18; i++)
        vu0_transform(i, 1, 2, 3, 4, i);
    for (i = 0; i < 4; i++)
        vu0_move(&VF(1 + i), VU0_XYZW, VF(14 + i));
}

/* vf14-vf17 = the rotation about an axis; sc is iosGetSinCosf's result. */
static inline void vu0k_rotation(int axis, const float *sc)
{
    vu0_identity(14, 15, 16, 17);
    vu0_mtc(5, sc[0]);
    vu0_mtc(6, sc[1]);
    if (axis == 0) {
        vu0_add(&VF(15), VU0_Y, VF(0), VU0K_BC(5, 0));
        vu0_sub(&VF(16), VU0_Y, VF(0), VU0K_BC(6, 0));
        vu0_add(&VF(15), VU0_Z, VF(0), VU0K_BC(6, 0));
        vu0_add(&VF(16), VU0_Z, VF(0), VU0K_BC(5, 0));
    } else if (axis == 1) {
        vu0_add(&VF(14), VU0_X, VF(0), VU0K_BC(5, 0));
        vu0_add(&VF(16), VU0_X, VF(0), VU0K_BC(6, 0));
        vu0_sub(&VF(14), VU0_Z, VF(0), VU0K_BC(6, 0));
        vu0_add(&VF(16), VU0_Z, VF(0), VU0K_BC(5, 0));
    } else {
        vu0_add(&VF(14), VU0_X, VF(0), VU0K_BC(5, 0));
        vu0_sub(&VF(15), VU0_X, VF(0), VU0K_BC(6, 0));
        vu0_add(&VF(14), VU0_Y, VF(0), VU0K_BC(6, 0));
        vu0_add(&VF(15), VU0_Y, VF(0), VU0K_BC(5, 0));
    }
}

/* lq/sq of the four rows, last row first. */
static inline void vu0k_copyMatrix(void *dst, const void *src)
{
    int i;
    for (i = 3; i >= 0; i--)
        __builtin_memmove((char *)dst + 16 * i, (const char *)src + 16 * i, 16);
}

/* The inverse of a rigid transform, as iosInverseMatrix computes it: transposed
 * rotation, rotated negated translation, translation's w kept. It overwrites
 * vf1-vf4, vf8 and vf9, as the Original does. */
static inline void vu0k_invertRigid(void *dst, const void *src)
{
    float m[3][4];
    int i;

    __builtin_memcpy(m, src, sizeof m);
    vu0_load(1, (const char *)src + 0x30);
    VF(2) = VF(1);
    vu0_sub(&VF(1), VU0_XYZ, VF(1), VF(1));
    VF(9) = VF(1);
    for (i = 0; i < 3; i++) {
        Vu0Reg column = {{m[0][i], m[1][i], m[2][i], 0.0f}};
        VF(i == 2 ? 8 : 3 + i) = column;
    }
    vu0_mul(&vu0_acc, VU0_XYZ, VF(3), VU0K_BC(2, 0));
    vu0_madd(&vu0_acc, VU0_XYZ, VF(4), VU0K_BC(2, 1));
    vu0_madd(&VF(1), VU0_XYZ, VF(8), VU0K_BC(2, 2));
    vu0_sub(&VF(1), VU0_XYZ, VF(9), VF(1));
    vu0_store(dst, 3);
    vu0_store((char *)dst + 0x10, 4);
    vu0_store((char *)dst + 0x20, 8);
    vu0_store((char *)dst + 0x30, 1);
}

#endif /* KERNEL_PORT_VU0K_H */
