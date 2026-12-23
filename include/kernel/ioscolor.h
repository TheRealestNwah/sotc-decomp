#ifndef KERNEL_IOSCOLOR_H
#define KERNEL_IOSCOLOR_H

#include "port.h"

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    EE_LONG lo, hi;
} Mvec;

typedef union { EE_LONG words[2]; int i[4]; s128 q; } IVector;

void iosIColAddVecXYZ(int *out, int col, int r, int g, int b);
void iosUcharColClampAdd(unsigned char *r, unsigned char *g, unsigned char *b, int ar, int ag, int ab);
void iosSWToMmColMvec(s128 *dst, Mvec *src);
void iosMmColToSWMvec(s128 *dst, Mvec *src);
void iosITOF15ToMmColMvec(s128 *dst, Mvec *src);
void iosMmColToITOF15Mvec(s128 *dst, Mvec *src);
void iosFvecToMmColMvec(Mvec *dst, void *src);
void iosMmColToFvecMvec(float *out, const IVector *in);
void iosSwClipMvec(s128 *dst, Mvec *a, Mvec *lo, Mvec *hi);
void iosFvecToICol(unsigned char *c, void *v);
void iosIColToMvecSl(int *v, unsigned int c);
void iosIColToFvec(void *v, unsigned int c);

#endif /* KERNEL_IOSCOLOR_H */
