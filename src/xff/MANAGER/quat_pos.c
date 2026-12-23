/* Rotations and positions: look-at and turn limits, conversions and offsets. */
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
    float x, y, z, w;
} __attribute__((aligned(16))) VecXYZW;

typedef struct {
    s128 quat;
    s128 pos;
} QuatPos;

extern float IdentityQuaternion[4];
extern float YUnitVector[4];
extern void GetDifferencialQuaternionWithNoRegularize(float *, float *, float *, float *);
extern void GetQuaternionByAxisDirZY(float *, float *, float *);
extern void SetQuaternionByAxisRotateV(void *, short, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern float iosGetACosf(float);
extern float iosGetACosfExact(float);
extern float iosGetATan2fExact(float, float);
extern void iosGetArbitraryUpVectorElement(float *, float *);
extern void iosGetStabXZVector(float *, float *);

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

/* No "memory" clobber: with one, gcc keeps the matrix addresses in saved
 * registers where the Original recomputes them. */
static inline void zeroRow(float *v)
{
#ifdef TARGET_PC
    {
        vu0_store((char *)(v), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v));
#endif
}

/* Aim the base Z axis at the ray's intersection with the target sphere. When both up and roll are supplied,
 * correct the roll about that axis. */
void GetTargetLookAtQuaternionOnBase(float *out, float *target, float *base, float *pos, float *origin,
                                     float *dir, float *upGlobal, float *upLocal, float *rollLocal,
                                     float *rollGlobal)
{
    Vector d;
    Vector nd;
    Vector look;
    Vector from;
    Vector m[4];
    Vector hit;
    Vector off;
    Vector inv;
    Vector r;
    Vector up;
    Vector roll;
    Vector m2[4];
    Vector m3[4];
    Vector m4[4];
    Vector zq;
    Vector zinv;
    Vector dirv;
    Vector inv2;
    float dist;
    float rinv;
    float b;
    float s;

    vu0_sub4(d, target, pos);
    vu0_scale3(nd, dir, -1.0f);
    dist = vu0_lengthSq3(d);
    rinv = 1.0f / vu0_sqrt(dist);
    s = 1.0f / vu0_length3(dir);
    b = vu0_dot3(nd, origin) * s;
    b += vu0_sqrt(b * b - vu0_lengthSq3(origin) + dist);
    b *= s;
    /* Keep each VU operand in its register only until its last use. */
    {
        register float *offset REGPIN("$3") = off;
        ASM_BARRIER("" : "+r"(offset));
        vu0_scale3(offset, dir, b);
        vu0_add3(hit, origin, offset);
    }
    {
        register float *direction REGPIN("$4") = look;
        ASM_BARRIER("" : "+r"(direction));
        vu0_scale3(direction, hit, rinv);
    }
    {
        register float *inverse REGPIN("$3") = inv;
        ASM_BARRIER("" : "+r"(inverse));
        vu0_quatConj(inverse, base);
        {
            register float *matrix REGPIN("$4") = m[0];
            ASM_BARRIER("" : "+r"(matrix));
            vu0_quatToRotation(matrix, inverse);
        }
        {
            register float *row REGPIN("$2") = m[3];
            ASM_BARRIER("" : "+r"(row));
            zeroRow(row);
        }
    }
    vu0_scale3(from, d, rinv);
    vu0_apply(from, m, from);
    GetDifferencialQuaternionWithNoRegularize(out, from, look, YUnitVector);

    if ((upGlobal != 0 || upLocal != 0) && (rollLocal != 0 || rollGlobal != 0)) {
        if (upLocal != 0)
            vu0_apply(up, m, upLocal);
        else
            *(s128 *)up = *(s128 *)upGlobal;
        vu0_quatToRotation(m2[0], out);
        zeroRow(m2[3]);
        vu0_apply(up, m2, up);
        if (rollGlobal != 0) {
            vu0_quatConj(inv2, base);
            vu0_quatToRotation(m3[0], inv2);
            {
                register float *row REGPIN("$2") = m3[3];
                ASM_BARRIER("" : "+r"(row));
                zeroRow(row);
            }
            vu0_apply(roll, m3, rollGlobal);
        } else {
            *(s128 *)roll = *(s128 *)rollLocal;
        }
        GetQuaternionByAxisDirZY(zq, from, roll);
        vu0_quatConj(zinv, zq);
        {
            register float *matrix REGPIN("$4") = m4[0];
            ASM_BARRIER("" : "+r"(matrix));
            vu0_quatToRotation(matrix, zinv);
        }
        {
            register float *row REGPIN("$3") = m4[3];
            ASM_BARRIER("" : "+r"(row));
            zeroRow(row);
        }
        {
            register float *direction REGPIN("$2") = dirv;
            ASM_BARRIER("" : "+r"(direction));
            vu0_apply(direction, m4, up);
            dirv[2] = 0.0f;
            vu0_unit3(direction);
        }
        SetQuaternionByAxisRotateV(r, -(int)(iosGetATan2fExact(dirv[0], dirv[1]) * 32768.0f / 3.1415926f), from);
        vu0_quatMul(out, r, out);
    }
}

static inline void copyQuatPosByValue(QuatPos dst, QuatPos src)
{
    dst.quat = src.quat;
    dst.pos = src.pos;
}

void CopyMultiQuatPos(QuatPos *dst, QuatPos *src, int n)
{
    int i;

    for (i = 0; i < n; i++)
        copyQuatPosByValue(dst[i], src[i]);
}

float GetYRotLimitQuaternionFromDir(float *out, float *dir, float limit)
{
    float r[4] __attribute__((aligned(16)));
    float *id;
    short ang;
    float a = iosGetATan2fExact(dir[0], dir[2]);

    id = IdentityQuaternion;
    if (a < 0.0f ? limit < -a : limit < a) {
        a = a < 0.0f ? -limit : limit;
    }
    ang = a * 32768.0f / 3.1415925026f;
    SetQuaternionByAxisRotateVWithNoRegularize(r, -ang, YUnitVector);
    vu0_quatMul(out, id, r);
    return a;
}

float GetTurnYAngleFromGlobalDir(float *q, float *dir)
{
    Vec4 stab;
    Vec4 local;
    float *st = stab.f;
    float *out = local.f;
    Vec4 matrix[4];
    Vec4 inverse[4];
    float *m = matrix[0].f;
    vu0_quatToRotation(m, q);
#ifdef TARGET_PC
    {
        vu0_store((char *)(matrix[3].f), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0(%0)\n" : : "r"(matrix[3].f));
#endif
    vu0_invert(inverse, matrix);
    vu0_apply(out, inverse, dir);
    iosGetStabXZVector(st, local.f);
    return iosGetATan2fExact(stab.f[0], stab.f[2]) * 180.0f / 3.14159251f;
}

float GetTurnYLimitAngleFromGlobalDir(float *res, float *q, float *dir, float limit)
{
    Vec4 stab;
    Vec4 local;
    float *st = stab.f;
    float *out = local.f;
    Vec4 matrix[4];
    Vec4 inverse[4];
    Vec4 rot;
    short s;
    float ang;
    float t;
    float *iq;
    float *yv;
    float *m = matrix[0].f;
    vu0_quatToRotation(m, q);
#ifdef TARGET_PC
    {
        vu0_store((char *)(matrix[3].f), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0(%0)\n" : : "r"(matrix[3].f));
#endif
    vu0_invert(inverse, matrix);
    vu0_apply(out, inverse, dir);
    iosGetStabXZVector(st, local.f);
    ang = iosGetATan2fExact(stab.f[0], stab.f[2]);
    if (ang < 0.0f ? limit < -ang : limit < ang) {
        t = limit;
        if (ang < 0.0f)
            t = -t;
        ang = t;
    }
    yv = YUnitVector;
    iq = IdentityQuaternion;
    s = (int)(ang * 32768.0f / 3.14159274f);
    {
        float *nv = rot.f;

        SetQuaternionByAxisRotateVWithNoRegularize(nv, -s, yv);
        ASM_BARRIER("" : "+r"(nv));
    }
    vu0_quatMul(res, iq, rot.f);
    return ang;
}

void GetMatrixFromQuatPos(void *a0, void *a1)
{
    quatPosToMatrix(a0, a1, (char *)a1 + 0x10);
}

void ExchangeLWQuaternion(float *out, float *q)
{
    float r[4] __attribute__((aligned(16)));

    SetQuaternionByAxisRotateVWithNoRegularize(r, -0x8000, YUnitVector);
    vu0_quatMul(out, q, r);
}

void GetQuaternionAxisRot(float *out, float *axis, int mode, float angle)
{
    if (mode) {
        SetQuaternionByAxisRotateVWithNoRegularize(out, -(int)((angle * 32768.0f) / 3.1415926f), axis);
    } else {
        SetQuaternionByAxisRotateV(out, -(int)((angle * 32768.0f) / 3.1415926f), axis);
    }
}

void GetQuaternionFromDir(float *out, float *from, float *to, int mode)
{
    Vec4 axis;
    float d;
    float angle;

#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(to));
        vu0_load(6, (char *)(from));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &VF(6), sizeof(d)); d = d_; }
    }
#else
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "lqc2 vf06, 0(%2)\n"
                         "vaddw.x vf07, vf00, vf00w\n"
                         "vmul.xyz vf06, vf05, vf06\n"
                         "vaddax.x ACC, vf00, vf06x\n"
                         "vmadday.x ACC, vf07, vf06y\n"
                         "vmaddz.x vf06, vf07, vf06z\n"
                         "qmfc2 %0, vf06\n"
                         : "=r"(d) : "r"(to), "r"(from));
#endif

    if (1.0f <= d) {
        vu0_clear(out);
        return;
    }
    if (d <= -1.0f) {
        angle = 3.1415926f;
        iosGetArbitraryUpVectorElement(axis.f, from);
    } else {
        if (mode)
            angle = iosGetACosf(d);
        else
            angle = iosGetACosfExact(d);
        vu0_cross(axis.f, from, to);
    }
    SetQuaternionByAxisRotateV(out, -(int)((angle * 32768.0f) / 3.1415926f), axis.f);
}

float GetTargetLocalDir(float *out, float *q, float *dir)
{
    Vec4 matrix[4];
    Vec4 inverse[4];
    float *m = matrix[0].f;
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
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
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
        ".set reorder\n"
        : : "r"(q), "r"(m));
#endif
    m += 12;
    vu0_clear(m);
    vu0_invert(inverse, matrix);
    vu0_apply(out, inverse, dir);
    return out[1];
}

