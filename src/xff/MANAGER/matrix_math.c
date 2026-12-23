/* Matrix helpers of the MANAGER geometry code: inverses, copies, matrices from directions and the moves of a
 * character on a view plane (WV). */
#include "port.h"
#include "vu0.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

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

/* A matrix from a rotation and a position. */
static inline void quatPosToMatrix(void *m, void *q, void *pos)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store((char *)(m), 14);
        vu0_store((char *)(m) + 0x10, 15);
        vu0_store((char *)(m) + 0x20, 16);
        vu0_load(4, (char *)(pos));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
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
#endif
}

void GetMultiLocalizeMatrix(char *dst, char *src, int n)
{
    while (n-- != 0) {
        vu0_invert(dst, src);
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
    vu0_invert((float *)inv, matrix);
    vu0_apply(v, (float *)inv, ZUnitVector);
    y = v[1];
    if (y < 0.0f ? y < -0.707f : 0.707f < y) {
        vu0_apply(v, (float *)inv, YUnitVectorInv);
        sign = y < 0.0f ? -1.0f : 1.0f;
        vu0_mulBy3(v, sign);
    }
    v[1] = 0.0f;
    vu0_mulBy3(v, -1.0f);
    vu0_unit3(v);
    iosCopyMatrix(m, UnitMatrix);
    vx = v[0];
#ifdef TARGET_PC
    mp = (float *)m;
#else
    __asm__ __volatile__("addiu %0, $29, 0x10" : "=r"(mp) : "f"(vx));
#endif
    vz = v[2];
    ASM_BARRIER("" : : "f"(vz), "f"(vx));
    m[0][2] = -vx;
    m[2][0] = vx;
    m[2][2] = vz;
    m[0][0] = vz;
    vu0_apply(out, mp, vec);
    vu0_mulBy3(out, speed);
    out[1] = tmp[1];
}

void GetXZVectorOnWV(float *out, float *matrix, float *vec)
{
    Vector m[4];
    Vector inv[4];
    Vector v;
    float sign;
    float y;

    vu0_invert((float *)inv, matrix);
    vu0_apply(v, (float *)inv, ZUnitVector);
    y = v[1];
    if (y < 0.0f ? y < -0.707f : 0.707f < y) {
        vu0_apply(v, (float *)inv, YUnitVectorInv);
        sign = y < 0.0f ? -1.0f : 1.0f;
        vu0_mulBy3(v, sign);
    }
    v[1] = 0.0f;
    vu0_mulBy3(v, -1.0f);
    vu0_unit3(v);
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

#ifdef TARGET_PC
    {
        vu0_load(27, (char *)(point));
        vu0_load(28, (char *)(matrix));
        vu0_load(29, (char *)(matrix) + 0x10);
        vu0_load(30, (char *)(matrix) + 0x20);
        vu0_load(31, (char *)(matrix) + 0x30);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(28), vu0_bc(VF(27), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(29), vu0_bc(VF(27), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(30), vu0_bc(VF(27), 2));
        vu0_madd(&VF(27), VU0_XYZW, VF(31), vu0_bc(VF(0), 3));
        vu0_add(&VF(27), VU0_W, VF(27), vu0_bc(VF(26), 0));
        vu0_clipw(VF(27), vu0_bc(VF(27), 3));
        flags = vu0_clip;
    }
#else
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
#endif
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
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(target));
        vu0_load(6, (char *)(pos));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_store((char *)(d), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(target), "r"(pos), "r"(out) : "memory");
#endif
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
    vu0_invert(out, vm);
    vu0_apply(result.f, out, target);
    return result.f[2];
}

void iosRotMatrixAxis(float *out, float *axis, int mode, float angle)
{
    Vec4 rotation;

    GetQuaternionAxisRot(rotation.f, axis, mode, angle);
    vu0_quatToRotation(out, rotation.f);
    out += 12;
    vu0_clear(out);
}

void iosRotMatrixFromDirection(float *out, float *from, float *to, int mode)
{
    Vec4 rotation;

    GetQuaternionFromDir(rotation.f, from, to, mode);
    vu0_quatToRotation(out, rotation.f);
    out += 12;
    vu0_clear(out);
}

void iosGetMatrixFromDirPosi(float *out, float *from, float *to, Vec4 *position, int mode)
{
    Vec4 rotation;
    Vec4 *translation;

    GetQuaternionFromDir(rotation.f, from, to, mode);
    vu0_quatToRotation(out, rotation.f);
    translation = (Vec4 *)(out + 12);
    vu0_clear(translation);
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
    register float *pm0 REGPIN("$2");
    register float *pm1 REGPIN("$3");
    register float *pm1b REGPIN("$2");
    register float *pm2 REGPIN("$4");

    GetQuaternionByAxisDirZY(q0, a2, a1);
#ifdef TARGET_PC
    pm0 = m0;
#else
    __asm__ __volatile__("addiu %0, $29, 0x20" : "=r"(pm0));
#endif
    quatPosToMatrix(pm0, q0, p1);
    GetQuaternionByAxisDirZY(q1, d1, d0);
#ifdef TARGET_PC
    pm1b = m1;
#else
    __asm__ __volatile__("addiu %0, $29, 0x60" : "=r"(pm1b));
#endif
    quatPosToMatrix(pm1b, q1, p2);
#ifdef TARGET_PC
    pm2 = m2;
#else
    __asm__ __volatile__("addiu %0, $29, 0xA0" : "=r"(pm2));
#endif
#ifdef TARGET_PC
    pm0 = m0;
#else
    __asm__ __volatile__("addiu %0, $29, 0x20" : "=r"(pm0));
#endif
    vu0_invert(pm2, pm0);
#ifdef TARGET_PC
    pm1 = m1;
#else
    __asm__ __volatile__("addiu %0, $29, 0x60" : "=r"(pm1));
#endif
    vu0_mulMatrix(out, pm2, pm1);
}

void GetSpaceTransformRotMatrix(float *out, int a1, int a2, int d0, int d1)
{
    float q0[4];
    float q1[4];
    float m0[16];
    float m1[16];
    float m2[16];
    register float *pm0 REGPIN("$2");
    register float *pm1 REGPIN("$3");
    register float *pm2 REGPIN("$4");

    GetQuaternionByAxisDirZY(q0, a2, a1);
#ifdef TARGET_PC
    pm1 = m0;
#else
    __asm__ __volatile__("addiu %0, $29, 0x20" : "=r"(pm1));
#endif
    vu0_quatToRotation(pm1, q0);
#ifdef TARGET_PC
    pm0 = m0 + 12;
#else
    __asm__ __volatile__("addiu %0, $29, 0x50" : "=r"(pm0));
#endif
    vu0_clear(pm0);
    GetQuaternionByAxisDirZY(q1, d1, d0);
#ifdef TARGET_PC
    pm1 = m1;
#else
    __asm__ __volatile__("addiu %0, $29, 0x60" : "=r"(pm1));
#endif
    vu0_quatToRotation(pm1, q1);
#ifdef TARGET_PC
    pm0 = m1 + 12;
#else
    __asm__ __volatile__("addiu %0, $29, 0x90" : "=r"(pm0));
#endif
    vu0_clear(pm0);
#ifdef TARGET_PC
    pm2 = m2;
#else
    __asm__ __volatile__("addiu %0, $29, 0xA0" : "=r"(pm2));
#endif
#ifdef TARGET_PC
    pm0 = m0;
#else
    __asm__ __volatile__("addiu %0, $29, 0x20" : "=r"(pm0));
#endif
    vu0_invert(pm2, pm0);
#ifdef TARGET_PC
    pm1 = m1;
#else
    __asm__ __volatile__("addiu %0, $29, 0x60" : "=r"(pm1));
#endif
    vu0_mulMatrix(out, pm2, pm1);
}
