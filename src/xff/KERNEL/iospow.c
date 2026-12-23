/* KERNEL powers: both go to libm. */
#include "kernel/iospow.h"

extern float powf(float, float);

float iosPowf(float base, float exponent)
{
    return powf(base, exponent);
}

float iosFastPowf(float base, float exponent)
{
    return powf(base, exponent);
}
