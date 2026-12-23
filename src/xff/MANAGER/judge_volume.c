/* MANAGER judge volumes: point tests, clipping and the per-object volume groups. */
#include "port.h"
#include "common.h"
#include "vu0.h"
#include "manager/judge_volume.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef struct {
    float a, b, c, d;
} VolumeShape __attribute__((aligned(8)));

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Float4;

typedef struct {
    float x, y, z;
    int w;
} Inverse3 __attribute__((aligned(8)));

typedef struct {
    void *obj;
} SysGroup;

extern int CheckEllipticalCylinderVolumeShape(void *, void *, float *, VolumeShape *);
extern int CheckEllipticalSphereVolumeShape(void *, void *, float *, VolumeShape *);
extern int CheckCubeVolume(void *, void *, float *);
extern char *GetCharacterClass(unsigned char *);
extern char *GetScriptAnimationClass(unsigned char *);
extern SysGroup *isysGroupForFirst(void *, int);
extern SysGroup *isysGroupForNext(SysGroup *, int);
extern void isysGroupForExit(void *, int);
extern int ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(void *, void *, void *);
extern void isysInitGroup(void *);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern void isysDeleteGroupAllObj(void *);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void iosAbsVector(void *, void *);
extern void iosGetScaleInverseVector(void *, void *);
extern float iosGetCosf(float);
extern float iosGetSinf(float);
extern void SetQuaternionByAxisRotateV(void *, short, void *);
extern int strcmp(const char *, const char *);
extern float ZeroVector[4];
extern float YUnitVector[4];
extern float ZUnitVector[4];
extern void *DldSysUndefSymbol;

static void func_00072858(float *out, JudgeVolume *volume, float *pos);
static void func_00072B58(JudgeVec *out, JudgeVolume *volume, JudgeVec *in);

/* vu0_quatToRotation + vu0_setTrans with pinned operands: the box case needs them. */
static inline void quatMatrix2(void *dst0, void *q0, void *t)
{
    register void *dst REGPIN("$3") = dst0;
    register void *q REGPIN("$2") = q0;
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
        vu0_store((char *)(dst), 14);
        vu0_store((char *)(dst) + 0x10, 15);
        vu0_store((char *)(dst) + 0x20, 16);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(dst), "r"(q) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(t));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(dst) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(t));
#endif
}

/* Tests a point against a judge volume: a cylinder is pre-checked against the larger of the X/Z radii and
   the Y half-height, a sphere against the largest radius. Each builds the volume matrix from its quaternion
   and centre. The shape {angle, ratio, 1, 1} goes by value (a 16-byte copy passed by address). The pins and
   the empty asm put the 1.0f load after the shape loads for the cylinder and before them for the sphere. */
static inline int inCylinder(JudgeVolume *info, void *p)
{
    s128 m[4];
    VolumeShape t;
    VolumeShape s;
    register VolumeShape *a3 REGPIN("$7");
    register s128 *a0 REGPIN("$4");
    register float x REGPIN("$f2");
    register float y REGPIN("$f0");
    register float one REGPIN("$f1");
    float *sc = info->scale.f;
    float d = vu0_distSq(info, p);
    float r = sc[2] <= sc[0] ? sc[0] : sc[2];

    if (!(d < sc[1] * sc[1] + r * r))
        return 0;
    vu0_quatToRotation(m, &info->quat);
    vu0_setTrans(m, &info->pos);
    y = info->angle;
    a3 = &t;
    x = info->ratio;
    a0 = m;
    ASM_BARRIER_VOLATILE("" : : "f"(x), "f"(y), "r"(a0), "r"(a3));
    one = 1.0f;
    s.a = y;
    s.b = x;
    s.c = one;
    s.d = one;
    t = s;
    return CheckEllipticalCylinderVolumeShape(a0, p, sc, a3);
}

