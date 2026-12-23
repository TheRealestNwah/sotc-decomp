#ifndef KERNEL_IOSVECTOR_H
#define KERNEL_IOSVECTOR_H

void iosFTOI15Vector(void *out, void *v);
void iosFTOI12Vector(void *out, void *v);
void iosFTOI4Vector(void *out, void *v);
void iosFTOI0Vector(void *out, void *v);
void iosITOF15Vector(void *out, void *v);
void iosITOF12Vector(void *out, void *v);
void iosITOF4Vector(void *out, void *v);
void iosITOF0Vector(void *out, void *v);
void iosGetStabXZVector(int *out, int *v);
void iosInitRandom(float a0);
float iosGetRandom(void);
void iosGetRandomVector(void *a0);
void iosGetDRandomVector(void *a0);
void iosGetRandomVector0(void *a0);
void iosAbsVector(void *out, void *v);
void iosGetReflectVector(void *a0, void *a1, void *a2);
void iosDumpFVector(void);
void iosDumpIVector(void);
void iosGetArbitraryUpVectorElement(float *out, float *v);
void iosGetScaleInverseVector(float *out, float *scale);
void iosGetStabXYVector(int *out, int *v);
void iosGetStabYZVector(int *out, int *v);
float iosGetLengthPointToLine(float *out, float *start, float *end, float *point);
void iosGetInverseVectorXYZ(void *dst, void *src);
void iosGetExceptAxisVector(float *out, float *v, float *axis);
float iosCalcFColorToBrightness(float *c);
void iosITOF15VectorXYZ(void *out, void *v);
void iosScaleColorTo255(void *out, void *v);

#endif /* KERNEL_IOSVECTOR_H */
