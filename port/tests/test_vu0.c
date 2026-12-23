/* The port's VU0 helpers on hand-worked values. */
#include "check.h"
#include "vu0_ext.h"
#include "vu0_regs.h"

#include <string.h>

#include <math.h>
#include <string.h>

typedef float Vec[4];
typedef float Mat[4][4];

static int eq(const float *v, float x, float y, float z, float w)
{
    return fabsf(v[0] - x) < 1e-5f && fabsf(v[1] - y) < 1e-5f && fabsf(v[2] - z) < 1e-5f &&
           fabsf(v[3] - w) < 1e-5f;
}

#define CHECK_VEC(v, x, y, z, w) CHECK(eq(v, x, y, z, w))

static void test_componentwise(void)
{
    Vec a = {10, 20, 30, 40}, b = {2, 4, 6, 8}, d;

    vu0_add3(d, a, b);
    CHECK_VEC(d, 12, 24, 36, 40); /* w comes from a */
    vu0_sub3(d, a, b);
    CHECK_VEC(d, 8, 16, 24, 40);
    vu0_mul3(d, a, b);
    CHECK_VEC(d, 20, 80, 180, 40);
    vu0_add4(d, a, b);
    CHECK_VEC(d, 12, 24, 36, 48);
    vu0_sub4(d, a, b);
    CHECK_VEC(d, 8, 16, 24, 32);
    vu0_scale3(d, b, 0.5f);
    CHECK_VEC(d, 1, 2, 3, 8);
    vu0_scale4(d, b, 0.5f);
    CHECK_VEC(d, 1, 2, 3, 4);
    vu0_mulBy3(d, 2);
    CHECK_VEC(d, 2, 4, 6, 4);
    vu0_mulBy4(d, 2);
    CHECK_VEC(d, 4, 8, 12, 8);
    vu0_lerp4(d, a, b, 0.25f);
    CHECK_VEC(d, 4, 8, 12, 16);
    vu0_lerp3(d, a, b, 0.25f);
    CHECK_VEC(d, 4, 8, 12, 40);
    vu0_add3(a, a, a); /* destination is a source */
    CHECK_VEC(a, 20, 40, 60, 40);
    vu0_clear(d);
    CHECK_VEC(d, 0, 0, 0, 1);
}

static void test_products(void)
{
    Vec a = {1, 2, 3, 4}, b = {5, 6, 7, 8}, x = {1, 0, 0, 0}, y = {0, 1, 0, 0};
    Vec one = {0, 0, 0, 1}, p = {4, 6, 3, 0}, d;

    CHECK(vu0_dot3(a, b) == 38);
    CHECK(vu0_vf[6].f[0] == 38); /* registers keep what the asm left */
    CHECK(vu0_dot4(a, b) == 70);
    CHECK(vu0_distSq(p, a) == 25);
    CHECK(vu0_lengthSq3(a) == 14);
    CHECK(vu0_length3(p) == sqrtf(61));
    CHECK(vu0_length3b(p) == sqrtf(61));
    CHECK(vu0_dist3(p, a) == 5);
    CHECK(vu0_dist3b(p, a) == 5);
    CHECK(vu0_distXZ(p, a) == 3);
    CHECK(vu0_distXZb(p, a) == 3);
    CHECK(vu0_distSqXZ(p, a) == 9);
    CHECK(vu0_lengthSqXZ(a) == 10);
    CHECK(vu0_sqrt(9) == 3);
    CHECK(vu0_sqrt(-4) == 2);

    vu0_cross(d, x, y);
    CHECK_VEC(d, 0, 0, 1, 0);
    /* The Original's product composes the other way round: i * j = -k. */
    vu0_quatMul(d, x, y);
    CHECK_VEC(d, 0, 0, -1, 0);
    vu0_quatMul(d, one, b);
    CHECK_VEC(d, 5, 6, 7, 8);
    vu0_quatMul(d, x, x);
    CHECK_VEC(d, 0, 0, 0, -1);
    vu0_quatConj(d, a);
    CHECK_VEC(d, -1, -2, -3, 4);
}

static void test_normalize(void)
{
    Vec a = {3, 4, 0, 9}, q = {1, 1, 1, 1}, zero = {0, 0, 0, 7}, d;

    vu0_normalize3(d, a);
    CHECK_VEC(d, 0.6f, 0.8f, 0, 9);
    vu0_unit3(a);
    CHECK_VEC(a, 0.6f, 0.8f, 0, 9);
    vu0_normalize4(q);
    CHECK_VEC(q, 0.5f, 0.5f, 0.5f, 0.5f);
    vu0_normalize4To(d, a);
    CHECK_VEC(d, 0.6f / sqrtf(82), 0.8f / sqrtf(82), 0, 9 / sqrtf(82));
    vu0_unit3(zero); /* Q saturates, so zero stays zero */
    CHECK_VEC(zero, 0, 0, 0, 7);
}