static inline int inSphere(JudgeVolume *info, void *p)
{
    s128 m[4];
    VolumeShape t;
    VolumeShape s;
    register VolumeShape *a3 REGPIN("$7");
    register s128 *a0 REGPIN("$4");
    register float x REGPIN("$f2");
    register float y REGPIN("$f0");
    register float one REGPIN("$f1");
    float *sc = info->scale.f;
    float d = vu0_distSq(info, p);
    float r = sc[0] > sc[1] ? (sc[2] < sc[0] ? sc[0] : sc[2]) : (sc[2] < sc[1] ? sc[1] : sc[2]);

    if (!(d < r * r))
        return 0;
    vu0_quatToRotation(m, &info->quat);
    vu0_setTrans(m, &info->pos);
    one = 1.0f;
    ASM_BARRIER_VOLATILE("" : : "f"(one));
    y = info->angle;
    a3 = &t;
    x = info->ratio;
    a0 = m;
    s.b = x;
    s.a = y;
    s.c = one;
    s.d = one;
    t = s;
    return CheckEllipticalSphereVolumeShape(a0, p, sc, a3);
}

static inline int inCube(JudgeVolume *info, void *p)
{
    s128 m[4];

    quatMatrix2(m, &info->quat, &info->pos);
    return CheckCubeVolume(m, p, info->scale.f);
}

int CheckPositionInsideOfJudgeVolumeInfo(JudgeVolume *info, void *p)
{
    JudgeVolume *v;

    switch (info->type) {
    case 0:
        return inCylinder(info, p);
    case 1:
        v = info;
        return inSphere(v, p);
    case 2:
        return inCube(info, p);
    }
    return 0;
}

/* Clamps a point into an elliptical cylinder of the volume's scale, cut to its angle and inner ratio. */
static void func_00072858(float *out, JudgeVolume *volume, float *pos)
{
    Float4 base = { 0.0f, 0.0f, (volume->ratio + 1.0f) * 0.5f };
    Float4 abs;
    Float4 inv;
    Float4 n;
    JudgeVec dir;
    float t;
    float len;
    float half;
    float c;
    float d;
    float one;
    float r;

    iosAbsVector(&abs, &volume->scale);
    if (abs.x < 0.001f || abs.z < 0.001f || abs.y < 0.001f) {
        vu0_mul3(out, &base, &abs);
    }
    iosGetScaleInverseVector(&inv, &abs);
    vu0_mul3(out, pos, &inv);
    vu0_sub3(out, out, &base);
    one = 1.0f;
    t = out[1];
    if (t < 0.0f) t = -t;
    if (0.001f < t) {
        float u = one / t;
        if (u < one) {
            vu0_lerp3(out, out, ZeroVector, u);
        }
    }
    vu0_add3(out, out, &base);
    dir.q = *(s128 *)out;
    dir.f[1] = 0.0f;
    vu0_normalize3((float *)&n, dir.f);
    len = vu0_length3(dir.f);
    r = volume->ratio;
    if (1.0f < len) {
        dir.q = *(s128 *)&n;
        len = 1.0f;
    } else if (len < r) {
        vu0_scale4(dir.f, (float *)&n, r);
        len = r;
    }
    d = vu0_dot3((float *)&n, ZUnitVector);
    half = volume->angle * 0.5f;
    c = iosGetCosf(half);
    if (d < c) {
        float s = iosGetSinf(half);
        dir.f[0] = (dir.f[0] < 0.0f ? -len : len) * s;
        dir.f[2] = len * c;
    }
    out[0] = dir.f[0];
    out[2] = dir.f[2];
    vu0_mul3(out, out, &abs);
}

static inline void normalize(void *v)
{
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(v));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
        vu0_store((char *)(v), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(v), "r"(v)
                         : "memory");
#endif
}

static inline void quatRotateVector(JudgeVec *out0, void *quat0, void *vec0)
{
    register void *vec REGPIN("$2") = vec0;
    register JudgeVec *out REGPIN("$3") = out0;
    register void *quat REGPIN("$4") = quat0;
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(vec));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         :
                         : "r"(vec), "r"(quat));
