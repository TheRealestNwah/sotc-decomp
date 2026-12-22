#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    float x, y, z, w;
} F4 __attribute__((aligned(8)));

extern int ClipCollisionFinderWithKeep_VWallOnly(void *, void *, void *, void *, float);
extern int charrootdyn_getCyclicCollisionDetectZY(void *, void *, void *, int, void *, float);
extern void UnlinkSecureParentInfo(void *);
extern void LinkSecureParentInfoByGP(void *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void CompletePlaneD(void *, void *);
extern void GetPlaneFittingPoint(void *, void *, void *);

#define QUAT_MATRIX_BODY             \
    "vaddw.xyz vf12, vf0, vf0w\n"    \
    "lqc2 vf11, 0x0(%1)\n"           \
    "vmr32.w vf14, vf0\n"            \
    "vmr32.w vf15, vf0\n"            \
    "vmr32.w vf16, vf0\n"            \
    "vopmula.xyz ACC, vf11, vf12\n"  \
    "vmadd.xyz vf11, vf0, vf0\n"     \
    "vmadd.xyz vf10, vf11, vf12\n"   \
    "vmul.xyz vf13, vf11, vf10\n"    \
    "vopmula.xyz ACC, vf11, vf10\n"  \
    "vmaddw.xyz vf15, vf10, vf11w\n" \
    "vmsubw.xyz vf16, vf10, vf11w\n" \
    "vopmula.xyz ACC, vf13, vf12\n"  \
    "vmadd.xyz vf17, vf13, vf12\n"   \
    "vopmula.xyz ACC, vf15, vf12\n"  \
    "vmadd.xyz vf15, vf0, vf0\n"     \
    "vsub.xyz vf14, vf12, vf17\n"    \
    "vmove.yz vf17, vf14\n"          \
    "vmove.y vf14, vf16\n"           \
    "vmove.y vf16, vf15\n"           \
    "vmove.y vf15, vf17\n"           \
    "vmove.z vf14, vf15\n"           \
    "vmove.z vf15, vf16\n"           \
    "vmove.z vf16, vf17\n"

static inline void rotatePoint(void *out0, void *point0, void *quaternion)
{
    register void *out __asm__("$2") = out0;
    void *point = point0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n" QUAT_MATRIX_BODY "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(quaternion), "r"(point));
}

static inline void transformPoint(void *out, void *point, void *quaternion, void *pos)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf18, 0x0(%3)\n"
                         "vmove.w vf18, vf0\n" QUAT_MATRIX_BODY "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(quaternion), "r"(point), "r"(pos));
}

static inline void addXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void subXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void scaleXYZ(void *out, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(s)
                         : "memory");
}

static inline void quatAxisY(void *out, void *q)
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
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline void quatAxisX(void *out, void *q)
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
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline void quatAxisZ(void *out, void *q)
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
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline void lerp4(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static void func_0006E2E8(Vec4 *out, Vec4 *quat, Vec4 *pos, Vec4 *base, Vec4 *ofs, float *rate,
                          char *obj, char *gp, float h, float step, void *finder, void *cyc,
                          int (*cb)(void *))
{
    Vec4 to;
    Vec4 from;
    Vec4 v;
    Vec4 off;
    Vec4 clip[3];
    Vec4 cyc_[5];
    Vec4 ydir;
    Vec4 dpos;
    F4 e;
    int hit;

    v.q = ofs->q;
    v.f[3] = 1.0f;
    transformPoint(&from, &v, quat, base);
    rotatePoint(&off, &v, quat);
    addXYZ(&to, pos, &off);
    if (ClipCollisionFinderWithKeep_VWallOnly(clip, &from, &to, finder, ofs->f[3]))
        subXYZ(out, clip, &off);
    else
        out->q = pos->q;
    hit = 0;
    if (cb) {
        quatAxisY(&ydir, quat);
        scaleXYZ(&ydir, &ydir, h);
        subXYZ(&dpos, out, &ydir);
        if (charrootdyn_getCyclicCollisionDetectZY(cyc_, &dpos, quat, 4, cyc, v.f[2]) && cb(cyc_)) {
            hit = 1;
            UnlinkSecureParentInfo(gp);
            LinkSecureParentInfoByGP(gp, cyc_);
        }
        if (!hit && *(int *)(gp + 0x4C)) {
            F4 f;

            v.f[1] = h;
            v.f[3] = v.f[0] = 0.0f;
            v.f[2] = -ofs->f[2];
            {
                Vec4 *o = &off;

                rotatePoint(o, &v, quat);
            }
            GetGeometryPointerPosition(&e, gp);
            addXYZ(&e, &e, &off);
            quatAxisX(&f, quat);
            CompletePlaneD(&f, &e);
            GetPlaneFittingPoint(out, &f, out);
            quatAxisZ(&f, quat);
            CompletePlaneD(&f, &e);
            GetPlaneFittingPoint(out, &f, out);
        }
    }
    if (*rate < 1.0f) {
        float r = *rate + step;

        if (r <= 1.0f)
            *rate = r;
        else
            *rate = 1.0f;
        e = (F4){*(float *)(obj + 0x18), *(float *)(obj + 0x1C), *(float *)(obj + 0x20),
                 *(float *)(obj + 0x24)};
        lerp4(ofs, &e, ofs, *rate);
    }
}
