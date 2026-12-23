#ifndef KERNEL_IOSMATRIX_H
#define KERNEL_IOSMATRIX_H

void iosScaleMatrixV(void *a0, void *a1, void *a2);
float iosFloatModulo(float a, float b);
void iosSetCameraMatrix(float *out, float *pos, float *dir, float *up);
void iosMakeNormalLightMatrix(void *m, void *l0, void *l1, void *l2, void *l3);
void iosScaleNormalLightMatrix(void *a0, void *a1, void *a2);
void iosMakeLightColorMatrix(float *dst, float *color0, float *color1, float *color2, float *ambient);
void iosTransMatrix(float *out, float *m, float *v);
void iosTransMatrixF(float *out, float *m, float x, float y, float z);
void iosScaleMatrix(float *m, float x, float y, float z);
void iosMulRotMatrixXInt16(float *out, float *m, short ang);
void iosMulRotMatrixYInt16(float *out, float *m, short ang);
void iosMulRotMatrixZInt16(float *out, float *m, short ang);
void iosRotMatrixX(float *m, float a);
void iosRotMatrixY(float *m, float a);
void iosRotMatrixZ(float *m, float a);
void iosDumpMatrix(const char *prefix, const char *format, const char *suffix, const float *matrix);
void iosGetScaleMatrixV(float *m, float *scale);
void iosGetYDirXYZFromMatrix(void *out, void *v);
void iosGetXDirXYZFromMatrix(void *out, void *v);
float iosFmodf(float dividend, float divisor);
float iosRotTransCurrentMatrix(void *out, void *v);

#endif /* KERNEL_IOSMATRIX_H */
