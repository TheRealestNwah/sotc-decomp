#ifndef MANAGER_PLANE_FIT_H
#define MANAGER_PLANE_FIT_H

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

void GetPlaneTopDir(s128 *out, float *normal);
void GetPlaneFittingVector(void *dst, void *p, void *n);
void GetPlaneZTopYPlaneCoordQuaternion(void *q, void *plane);

#endif /* MANAGER_PLANE_FIT_H */
