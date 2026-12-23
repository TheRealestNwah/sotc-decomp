/* Rotations and positions: look-at and turn limits, conversions and offsets. */
#include "vu0.h"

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

static inline float lengthSq(float *a)
{
    float r;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline float fsqrt(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void conj(float *out, float *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

/* No "memory" clobber: with one, gcc keeps the matrix addresses in saved
 * registers where the Original recomputes them. */
static inline void zeroRow(float *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v));
}

static inline void normalizeXYZ(float *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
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
    dist = lengthSq(d);
    rinv = 1.0f / fsqrt(dist);
    s = 1.0f / vu0_length3(dir);
    b = vu0_dot3(nd, origin) * s;
    b += fsqrt(b * b - lengthSq(origin) + dist);
    b *= s;
    /* Keep each VU operand in its register only until its last use. */
    {
        register float *offset asm("$3") = off;
        __asm__("" : "+r"(offset));
        vu0_scale3(offset, dir, b);
        vu0_add3(hit, origin, offset);
    }
    {
        register float *direction asm("$4") = look;
        __asm__("" : "+r"(direction));
        vu0_scale3(direction, hit, rinv);
    }
    {
        register float *inverse asm("$3") = inv;
        __asm__("" : "+r"(inverse));
        conj(inverse, base);
        {
            register float *matrix asm("$4") = m[0];
            __asm__("" : "+r"(matrix));
            quatToRotation(matrix, inverse);
        }
        {
            register float *row asm("$2") = m[3];
            __asm__("" : "+r"(row));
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
        quatToRotation(m2[0], out);
        zeroRow(m2[3]);
        vu0_apply(up, m2, up);
        if (rollGlobal != 0) {
            conj(inv2, base);
            quatToRotation(m3[0], inv2);
            {
                register float *row asm("$2") = m3[3];
                __asm__("" : "+r"(row));
                zeroRow(row);
            }
            vu0_apply(roll, m3, rollGlobal);
        } else {
            *(s128 *)roll = *(s128 *)rollLocal;
        }
        GetQuaternionByAxisDirZY(zq, from, roll);
        conj(zinv, zq);
        {
            register float *matrix asm("$4") = m4[0];
            __asm__("" : "+r"(matrix));
            quatToRotation(matrix, zinv);
        }
        {
            register float *row asm("$3") = m4[3];
            __asm__("" : "+r"(row));
            zeroRow(row);
        }
        {
            register float *direction asm("$2") = dirv;
            __asm__("" : "+r"(direction));
            vu0_apply(direction, m4, up);
            dirv[2] = 0.0f;
            normalizeXYZ(direction);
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
    quatToRotation(m, q);
    __asm__ __volatile__("sqc2 vf0, 0(%0)\n" : : "r"(matrix[3].f));
    invertMatrix(inverse, matrix);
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
    quatToRotation(m, q);
    __asm__ __volatile__("sqc2 vf0, 0(%0)\n" : : "r"(matrix[3].f));
    invertMatrix(inverse, matrix);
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
        __asm__("" : "+r"(nv));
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

    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "lqc2 vf06, 0(%2)\n"
                         "vaddw.x vf07, vf00, vf00w\n"
                         "vmul.xyz vf06, vf05, vf06\n"
                         "vaddax.x ACC, vf00, vf06x\n"
                         "vmadday.x ACC, vf07, vf06y\n"
                         "vmaddz.x vf06, vf07, vf06z\n"
                         "qmfc2 %0, vf06\n"
                         : "=r"(d) : "r"(to), "r"(from));

    if (1.0f <= d) {
        clearVector(out);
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
    m += 12;
    clearVector(m);
    invertMatrix(inverse, matrix);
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

    __asm__ __volatile__("lqc2 vf05, 0x0(%1)\n"
                         "lqc2 vf06, 0x0(%2)\n"
                         "vmul.xyz vf07, vf05, vf06\n"
                         "vaddy.x vf07, vf07, vf07y\n"
                         "vaddz.x vf07, vf07, vf07z\n"
                         "vaddw.x vf07, vf07, vf06w\n"
                         "qmfc2 %0, vf07\n"
                         : "=r"(d) : "r"(point), "r"(plane));
    return d;
}

float GetDistanceSquare(float *a, float *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf05, 0x0(%1)\n"
                         "lqc2 vf06, 0x0(%2)\n"
                         "vsub.xyzw vf07, vf05, vf06\n"
                         "vmul.xyz vf07, vf07, vf07\n"
                         "vaddy.x vf07, vf07, vf07y\n"
                         "vaddz.x vf07, vf07, vf07z\n"
                         "qmfc2 %0, vf07\n"
                         : "=r"(d) : "r"(a), "r"(b));
    return d;
}

float GetDistanceSquareXZ(float *a, float *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf05, 0x0(%1)\n"
                         "lqc2 vf06, 0x0(%2)\n"
                         "vsub.xyzw vf07, vf05, vf06\n"
                         "vmul.xz vf07, vf07, vf07\n"
                         "vaddz.x vf07, vf07, vf07z\n"
                         "qmfc2 %0, vf07\n"
                         : "=r"(d) : "r"(a), "r"(b));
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

static inline void QuatAxisX(VecXYZW *out, VecXYZW *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubz.x vf6, vf7, vf7z\n"
                         "vaddx.y vf6, vf0, vf6x\n"
                         "vsuby.x vf6, vf0, vf5y\n"
                         "vsubz.x vf6, vf6, vf5z\n"
                         "vaddw.z vf6, vf8, vf8w\n"
                         "vsub.w vf6, vf6, vf6\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.x vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void QuatAxisY(VecXYZW *out, VecXYZW *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void QuatAxisZ(VecXYZW *out, VecXYZW *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

void GetOffsetPositionQuaternion(VecXYZW *out, VecXYZW *pos, VecXYZW *offset, VecXYZW *quat)
{
    VecXYZW m[3];
    Vec4 off;
    VecXYZW tmp;
    VecXYZW *m1;
    VecXYZW *m2;
    VecXYZW *t;

    QuatAxisX(&m[0], quat);
    QuatAxisY(&m[1], quat);
    QuatAxisZ(&m[2], quat);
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
