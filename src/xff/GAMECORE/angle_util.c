#ifdef TARGET_PC
extern float fabsf(float x);
#include "vu0_gpr.h"
#endif
/* Angle and quaternion helpers: move-angle tests, motion analysis, turn/pitch/bank from a direction,
 * limits and scaling. */
#include "vu0.h"
#include "common.h"
#include "kernel/sincos_pair.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

extern int GetMotionResourceFrames(char *);
extern void PredictMotionGeometryPotentialWithScaleElem(float *, float *, void *, char *, float, float);
extern float GetMotionStretchRatio(char *);
extern void GetZDirFromQuaternion(float *, float *);
extern float iosGetATan2fExact(float, float);
extern float iosGetACosfExact(float);
extern void GetQuaternionByEulerYXZExact(float *, float, float, float);
extern void GetQuaternionByEulerZXYExact(float *, float, float, float);
extern void iosGetSinCosf(float *, float);
extern float getRatioFromInterp(float, float);

int chkMoveAngle(float angle, float target)
{
    int result;

    result = 1;
    if (!(fabsf(angle + target) <= 1.7453293e-02f) && (((target >= 0.0f) && (angle >= 0.0f)) || ((result = 0,
            (target <= 0.0f)) && (angle <= 0.0f)))) {
        result = 1;
        if (!(fabsf(angle) >= fabsf(target))) {
            result = 0;
        }
    }
    return result;
}

int chkMoveAngle2(float a, float b)
{
    if (__builtin_fabsf(a + b) <= 0.0174532925f) {
        return 1;
    }
    return 0;
}

void analyzeMotionProperty(void *obj, char *elem, float *len, float *speed, float *yaw, float scale, float from)
{
    float pos[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float quat[4] __attribute__((aligned(16)));
    int res = GetMotionResourceFrames(elem + 0x50);
    float frames = (float)*(int *)(elem + 0x5C) * scale;
    float to = (float)res;

    PredictMotionGeometryPotentialWithScaleElem(quat, pos, obj, elem, from, -1.0f);
    if (len != 0) {
        float l;

#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(pos);
            EeReg r2 = {{0}};
            vu0_load(7, EE_ADDR(o1, 0x0));
            vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_sqrtq(VF(7).f[3]);
            r2 = vu0_cfc2q();
            o0 = r2;
            EE_OUT(l, o0);
        }
#else
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vsqrt Q, vf7w\n"
                             "vwaitq\n"
                             "cfc2 $2, $vi22\n"
                             "mtc1 $2, %0\n"
                             : "=f"(l) : "r"(pos) : "$2");
#endif
        *len = l;
    }
    if (speed != 0)
        *speed = (to - from) / GetMotionStretchRatio(elem + 0x50) / frames;
    if (yaw != 0) {
        GetZDirFromQuaternion(dir, quat);
        dir[1] = 0.0f;
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(dir);
            vu0_load(5, EE_ADDR(o0, 0x0));
            vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
            vu0_store(EE_ADDR(o0, 0x0), 5);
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
                             : : "r"(dir) : "memory");
#endif
        *yaw = -iosGetATan2fExact(dir[0], dir[2]);
    }
}

void analyzeMotionPropertyXZ(void *obj, char *elem, float *len, float *speed, float *yaw, float scale, float from)
{
    float pos[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float quat[4] __attribute__((aligned(16)));
    int res = GetMotionResourceFrames(elem + 0x50);
    float frames = (float)*(int *)(elem + 0x5C) * scale;
    float to = (float)res;

    PredictMotionGeometryPotentialWithScaleElem(quat, pos, obj, elem, from, -1.0f);
    if (len != 0) {
        float l;

        pos[1] = 0.0f;
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(pos);
            EeReg r2 = {{0}};
            vu0_load(7, EE_ADDR(o1, 0x0));
            vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_sqrtq(VF(7).f[3]);
            r2 = vu0_cfc2q();
            o0 = r2;
            EE_OUT(l, o0);
        }
#else
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vsqrt Q, vf7w\n"
                             "vwaitq\n"
                             "cfc2 $2, $vi22\n"
                             "mtc1 $2, %0\n"
                             : "=f"(l) : "r"(pos) : "$2");
#endif
        *len = l;
    }
    if (speed != 0)
        *speed = (to - from) / GetMotionStretchRatio(elem + 0x50) / frames;
    if (yaw != 0) {
        GetZDirFromQuaternion(dir, quat);
        dir[1] = 0.0f;
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(dir);
            vu0_load(5, EE_ADDR(o0, 0x0));
            vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
            vu0_store(EE_ADDR(o0, 0x0), 5);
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
                             : : "r"(dir) : "memory");
