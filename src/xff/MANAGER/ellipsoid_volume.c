/* The MANAGER elliptical sphere volume Source group
 * (GetRateInOutEllipticalSphereVolume .. GetRateInOutEllipticalSphereVolumeWithInverseMatrix). */

#include "vu0.h"
#include "manager/ellipsoid_volume.h"

extern void iosInverseMatrix(float *, void *);

float GetRateInOutEllipticalSphereVolume(void *matrix, void *point, void *inner_radius,
                                        void *outer_radius)
{
    float inverse[16] __attribute__((aligned(16)));
    iosInverseMatrix(inverse, matrix);
    return GetRateInOutEllipticalSphereVolumeWithInverseMatrix(inverse, point, inner_radius,
                                                              outer_radius);
}

float GetRateInOutEllipticalSphereVolumeWithInverseMatrix(float *inv, float *point, float *inner, float *radius)
{
    float local[4] __attribute__((aligned(16)));
    Vec4 scale __attribute__((aligned(16)));
    float len;

    {
        float one = 1.0f;
        scale = (Vec4){one / radius[0], one / radius[1], one / radius[2], 0.0f};
    }
    vu0_apply(local, inv, point);
    vu0_mul3(local, local, &scale);
    len = vu0_sqrt(vu0_lengthSq3(local));
    if (len <= 1.0f) {
        float r = vu0_sqrt(vu0_lengthSq3(radius));
        float q = vu0_sqrt(vu0_lengthSq3(inner)) / r;
        if (len <= q) {
            len = 1.0f;
        } else {
            len = ((1.0f - q) - (len - q)) / (1.0f - q);
        }
    } else {
        len = -1.0f;
    }
    return len;
}
