/* KERNEL multimedia vectors: constants, sums and saturating sums of four words. */
#include "kernel/iosmvec.h"

typedef union { Mvec m; s128 q; } MvecU;

void iosMvecZero(s128 *v)
{
    s128 t;
    __asm__("daddu %0, $0, $0" : "=r"(t));
    *v = t;
}

void iosMvecAllOnes(s128 *v)
{
    s128 t;
    __asm__("pceqw %0, $0, $0" : "=r"(t));
    *v = t;
}

void iosMvecAllOne(s128 *v)
{
    s128 t;
    __asm__("pceqw %0, $0, $0" : "=r"(t));
    __asm__("psrlw %0, %1, 31" : "=r"(t) : "r"(t));
    *v = t;
}

void iosAddMvec(s128 *dst, Mvec *a, Mvec *b)
{
    MvecU x;
    MvecU y;
    s128 r;
    x.m = *a;
    y.m = *b;
    __asm__ __volatile__("paddw %0, %1, %2" : "=r"(r) : "r"(x.q), "r"(y.q));
    *dst = r;
}

void iosClampSW_AddMvec(s128 *dst, Mvec *a, Mvec *b)
{
    MvecU x;
    MvecU y;
    s128 r;
    x.m = *a;
    y.m = *b;
    __asm__ __volatile__("paddsw %0, %1, %2" : "=r"(r) : "r"(x.q), "r"(y.q));
    *dst = r;
}

void iosClampUW_AddMvec(s128 *dst, Mvec *a, Mvec *b)
{
    MvecU x;
    MvecU y;
    s128 r;
    x.m = *a;
    y.m = *b;
    __asm__ __volatile__("padduw %0, %1, %2" : "=r"(r) : "r"(x.q), "r"(y.q));
    *dst = r;
}

void iosSubMvec(s128 *dst, Mvec *a, Mvec *b)
{
    MvecU x;
    MvecU y;
    s128 r;
    x.m = *a;
    y.m = *b;
    __asm__ __volatile__("psubw %0, %1, %2" : "=r"(r) : "r"(x.q), "r"(y.q));
    *dst = r;
}
