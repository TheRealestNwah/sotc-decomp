/* KERNEL matrices: rotation, scale, translation, camera and light matrices. */
#include "vu0.h"
#include "kernel/iosmatrix.h"
#ifdef TARGET_PC
#include "port.h"
#include "kernel/port_vu0k.h"
#include "vu0.h"
#endif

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

static inline void copyMatrix(void *out, void *m)
{
#ifdef TARGET_PC
    vu0k_copyMatrix(out, m);
#else
    __asm__ __volatile__("lq $9, 0x30(%1)\n"
                         "sq $9, 0x30(%0)\n"
                         "lq $8, 0x20(%1)\n"
                         "sq $8, 0x20(%0)\n"
                         "lq $7, 0x10(%1)\n"
                         "sq $7, 0x10(%0)\n"
                         "lq $6, 0x0(%1)\n"
                         "sq $6, 0x0(%0)\n"
                         : : "r"(out), "r"(m) : "$6", "$7", "$8", "$9", "memory");
#endif
}

static inline void unitMatrix(void *m)
{
#ifdef TARGET_PC
    vu0_identity(14, 15, 16, 17);
    vu0k_store4(m, 14);
#else
    __asm__ __volatile__("vmove.xyzw vf17, vf0\n"
                         "vmr32.xyzw vf16, vf17\n"
                         "vmr32.xyzw vf15, vf16\n"
                         "vmr32.xyzw vf14, vf15\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "sqc2 vf17, 0x30(%0)\n"
                         : : "r"(m) : "memory");
#endif
}

void iosScaleMatrixV(void *a0, void *a1, void *a2)
{
#ifdef TARGET_PC
    vu0k_load4(14, a1);
    vu0_load(8, a2);
    vu0_mul(&VF(14), VU0_XYZW, VF(14), VU0K_BC(8, 0));
    vu0_mul(&VF(15), VU0_XYZW, VF(15), VU0K_BC(8, 1));
    vu0_mul(&VF(16), VU0_XYZW, VF(16), VU0K_BC(8, 2));
    vu0k_store4(a0, 14);
#else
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
#endif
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
#ifdef TARGET_PC
    vu0_cross(L.t, up, dir);
    vu0_normalize3(L.m[0], L.t);
#else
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
#endif
    vu0_normalize3(L.m[2], dir);
    vu0_cross(L.m[1], L.m[2], L.m[0]);
    *(s128 *)L.m[3] = *(s128 *)pos;
#ifdef TARGET_PC
    vu0k_invertRigid(out, L.m[0]);
#else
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
#endif
}

void iosMakeNormalLightMatrix(void *m, void *l0, void *l1, void *l2, void *l3)
{
#ifdef TARGET_PC
    {
        static const int dot[4] = {14, 15, 16, 17};
        void *light[4] = {l0, l1, l2, l3};
        int i;
        vu0_sub(&VF(5), VU0_X, VF(0), VU0K_BC(0, 3));
        for (i = 0; i < 4; i++) {
            vu0_load(24 + i, light[i]);
            vu0_mul(&VF(24 + i), VU0_XYZ, VF(24 + i), VU0K_BC(5, 0));
        }
        for (i = 0; i < 4; i++) {
            vu0_mul(&VF(dot[i]), VU0_XYZ, VF(24 + i), VF(24 + i));
            vu0_add(&VF(dot[i]), VU0_X, VF(dot[i]), VU0K_BC(dot[i], 1));
            vu0_add(&VF(dot[i]), VU0_X, VF(dot[i]), VU0K_BC(dot[i], 2));
            vu0_rsqrtq(VF(0).f[3], VF(dot[i]).f[0]);
            vu0_mul(&VF(24 + i), VU0_XYZ, VF(24 + i), vu0_bc((Vu0Reg){{vu0_q}}, 0));
        }
        for (i = 0; i < 4; i++)
            VF(14 + i) = VF(24 + i);
        vu0_sub(&VF(5), VU0_XYZW, VF(0), VF(0));
        vu0_add(&VF(14), VU0_Y, VF(5), VU0K_BC(25, 0));
        vu0_add(&VF(14), VU0_Z, VF(5), VU0K_BC(26, 0));
        vu0_add(&VF(14), VU0_W, VF(5), VU0K_BC(27, 0));
        vu0_add(&VF(15), VU0_X, VF(5), VU0K_BC(24, 1));
        vu0_add(&VF(15), VU0_Z, VF(5), VU0K_BC(26, 1));
        vu0_add(&VF(15), VU0_W, VF(5), VU0K_BC(27, 1));
        vu0_add(&VF(16), VU0_X, VF(5), VU0K_BC(24, 2));
        vu0_add(&VF(16), VU0_Y, VF(5), VU0K_BC(25, 2));
        vu0_add(&VF(16), VU0_W, VF(5), VU0K_BC(27, 2));
        vu0_add(&VF(17), VU0_X, VF(5), VU0K_BC(24, 3));
        vu0_add(&VF(17), VU0_Y, VF(5), VU0K_BC(25, 3));
        vu0_add(&VF(17), VU0_Z, VF(5), VU0K_BC(26, 3));
        vu0k_store4(m, 14);
    }
#else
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
#endif
}

