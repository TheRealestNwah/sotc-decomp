/* The port's include/vu0.h helpers. Each is the PS2 inline asm of the same
 * name, instruction for instruction, on the register file in vu0_regs.h. */
#include "vu0_ext.h"
#include "vu0_regs.h"

#include <math.h>
#include <string.h>

#define X VU0_X
#define Y VU0_Y
#define Z VU0_Z
#define W VU0_W
#define XYZ VU0_XYZ
#define XYZW VU0_XYZW
#define ACC (&vu0_acc)
#define BCX(n) vu0_bc(VF(n), 0)
#define BCY(n) vu0_bc(VF(n), 1)
#define BCZ(n) vu0_bc(VF(n), 2)
#define BCW(n) vu0_bc(VF(n), 3)

Vu0Reg vu0_vf[32] = {{{0.0f, 0.0f, 0.0f, 1.0f}}};
Vu0Reg vu0_acc;
float vu0_q;
int vu0_clip;
unsigned vu0_r = 0x3F800000;

/* vf5 = a, vf6 = b */
static void load56(const void *a, const void *b)
{
    vu0_load(5, a);
    vu0_load(6, b);
}

void vu0_add3(void *d, void *a, void *b)
{
    load56(a, b);
    vu0_add(&VF(5), XYZ, VF(5), VF(6));
    vu0_store(d, 5);
}

void vu0_sub3(void *d, void *a, void *b)
{
    load56(a, b);
    vu0_sub(&VF(5), XYZ, VF(5), VF(6));
    vu0_store(d, 5);
}

void vu0_add4(void *d, void *a, void *b)
{
    load56(a, b);
    vu0_add(&VF(7), XYZW, VF(5), VF(6));
    vu0_store(d, 7);
}

void vu0_sub4(void *d, void *a, void *b)
{
    load56(a, b);
    vu0_sub(&VF(7), XYZW, VF(5), VF(6));
    vu0_store(d, 7);
}

static void scale(void *d, const void *a, float s, int mask)
{
    vu0_load(5, a);
    vu0_mtc(6, s);
    vu0_mul(&VF(5), mask, VF(5), BCX(6));
    vu0_store(d, 5);
}

void vu0_scale3(void *d, void *a, float s)
{
    scale(d, a, s, XYZ);
}

void vu0_scale4(void *d, void *a, float s)
{
    scale(d, a, s, XYZW);
}

void vu0_mulBy3(void *v, float s)
{
    scale(v, v, s, XYZ);
}

void vu0_mulBy4(void *v, float s)
{
    scale(v, v, s, XYZW);
}

/* vf7.w = |vf7.xyz|^2 from vf7's squares */
static void sum3w(void)
{
    vu0_mul(ACC, W, VF(0), BCX(7));
    vu0_madd(ACC, W, VF(0), BCY(7));
    vu0_madd(&VF(7), W, VF(0), BCZ(7));
}

void vu0_normalize3(void *d, void *a)
{
    vu0_load(5, a);
    vu0_mul(&VF(7), XYZ, VF(5), VF(5));
    sum3w();
    vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
    vu0_mul(&VF(5), XYZ, VF(5), vu0_bc((Vu0Reg){{vu0_q}}, 0));
    vu0_store(d, 5);
}

void vu0_unit3(void *v)
{
    vu0_normalize3(v, v);
}

/* vf15.x += vf15.y + vf15.z + vf15.w */
static void sum4x(void)
{
    vu0_add(&VF(15), X, VF(15), BCY(15));
    vu0_add(&VF(15), X, VF(15), BCZ(15));
    vu0_add(&VF(15), X, VF(15), BCW(15));
}

void vu0_normalize4To(void *d, void *a)
{
    vu0_load(14, a);
    vu0_mul(&VF(15), XYZW, VF(14), VF(14));
    sum4x();
    vu0_rsqrtq(VF(0).f[3], VF(15).f[0]);
    vu0_mul(&VF(15), XYZW, VF(14), vu0_bc((Vu0Reg){{vu0_q}}, 0));
    vu0_store(d, 15);
}

void vu0_normalize4(void *v)
{
    vu0_normalize4To(v, v);
}

