#include "vu0.h"

typedef float Vec4[4] __attribute__((aligned(16)));

extern char *GetCharacterClass(int);
extern int MotRootDyn_PENDULUM;
extern float YUnitVector[];
extern void GetDifferencialQuaternionWithNoRegularize(float *, float *, float *, float *);

void pendulum_test(int *obj)
{
    char *cls = GetCharacterClass(obj[0]);
    Vec4 axis;
    Vec4 dir;
    Vec4 q;
    float *rot;

    if (*(int *)(cls + 0x438) == MotRootDyn_PENDULUM) {
        vu0_axisZ(axis, *(float **)(cls + 0x13C));
        vu0_sub3(dir, (float *)(cls + 0xB40), (float *)(cls + 0xB60));
        vu0_normalize3(dir, dir);
        GetDifferencialQuaternionWithNoRegularize(q, dir, axis, YUnitVector);
        rot = (float *)((obj[5] << 4) + obj[1]);
        vu0_quatMul(rot, q, rot);
    }
}
