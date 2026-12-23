#ifndef KERNEL_IOSBEZIER_H
#define KERNEL_IOSBEZIER_H

typedef float Vector[4] __attribute__((aligned(16)));

float iosCubicBezier(float *coefficients, float t);
void iosCubicInterVectorXYZ(float *out, float *a, float *b, float *coefficients, float t);
float iosFourthBezier(float *coefficients, float t);
void iosCubicBezierVectorXYZ(float *out, Vector *p, float t);

#endif /* KERNEL_IOSBEZIER_H */