/* ACC = vf<c0..> * t.x/y/z, then d = ACC + last * t.w */
static void transform(int d, int c0, int c1, int c2, int last, int t)
{
    vu0_mul(ACC, XYZW, VF(c0), BCX(t));
    vu0_madd(ACC, XYZW, VF(c1), BCY(t));
    vu0_madd(ACC, XYZW, VF(c2), BCZ(t));
    vu0_madd(&VF(d), XYZW, VF(last), BCW(t));
}

static void loadMatrix(int n, const void *m)
{
    for (int i = 0; i < 4; i++)
        vu0_load(n + i, (const char *)m + 16 * i);
}

void vu0_apply(void *d, void *m, void *v)
{
    vu0_load(8, v);
    loadMatrix(14, m);
    transform(10, 14, 15, 16, 17, 8);
    vu0_store(d, 10);
}

void vu0_mulMatrix(void *out, void *a, void *b)
{
    loadMatrix(14, a);
    loadMatrix(24, b);
    for (int i = 24; i < 28; i++)
        transform(i, 14, 15, 16, 17, i);
    for (int i = 0; i < 4; i++)
        vu0_store((char *)out + 16 * i, 24 + i);
}

void vu0_cross(void *d, void *a, void *b)
{
    load56(a, b);
    vu0_opmula(VF(5), VF(6));
    vu0_opmsub(&VF(7), VF(6), VF(5));
    vu0_sub(&VF(7), W, VF(7), VF(7));
    vu0_store(d, 7);
}

void vu0_quatMul(void *d, void *a, void *b)
{
    vu0_load(11, a);
    vu0_load(12, b);
    vu0_mul(&VF(13), XYZW, VF(11), VF(12));
    vu0_add(&VF(13), X, VF(13), BCY(13));
    vu0_add(&VF(13), X, VF(13), BCZ(13));
    vu0_sub(&VF(13), W, VF(13), BCX(13));
    vu0_mul(&VF(14), XYZ, VF(12), BCW(11));
    vu0_mul(&VF(15), XYZ, VF(11), BCW(12));
    vu0_opmula(VF(12), VF(11));
    vu0_opmsub(&VF(16), VF(11), VF(12));
    vu0_add(&VF(13), XYZ, VF(14), VF(15));
    vu0_add(&VF(13), XYZ, VF(13), VF(16));
    vu0_store(d, 13);
}

float vu0_dot3(void *a, void *b)
{
    load56(a, b);
    vu0_add(&VF(7), X, VF(0), BCW(0));
    vu0_mul(&VF(6), XYZ, VF(5), VF(6));
    vu0_add(ACC, X, VF(0), BCX(6));
    vu0_madd(ACC, X, VF(7), BCY(6));
    vu0_madd(&VF(6), X, VF(7), BCZ(6));
    return VF(6).f[0];
}

float vu0_dot4(void *a, void *b)
{
    vu0_load(14, a);
    vu0_load(15, b);
    vu0_mul(&VF(15), XYZW, VF(14), VF(15));
    sum4x();
    return VF(15).f[0];
}

float vu0_lengthSqXZ(void *v)
{
    vu0_load(7, v);
    vu0_mul(&VF(7), X | Z, VF(7), VF(7));
    vu0_add(&VF(7), X, VF(7), BCZ(7));
    return VF(7).f[0];
}

/* vf7 = a - b */
static void difference(const void *a, const void *b)
{
    load56(a, b);
    vu0_sub(&VF(7), XYZW, VF(5), VF(6));
}

/* vf7.x = |vf7.xyz|^2 */
static float sum3x(void)
{
    vu0_mul(&VF(7), XYZ, VF(7), VF(7));
    vu0_add(&VF(7), X, VF(7), BCY(7));
    vu0_add(&VF(7), X, VF(7), BCZ(7));
    return VF(7).f[0];
}

float vu0_distSq(void *a, void *b)
{
    difference(a, b);
    return sum3x();
}

float vu0_distSqXZ(void *a, void *b)
{
    difference(a, b);
    vu0_mul(&VF(7), X | Z, VF(7), VF(7));
    vu0_add(&VF(7), X, VF(7), BCZ(7));
    return VF(7).f[0];
}

