/* KERNEL inverse trigonometry, exact and by series, and the sine and cosine table. */
#include "kernel/iosarcfunc.h"

extern float B_00054C00[];
extern int D_000409C4;
extern int D_000409C8;
extern int D_000409CC;
extern int D_000409D0;
extern int D_000409D4;

extern float acosf(float);
extern float asinf(float);
extern float atanf(float);
extern float atan2f(float, float);
extern float sinf(float);
extern float cosf(float);
extern float sqrtf(float);

float iosGetACosf(float x)
{
    float x3;
    float x5;
    float x7;

    x3 = x * x * x;
    x5 = x3 * x * x;
    x7 = x5 * x * x;
    return 1.5707963f - x - x3 * 0.16666666f - x5 * 0.075f - x7 * 0.044642855f
         - x7 * x * x * 0.030381943f;
}

float iosGetACos(int value)
{
    float x;
    float x3;
    float x5;
    float x7;

    x = (float)value * 4.65661e-10f;
    x3 = x * x * x;
    x5 = x3 * x * x;
    x7 = x5 * x * x;
    return 1.5707963f - x - x3 * 0.16666666f - x5 * 0.075f - x7 * 0.044642855f
         - x7 * x * x * 0.030381943f;
}

float iosGetACosfExact(float x)
{
    if (x >= 1.0f) {
        return 0.0f;
    }
    if (x <= -1.0f) {
        return 3.1415927f;
    }
    return acosf(x);
}

float iosGetASinfExact(float x)
{
    if (x >= 1.0f) {
        return 1.5707963f;
    }
    if (x <= -1.0f) {
        return -1.5707963f;
    }
    return asinf(x);
}

float iosGetATanfExact(float value)
{
    return atanf(value);
}

float iosGetATan2fExact(float y, float x)
{
    if (y > 1.0f) {
        y = 1.0f;
    } else if (y < -1.0f) {
        y = -1.0f;
    }
    if (x > 1.0f) {
        x = 1.0f;
    } else if (x < -1.0f) {
        x = -1.0f;
    }
    return atan2f(y, x);
}

float iosGetATan2fExact2(float y, float x)
{
    return atan2f(y, x);
}

float iosGetASin(void)
{
    return 0.0f;
}

float iosGetATan2(void)
{
    return 0.0f;
}

void resetArcFuncCall(void)
{
    int *p4 = &D_000409C4;
    int *p8 = &D_000409C8;
    int *pcc = &D_000409CC;
    int *p0 = &D_000409D0;

    *p0 = 0;
    *pcc = 0;
    *p8 = 0;
    *p4 = 0;
}

float iosGetTableSin(short angle)
{
    int i = (short)(angle - 0x4000);
    int neg;
    float f;

    i = i < 0 ? -i : i;
    neg = 0;
    if (i >= 0x4000) {
        neg = 1;
        i = 0x8000 - i;
    }
    f = B_00054C00[i];
    if (neg) {
        f = -f;
    }
    return f;
}

float iosGetTableCos(short angle)
{
    int i = angle;
    int neg;
    float f;

    i = i < 0 ? -i : i;
    neg = 0;
    if (i >= 0x4000) {
        neg = 1;
        i = 0x8000 - i;
    }
    f = B_00054C00[i];
    if (neg) {
        f = -f;
    }
    return f;
}

void InitTableSinCos(void)
{
    int i;
    if (D_000409D4 == 0) {
        for (i = 0; i <= 0x4000; i++) {
            float x = i * (1.0f / 16384.0f);
            if (x > 0.5f) {
                float s = sinf(x * 1.5707963f);
                B_00054C00[i] = sqrtf(1.0f - s * s);
            } else {
                B_00054C00[i] = cosf(x * 1.5707963f);
            }
        }
        D_000409D4 = 1;
    }
}