static void test_rotations(void)
{
    float s = sqrtf(0.5f);
    Vec q = {0, 0, s, s}, any = {0.1f, -0.7f, 0.5f, 0.5f}, d;
    Mat m;

    memset(m, 0, sizeof m);
    vu0_quatToRotation(m, q);
    CHECK_VEC(m[0], 0, -1, 0, 0);
    CHECK_VEC(m[1], 1, 0, 0, 0);
    CHECK_VEC(m[2], 0, 0, 1, 0);

    Vec v = {1, 0, 0, 7}, t = {1, 2, 3, 0};
    vu0_quatRotate(d, q, v);
    CHECK_VEC(d, 0, -1, 0, 7);
    vu0_quatPosMatrix(m, q, t);
    CHECK_VEC(m[1], 1, 0, 0, 0);
    CHECK_VEC(m[3], 1, 2, 3, 1);

    /* The axis helpers are other code for the same matrix rows. */
    vu0_quatToRotation(m, any);
    vu0_axisX(d, any);
    CHECK_VEC(d, m[0][0], m[0][1], m[0][2], 0);
    vu0_axisY(d, any);
    CHECK_VEC(d, m[1][0], m[1][1], m[1][2], 0);
    vu0_axisZ(d, any);
    CHECK_VEC(d, m[2][0], m[2][1], m[2][2], 0);
}

static void test_matrices(void)
{
    Mat m = {{0, 1, 0, 0}, {-1, 0, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    Mat inv, id;
    Vec t = {1, 2, 3, 99}, p = {5, 6, 7, 1}, d, back;

    vu0_setTrans(m, t);
    CHECK_VEC(m[3], 1, 2, 3, 1);
    vu0_apply(d, m, p);
    CHECK_VEC(d, -5, 7, 10, 1);

    vu0_invert(inv, m);
    CHECK_VEC(inv[0], 0, -1, 0, 0);
    CHECK_VEC(inv[1], 1, 0, 0, 0);
    CHECK_VEC(inv[2], 0, 0, 1, 0);
    CHECK_VEC(inv[3], -2, 1, -3, 1);
    vu0_apply(back, inv, d);
    CHECK_VEC(back, 5, 6, 7, 1);

    vu0_mulMatrix(id, inv, m);
    CHECK_VEC(id[0], 1, 0, 0, 0);
    CHECK_VEC(id[1], 0, 1, 0, 0);
    CHECK_VEC(id[2], 0, 0, 1, 0);
    CHECK_VEC(id[3], 0, 0, 0, 1);

    vu0_invert(m, m); /* in place */
    CHECK(memcmp(m, inv, sizeof m) == 0);
}

/* The operations only Game code's own asm uses. */
static void test_register_ops(void)
{
    Vu0Reg a = {{2.5f, -3.0f, 0.5f, -1.0f}}, d = a;
    int bits[4];

    vu0_max(&d, VU0_X | VU0_Y, a, VF(0));
    CHECK(d.f[0] == 2.5f && d.f[1] == 0.0f && d.f[2] == 0.5f);
    vu0_mini(&d, VU0_X, a, VF(0));
    CHECK(d.f[0] == 0.0f);
    vu0_ftoi(&d, VU0_XYZW, a, 4);
    memcpy(bits, &d, 16);
    CHECK(bits[0] == 40 && bits[1] == -48 && bits[2] == 8 && bits[3] == -16);
    vu0_itof(&d, VU0_XYZW, d, 4);
    CHECK(memcmp(&d, &a, 16) == 0);
    vu0_divq(1.0f, 0.0f);
    CHECK(vu0_q == FLT_MAX);
    vu0_divq(-1.0f, 4.0f);
    CHECK(vu0_qreg().f[3] == -0.25f);
    vu0_clip = 0;
    vu0_clipw(a, a); /* |w| = 1: x > 1, y < -1 */
    CHECK(vu0_clip == 0x09);
    vu0_clipw(VF(0), a);
    CHECK(vu0_clip == 0x09 << 6);
    vu0_rnext(&d, VU0_X);
    CHECK(d.f[0] >= 1.0f && d.f[0] < 2.0f);
}

int main(void)
{
    test_componentwise();
    test_products();
    test_normalize();
    test_rotations();
    test_matrices();
    test_register_ops();
    return check_finish("test_vu0");
}
