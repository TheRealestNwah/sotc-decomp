/* Matrix helpers of the MANAGER geometry code: inverses, copies, matrices from directions and the moves of a
 * character on a view plane (WV). */
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    float m[16];
} Matrix;

extern float UnitMatrix[4][4];
extern float YUnitVectorInv[4];
extern float ZUnitVector[4];
extern void GetQuaternionAxisRot(float *, float *, int, float);
extern void GetQuaternionByAxisDirZY(float *q, int a, int b);
extern void GetQuaternionByAxisDirZYExact(float *, float *, float *);
extern void GetQuaternionFromDir(float *, float *, float *, int);
extern void iosCopyMatrix(void *, void *);
extern void iosGetArbitraryUpVectorElement(float *, float *);

static inline void clearVector(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

/* Inverse of a rigid transform: transposed rotation, rotated negated translation. */
static inline void invertMatrix(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2 $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2 $8, vf24\n"
                         "qmtc2 $9, vf25\n"
                         "qmtc2 $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

/* The rotation rows of a matrix. */
static inline void quatToRotation(void *m, void *q)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         : : "r"(q), "r"(m) : "memory");
}

/* A matrix from a rotation and a position. */
static inline void quatPosToMatrix(void *m, void *q, void *pos)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%1)\n"
                         : : "r"(q), "r"(m), "r"(pos) : "memory");
}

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

void GetMultiLocalizeMatrix(char *dst, char *src, int n)
{
    while (n-- != 0) {
        invertMatrix(dst, src);
        src += 0x40;
        dst += 0x40;
    }
}

void CopyMultiMatrix(Matrix *d, Matrix *s, int n)
{
    while (n-- != 0) {
        iosCopyMatrix(d, s);
        d++;
        s++;
    }
}

static inline void scaleXYZ(float *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "qmtc2.ni %1, vf6
"
                         "vmulx.xyz vf5, vf5, vf6x
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(v), "r"(s) : "memory");
}

/* The explicit addiu after iosCopyMatrix keeps the matrix pointer out of a saved register; the empty asm on
 * vx/vz orders the v[2] load before the neg.s. */
void GetMoveVectorOnWV(float *out, float *vec, float *v2, float *matrix, float speed)
{
    Vector tmp;
    Vector m[4];
    Vector inv[4];
    Vector v;
    float y;
    float sign;
    float vx;
    float vz;
    float *mp;

    vu0_scale3(tmp, v2, -speed);
    invertMatrix((float *)inv, matrix);
    vu0_apply(v, (float *)inv, ZUnitVector);
    y = v[1];
    if (y < 0.0f ? y < -0.707f : 0.707f < y) {
        vu0_apply(v, (float *)inv, YUnitVectorInv);
        sign = y < 0.0f ? -1.0f : 1.0f;
        scaleXYZ(v, sign);
    }
    v[1] = 0.0f;
    scaleXYZ(v, -1.0f);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "vmul.xyz vf7, vf5, vf5
"
                         "vmulax.w ACC, vf0, vf7x
"
                         "vmadday.w ACC, vf0, vf7y
"
                         "vmaddz.w vf7, vf0, vf7z
"
                         "vrsqrt Q, vf0w, vf7w
"
                         "vwaitq
"
                         "vmulq.xyz vf5, vf5, Q
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(v) : "memory");
    iosCopyMatrix(m, UnitMatrix);
    vx = v[0];
    __asm__ __volatile__("addiu %0, $29, 0x10" : "=r"(mp) : "f"(vx));
    vz = v[2];
    __asm__("" : : "f"(vz), "f"(vx));
    m[0][2] = -vx;
    m[2][0] = vx;
    m[2][2] = vz;
    m[0][0] = vz;
    vu0_apply(out, mp, vec);
    scaleXYZ(out, speed);
    out[1] = tmp[1];
}

void GetXZVectorOnWV(float *out, float *matrix, float *vec)
{
    Vector m[4];
    Vector inv[4];
    Vector v;
    float sign;
    float y;

    invertMatrix((float *)inv, matrix);
    vu0_apply(v, (float *)inv, ZUnitVector);
    y = v[1];
    if (y < 0.0f ? y < -0.707f : 0.707f < y) {
        vu0_apply(v, (float *)inv, YUnitVectorInv);
        sign = y < 0.0f ? -1.0f : 1.0f;
        scaleXYZ(v, sign);
    }
    v[1] = 0.0f;
    scaleXYZ(v, -1.0f);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "vmul.xyz vf7, vf5, vf5
"
                         "vmulax.w ACC, vf0, vf7x
"
                         "vmadday.w ACC, vf0, vf7y
"
                         "vmaddz.w vf7, vf0, vf7z
"
                         "vrsqrt Q, vf0w, vf7w
"
                         "vwaitq
"
                         "vmulq.xyz vf5, vf5, Q
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(v) : "memory");
    iosCopyMatrix(m, UnitMatrix);
    m[2][0] = v[0];
    m[2][2] = v[2];
    m[0][0] = v[2];
    m[0][2] = -v[0];
    vu0_apply(out, (float *)m, vec);
}

int ClipPoint(void *point, void *matrix)
{
    int flags;

    __asm__ __volatile__(
        ".set noreorder\n"
        "lqc2 vf27, 0(%1)\n"
        "lqc2 vf28, 0(%2)\n"
        "lqc2 vf29, 0x10(%2)\n"
        "lqc2 vf30, 0x20(%2)\n"
        "lqc2 vf31, 0x30(%2)\n"
        "vmulax.xyzw ACC, vf28, vf27x\n"
        "vmadday.xyzw ACC, vf29, vf27y\n"
        "vmaddaz.xyzw ACC, vf30, vf27z\n"
        "vmaddw.xyzw vf27, vf31, vf0w\n"
        "vaddx.w vf27, vf27, vf26x\n"
        "vclipw.xyz vf27, vf27w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2.ni %0, $18\n"
        ".set reorder\n"
        : "=r"(flags) : "r"(point), "r"(matrix) : "memory");
    return flags & 0x3F;
}