#endif
        *yaw = -iosGetATan2fExact(dir[0], dir[2]);
    }
}

void analyzeMotionProperty2(void *obj, char *elem, float *len, float *speed, float *yaw, float scale, float from,
                            float to)
{
    float pos[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float quat[4] __attribute__((aligned(16)));
    float frames = (float)*(int *)(elem + 0x5C) * scale;

    PredictMotionGeometryPotentialWithScaleElem(quat, pos, obj, elem, from, to);
    if (len != 0) {
        float l;

#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(pos);
            EeReg r2 = {{0}};
            vu0_load(7, EE_ADDR(o1, 0x0));
            vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_sqrtq(VF(7).f[3]);
            r2 = vu0_cfc2q();
            o0 = r2;
            EE_OUT(l, o0);
        }
#else
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vsqrt Q, vf7w\n"
                             "vwaitq\n"
                             "cfc2 $2, $vi22\n"
                             "mtc1 $2, %0\n"
                             : "=f"(l) : "r"(pos) : "$2");
#endif
        *len = l;
    }
    if (speed != 0)
        *speed = (to - from) / GetMotionStretchRatio(elem + 0x50) / frames;
    if (yaw != 0) {
        GetZDirFromQuaternion(dir, quat);
        dir[1] = 0.0f;
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(dir);
            vu0_load(5, EE_ADDR(o0, 0x0));
            vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
            vu0_store(EE_ADDR(o0, 0x0), 5);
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
                             : : "r"(dir) : "memory");
#endif
        *yaw = -iosGetATan2fExact(dir[0], dir[2]);
    }
}

void analyzeMotionProperty2XZ(void *obj, char *elem, float *len, float *speed, float *yaw, float scale, float from,
                              float to)
{
    float pos[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float quat[4] __attribute__((aligned(16)));
    float frames = (float)*(int *)(elem + 0x5C) * scale;

    PredictMotionGeometryPotentialWithScaleElem(quat, pos, obj, elem, from, to);
    if (len != 0) {
        float l;

        pos[1] = 0.0f;
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(pos);
            EeReg r2 = {{0}};
            vu0_load(7, EE_ADDR(o1, 0x0));
            vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_sqrtq(VF(7).f[3]);
            r2 = vu0_cfc2q();
            o0 = r2;
            EE_OUT(l, o0);
        }
#else
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vsqrt Q, vf7w\n"
                             "vwaitq\n"
                             "cfc2 $2, $vi22\n"
                             "mtc1 $2, %0\n"
                             : "=f"(l) : "r"(pos) : "$2");
#endif
        *len = l;
    }
    if (speed != 0)
        *speed = (to - from) / GetMotionStretchRatio(elem + 0x50) / frames;
    if (yaw != 0) {
        GetZDirFromQuaternion(dir, quat);
        dir[1] = 0.0f;
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(dir);
            vu0_load(5, EE_ADDR(o0, 0x0));
            vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
            vu0_store(EE_ADDR(o0, 0x0), 5);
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
                             : : "r"(dir) : "memory");
#endif
        *yaw = -iosGetATan2fExact(dir[0], dir[2]);
    }
}

int chkLeftPointForLineXZ(Vec4 *pt, Vec4 *a, Vec4 *b)
{
    Vec4 p;
    Vec4 s;
    Vec4 dir;
    Vec4 d;

    p.q = pt->q;
    s.q = a->q;
    dir.q = b->q;
    p.f[1] = 0.0f;
    s.f[1] = 0.0f;
    dir.f[1] = 0.0f;
    vu0_unit3(&dir);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&d);
        EeReg o1 = EE_REG(&p);
        EeReg o2 = EE_REG(&s);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(&d), "r"(&p), "r"(&s) : "memory");
