/* KERNEL colors: packed bytes, words, 15-bit fixed point and the shifted form that saturates (MmCol). */
#include "kernel/ioscolor.h"
#ifdef TARGET_PC
#include "port.h"
#include "kernel/port_mmi.h"
#endif

typedef struct { unsigned int r : 8; unsigned int g : 8; unsigned int b : 8; unsigned int a : 8; } Col;

typedef union { Col c; int i; s128 q; } ColU;

typedef struct { unsigned char r, g, b, a; } __attribute__((aligned(4))) UcharCol;

typedef union { UcharCol c; int i; s128 q; } UcharColU;

typedef union { Mvec m; s128 q; } MvecU;

extern void iosFTOI15Vector(Mvec *, void *);
extern void iosITOF15Vector(float *, IVector *);
extern void iosFTOI0Vector(int *, void *);
extern void iosITOF0Vector(void *, int *);

void iosIColAddVecXYZ(int *out, int col, int r, int g, int b)
{
    ColU x;
    ColU y;
    ColU z;
    Col t;
    t.r = r;
    t.g = g;
    t.b = b;
    t.a = 0xFF;
    x.i = col;
    y.c = t;
#ifdef TARGET_PC
    mmi_paddub(&z.q, &x.q, &y.q);
#else
    __asm__ __volatile__("paddub %0, %1, %2" : "=r"(z.q) : "r"(x.q), "r"(y.q));
#endif
    *out = z.i;
}

void iosUcharColClampAdd(unsigned char *r, unsigned char *g, unsigned char *b, int ar, int ag, int ab)
{
    UcharColU x;
    UcharColU y;
    UcharColU z;
    UcharColU w;
    UcharCol cx;
    UcharCol cy;

    cx.r = *r;
    cy.r = ar;
    cx.g = *g;
    cy.g = ag;
    cx.b = *b;
    cy.b = ab;
    cx.a = 0xFF;
    cy.a = 0xFF;
    x.c = cx;
    y.c = cy;
#ifdef TARGET_PC
    mmi_paddub(&z.q, &x.q, &y.q);
#else
    __asm__ __volatile__("paddub %0, %1, %2" : "=r"(z.q) : "r"(x.q), "r"(y.q));
#endif
    w.i = z.i;
    *r = w.c.r;
    *g = w.c.g;
    *b = w.c.b;
}

void iosSWToMmColMvec(s128 *dst, Mvec *src)
{
    s128 t;

    *(Mvec *)&t = *src;
#ifdef TARGET_PC
    mmi_psllw(&t, &t, 23);
#else
    __asm__("psllw %0, %1, 23" : "=r"(t) : "r"(t));
#endif
    *dst = t;
}

void iosMmColToSWMvec(s128 *dst, Mvec *src)
{
    s128 t;

    *(Mvec *)&t = *src;
#ifdef TARGET_PC
    mmi_psrlw(&t, &t, 23);
#else
    __asm__("psrlw %0, %1, 23" : "=r"(t) : "r"(t));
#endif
    *dst = t;
}

void iosITOF15ToMmColMvec(s128 *dst, Mvec *src)
{
    s128 t;

    *(Mvec *)&t = *src;
#ifdef TARGET_PC
    mmi_psllw(&t, &t, 8);
#else
    __asm__("psllw %0, %1, 8" : "=r"(t) : "r"(t));
#endif
    *dst = t;
}

void iosMmColToITOF15Mvec(s128 *dst, Mvec *src)
{
    s128 t;

    *(Mvec *)&t = *src;
#ifdef TARGET_PC
    mmi_psrlw(&t, &t, 8);
#else
    __asm__("psrlw %0, %1, 8" : "=r"(t) : "r"(t));
#endif
    *dst = t;
}

void iosFvecToMmColMvec(Mvec *dst, void *src)
{
    MvecU x;
    s128 r;
    iosFTOI15Vector(dst, src);
    x.m = *dst;
#ifdef TARGET_PC
    mmi_psllw(&r, &x.q, 8);
#else
    __asm__ __volatile__("psllw %0, %1, 8" : "=r"(r) : "r"(x.q));
#endif
    *(s128 *)dst = r;
}

void iosMmColToFvecMvec(float *out, const IVector *in)
{
    IVector x;
    IVector r;
    IVector y;

    x = *in;
    y = x;
#ifdef TARGET_PC
    mmi_psrlw(&r.q, &y.q, 8);
#else
    __asm__ __volatile__("psrlw %0, %1, 8" : "=r"(r.q) : "r"(y.q));
#endif
    iosITOF15Vector(out, &r);
}

void iosSwClipMvec(s128 *dst, Mvec *a, Mvec *lo, Mvec *hi)
{
    MvecU x;
    MvecU y;
    MvecU z;
    s128 r;
    x.m = *a;
    y.m = *lo;
    z.m = *hi;
#ifdef TARGET_PC
    {
        static const int hi[4] = {INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX};
        static const int lo[4] = {INT32_MIN, INT32_MIN, INT32_MIN, INT32_MIN};
        mmi_psubsw(&r, &x.q, &y.q);
        mmi_paddsw(&r, &r, hi);
        mmi_psubsw(&r, &r, hi);
        mmi_paddsw(&r, &r, &y.q);
        mmi_psubsw(&r, &r, &z.q);
        mmi_paddsw(&r, &r, lo);
        mmi_psubsw(&r, &r, lo);
        mmi_paddsw(&r, &r, &z.q);
    }
#else
    __asm__ __volatile__("pceqw $8, $0, $0\n"
                         "psrlw $9, $8, 1\n"
                         "psrlw $10, $8, 31\n"
                         "paddw $10, $9, $10\n"
                         "psubsw %0, %1, %2\n"
                         "paddsw %0, %0, $9\n"
                         "psubsw %0, %0, $9\n"
                         "paddsw %0, %0, %2\n"
                         "psubsw %0, %0, %3\n"
                         "paddsw %0, %0, $10\n"
                         "psubsw %0, %0, $10\n"
                         "paddsw %0, %0, %3\n"
                         : "=r"(r) : "0"(x.q), "r"(y.q), "r"(z.q) : "$8", "$9", "$10");
#endif
    *dst = r;
}

void iosFvecToICol(unsigned char *c, void *v)
{
    int t[4];
    iosFTOI0Vector(t, v);
    c[0] = t[0];
    c[1] = t[1];
    c[2] = t[2];
    c[3] = t[3];
}

/* Splits a packed RGBA color into four ints. */
void iosIColToMvecSl(int *v, unsigned int c)
{
    v[0] = c & 0xFF;
    v[1] = (c >> 8) & 0xFF;
    v[2] = (c >> 16) & 0xFF;
    v[3] = c >> 24;
}

void iosIColToFvec(void *v, unsigned int c)
{
    int t[4];
    t[0] = c & 0xFF;
    t[1] = (c >> 8) & 0xFF;
    t[2] = (c >> 16) & 0xFF;
    t[3] = c >> 24;
    iosITOF0Vector(v, t);
}
