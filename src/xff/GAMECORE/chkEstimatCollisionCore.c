/* Casts three rays ahead of the character (centre and both sides, width apart) and reports which hit a wall steeper than the climbable slope: 0 none, 1 all three or only the centre, 2 the last side, 3 the first. With width 0 only the first ray counts. */
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
typedef union { struct { float x, y, z, w; } v; s128 q; } Vec4;
typedef struct Link { int obj; } Link;

extern Vec4 YUnitVector;
extern void *memset(void *, int, unsigned int);
extern float iosGetCosf(float);
extern int getColiGroupByUserPathWork(void *);
extern Link *isysGroupForFirst(int, int);
extern Link *isysGroupForNext(Link *, int);
extern void isysGroupForExit(int, int);
extern int CheckCollisionInsideOfObjectBoundary(int, void *, float);
extern void *getRealColJudgeFunc(void *);
extern int ClipCollisionDirectCallBackObjAry(void *, void *, void *, int *, int, int, int, int, void *, int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, int, int, int, int, void *, int);
extern Vec4 *GetGeometryPointerSurfacePlane(void *);
extern float GetPlaneSlopeDegree(void *);
extern void glColor4f(float, float, float, float);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

static inline void quatRotY(void *dst, void *q)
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
                         : : "r"(dst), "r"(q) : "memory");
}

static inline float dist3(void *a, void *b)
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

static inline float rootf(float x)
{
    __asm__ __volatile__("sqrt.s %0, %0" : "+f"(x));
    return x;
}

/* Collects the objects whose boundary touches the ball; -1 when there are more than max. */
static inline int collect(int *objs, int max, int group, void *ball, float radius)
{
    int count = 0;
    int over = 0;
    int obj = 0;
    Link *g;

    for (g = isysGroupForFirst(group, 0); g != 0; g = isysGroupForNext(g, 0)) {
        obj = g->obj;
        if (CheckCollisionInsideOfObjectBoundary(obj, ball, radius) != 0) {
            if (count >= max) {
                over = 1;
                break;
            }
            *objs++ = obj;
            count++;
        }
    }
    if (obj != 0)
        isysGroupForExit(obj, 0);
    return over != 0 ? -1 : count;
}

int chkEstimatCollisionCore(char *w, int check, void *target, float range, float angle, float width)
{
    Vec4 dir;
    Vec4 side;
    Vec4 from[3];
    Vec4 to[3];
    Vec4 step;
    int hit[3];
    char geom[0x50] __attribute__((aligned(16)));
    int objs[32];
    Vec4 ball;
    float len = range + F(P(w, 0x14), 0x3E4);
    float limit;
    float slope;
    float half;
    float radius;
    int count;
    int i;

    if (check != 0 && !(len <= dist3(target, P(P(w, 0x18), 0x134))))
        goto none;
    quatRotY(&dir, P(P(w, 0x18), 0x13C));
    vu0_cross(&side, &dir, &YUnitVector);
    vu0_normalize3(&side, &side);
    vu0_scale3(&side, &side, width);
    memset(hit, 0, 0xC);
    limit = iosGetCosf(angle);
    slope = F(P(w, 0x14), 0x400) * 57.295780f;
    vu0_scale3(&step, &dir, len);
    from[0].q = *(s128 *)P(P(w, 0x18), 0x134);
    from[1].q = *(s128 *)P(P(w, 0x18), 0x134);
    from[2].q = *(s128 *)P(P(w, 0x18), 0x134);
    vu0_add3(&from[0], &from[0], &side);
    vu0_sub3(&from[2], &from[2], &side);
    vu0_add3(&to[0], &from[0], &step);
    vu0_add3(&to[1], &from[1], &step);
    vu0_add3(&to[2], &from[2], &step);
    half = len * 0.5f;
    radius = rootf(width * width + half * half);
    vu0_scale3(&ball, &dir, len * 0.5f);
    vu0_add3(&ball, &ball, P(P(w, 0x18), 0x134));
    ball.v.w = 1.0f;
    count = collect(objs, 32, getColiGroupByUserPathWork(P(w, 4)), &ball, radius * 1.05f);
    for (i = 0; i < 3; i++) {
        int r = 0;
        if (count > 0)
            r = ClipCollisionDirectCallBackObjAry(geom, &from[i], &to[i], objs, count, 0, 0, 0, getRealColJudgeFunc(P(w, 4)), 0);
        else if (count < 0)
            r = ClipCollisionDirectCallBack(geom, &from[i], &to[i], getColiGroupByUserPathWork(P(w, 4)), 0, 0, 0, getRealColJudgeFunc(P(w, 4)), 0);
        if (r != 0) {
            Vec4 n;
            Vec4 *plane = GetGeometryPointerSurfacePlane(geom);

            n.q = plane->q;
            *(int *)&n.v.y = 0;
            vu0_normalize3(&n, &n);
            if (slope <= __builtin_fabsf(GetPlaneSlopeDegree(plane))) {
                if (-limit > vu0_dot3(&n, &dir)) {
                    glColor4f(0.0f, 0.0f, 1.0f, 1.0f);
                    hit[i] = 1;
                }
            }
        }
    }
    if (width == 0.0f)
        return hit[0];
    if (hit[0] != 0 && hit[1] != 0 && hit[2] != 0)
        return 1;
    if (hit[0] != 0)
        return 3;
    if (hit[2] != 0)
        return 2;
    if (hit[1] != 0)
        return 1;
none:
    return 0;
}
