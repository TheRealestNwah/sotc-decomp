/* KERNEL multimedia vectors: constants, sums and saturating sums of four words. */
#include "kernel/iosmvec.h"
#ifdef TARGET_PC
#include "port.h"
#include "kernel/port_mmi.h"
#endif

typedef union { Mvec m; s128 q; } MvecU;

void iosMvecZero(s128 *v)
{
    s128 t;
#ifdef TARGET_PC
    __builtin_memset(&t, 0, 16);
#else
    __asm__("daddu %0, $0, $0" : "=r"(t));
#endif
    *v = t;
}

void iosMvecAllOnes(s128 *v)
{
    s128 t;
#ifdef TARGET_PC
    __builtin_memset(&t, 0xFF, 16);
#else
    __asm__("pceqw %0, $0, $0" : "=r"(t));
#endif
    *v = t;
}

void iosMvecAllOne(s128 *v)
{
    s128 t;
#ifdef TARGET_PC
    __builtin_memset(&t, 0xFF, 16);
#else
    __asm__("pceqw %0, $0, $0" : "=r"(t));
#endif
#ifdef TARGET_PC
    mmi_psrlw(&t, &t, 31);
#else
    __asm__("psrlw %0, %1, 31" : "=r"(t) : "r"(t));
#endif
    *v = t;
}

void iosAddMvec(s128 *dst, Mvec *a, Mvec *b)
{
    MvecU x;
    MvecU y;
    s128 r;
    x.m = *a;
    y.m = *b;
#ifdef TARGET_PC
    mmi_paddw(&r, &x.q, &y.q);
#else
    __asm__ __volatile__("paddw %0, %1, %2" : "=r"(r) : "r"(x.q), "r"(y.q));
#endif
    *dst = r;
}

void iosClampSW_AddMvec(s128 *dst, Mvec *a, Mvec *b)
{
    MvecU x;
    MvecU y;
    s128 r;
    x.m = *a;
    y.m = *b;
#ifdef TARGET_PC
    mmi_paddsw(&r, &x.q, &y.q);
#else
    __asm__ __volatile__("paddsw %0, %1, %2" : "=r"(r) : "r"(x.q), "r"(y.q));
#endif
    *dst = r;
}

void iosClampUW_AddMvec(s128 *dst, Mvec *a, Mvec *b)
{
    MvecU x;
    MvecU y;
    s128 r;
    x.m = *a;
    y.m = *b;
#ifdef TARGET_PC
    mmi_padduw(&r, &x.q, &y.q);
#else
    __asm__ __volatile__("padduw %0, %1, %2" : "=r"(r) : "r"(x.q), "r"(y.q));
#endif
    *dst = r;
}

void iosSubMvec(s128 *dst, Mvec *a, Mvec *b)
{
    MvecU x;
    MvecU y;
    s128 r;
    x.m = *a;
    y.m = *b;
#ifdef TARGET_PC
    mmi_psubw(&r, &x.q, &y.q);
#else
    __asm__ __volatile__("psubw %0, %1, %2" : "=r"(r) : "r"(x.q), "r"(y.q));
#endif
    *dst = r;
}