void CopyQuatPos(QuatPos *dst, QuatPos *src)
{
    copyQuatPosByValue(*dst, *src);
}

float GetPlaneDistance(float *point, float *plane)
{
    float d;

#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(point));
        vu0_load(6, (char *)(plane));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(6));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(6), 3));
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &VF(7), sizeof(d)); d = d_; }
    }
#else
    __asm__ __volatile__("lqc2 vf05, 0x0(%1)\n"
                         "lqc2 vf06, 0x0(%2)\n"
                         "vmul.xyz vf07, vf05, vf06\n"
                         "vaddy.x vf07, vf07, vf07y\n"
                         "vaddz.x vf07, vf07, vf07z\n"
                         "vaddw.x vf07, vf07, vf06w\n"
                         "qmfc2 %0, vf07\n"
                         : "=r"(d) : "r"(point), "r"(plane));
#endif
    return d;
}

float GetDistanceSquare(float *a, float *b)
{
    float d;

#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &VF(7), sizeof(d)); d = d_; }
    }
#else
    __asm__ __volatile__("lqc2 vf05, 0x0(%1)\n"
                         "lqc2 vf06, 0x0(%2)\n"
                         "vsub.xyzw vf07, vf05, vf06\n"
                         "vmul.xyz vf07, vf07, vf07\n"
                         "vaddy.x vf07, vf07, vf07y\n"
                         "vaddz.x vf07, vf07, vf07z\n"
                         "qmfc2 %0, vf07\n"
                         : "=r"(d) : "r"(a), "r"(b));
