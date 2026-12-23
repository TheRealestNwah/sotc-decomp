#ifndef KERNEL_IOSMVEC_H
#define KERNEL_IOSMVEC_H

#include "port.h"

typedef int s128 __attribute__((mode(TI)));

typedef struct { EE_LONG lo, hi; } Mvec;

void iosMvecZero(s128 *v);
void iosMvecAllOnes(s128 *v);
void iosMvecAllOne(s128 *v);
void iosAddMvec(s128 *dst, Mvec *a, Mvec *b);
void iosClampSW_AddMvec(s128 *dst, Mvec *a, Mvec *b);
void iosClampUW_AddMvec(s128 *dst, Mvec *a, Mvec *b);
void iosSubMvec(s128 *dst, Mvec *a, Mvec *b);

#endif /* KERNEL_IOSMVEC_H */
