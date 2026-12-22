#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 pad[4];
    Vec4 pos;
} Hit;

/* Which hits may bend the plane: mode picks the test, angle is the steepest slope. */
typedef struct {
    int mode;
    float angle;
    int (*cb)(Hit *);
} SlopeFilter;

extern float D_00136B30[];
extern float D_00136B44[];
extern Vec4 D_00136B50;
extern float D_00136B58[];
extern float iosGetTableCos(short);
extern Vec4 *GetGeometryPointerSurfacePlane(void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern void GetPlaneFittingPoint(void *, void *, void *);
static int func_0005BF30(Hit *, float *, void *, int, void *, float, float, float);

static inline void quatToMatrix(Vec4 *m, Vec4 *quat)
{
    register Vec4 *o __asm__("$3") = m;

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
                         :
                         : "r"(o), "r"(quat));
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&m[3]));
}

static inline void quatPosToMatrix(Vec4 *m, Vec4 *quat, Vec4 *pos)
{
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
                         :
                         : "r"(m), "r"(quat)
                         : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(pos)
                         : "memory");
}

static inline void inverseMatrix(Vec4 *dst, Vec4 *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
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
                         :
                         : "r"(dst), "r"(src)
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void matApply(Vec4 *out, Vec4 *m, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(m), "r"(v)
                         : "memory");
}

static inline void crossXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void normalizeXYZ(Vec4 *d)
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
                         :
                         : "r"(d)
                         : "memory");
}

static inline void lerpXYZ(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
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

static inline void subXYZ(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline void subXYZW(void *t, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(t), "r"(a), "r"(b)
                         : "memory");
}

/* Averages the surface normal under four points around pos: along local x and z. */
int getAverageNormal(Vec4 *normal, Vec4 *out, Vec4 *quat, Vec4 *pos, void *db, SlopeFilter *filter,
                     void *plane, float x, float y, float z)
{
    Vec4 pt[4];
    Vec4 v;
    Vec4 m[4];
    Vec4 inv[4];
    Hit hit;
    Vec4 point;
    float t;
    float cosLimit;
    int found;
    float zero;
    Hit *h;
    int i;

    if (filter->mode != 0) {
        cosLimit = iosGetTableCos((short)(int)(filter->angle * 32768.0f / 3.1415927f));
    } else {
        cosLimit = 0.0f;
    }
    found = 0;
    D_00136B30[0] = x;
    D_00136B44[0] = y;
    D_00136B58[0] = z;
    quatToMatrix(m, quat);
    inverseMatrix(inv, m);
    matApply(&v, m, (Vec4 *)D_00136B30);
    addXYZ(&pt[1], pos, &v);
    subXYZ(&pt[3], pos, &v);
    matApply(&v, m, &D_00136B50);
    addXYZ(&pt[0], pos, &v);
    subXYZ(&pt[2], pos, &v);
    quatPosToMatrix(m, quat, pos);
    zero = 0.0f;
    h = &hit;
    for (i = 0; i < 4; i++) {
        if (func_0005BF30(h, &t, db, i, m, x, y, z)) {
            int reject = 0;

            switch (filter->mode) {
            case 2:
                reject = 1;
            case 1:
            default:
                if (filter->cb != 0 && filter->cb(h) == 0) {
                    reject = 1;
                } else {
                    Vec4 *surface = GetGeometryPointerSurfacePlane(h);

                    matApply(&point, inv, surface);
                    if (point.f[1] < cosLimit && GetPointDistanceFromPlane(surface, pos) > zero) {
                        reject = 1;
                    }
                }
                break;
            case 0:
                if (filter->cb != 0) {
                    reject = filter->cb(h) == 0;
                }
                break;
            case 3:
                break;
            }
            GetPlaneFittingPoint(&point, plane, &pt[i]);
            if (reject) {
                out[i].q = point.q;
            } else {
                float w = t;

                if (w < zero) {
                    w = -w;
                }
                lerpXYZ(&out[i], &hit.pos, &point, w);
                found = 1;
            }
        } else {
            GetPlaneFittingPoint(&out[i], plane, &pt[i]);
        }
    }
    subXYZW(&hit.pad[0], &out[1], &out[3]);
    subXYZW(&hit.pad[1], &out[0], &out[2]);
    crossXYZ(normal, &hit.pad[1], &hit.pad[0]);
    normalizeXYZ(normal);
    return found;
}