#endif
    return d;
}

float GetDistanceSquareXZ(float *a, float *b)
{
    float d;

#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), 5, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &VF(7), sizeof(d)); d = d_; }
    }
#else
    __asm__ __volatile__("lqc2 vf05, 0x0(%1)\n"
                         "lqc2 vf06, 0x0(%2)\n"
                         "vsub.xyzw vf07, vf05, vf06\n"
                         "vmul.xz vf07, vf07, vf07\n"
                         "vaddz.x vf07, vf07, vf07z\n"
                         "qmfc2 %0, vf07\n"
                         : "=r"(d) : "r"(a), "r"(b));
#endif
    return d;
}

void ExchangeLWVector(float *out, float *in)
{
    float s = -1.0f;

    vu0_scale3(out, in, s);
    out[1] = -out[1];
}

void GetOffsetPositionAxis(float *out, float *base, s128 *offs, float *ax, float *ay, float *az)
{
    Vec4 o;
    Vec4 t;

    o.q = *offs;
    vu0_scale3(&t, ax, o.f[0]);
    vu0_add3(out, base, &t);
    vu0_scale3(&t, ay, o.f[1]);
    vu0_add3(out, out, &t);
    vu0_scale3(&t, az, o.f[2]);
    vu0_add3(out, out, &t);
}

void GetOffsetPositionQuaternion(VecXYZW *out, VecXYZW *pos, VecXYZW *offset, VecXYZW *quat)
{
    VecXYZW m[3];
    Vec4 off;
    VecXYZW tmp;
    VecXYZW *m1;
    VecXYZW *m2;
    VecXYZW *t;

    vu0_axisX(&m[0], quat);
    vu0_axisY(&m[1], quat);
    vu0_axisZ(&m[2], quat);
    off.q = *(s128 *)offset;
    m1 = &m[1];
    m2 = &m[2];
    vu0_scale3(&tmp, &m[0], off.f[0]);
    vu0_add3(out, pos, &tmp);
    vu0_scale3(&tmp, m1, off.f[1]);
    vu0_add3(out, out, t = &tmp);
    vu0_scale3(t, m2, off.f[2]);
    vu0_add3(out, out, t);
}