#endif
    vu0_unit3(&d);
    return 0.0f <= dir.f[0] * d.f[2] - dir.f[2] * d.f[0];
}

int chkUpPointForLineYZ(Vec4 *pt, Vec4 *a, Vec4 *b)
{
    Vec4 p;
    Vec4 s;
    Vec4 dir;
    Vec4 d;

    p.q = pt->q;
    s.q = a->q;
    dir.q = b->q;
    p.f[0] = 0.0f;
    s.f[0] = 0.0f;
    dir.f[0] = 0.0f;
    vu0_unit3(&dir);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&d);
        EeReg o1 = EE_REG(&p);
        EeReg o2 = EE_REG(&s);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(&d), "r"(&p), "r"(&s) : "memory");
#endif
    vu0_unit3(&d);
    return 0.0f <= dir.f[1] * d.f[2] - dir.f[2] * d.f[1];
}

float adjustAngleForLimit(float angle, float limit)
{
    if (limit < angle) {
        return limit;
    }
    if (angle < -limit) {
        return -limit;
    }
    return angle;
}

void getTurnAndPitchFromDir(Vec4 *dir, float *turn, float *pitch)
{
    Vec4 t;

    t.q = dir->q;
    t.f[1] = 0.0f;
    vu0_unit3(&t);
    *turn = iosGetATan2fExact(t.f[0], t.f[2]);
    *pitch = iosGetACosfExact(vu0_dot3(dir, &t));
    if (0.0f <= dir->f[1])
        *pitch = -*pitch;
}

void getTurnAndPitchFromQuaternion(float *q, float *turn, float *pitch)
{
    Vec4 dir;
    Vec4 t;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&dir);
        EeReg o1 = EE_REG(q);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
        vu0_sub(&VF(6), VU0_Z, VF(0), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_Z, VF(6), vu0_bc(VF(5), 1));
        vu0_add(&VF(6), VU0_Y, VF(7), vu0_bc(VF(7), 3));
        vu0_sub(&VF(6), VU0_X, VF(8), vu0_bc(VF(8), 1));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_Z, VF(6), vu0_bc(VF(0), 3));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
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
                         : : "r"(&dir), "r"(q) : "memory");
#endif
    t.q = dir.q;
    t.f[1] = 0.0f;
    vu0_unit3(&t);
    *turn = iosGetATan2fExact(t.f[0], t.f[2]);
    *pitch = iosGetACosfExact(vu0_dot3(&dir, &t));
    if (0.0f <= dir.f[1])
        *pitch = -*pitch;
}

void getBankAndPitchFromDir(Vec4 *dir, float *bank, float *pitch)
{
    Vec4 t;

    t.q = dir->q;
    t.f[2] = 0.0f;
    vu0_unit3(&t);
    *bank = -iosGetATan2fExact(t.f[0], t.f[1]);
    *pitch = iosGetACosfExact(vu0_dot3(dir, &t));
    if (dir->f[2] < 0.0f)
        *pitch = -*pitch;
}

static inline void getTurnPitch(float *q, float *turn, float *pitch)
{
    Vec4 dir;
    Vec4 t;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&dir);
        EeReg o1 = EE_REG(q);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
        vu0_sub(&VF(6), VU0_Z, VF(0), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_Z, VF(6), vu0_bc(VF(5), 1));
        vu0_add(&VF(6), VU0_Y, VF(7), vu0_bc(VF(7), 3));
        vu0_sub(&VF(6), VU0_X, VF(8), vu0_bc(VF(8), 1));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_Z, VF(6), vu0_bc(VF(0), 3));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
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
                         : : "r"(&dir), "r"(q) : "memory");
#endif
    t.q = dir.q;
    t.f[1] = 0.0f;
    vu0_unit3(&t);
    *turn = iosGetATan2fExact(t.f[0], t.f[2]);
    *pitch = iosGetACosfExact(vu0_dot3(&dir, &t));
    if (0.0f <= dir.f[1])
        *pitch = -*pitch;
}

