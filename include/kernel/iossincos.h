#ifndef KERNEL_IOSSINCOS_H
#define KERNEL_IOSSINCOS_H

void iosGetAlignSinCosf(float *out, float a);
void iosGetSinCosf(float *out, float x);
float iosGetSinf(float x);
float iosGetCosf(float x);
float iosGetTanf(float angle);
void iosGetSinCos(float *output, int angle);
float iosGetSin(int arg0);
float iosGetCos(int arg0);
float iosGetTan(int a);

#endif /* KERNEL_IOSSINCOS_H */
