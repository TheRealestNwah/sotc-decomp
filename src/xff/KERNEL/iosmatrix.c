/* KERNEL matrices: rotation, scale, translation, camera and light matrices. */
#include "vu0.h"
#include "kernel/iosmatrix.h"

typedef int s128 __attribute__((mode(TI)));

typedef float Vector[4] __attribute__((aligned(16)));

extern float UnitMatrix[];
extern const char _ctype_[];

extern float iosGetTableSin(short);
extern float iosGetTableCos(short);
extern void iosGetAlignSinCosf(float *, float);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);
extern void iosDumpFVector(const char *, const char *, const char *, const float *);
extern float fmodf(float, float);

/* out = a * b */
static inline void mulMatrix(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf24, 0x0(%2)\n"
                         "lqc2 vf25, 0x10(%2)\n"
                         "lqc2 vf26, 0x20(%2)\n"
                         "lqc2 vf27, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf24x\n"
                         "vmadday.xyzw ACC, vf15, vf24y\n"
                         "vmaddaz.xyzw ACC, vf16, vf24z\n"
                         "vmaddw.xyzw vf24, vf17, vf24w\n"
                         "vmulax.xyzw ACC, vf14, vf25x\n"
                         "vmadday.xyzw ACC, vf15, vf25y\n"
                         "vmaddaz.xyzw ACC, vf16, vf25z\n"
                         "vmaddw.xyzw vf25, vf17, vf25w\n"
                         "vmulax.xyzw ACC, vf14, vf26x\n"
                         "vmadday.xyzw ACC, vf15, vf26y\n"
                         "vmaddaz.xyzw ACC, vf16, vf26z\n"
                         "vmaddw.xyzw vf26, vf17, vf26w\n"
                         "vmulax.xyzw ACC, vf14, vf27x\n"
                         "vmadday.xyzw ACC, vf15, vf27y\n"
                         "vmaddaz.xyzw ACC, vf16, vf27z\n"
                         "vmaddw.xyzw vf27, vf17, vf27w\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void copyMatrix(void *out, void *m)
{
    __asm__ __volatile__("lq $9, 0x30(%1)\n"
                         "sq $9, 0x30(%0)\n"
                         "lq $8, 0x20(%1)\n"
                         "sq $8, 0x20(%0)\n"
                         "lq $7, 0x10(%1)\n"
                         "sq $7, 0x10(%0)\n"
                         "lq $6, 0x0(%1)\n"
                         "sq $6, 0x0(%0)\n"
                         : : "r"(out), "r"(m) : "$6", "$7", "$8", "$9", "memory");
}

static inline void unitMatrix(void *m)
{
    __asm__ __volatile__("vmove.xyzw vf17, vf0\n"
                         "vmr32.xyzw vf16, vf17\n"
                         "vmr32.xyzw vf15, vf16\n"
                         "vmr32.xyzw vf14, vf15\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "sqc2 vf17, 0x30(%0)\n"
                         : : "r"(m) : "memory");
}

void iosScaleMatrixV(void *a0, void *a1, void *a2)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf8, 0x0(%2)\n"
                         "vmulx.xyzw vf14, vf14, vf8x\n"
                         "vmuly.xyzw vf15, vf15, vf8y\n"
                         "vmulz.xyzw vf16, vf16, vf8z\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "sqc2 vf17, 0x30(%0)\n"
                         : : "r"(a0), "r"(a1), "r"(a2) : "memory");
}

float iosFloatModulo(float a, float b)
{
    if (b == 0.0f)
        return 0.0f;
    return a - b * (float)(int)(a / b);
}