float vu0_lengthSq3(void *v)
{
    vu0_load(7, v);
    return sum3x();
}

/* |vf7.xyz| */
static float length7(void)
{
    vu0_mul(&VF(7), XYZ, VF(7), VF(7));
    sum3w();
    vu0_sqrtq(VF(7).f[3]);
    return vu0_q;
}

float vu0_length3(void *a)
{
    vu0_load(7, a);
    return length7();
}

float vu0_dist3(void *a, void *b)
{
    difference(a, b);
    return length7();
}

float vu0_distXZ(void *a, void *b)
{
    difference(a, b);
    vu0_mul(&VF(7), X | Z, VF(7), VF(7));
    vu0_add(&VF(7), X, VF(7), BCZ(7));
    vu0_sqrtq(VF(7).f[0]);
    return vu0_q;
}

float vu0_length3b(void *a)
{
    return vu0_length3(a);
}

float vu0_dist3b(void *a, void *b)
{
    return vu0_dist3(a, b);
}

float vu0_distXZb(void *a, void *b)
{
    return vu0_distXZ(a, b);
}

/* vf8.w = 1 - t, then dst = a * t + b * vf8.w on the masked fields */
static void lerp(int dst, const void *a, const void *b, float t, int mask)
{
    vu0_mtc(7, t);
    load56(a, b);
    vu0_sub(&VF(8), W, VF(0), BCX(7));
    vu0_mul(ACC, mask, VF(5), BCX(7));
    vu0_madd(&VF(dst), mask, VF(6), BCW(8));
}

void vu0_lerp4(void *d, void *a, void *b, float t)
{
    lerp(9, a, b, t, XYZW);
    vu0_store(d, 9);
}

void vu0_lerp3(void *out, void *a, void *b, float t)
{
    lerp(5, a, b, t, XYZ);
    vu0_store(out, 5);
}

void vu0_mul3(void *out, void *a, void *b)
{
    load56(a, b);
    vu0_mul(&VF(5), XYZ, VF(5), VF(6));
    vu0_store(out, 5);
}

/* vf4 = q, vf5 = q^2, vf6 = q rotated by one, vf7 = their products; with
 * second, vf6 rotated once more and vf8 = its products with q. */
static void axisProducts(const void *q, int second)
{
    vu0_load(4, q);
    vu0_mul(&VF(5), XYZW, VF(4), VF(4));
    vu0_mr32(&VF(6), XYZW, VF(4));
    vu0_mul(&VF(7), XYZW, VF(6), VF(4));
    if (second) {
        vu0_mr32(&VF(6), XYZW, VF(6));
        vu0_mul(&VF(8), XYZW, VF(6), VF(4));
    }
}

/* The shared tail: double vf6.xyz, add 1 to one field, store. */
static void axisStore(void *d, int field)
{
    vu0_sub(&VF(6), W, VF(0), VF(0));
    vu0_add(&VF(5), W, VF(0), VF(0));
    vu0_mul(&VF(6), XYZ, VF(6), BCW(5));
    vu0_add(&VF(6), field, VF(6), BCW(0));
    vu0_store(d, 6);
}

void vu0_axisX(void *d, void *q)
{
    axisProducts(q, 1);
    vu0_sub(&VF(6), X, VF(7), BCZ(7));
    vu0_add(&VF(6), Y, VF(0), BCX(6));
    vu0_sub(&VF(6), X, VF(0), BCY(5));
    vu0_sub(&VF(6), X, VF(6), BCZ(5));
    vu0_add(&VF(6), Z, VF(8), BCW(8));
    vu0_sub(&VF(6), W, VF(6), VF(6));
    axisStore(d, X);
}

void vu0_axisY(void *d, void *q)
{
    axisProducts(q, 0);
    vu0_add(&VF(6), Z, VF(0), BCY(7));
    vu0_sub(&VF(6), Z, VF(6), BCW(7));
    vu0_sub(&VF(6), Y, VF(0), BCX(5));
    vu0_sub(&VF(6), Y, VF(6), BCZ(5));
    vu0_add(&VF(6), X, VF(7), BCZ(7));
    axisStore(d, Y);
}

