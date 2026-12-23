#ifndef KERNEL_IOSICOLSCALE_H
#define KERNEL_IOSICOLSCALE_H

#include "port.h"

typedef int s128 __attribute__((mode(TI)));

typedef union { EE_LONG words[2]; int i[4]; s128 q; } IVector;

typedef struct { unsigned char r, g, b, a; } Col;

typedef union { Col c; int i; s128 q; } ColU;

void iosApplyM_Mat(void *unused, IVector *m, const IVector *v);
int iosCalcIcolorToBrightness(unsigned int color);
void iosIColScale(Col *out, unsigned int color, float scale);
void iosIColAddVec(Col *out, int a, int b);

#endif /* KERNEL_IOSICOLSCALE_H */
