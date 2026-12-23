/* Setting up a kite path work: animal id, event IDs and checks, layout and path offset. */
#include "common.h"

typedef union { s128 q; float f[4]; int i[4]; } Vec4;

extern void AI_SetAnimalLayout(char *, s128 *, float, float);

void Kite_SetAnimalID_KitePathWork(int *arg0, int arg1)
{
    *arg0 = arg1;
}

void Kite_SetEventIDList(int arg0, int arg1, unsigned int arg2)
{
    if (arg2 < 0xAU) {
        (*(int *)((char *)(((arg2 * 4) + arg0)) + 0x1BC)) = arg1;
    }
}

void Kite_InitEventCheck(char *pa0)
{
    *(int *)(pa0 + 0x0) = -1;
    *(int *)(pa0 + 0x4) = 0;
    *(int *)(pa0 + 0x8) = 0;
    *(int *)(pa0 + 0xC) = 0;
}

void Kite_ResetEventFrameCheck(char *p)
{
    *(int *)(p + 0x8) = 0;
    *(int *)(p + 0xC) = 0;
}

void Kite_StartEventCheck(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0)) = arg1;
    (*(int *)((char *)(arg0) + 8)) = 1;
    (*(int *)((char *)(arg0) + 4)) = 0;
}

void Kite_EndEventCheck(char *p)
{
    *(int *)(p + 0x4) = 1;
    *(int *)(p + 0xC) = 1;
}

static inline float sub_or_keep(float v, float d)
{
    float r = v - d;

    if (r > 0.0f) {
        return r;
    }
    return v;
}

void Kite_SetAnimalLayout(char *p, s128 *v, float a, float b, float ofs)
{
    *(s128 *)p = *v;
    {
        float x = sub_or_keep(a, ofs);
        float y = sub_or_keep(b, ofs);

        *(float *)(p + 0x10) = x;
        *(float *)(p + 0x14) = y;
    }
}

void Kite_SetKiteObj(char *p, int a1)
{
    *(int *)(p + 0xF0) = a1;
    *(int *)(p + 0x1E8) = a1;
}

void Kite_SetPathOfs(char *p, s128 *v)
{
    *(s128 *)(p + 0xD0) = *v;
    *(s128 *)(p + 0x1A0) = *v;
}

void Kite_SetSpecialPathLayout(char *kite, s128 *position, float first, float second)
{
    AI_SetAnimalLayout(kite + 0x1F0, position, first, second);
}