int GetArbitraryDirectionMatrix(float *out, float *pos, float *target)
{
    Vec4 dir;
    Vec4 up;
    Vec4 rotation;

    vu0_sub4(dir.f, target, pos);
    if (dir.f[0] == 0.0f && dir.f[0] == dir.f[1] && dir.f[1] == dir.f[2]) {
        return 0;
    }
    vu0_normalize3(dir.f, dir.f);
    iosGetArbitraryUpVectorElement(up.f, dir.f);
    GetQuaternionByAxisDirZYExact(rotation.f, dir.f, up.f);
    quatPosToMatrix(out, rotation.f, pos);
    return 1;
}

static inline int adm(float *out, float *pos, float *target)
{
    Vec4 dir;
    Vec4 up;
    Vec4 rotation;
    float *d = dir.f;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(target), "r"(pos), "r"(out) : "memory");
    if (dir.f[0] == 0.0f && dir.f[0] == dir.f[1] && dir.f[1] == dir.f[2]) {
        return 0;
    }
    vu0_normalize3(d, d);
    iosGetArbitraryUpVectorElement(up.f, d);
    GetQuaternionByAxisDirZYExact(rotation.f, d, up.f);
    quatPosToMatrix(out, rotation.f, pos);
    return 1;
}

/* The inlined GetArbitraryDirectionMatrix keeps &dir in a local pointer, and matrix goes through a local copy.
 * The unused out operand on the first asm keeps out live from there, which gives the Original's saved
 * registers (s1 = matrix, s2 = pos). */
float GetArbitraryDirectionInverseMatrix(float *out, float *matrix, float *pos, float *target)
{
    float *vm = matrix;
    Vec4 result;

    if (!adm(vm, pos, target))
        return -1.0f;
    invertMatrix(out, vm);
    vu0_apply(result.f, out, target);
    return result.f[2];
}

void iosRotMatrixAxis(float *out, float *axis, int mode, float angle)
{
    Vec4 rotation;

    GetQuaternionAxisRot(rotation.f, axis, mode, angle);
    quatToRotation(out, rotation.f);
    out += 12;
    clearVector(out);
}

void iosRotMatrixFromDirection(float *out, float *from, float *to, int mode)
{
    Vec4 rotation;

    GetQuaternionFromDir(rotation.f, from, to, mode);
    quatToRotation(out, rotation.f);
    out += 12;
    clearVector(out);
}

void iosGetMatrixFromDirPosi(float *out, float *from, float *to, Vec4 *position, int mode)
{
    Vec4 rotation;
    Vec4 *translation;

    GetQuaternionFromDir(rotation.f, from, to, mode);
    quatToRotation(out, rotation.f);
    translation = (Vec4 *)(out + 12);
    clearVector(translation);
    translation->q = position->q;
    out[15] = 1.0f;
}

void GetSpaceTransformMatrix(float *out, int a1, int a2, float *p1, int d0, int d1, float *p2)
{
    float q0[4];
    float q1[4];
    float m0[16];
    float m1[16];
    float m2[16];
    register float *pm0 __asm__("$2");
    register float *pm1 __asm__("$3");
    register float *pm1b __asm__("$2");
    register float *pm2 __asm__("$4");

    GetQuaternionByAxisDirZY(q0, a2, a1);
    __asm__ __volatile__("addiu %0, $29, 0x20" : "=r"(pm0));
    quatPosToMatrix(pm0, q0, p1);
    GetQuaternionByAxisDirZY(q1, d1, d0);
    __asm__ __volatile__("addiu %0, $29, 0x60" : "=r"(pm1b));
    quatPosToMatrix(pm1b, q1, p2);
    __asm__ __volatile__("addiu %0, $29, 0xA0" : "=r"(pm2));
    __asm__ __volatile__("addiu %0, $29, 0x20" : "=r"(pm0));
    invertMatrix(pm2, pm0);
    __asm__ __volatile__("addiu %0, $29, 0x60" : "=r"(pm1));
    mulMatrix(out, pm2, pm1);
}

void GetSpaceTransformRotMatrix(float *out, int a1, int a2, int d0, int d1)
{
    float q0[4];
    float q1[4];
    float m0[16];
    float m1[16];
    float m2[16];
    register float *pm0 __asm__("$2");
    register float *pm1 __asm__("$3");
    register float *pm2 __asm__("$4");

    GetQuaternionByAxisDirZY(q0, a2, a1);
    __asm__ __volatile__("addiu %0, $29, 0x20" : "=r"(pm1));
    quatToRotation(pm1, q0);
    __asm__ __volatile__("addiu %0, $29, 0x50" : "=r"(pm0));
    clearVector(pm0);
    GetQuaternionByAxisDirZY(q1, d1, d0);
    __asm__ __volatile__("addiu %0, $29, 0x60" : "=r"(pm1));
    quatToRotation(pm1, q1);
    __asm__ __volatile__("addiu %0, $29, 0x90" : "=r"(pm0));
    clearVector(pm0);
    __asm__ __volatile__("addiu %0, $29, 0xA0" : "=r"(pm2));
    __asm__ __volatile__("addiu %0, $29, 0x20" : "=r"(pm0));
    invertMatrix(pm2, pm0);
    __asm__ __volatile__("addiu %0, $29, 0x60" : "=r"(pm1));
    mulMatrix(out, pm2, pm1);
}
