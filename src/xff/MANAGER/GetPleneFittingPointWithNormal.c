#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

extern float GetPointDistanceFromPlane(float *plane, float *p);

void GetPleneFittingPointWithNormal(float *out, float *plane, float *point, float *dir)
{
    float offset[4] __attribute__((aligned(16)));
    float dot;
    float t;

    dot = vu0_dot3(plane, dir);
    if (dot == 0.0f) {
        *(s128 *)out = *(s128 *)point;
        return;
    }
    t = -GetPointDistanceFromPlane(plane, point) / dot;
    vu0_scale3(offset, dir, t);
    vu0_add3(out, point, offset);
}