void vu0_axisZ(void *d, void *q)
{
    axisProducts(q, 1);
    vu0_sub(&VF(6), Z, VF(0), BCX(5));
    vu0_sub(&VF(6), Z, VF(6), BCY(5));
    vu0_add(&VF(6), Y, VF(7), BCW(7));
    vu0_sub(&VF(6), X, VF(8), BCY(8));
    axisStore(d, Z);
}

void vu0_quatConj(void *d, void *q)
{
    vu0_load(11, q);
    vu0_sub(&VF(5), X, VF(0), BCW(0));
    vu0_mul(&VF(11), XYZ, VF(11), BCX(5));
    vu0_store(d, 11);
}

void vu0_setTrans(void *m, void *p)
{
    vu0_load(4, p);
    vu0_move(&VF(4), W, VF(0));
    vu0_store((char *)m + 0x30, 4);
}

float vu0_sqrt(float x)
{
    return sqrtf(fabsf(x)); /* the EE's sqrt.s also takes |x| */
}

void vu0_clear(void *v)
{
    vu0_store(v, 0);
}

void vu0_invert(void *dst, void *src)
{
    float m[3][4];

    vu0_load(24, (const char *)src + 0x30);
    vu0_sub(&VF(25), X, VF(0), BCW(0));
    vu0_mul(&VF(28), XYZ, VF(24), BCX(25));
    vu0_sub(&VF(28), W, VF(28), VF(28));
    /* The Original transposes the three rotation rows in EE registers. */
    memcpy(m, src, sizeof m);
    for (int i = 0; i < 3; i++) {
        Vu0Reg row = {{m[0][i], m[1][i], m[2][i], 0.0f}};
        VF(24 + i) = row;
    }
    transform(29, 24, 25, 26, 0, 28);
    vu0_sub(&VF(29), W, VF(29), VF(29));
    vu0_add(&VF(29), W, VF(29), VF(0));
    for (int i = 0; i < 3; i++)
        vu0_store((char *)dst + 16 * i, 24 + i);
    vu0_store((char *)dst + 0x30, 29);
}

/* vf14-vf16 = the rotation rows of q */
static void rotationRows(const void *q)
{
    vu0_add(&VF(12), XYZ, VF(0), BCW(0));
    vu0_load(11, q);
    vu0_mr32(&VF(14), W, VF(0));
    vu0_mr32(&VF(15), W, VF(0));
    vu0_mr32(&VF(16), W, VF(0));
    vu0_opmula(VF(11), VF(12));
    vu0_madd(&VF(11), XYZ, VF(0), VF(0));
    vu0_madd(&VF(10), XYZ, VF(11), VF(12));
    vu0_mul(&VF(13), XYZ, VF(11), VF(10));
    vu0_opmula(VF(11), VF(10));
    vu0_madd(&VF(15), XYZ, VF(10), BCW(11));
    vu0_msub(&VF(16), XYZ, VF(10), BCW(11));
    vu0_opmula(VF(13), VF(12));
    vu0_madd(&VF(17), XYZ, VF(13), VF(12));
    vu0_opmula(VF(15), VF(12));
    vu0_madd(&VF(15), XYZ, VF(0), VF(0));
    vu0_sub(&VF(14), XYZ, VF(12), VF(17));
    vu0_move(&VF(17), Y | Z, VF(14));
    vu0_move(&VF(14), Y, VF(16));
    vu0_move(&VF(16), Y, VF(15));
    vu0_move(&VF(15), Y, VF(17));
    vu0_move(&VF(14), Z, VF(15));
    vu0_move(&VF(15), Z, VF(16));
    vu0_move(&VF(16), Z, VF(17));
}

void vu0_quatToRotation(void *m, void *q)
{
    rotationRows(q);
    for (int i = 0; i < 3; i++)
        vu0_store((char *)m + 16 * i, 14 + i);
}

void vu0_quatPosMatrix(void *m, void *q, void *p)
{
    vu0_quatToRotation(m, q);
    vu0_setTrans(m, p);
}

void vu0_quatRotate(void *d, void *q, void *v)
{
    vu0_load(8, v);
    rotationRows(q);
    transform(10, 14, 15, 16, 0, 8);
    vu0_store(d, 10);
}
