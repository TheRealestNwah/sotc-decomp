extern float __ieee754_sqrtf(float x);

#ifndef TARGET_PC /* the port links the host's sqrtf */
float sqrtf(float x)
{
    return __ieee754_sqrtf(x);
}
#endif
