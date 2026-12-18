#ifndef MANAGER_ELLIPSOID_VOLUME_H
#define MANAGER_ELLIPSOID_VOLUME_H

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Vec4;

float GetRateInOutEllipticalSphereVolume(void *matrix, void *point, void *inner_radius,
                                        void *outer_radius);
float GetRateInOutEllipticalSphereVolumeWithInverseMatrix(float *inv, float *point, float *inner,
                                                          float *radius);

#endif /* MANAGER_ELLIPSOID_VOLUME_H */
