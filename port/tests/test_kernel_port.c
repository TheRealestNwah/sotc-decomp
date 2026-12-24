/* The C that stands in for KERNEL's inline asm (TARGET_PC), run through the
 * Game code's own functions. */
#include <math.h>
#include <string.h>

#include "check.h"
#include <stdint.h>

#include "kernel/iosIColScale.h"

typedef struct {
    long long lo, hi;
} Mvec;

void iosClampSW_AddMvec(void *dst, Mvec *a, Mvec *b);
void iosSwClipMvec(void *dst, Mvec *a, Mvec *lo, Mvec *hi);
void iosGetSinCosf(float *out, float x);
float iosGetSinf(float x);
float iosGetCosf(float x);
void iosUnitCurrentMatrix(void);
void iosSetTransCurrentMatrix(void *v);
void iosRotCurrentMatrixZ(float angle);
void iosGetCurrentMatrix(void *m);
void iosApplyCurrentMatrix(void *out, void *v);
void iosInverseCurrentMatrix(void);
void iosFTOI4Vector(void *out, void *v);
void iosInitRandom(float seed);
float iosGetRandom(void);

/* sin(t) = t + w t^3 + z t^5 + y t^7 + x t^9, the order of KERNEL's table. */
float RO_00042F60[4] __attribute__((aligned(16))) = {1.0f / 362880, -1.0f / 5040, 1.0f / 120, -1.0f / 6};

/* What the functions not under test refer to. */
int B_000543F0[32 * 8], B_000545F0[32 * 4], B_000547F0[4];
float ZUnitVectorInv[4], ZUnitVector[4], YUnitVector[4], RO_00042F70[4], RO_00042F80[4];
void iosDI(void) {}
void iosEI(void) {}
int iosCreateSema(int init, int max, int option) { return init + max + option; }

static void test_mmi(void)
{
    int a[4] __attribute__((aligned(16))) = {0x7FFFFFFF, -5, INT32_MIN, 7};
    int b[4] __attribute__((aligned(16))) = {1, 3, -1, 8};
    int lo[4] __attribute__((aligned(16))) = {0, 0, 0, 0};
    int hi[4] __attribute__((aligned(16))) = {100, 100, 100, 100};
    int c[4] __attribute__((aligned(16))) = {-3, 50, 200, 100};
    int r[4] __attribute__((aligned(16)));
    Col out;

    iosClampSW_AddMvec(r, (Mvec *)a, (Mvec *)b);
    CHECK(r[0] == INT32_MAX && r[1] == -2 && r[2] == INT32_MIN && r[3] == 15);
    iosSwClipMvec(r, (Mvec *)c, (Mvec *)hi, (Mvec *)lo); /* upper bound first */
    CHECK(r[0] == 0 && r[1] == 50 && r[2] == 100 && r[3] == 100);
    iosIColAddVec(&out, (int)0x80F01002u, (int)0x90202001u);
    CHECK(out.r == 3 && out.g == 0x30 && out.b == 0xFF && out.a == 0xFF);
    CHECK(iosCalcIcolorToBrightness(0x00FFFFFFu) == 254);
    iosIColScale(&out, 0x00406080u, 0.5f);
    CHECK(out.r == 0x40 && out.g == 0x30 && out.b == 0x20 && out.a == 0xFF);
}

static void test_sincos(void)
{
    float out[4] __attribute__((aligned(16)));
    float x;

    for (x = -20.0f; x <= 20.0f; x += 0.37f) {
        iosGetSinCosf(out, x);
        CHECK(fabsf(out[0] - cosf(x)) < 2e-3f && fabsf(out[1] - sinf(x)) < 2e-2f);
        CHECK(fabsf(iosGetSinf(x) - sinf(x)) < 1e-2f);
        CHECK(fabsf(iosGetCosf(x) - cosf(x)) < 2e-3f);
    }
}

static void test_current_matrix(void)
{
    float t[4] __attribute__((aligned(16))) = {1.0f, 2.0f, 3.0f, 1.0f};
    float v[4] __attribute__((aligned(16))) = {1.0f, 0.0f, 0.0f, 1.0f};
    float out[4] __attribute__((aligned(16)));
    float back[4] __attribute__((aligned(16)));

    iosUnitCurrentMatrix();
    iosSetTransCurrentMatrix(t);
    iosRotCurrentMatrixZ(1.57079632679f);
    iosApplyCurrentMatrix(out, v); /* rotate x to y, then translate */
    CHECK(fabsf(out[0] - 1.0f) < 1e-2f && fabsf(out[1] - 3.0f) < 1e-2f && fabsf(out[2] - 3.0f) < 1e-2f);
    iosInverseCurrentMatrix();
    iosApplyCurrentMatrix(back, out);
    CHECK(fabsf(back[0] - 1.0f) < 1e-2f && fabsf(back[1]) < 1e-2f && fabsf(back[2]) < 1e-2f);
}

static void test_vectors(void)
{
    float v[4] __attribute__((aligned(16))) = {1.5f, -2.25f, 0.0f, 1e9f};
    int fixed[4] __attribute__((aligned(16)));
    float first, x;
    int i;

    iosFTOI4Vector(fixed, v);
    CHECK(fixed[0] == 24 && fixed[1] == -36 && fixed[2] == 0 && fixed[3] == INT32_MAX);
    iosInitRandom(0.25f);
    first = iosGetRandom();
    for (i = 0; i < 100; i++) {
        x = iosGetRandom();
        CHECK(x >= 0.0f && x < 1.0f);
    }
    iosInitRandom(0.25f);
    CHECK(iosGetRandom() == first);
}

/* The files under test call sqrtf, which the UCRT only has as an inline and
 * this program links no CRT: taking its address gives them a definition. */
float (*const kernel_crt[])(float) = {sqrtf};

int main(void)
{
    test_mmi();
    test_sincos();
    test_current_matrix();
    test_vectors();
    return check_finish("test_kernel_port");
}
