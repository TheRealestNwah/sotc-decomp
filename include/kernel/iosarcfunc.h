#ifndef KERNEL_IOSARCFUNC_H
#define KERNEL_IOSARCFUNC_H

float iosGetACosf(float x);
float iosGetACos(int value);
float iosGetACosfExact(float x);
float iosGetASinfExact(float x);
float iosGetATanfExact(float value);
float iosGetATan2fExact(float y, float x);
float iosGetATan2fExact2(float y, float x);
float iosGetASin(void);
float iosGetATan2(void);
void resetArcFuncCall(void);
float iosGetTableSin(short angle);
float iosGetTableCos(short angle);
void InitTableSinCos(void);

#endif /* KERNEL_IOSARCFUNC_H */