#endif
#ifdef TARGET_PC
    {
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

static float D_00136BD0[4] = {0.0f, 0.0f, 1.0f, 0.0f};

/* Clamps a vector's length into [ratio, 1] and its direction into a cone around +Z. */
static void func_00072B58(JudgeVec *out, JudgeVolume *volume, JudgeVec *in)
{
    JudgeVec v;
    Inverse3 inv;
    float *scale = volume->scale.f;
    int changed = 0;
    float len;
    float c;
    float half;
    float lim;

    inv = (Inverse3){1.0f / scale[0], 1.0f / scale[1], 1.0f / scale[2], 0};
    {
        Inverse3 n __attribute__((aligned(16)));
        JudgeVec q;
        JudgeVec axis;
        JudgeVec t;

        vu0_mul3(&v, in, &inv);
        len = vu0_length3(&v);
        vu0_scale3(&n, &v, 1.0f / len);
        if (1.0f <= len) {
            v.q = *(s128 *)&n;
            len = 1.0f;
            changed = 1;
        } else {
            lim = volume->ratio;
            if (len <= lim) {
                vu0_scale3(&v, &n, lim);
                len = lim;
                changed = 1;
            }
        }
        c = vu0_dot3(&n, ZUnitVector);
        half = volume->angle * 0.5f;
        if (c < iosGetCosf(half)) {
            JudgeVec *qp;
            short ang = (int)(half * 32768.0f / 3.1415927f);
            if (c <= -0.9999f) {
                qp = &q;
                SetQuaternionByAxisRotateV(qp, ang, YUnitVector);
            } else {
                t.q = *(s128 *)&n;
                t.f[2] = 0.0f;
                normalize(&t);
                vu0_cross(&axis, ZUnitVector, &t);
                qp = &q;
                SetQuaternionByAxisRotateV(qp, -ang, &axis);
            }
            D_00136BD0[2] = len;
            quatRotateVector(&v, qp, D_00136BD0);
            changed = 1;
        }
    }
    if (changed) {
        vu0_mul3(out, &v, scale);
        out->f[3] = 1.0f;
    } else {
        out->q = in->q;
    }
}

static inline void quatMatrix(void *dst, void *q, void *t)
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
        vu0_store((char *)(dst), 14);
        vu0_store((char *)(dst) + 0x10, 15);
        vu0_store((char *)(dst) + 0x20, 16);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(dst), "r"(q) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(t));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(dst) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(t));
#endif
}

static inline void clampBox(float *p, void *size)
{
    JudgeVec s;
    float *d = p;
    float *zero;
    int live;
    int i;

    /* Stand-in: the Original keeps $v0 busy from this call until ZeroVector's address is loaded, for a reason we don't
       know. iosAbsVector returns nothing; the cast and the empty asm only keep $v0 live. */
#ifdef TARGET_PC
    live = (((void (*)(void *, void *))iosAbsVector)(&s, size), 0);
#else
    live = ((int (*)(void *, void *))iosAbsVector)(&s, size);
#endif
    i = 0;
    ASM_COPY_LIVE(zero, ZeroVector, "r"(live), "r"(i));
    for (; i < 3; i++) {
        float v = p[i];
        float e = s.f[i];
        if (v < 0.0f)
            v = -v;
        if (v > 0.001f) {
            float r = e / v;
            if (r < 1.0f)
                vu0_lerp3(d, d, zero, r);
        }
    }
}

float ClipJudgeVolumeInfo(s128 *out, JudgeVolume *info, s128 *pos)
{
    JudgeVec buf[10];
    float *m;
    float *lp;
    int i;

    buf[0].q = *pos;
    if (CheckPositionInsideOfJudgeVolumeInfo(info, pos)) {
        *out = *pos;
    } else {
        float *ip;
        m = buf[1].f;
        ip = buf[5].f;
        quatMatrix(m, &info->quat, &info->pos);
        vu0_invert(ip, m);
        lp = buf[9].f;
        vu0_apply(lp, buf[5].f, (float *)pos);
        switch (info->type) {
        case 0:
            func_00072858(lp, info, lp);
            break;
        case 1:
            func_00072B58((JudgeVec *)lp, info, (JudgeVec *)lp);
            break;
        case 2: {
            clampBox(lp, &info->scale);
            break;
        }
        }
        vu0_apply((float *)out, m, lp);
    }
    return vu0_distSq((float *)out, buf[0].f);
}

