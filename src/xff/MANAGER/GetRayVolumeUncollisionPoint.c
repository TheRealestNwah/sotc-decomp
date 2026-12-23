/* Finds a point to put the camera at when the view ray from `to` back to `from` is blocked. Four
   parallel rays at `radius` around it are tested; if one hits, the ray is turned around `to`
   (binary search, 7 steps) until it is free, and shortened if even the full turn is blocked.
   Returns whether anything was hit. */
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { char pad0[0x40] __attribute__((aligned(16))); } ClipHit;

extern Vec4 YUnitVector;
extern Vec4 RO_00140810[4];
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, int, int);
extern void *GetGeometryPointerCollisionDB(void *);
extern int func_0009D8F8(void *, void *, void *, int);
extern void iosGetArbitraryUpVectorElement(void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern float iosGetACosfExact(float);
extern void CompletePlaneD(void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);

static inline void clearPoint(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

static inline void quatRotation(void *dst, void *q)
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
                         : : "r"(dst), "r"(q) : "memory");
}

static inline void quatMatrix(void *dst, void *q, void *t)
{
    quatRotation(dst, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(t));
}

static inline void rotateAndMove(void *out, void *v, void *pos, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf18, 0x0(%1)\n"
                         "vmove.w vf18, vf0\n"
                         :
                         : "r"(v), "r"(pos));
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline float distance(void *a, void *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void hitPlane(void *p, void *hit, void *pos)
{
    func_0009D8F8(p, GetGeometryPointerCollisionDB(hit), pos, 0);
}

int GetRayVolumeUncollisionPoint(Vec4 *out, Vec4 *from, Vec4 *to, Vec4 *target, float radius, int filter, int judge,
                                 int a, int b, int callback, int arg)
{
    Vec4 offset;
    Vec4 start;
    Vec4 end;
    Vec4 normal;
    ClipHit hit;
    Vec4 pos;
    Vec4 mtx[4];
    Vec4 dir;
    Vec4 up;
    Vec4 rot;
    Vec4 plane;
    int i;
    int found;

    vu0_sub3(&dir, to, from);
    vu0_normalize3(&dir, &dir);
    iosGetArbitraryUpVectorElement(&up, &dir);
    GetQuaternionByAxisDirZY(&rot, &dir, &up);
    quatRotation(mtx, &rot);
    clearPoint(&mtx[3]);
    for (i = 0; i < 4; i++) {
        vu0_apply(&offset, mtx, &RO_00140810[i]);
        vu0_scale3(&offset, &offset, radius);
        vu0_add3(&start, from, &offset);
        vu0_add3(&end, to, &offset);
        found = ClipCollisionDirectCallBack(&hit, &start, &end, (void *)filter, judge, a, b, callback, arg);
        if (found) {
            hitPlane(&plane, &hit, &pos);
            vu0_sub3(&normal, &plane, &pos);
            break;
        }
    }
    if (found) {
        Vec4 toFrom;
        Vec4 ray;
        Vec4 cross;
        Vec4 away;
        Vec4 rayDir;
        Vec4 tmp;
        Vec4 result;
        Vec4 center;
        Vec4 moved;
        Vec4 m[4];
        Vec4 q;
        Vec4 p0;
        Vec4 p1;
        float angle;
        int k;
        int j;

        vu0_sub3(&cross, from, &end);
        vu0_sub3(&cross, &cross, &normal);
        vu0_normalize3(&cross, &cross);
        vu0_sub3(&ray, to, from);
        vu0_normalize3(&rayDir, &ray);
        vu0_sub3(&tmp, to, target);
        vu0_add3(&away, &tmp, &normal);
        vu0_normalize3(&away, &away);
        angle = iosGetACosfExact(vu0_dot3(&rayDir, &away));
        vu0_sub3(&toFrom, from, target);
        vu0_length3(&toFrom);
        vu0_normalize3(&toFrom, &toFrom);
        if (angle > 0.01f) {
            vu0_cross(&plane, &toFrom, &cross);
            vu0_normalize3(&plane, &plane);
        } else {
            plane.q = YUnitVector.q;
        }
        CompletePlaneD(&plane, from);
        k = 0;
        vu0_scale3(&center, &ray, -1.0f);
        offset.f[3] = 1.0f;
    again:
        if (k < 2) {
            float hi;
            float lo;
            float cur;

            center.f[3] = 1.0f;
            vu0_add3(&moved, &center, &offset);
            hi = angle;
            lo = 0.0f;
            cur = angle;
            for (j = 0; j < 7; j++) {
                SetQuaternionByAxisRotateVWithNoRegularize(&q, -(int)(cur * 32768.0f / 3.14159265f), &plane);
                quatMatrix(m, &q, to);
                vu0_apply(&p0, m, &moved);
                vu0_apply(&p1, m, &offset);
                if (ClipCollisionDirectCallBack(&hit, &p0, &p1, (void *)filter, judge, a, b, callback, arg)) {
                    if (j == 0) {
                        float d;
                        float len;

                        if (!ClipCollisionDirectCallBack(&hit, &p1, &p0, (void *)filter, judge, a, b, callback, arg))
                            return found;
                        d = distance(&pos, &p1);
                        len = distance(&p0, &p1);
                        vu0_scale3(&center, &center, (d > 0.2f ? d - 0.2f : 0.0f) / len);
                        k++;
                        goto again;
                    }
                    lo = cur;
                } else {
                    hi = cur;
                }
                cur = (lo + hi) * 0.5f;
            }
            SetQuaternionByAxisRotateVWithNoRegularize(&p0, -(int)(hi * 32768.0f / 3.14159265f), &plane);
            rotateAndMove(&result, &center, to, &p0);
        }
        vu0_sub3(&moved, &result, to);
        vu0_scale3(&moved, &moved, distance(to, from) / vu0_length3(&moved));
        vu0_add3(out, to, &moved);
    } else {
        out->q = from->q;
    }
    return found;
}