void adjustQuaternionYXZForLimit(float *out, float *q, float limTurn, float limPitch)
{
    float turn;
    float pitch;

    getTurnPitch(q, &turn, &pitch);
    turn = limTurn < turn ? limTurn : (turn < -limTurn ? -limTurn : turn);
    pitch = limPitch < pitch ? limPitch : (pitch < -limPitch ? -limPitch : pitch);
    GetQuaternionByEulerYXZExact(out, pitch, turn, 0.0f);
}

static inline void getTurnPitchZXY(float *q, float *turn, float *pitch)
{
    Vec4 dir;
    Vec4 t;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&dir);
        EeReg o1 = EE_REG(q);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_add(&VF(6), VU0_Z, VF(0), vu0_bc(VF(7), 1));
        vu0_sub(&VF(6), VU0_Z, VF(6), vu0_bc(VF(7), 3));
        vu0_sub(&VF(6), VU0_Y, VF(0), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_Y, VF(6), vu0_bc(VF(5), 2));
        vu0_add(&VF(6), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_Y, VF(6), vu0_bc(VF(0), 3));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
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
                         : : "r"(&dir), "r"(q) : "memory");
#endif
    t.q = dir.q;
    t.f[2] = 0.0f;
    vu0_unit3(&t);
    *turn = -iosGetATan2fExact(t.f[0], t.f[1]);
    *pitch = iosGetACosfExact(vu0_dot3(&dir, &t));
    if (dir.f[2] < 0.0f)
        *pitch = -*pitch;
}

void adjustQuaternionZXYForLimit(float *out, float *q, float limTurn, float limPitch)
{
    float turn;
    float pitch;

    getTurnPitchZXY(q, &turn, &pitch);
    turn = limTurn < turn ? limTurn : (turn < -limTurn ? -limTurn : turn);
    pitch = limPitch < pitch ? limPitch : (pitch < -limPitch ? -limPitch : pitch);
    GetQuaternionByEulerZXYExact(out, pitch, 0.0f, turn);
}

void adjustQuaternionYXZForLimit2(float *out, float *q, float turnMax, float turnMin, float pitchMax,
                                  float pitchMin)
{
    float turn;
    float pitch;
    float lim;

    getTurnPitch(q, &turn, &pitch);
    if (0.0f <= turn) {
        lim = __builtin_fabsf(turnMax);
        if (lim < turn)
            turn = lim;
    } else {
        lim = -__builtin_fabsf(turnMin);
        if (turn < lim)
            turn = lim;
    }
    if (0.0f <= pitch) {
        if (__builtin_fabsf(pitchMax) < pitch)
            pitch = __builtin_fabsf(pitchMax);
    } else {
        lim = -__builtin_fabsf(pitchMin);
        if (pitch < lim)
            pitch = lim;
    }
    GetQuaternionByEulerYXZExact(out, pitch, turn, 0.0f);
}

float adjustAnglePI(float a)
{
    if (a > 6.2831851f) {
        a -= 6.2831851f;
    } else if (a < -6.2831851f) {
        a += 6.2831851f;
    }
    if (a > 3.1415926f) {
        a += -6.2831851f;
    } else if (a < -3.1415926f) {
        a += 6.2831851f;
    }
    return a;
}

static inline void quatAxis(float *out, float *q, float *sc)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(q);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(sc[1]);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_qmtc2(6, o1);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(sc[1]) : "memory");
#endif
    out[3] = sc[0];
}

void GetAdjustQuaternion(float *out, float *q, float s)
{
    float sc[SINCOS_PAIR];

    iosGetSinCosf(sc, iosGetACosfExact(q[3]) * 2.0f < 0.0f ? -s * 0.5f : s * 0.5f);
    quatAxis(out, q, sc);
}

void GetScaleQuaternion(float *out, float *q, float s)
{
    float sc[SINCOS_PAIR];

    s = s * (iosGetACosfExact(q[3]) * 2.0f);
    iosGetSinCosf(sc, s * 0.5f);
    quatAxis(out, q, sc);
}

float getValueInterp(float fparg0, float fparg1, float fparg2, float fparg3)
{
    float temp_f0;

    temp_f0 = getRatioFromInterp(fparg2, fparg3);
    return (fparg1 * temp_f0) + (fparg0 * (1.0f - temp_f0));
}