void iosSetCameraMatrix(float *out, float *pos, float *dir, float *up)
{
    struct { Vector m[4]; Vector t; } L;

    unitMatrix(L.m[0]);
    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(L.t), "r"(L.m[0]), "r"(up), "r"(dir) : "memory");
    vu0_normalize3(L.m[2], dir);
    vu0_cross(L.m[1], L.m[2], L.m[0]);
    *(s128 *)L.m[3] = *(s128 *)pos;
    __asm__ __volatile__("lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "lqc2 vf1, 0x30(%1)\n"
                         "vmove.xyzw vf2, vf1\n"
                         "vsub.xyz vf1, vf1, vf1\n"
                         "vmove.xyzw vf9, vf1\n"
                         "qmfc2.ni $11, vf1\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "qmtc2.ni $8, vf3\n"
                         "qmtc2.ni $9, vf4\n"
                         "qmtc2.ni $10, vf8\n"
                         "vmulax.xyz ACC, vf3, vf2x\n"
                         "vmadday.xyz ACC, vf4, vf2y\n"
                         "vmaddz.xyz vf1, vf8, vf2z\n"
                         "vsub.xyz vf1, vf9, vf1\n"
                         "sq $8, 0x0(%0)\n"
                         "sq $9, 0x10(%0)\n"
                         "sq $10, 0x20(%0)\n"
                         "sqc2 vf1, 0x30(%0)\n"
                         : : "r"(out), "r"(L.m[0])
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

void iosMakeNormalLightMatrix(void *m, void *l0, void *l1, void *l2, void *l3)
{
    __asm__ __volatile__("vsubw.x vf5, vf0, vf0w\n"
                         "lqc2 vf24, 0x0(%4)\n"
                         "lqc2 vf25, 0x0(%0)\n"
                         "lqc2 vf26, 0x0(%1)\n"
                         "lqc2 vf27, 0x0(%2)\n"
                         "vmulx.xyz vf24, vf24, vf5x\n"
                         "vmulx.xyz vf25, vf25, vf5x\n"
                         "vmulx.xyz vf26, vf26, vf5x\n"
                         "vmulx.xyz vf27, vf27, vf5x\n"
                         "vmul.xyz vf14, vf24, vf24\n"
                         "vaddy.x vf14, vf14, vf14y\n"
                         "vaddz.x vf14, vf14, vf14z\n"
                         "vrsqrt Q, vf0w, vf14x\n"
                         "vmul.xyz vf15, vf25, vf25\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vwaitq\n"
                         "vmulq.xyz vf24, vf24, Q\n"
                         "vnop\n"
                         "vnop\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vmul.xyz vf16, vf26, vf26\n"
                         "vaddy.x vf16, vf16, vf16y\n"
                         "vaddz.x vf16, vf16, vf16z\n"
                         "vwaitq\n"
                         "vmulq.xyz vf25, vf25, Q\n"
                         "vmul.xyz vf17, vf27, vf27\n"
                         "vaddy.x vf17, vf17, vf17y\n"
                         "vaddz.x vf17, vf17, vf17z\n"
                         "vrsqrt Q, vf0w, vf16x\n"
                         "vwaitq\n"
                         "vmulq.xyz vf26, vf26, Q\n"
                         "vrsqrt Q, vf0w, vf17x\n"
                         "vwaitq\n"
                         "vmulq.xyz vf27, vf27, Q\n"
                         "vmove.xyzw vf14, vf24\n"
                         "vmove.xyzw vf15, vf25\n"
                         "vmove.xyzw vf16, vf26\n"
                         "vmove.xyzw vf17, vf27\n"
                         "vsub.xyzw vf5, vf0, vf0\n"
                         "vaddx.y vf14, vf5, vf25x\n"
                         "vaddx.z vf14, vf5, vf26x\n"
                         "vaddx.w vf14, vf5, vf27x\n"
                         "vaddy.x vf15, vf5, vf24y\n"
                         "vaddy.z vf15, vf5, vf26y\n"
                         "vaddy.w vf15, vf5, vf27y\n"
                         "vaddz.x vf16, vf5, vf24z\n"
                         "vaddz.y vf16, vf5, vf25z\n"
                         "vaddz.w vf16, vf5, vf27z\n"
                         "vaddw.x vf17, vf5, vf24w\n"
                         "vaddw.y vf17, vf5, vf25w\n"
                         "vaddw.z vf17, vf5, vf26w\n"
                         "sqc2 vf14, 0x0(%3)\n"
                         "sqc2 vf15, 0x10(%3)\n"
                         "sqc2 vf16, 0x20(%3)\n"
                         "sqc2 vf17, 0x30(%3)\n"
                         : : "r"(l1), "r"(l2), "r"(l3), "r"(m), "r"(l0) : "$6", "$7", "$8", "$9", "memory");
}

void iosScaleNormalLightMatrix(void *a0, void *a1, void *a2)
{
    __asm__ __volatile__("lqc2 vf24, 0x0(%1)\n"
                         "lqc2 vf25, 0x10(%1)\n"
                         "lqc2 vf26, 0x20(%1)\n"
                         "lqc2 vf27, 0x30(%1)\n"
                         "lqc2 vf28, 0x0(%2)\n"
                         "vmulx.xyz vf24, vf24, vf28x\n"
                         "vmuly.xyz vf25, vf25, vf28y\n"
                         "vmulz.xyz vf26, vf26, vf28z\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         : : "r"(a0), "r"(a1), "r"(a2) : "memory");
}

void iosMakeLightColorMatrix(float *dst, float *color0, float *color1, float *color2, float *ambient)
{
    __asm__ __volatile__("lq $6, 0x0(%1)\n"
                         "lq $7, 0x0(%2)\n"
                         "lq $8, 0x0(%3)\n"
                         "lq $9, 0x0(%4)\n"
                         "sq $6, 0x0(%0)\n"
                         "sq $7, 0x10(%0)\n"
                         "sq $8, 0x20(%0)\n"
                         "sq $9, 0x30(%0)\n"
                         :
                         : "r"(dst), "r"(color0), "r"(color1), "r"(color2), "r"(ambient)
                         : "$6", "$7", "$8", "$9", "memory");
}

void iosTransMatrix(float *out, float *m, float *v)
{
    __asm__ __volatile__("lq $9, 0x30(%1)\n"
                         "sq $9, 0x30(%0)\n"
                         "lq $8, 0x20(%1)\n"
                         "sq $8, 0x20(%0)\n"
                         "lq $7, 0x10(%1)\n"
                         "sq $7, 0x10(%0)\n"
                         "lq $6, 0x0(%1)\n"
                         "sq $6, 0x0(%0)\n"
                         "addiu %0, %0, 0x30\n"
                         "lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : "+r"(out)
                         : "r"(m), "r"(v)
                         : "$6", "$7", "$8", "$9", "memory");
}

static inline void transMatrix(float *out, float *m, float *v)
{
    copyMatrix(out, m);
    out += 12;
    vu0_apply(out, m, v);
}

void iosTransMatrixF(float *out, float *m, float x, float y, float z)
{
    float v[4] __attribute__((aligned(16)));
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
    transMatrix(out, m, v);
}

void iosScaleMatrix(float *m, float x, float y, float z)
{
    unitMatrix(m);
    m[0] = x;
    m[5] = y;
    m[10] = z;
}

void iosMulRotMatrixXInt16(float *out, float *m, short ang)
{
    float rot[16] __attribute__((aligned(16)));
    float c = iosGetTableCos(ang);
    float s = iosGetTableSin(ang);

    copyMatrix(rot, UnitMatrix);
    rot[5] = c;
    rot[10] = c;
    rot[6] = s;
    rot[9] = -s;
    mulMatrix(out, m, rot);
}

void iosMulRotMatrixYInt16(float *out, float *m, short ang)
{
    float rot[16] __attribute__((aligned(16)));
    float c = iosGetTableCos(ang);
    float s = iosGetTableSin(ang);

    copyMatrix(rot, UnitMatrix);
    rot[0] = c;
    rot[2] = -s;
    rot[8] = s;
    rot[10] = c;
    mulMatrix(out, m, rot);
}

void iosMulRotMatrixZInt16(float *out, float *m, short ang)
{
    float rot[16] __attribute__((aligned(16)));
    float c = iosGetTableCos(ang);
    float s = iosGetTableSin(ang);

    copyMatrix(rot, UnitMatrix);
    rot[0] = c;
    rot[5] = c;
    rot[1] = s;
    rot[4] = -s;
    mulMatrix(out, m, rot);
}

void iosRotMatrixX(float *m, float a)
{
    float sc[2];
    float s, c;
    iosGetAlignSinCosf(sc, a);
    copyMatrix(m, UnitMatrix);
    s = sc[0];
    c = sc[1];
    m[5] = c;
    m[6] = s;
    m[9] = -s;
    m[10] = c;
}

void iosRotMatrixY(float *m, float a)
{
    float sc[2];
    float s, c;
    iosGetAlignSinCosf(sc, a);
    copyMatrix(m, UnitMatrix);
    s = sc[0];
    c = sc[1];
    m[0] = c;
    m[2] = -s;
    m[8] = s;
    m[10] = c;
}

void iosRotMatrixZ(float *m, float a)
{
    float sc[2];
    float s, c;
    iosGetAlignSinCosf(sc, a);
    copyMatrix(m, UnitMatrix);
    s = sc[0];
    c = sc[1];
    m[0] = c;
    m[1] = s;
    m[4] = -s;
    m[5] = c;
}

void iosDumpMatrix(const char *prefix, const char *format, const char *suffix, const float *matrix)
{
    char prefixSpaces[0x100];
    char suffixSpaces[0x100];
    int i;
    const float *row;
    int prefixLength = strlen(prefix);
    int suffixLength = strlen(suffix);
    strcpy(prefixSpaces, prefix);
    strcpy(suffixSpaces, suffix);
    /* newlib isgraph: punctuation, letters and digits, excluding spaces. */
    for (i = 0; i < prefixLength; i++) {
        if ((_ctype_ + 1)[(unsigned)prefixSpaces[i]] & 0x17)
            prefixSpaces[i] = ' ';
    }
    for (i = 0; i < suffixLength; i++) {
        if ((_ctype_ + 1)[(unsigned)suffixSpaces[i]] & 0x17)
            suffixSpaces[i] = ' ';
    }
    for (i = 0, row = matrix; i < 4; i++, row += 4)
        iosDumpFVector(i == 0 ? prefix : prefixSpaces, format, i == 3 ? suffix : suffixSpaces, row);
}

void iosGetScaleMatrixV(float *m, float *scale)
{
    copyMatrix(m, UnitMatrix);
    m[0] = scale[0];
    m[5] = scale[1];
    m[10] = scale[2];
}

void iosGetYDirXYZFromMatrix(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf4, 0x10(%1)\n"
                         "vsub.w vf4, vf4, vf4\n"
                         "sqc2 vf4, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

void iosGetXDirXYZFromMatrix(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vsub.w vf4, vf4, vf4\n"
                         "sqc2 vf4, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

float iosFmodf(float dividend, float divisor)
{
    return fmodf(dividend, divisor);
}

float iosRotTransCurrentMatrix(void *out, void *v)
{
    float r;

    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vmulax.xyzw ACC, vf1, vf8x\n"
                         "vmadday.xyzw ACC, vf2, vf8y\n"
                         "vmaddaz.xyzw ACC, vf3, vf8z\n"
                         "vmaddw.xyzw vf10, vf4, vf8w\n"
                         "vdiv Q, vf0w, vf10w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf10, vf10, Q\n"
                         "vftoi4.xyz vf10, vf10\n"
                         "vsub.xy vf14, vf10, vf11\n"
                         "vsub.xy vf15, vf12, vf11\n"
                         "vsub.zw vf14, vf14, vf14\n"
                         "vsub.zw vf15, vf15, vf15\n"
                         "vopmula.xyz ACC, vf14, vf15\n"
                         "vopmsub.xyz vf16, vf15, vf14\n"
                         "vmr32.y vf16, vf16\n"
                         "vmr32.x vf16, vf16\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         "qmfc2.ni $7, vf16\n"
                         "mtc1 $7, %0\n"
                         "vmove.xy vf12, vf11\n"
                         "vmove.xy vf11, vf10\n"
                         : "=f"(r) : "r"(v), "r"(out) : "$7", "memory");
    return r;
}
