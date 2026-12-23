/* MANAGER cube volumes: how far a point is inside a box with an inner and an outer half size. */
#include "vu0.h"

extern void iosInverseMatrix(float *, void *);
extern void iosAbsVector(void *, void *);

float GetRateInOutCubeVolumeWithInverseMatrix(float *matrix, float *point, float *inner, float *outer);

float GetRateInOutCubeVolume(void *matrix, float *point, float *inner, float *outer)
{
    float inv[16] __attribute__((aligned(16)));
    iosInverseMatrix(inv, matrix);
    return GetRateInOutCubeVolumeWithInverseMatrix(inv, point, inner, outer);
}

/* 1 inside the inner box, falling to 0 at the outer one, and -1 outside. */
float GetRateInOutCubeVolumeWithInverseMatrix(float *matrix, float *point, float *inner, float *outer)
{
    float local[4] __attribute__((aligned(16)));
    float range[4] __attribute__((aligned(16)));
    float dist[4] __attribute__((aligned(16)));
    float rate;
    float t;

    rate = -1.0f;
    vu0_apply(local, matrix, point);
    iosAbsVector(local, local);
    if (local[0] <= outer[0] && local[1] <= outer[1] && local[2] <= outer[2]) {
        if (local[0] <= inner[0] && local[1] <= inner[1] && local[2] <= inner[2]) {
            rate = 1.0f;
        } else {
            rate = 1.0f;
            vu0_sub3(range, outer, inner);
            vu0_sub3(dist, local, inner);
            vu0_sub3(dist, range, dist);
            if (local[0] > inner[0])
                rate = dist[0] / range[0];
            if (local[1] > inner[1]) {
                t = dist[1] / range[1];
                if (t <= rate)
                    rate = t;
            }
            if (local[2] > inner[2]) {
                t = dist[2] / range[2];
                if (t <= rate)
                    rate = t;
            }
        }
    }
    return rate;
}