static inline JudgeVolumeClass *getJudgeVolumeClass(unsigned char *p)
{
    JudgeVolumeClass *r;

    switch (p[8]) {
    case 9:
    case 0x16:
        r = &((JudgeVolumeCharacter *)GetCharacterClass(p))->volumes;
        break;
    case 0xD:
        r = ((JudgeVolumeScript *)GetScriptAnimationClass(p))->volumes;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

static inline JudgeVolumeResourceModule *resourceModule(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;

    return offset != 0 ? *(JudgeVolumeResourceModule **)((char *)reference - offset) : 0;
}

static inline int resourceCount(unsigned int *reference)
{
    JudgeVolumeResourceModule *module = resourceModule(reference);

    return module != 0 && module != DldSysUndefSymbol ? module->count : 0;
}

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    JudgeVolumeResourceModule *module = resourceModule(reference);

    return module != 0 && module != DldSysUndefSymbol
               ? module->data + ((encoded >> 18) & 0xFFF) * module->def->size
               : 0;
}

JudgeVolumeClass *GetJudgeVolumeClass(unsigned char *p)
{
    return getJudgeVolumeClass(p);
}

void InitJudgeVolumeClass(JudgeVolumeClass *w, unsigned int *resource, void *heap)
{
    int n = resourceCount(resource);
    int i;

    w->count = n;
    w->groups = n != 0 ? iosMallocAlign(heap, n * 4, 4) : 0;
    w->labels = (int *)resourceData(resource);
    for (i = 0; i < n; i++)
        isysInitGroup(&w->groups[i]);
}

void FlushJudgeVolumeClassImmediate(JudgeVolumeClass *w)
{
    int n;
    int *g = w->groups;

    if (w->count > 0) {
        n = w->count;
        do {
            isysDeleteGroupAllObj(g);
            g++;
        } while (--n);
    }
    if (w->groups != 0) {
        iosFree(w->groups);
        w->groups = 0;
        w->count = 0;
    }
}

void FlushJudgeVolumeObjImmediate(unsigned char *o)
{
    JudgeVolumeClass *w;
    int *g;
    int n;
    int i;

    switch (o[8]) {
    case 9:
    case 0x16:
        w = &((JudgeVolumeCharacter *)GetCharacterClass(o))->volumes;
        break;
    case 0xD:
        w = ((JudgeVolumeScript *)GetScriptAnimationClass(o))->volumes;
        break;
    default:
        w = 0;
        break;
    }
    g = w->groups;
    n = w->count;
    for (i = 0; i < n; i++) {
        isysDeleteGroupAllObj(g);
        g++;
    }
    if (w->groups) {
        iosFree(w->groups);
        w->groups = 0;
        w->count = 0;
    }
}

void FlushJudgeVolumeClass(void)
{
}

void FlushJudgeVolumeObj(unsigned char *p)
{
    switch (p[8]) {
    case 9:
    case 0x16:
        GetCharacterClass(p);
        p = 0;
        break;
    case 0xD:
        GetScriptAnimationClass(p);
        p = 0;
        break;
    }
}

int GetJudgeVolumeClassWorkSize(unsigned int *resource)
{
    int n = resourceCount(resource);

    if (n != 0)
        return n * 4 + 0x33;
    return 0;
}

int EntryJudgeVolumeClassObjectGroup(JudgeVolumeClass *w, int index, void *object)
{
    int *groups = w->groups;

    if (groups != 0) {
        isysAddGroupWithLinkParam(object, groups + index, 0, 0);
        return 1;
    }
    return 0;
}

int *GetJudgeVolumeClassObjectGroup(JudgeVolumeClass *w, unsigned int *attr)
{
    unsigned int index = (*attr >> 18) & 0xFFF;
    int *groups = w->groups;

    if (groups != 0)
        return groups + index;
    return 0;
}

int *GetJudgeVolumeClassObjectGroupById(JudgeVolumeClass *w, int index)
{
    int *groups = w->groups;

    if (groups != 0)
        return groups + index;
    return 0;
}

static inline int *getObjectGroup(JudgeVolumeClass *w, unsigned int *attr)
{
    unsigned int index = (*attr >> 18) & 0xFFF;
    int *groups = w->groups;

    if (groups != 0)
        return groups + index;
    return 0;
}

int CheckPositionInsideOfJudgeVolumeObject(void *pos, unsigned char *actor, unsigned int *attr, void *arg)
{
    JudgeVolumeClass *w = getJudgeVolumeClass(actor);
    int found = 0;

    if (w != 0) {
        int *head = getObjectGroup(w, attr);
        SysGroup *g;
        void *last = 0;

        for (g = isysGroupForFirst(head, 0); g != 0; g = isysGroupForNext(g, 0)) {
            last = g->obj;
            if (ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(pos, last, arg)) {
                found = 1;
                break;
            }
        }
        if (last != 0)
            isysGroupForExit(last, 0);
    }
    return found;
}

static inline int *getObjectGroupByLabel(JudgeVolumeClass *w, int *label)
{
    int i;
    int n = w->count;
    int *p = w->labels;

    for (i = 0; i < n; i++, p++) {
        if (p == label) {
            return w->groups != 0 ? w->groups + i : 0;
        }
    }
    return 0;
}

int CheckPositionInsideOfJudgeVolumeObjectByLabel(void *pos, unsigned char *actor, int *label, void *arg)
{
    JudgeVolumeClass *w = getJudgeVolumeClass(actor);
    int found = 0;

    if (w != 0) {
        int *head = getObjectGroupByLabel(w, label);

        if (head != 0) {
            SysGroup *g;
            void *last = 0;

            for (g = isysGroupForFirst(head, 0); g != 0; g = isysGroupForNext(g, 0)) {
                last = g->obj;
                if (ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(pos, last, arg)) {
                    found = 1;
                    break;
                }
            }
            if (last != 0)
                isysGroupForExit(last, 0);
        }
    }
    return found;
}

void GetCenterPositionOfJudgeVolumeInfo(JudgeVec *out, JudgeVolume *info)
{
    JudgeVec m[4];
    JudgeVec *mp;
    float h;

    switch (info->type) {
    case 0:
        mp = m;
        if (!(info->angle > 5.969026f) || info->ratio != 0.0f) {
            vu0_quatToRotation(mp, &info->quat);
            vu0_setTrans(mp, &info->pos);
            vu0_clear(out);
            h = info->scale.f[2] * 0.5f;
            out->f[2] = info->ratio * h + h;
            vu0_apply(out, m, out);
            break;
        }
    case 1:
        out->q = info->pos.q;
        break;
    }
}

void SetJudgeVolumeInfo(JudgeVolume *volume, int type, JudgeVec *pos, JudgeVec *quat, JudgeVec *scale,
                        JudgeVec *x20, JudgeVec *x30, float angle, float ratio, float x5C)
{
    volume->type = type;
    volume->pos.q = pos->q;
    volume->quat.q = quat->q;
    volume->scale.q = scale->q;
    volume->x20.q = x20->q;
    volume->x30.q = x30->q;
    volume->angle = angle;
    volume->ratio = ratio;
    volume->x5C = x5C;
}

int SearchJudgeVolumeByName(unsigned int *resource, const char *name)
{
    int count = resourceCount(resource);
    const char **names = (const char **)resourceData(resource);
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(names[i], name) == 0)
            return i;
    }
    return -1;
}