void iosScaleNormalLightMatrix(void *a0, void *a1, void *a2)
{
#ifdef TARGET_PC
    vu0k_load4(24, a1);
    vu0_load(28, a2);
    vu0_mul(&VF(24), VU0_XYZ, VF(24), VU0K_BC(28, 0));
    vu0_mul(&VF(25), VU0_XYZ, VF(25), VU0K_BC(28, 1));
    vu0_mul(&VF(26), VU0_XYZ, VF(26), VU0K_BC(28, 2));
    vu0k_store4(a0, 24);
#else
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
#endif
}

void iosMakeLightColorMatrix(float *dst, float *color0, float *color1, float *color2, float *ambient)
{
#ifdef TARGET_PC
    {
        const float *row[4] = {color0, color1, color2, ambient};
        float t[16];
        int i;
        for (i = 0; i < 4; i++)
            __builtin_memcpy(t + 4 * i, row[i], 16);
        __builtin_memcpy(dst, t, 64);
    }
#else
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
#endif
}

void iosTransMatrix(float *out, float *m, float *v)
{
#ifdef TARGET_PC
    vu0k_copyMatrix(out, m);
    vu0_load(8, v);
    vu0k_load4(14, m);
    vu0_transform(10, 14, 15, 16, 17, 8);
    vu0_store((char *)out + 0x30, 10);
#else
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
#endif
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
    vu0_mulMatrix(out, m, rot);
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
    vu0_mulMatrix(out, m, rot);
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
    vu0_mulMatrix(out, m, rot);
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
#ifdef TARGET_PC
    vu0_load(4, (char *)v + 0x10);
    vu0_sub(&VF(4), VU0_W, VF(4), VF(4));
    vu0_store(out, 4);
#else
    __asm__ __volatile__("lqc2 vf4, 0x10(%1)\n"
                         "vsub.w vf4, vf4, vf4\n"
                         "sqc2 vf4, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
#endif
}

void iosGetXDirXYZFromMatrix(void *out, void *v)
{
#ifdef TARGET_PC
    vu0_load(4, v);
    vu0_sub(&VF(4), VU0_W, VF(4), VF(4));
    vu0_store(out, 4);
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vsub.w vf4, vf4, vf4\n"
                         "sqc2 vf4, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
#endif
}

float iosFmodf(float dividend, float divisor)
{
    return fmodf(dividend, divisor);
}

float iosRotTransCurrentMatrix(void *out, void *v)
{
    float r;

#ifdef TARGET_PC
    vu0_load(8, v);
    vu0_transform(10, 1, 2, 3, 4, 8);
    vu0_divq(VF(0).f[3], VF(10).f[3]);
    vu0_mul(&VF(10), VU0_XYZ, VF(10), vu0_bc((Vu0Reg){{vu0_q}}, 0));
    vu0_ftoi(&VF(10), VU0_XYZ, VF(10), 4);
    vu0_sub(&VF(14), VU0_X | VU0_Y, VF(10), VF(11));
    vu0_sub(&VF(15), VU0_X | VU0_Y, VF(12), VF(11));
    vu0_sub(&VF(14), VU0_Z | VU0_W, VF(14), VF(14));
    vu0_sub(&VF(15), VU0_Z | VU0_W, VF(15), VF(15));
    vu0_opmula(VF(14), VF(15));
    vu0_opmsub(&VF(16), VF(15), VF(14));
    vu0_mr32(&VF(16), VU0_Y, VF(16));
    vu0_mr32(&VF(16), VU0_X, VF(16));
    vu0_store(out, 10);
    r = VF(16).f[0];
    vu0_move(&VF(12), VU0_X | VU0_Y, VF(11));
    vu0_move(&VF(11), VU0_X | VU0_Y, VF(10));
#else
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
#endif
    return r;
}
