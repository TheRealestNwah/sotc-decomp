/* Script functions and conditions of the Narga boss: the wall checks, attain targets and the way volume. */
#include "common.h"
#include "vu0.h"

typedef union {
    u128 q;
    float f[4];
} VecQ;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern int DldSysUndefSymbol;

extern char *GetSCRCharaAIWorkPtr(void *);
extern char *getSCRDataCtrlWork(void *);
extern char *GetLayoutClass(void *);
extern int getPassageNum(void *);
extern float iosGetCosf(float);
extern void *getColiGroupByUserPathWork(void *);
extern void *getRealColJudgeFunc(void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern long nico_GetGeometryPointerAttr(void *);
extern void setAttainmentPos(void *, void *);
extern void setAttainmentPosAndLock(char *, void *);
extern void setOffsetParamWormCtrlWork(void *, void *, int, float, float);
extern void CheckCollisionInsideOfSurfaceXZ(void *, void *, void *);

/* The front (z) axis of a layout's root quaternion. */
static inline void quatFrontAxis(void *d, void *q)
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
                         : : "r"(d), "r"(q) : "memory");
}

/* Casts a ray toward the target when the boss faces it within the angle, and keeps the wall it hits
 * (1: wall within range, 2: too close, 3: no hit) with the hit position and direction. */
void SCRFuncNargaWallCheckMain(void *obj, float f23, float f22, float f20, float f21)
{
    Vec4 *new_var;
    struct {
        Vec4 v10;
        Vec4 v20;
        Vec4 v30;
        char hit[0x50];
    } L;
    char *ai;
    char *data;
    char *lay;
    float cs;
    float dot;
    float d;
    int bits;
    int grp;
    char *s0;
    char *s1;
    char *s2;

    ai = ((char *(*)(void))GetSCRCharaAIWorkPtr)();
    data = getSCRDataCtrlWork(obj);
    lay = GetLayoutClass(obj);
    *(int *)(ai + 0x5AA0) = 0;
    if (getPassageNum(data) < 2) {
        s0 = (char *)&L.v20;
        quatFrontAxis(s0, *(char **)(lay + 0x13C));
        L.v20.y = 0.0f;
        vu0_normalize3(s0, s0);
        s1 = (char *)&L.v10;
        new_var = &L.v30;
        vu0_sub4(s1, *(char **)(*(char **)(data + 0x407C) + 0x134), *(char **)(lay + 0x134));
        L.v10.y = 0.0f;
        vu0_normalize3(s1, s1);
        cs = iosGetCosf(f21 * 0.017453294f);
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vaddw.x vf7, vf0, vf0w\n"
                             "vmul.xyz vf6, vf5, vf6\n"
                             "vaddax.x ACC, vf0, vf6x\n"
                             "vmadday.x ACC, vf7, vf6y\n"
                             "vmaddz.x vf6, vf7, vf6z\n"
                             "qmfc2.ni %0, vf6\n"
                             : "=&r"(bits) : "r"(s0), "r"(s1) : "memory");
        __asm__("mtc1 %1, %0" : "=f"(dot) : "r"(bits));
        if (cs < dot) {
            s2 = (char *)new_var;
            __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(f20));
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "qmtc2.ni %1, vf6\n"
                                 "vmulx.xyz vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%2)\n"
                                 : : "r"(s1), "r"(bits), "r"(s2) : "memory");
            vu0_add3(s2, s2, *(char **)(lay + 0x134));
            L.v30.w = 1.0f;
            grp = getColiGroupByUserPathWork(data);
            if (ClipCollisionDirectCallBack(L.hit, *(char **)(lay + 0x134), s2, grp, 0, 0, 0,
                                            getRealColJudgeFunc(data), 0) != 0) {
                int r;
                /* the pin keeps the hit position's register */
                register char *hp __asm__("$3") = L.hit + 0x40;

                __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                                     "lqc2 vf6, 0x0(%1)\n"
                                     "vsub.xyzw vf7, vf5, vf6\n"
                                     "vmul.xz vf7, vf7, vf7\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     ".word 0x4A2703BD\n"
                                     "vwaitq\n"
                                     "cfc2.ni %0, $vi22\n"
                                     : "=&r"(r) : "r"(*(char **)(lay + 0x134)), "r"(hp) : "memory");
                __asm__("mtc1 %1, %0" : "=f"(d) : "r"(r));
                if (d < f22) {
                    if (d < 20.0f) {
                        *(int *)(ai + 0x5AA0) = 2;
                    } else if ((nico_GetGeometryPointerAttr(L.hit) & 0x1E00000) != 0xA00000) {
                        if (f23 <= d) {
                            *(int *)(ai + 0x5AA0) = 1;
                            do { /* keeps the lq after the verdict store */
                                *(s128 *)(ai + 0x5A80) = *(s128 *)(L.hit + 0x40);
                            } while (0);
                            *(s128 *)(ai + 0x5A90) = *(s128 *)&L.v10;
                        }
                    }
                }
            } else {
                int t = 3;

                *(s128 *)(ai + 0x5A80) = *(s128 *)&L.v30;
                __asm__ __volatile__(""); /* keeps the two store tails apart */
                *(int *)(ai + 0x5AA0) = t;
                {
                    register s128 q __asm__("$3") = *(s128 *)&L.v10; /* the pin keeps the quad's register */

                    *(s128 *)(ai + 0x5A90) = q;
                }
            }
        }
    }
}

int SCRConditionNargaWallCheck2(void *obj, float dist)
{
    char *w = getSCRDataCtrlWork(obj);
    char *l = GetLayoutClass(obj);
    Vec4 v;
    char hit[0x50];

    if (getPassageNum(w) >= 2)
        return 0;
    vu0_sub4(&v, w + 0x70, *(void **)(l + 0x134));
    v.y = 0.0f;
    vu0_normalize3(&v, &v);
    vu0_scale3(&v, &v, dist);
    vu0_add3(&v, &v, *(void **)(l + 0x134));
    v.w = 1.0f;
    return ClipCollisionDirectCallBack(hit, *(void **)(l + 0x134), &v, getColiGroupByUserPathWork(w), 0, 0, 0,
                                       getRealColJudgeFunc(w), 0);
}

void SCRFuncNargaSetWallAttainPos(void *a, float s)
{
    VecQ p;
    char *ai = GetSCRCharaAIWorkPtr(a);
    char *w = getSCRDataCtrlWork(a);
    char *l = GetLayoutClass(a);
    vu0_scale3(&p, ai + 0x5A90, s);
    vu0_add3(&p, &p, *(void **)(l + 0x134));
    p.f[3] = 1.0f;
    setAttainmentPosAndLock(w, &p);
}

void SCRFuncNargaSetWallAttainDir(void *actor)
{
    char *ai = GetSCRCharaAIWorkPtr(actor);
    char *work = getSCRDataCtrlWork(actor);
    char *layout = GetLayoutClass(actor);
    char *target = *(char **)(work + 0x407C);
    float *direction = (float *)(ai + 0x5A90);
    vu0_sub4(direction, *(float **)(target + 0x134), *(float **)(layout + 0x134));
    *(float *)(ai + 0x5A94) = 0.0f;
    vu0_normalize3(direction, direction);
}

void SCRFuncNargaFloatMain(void *obj, float speed, float start, float time)
{
    char *work = getSCRDataCtrlWork(obj);
    float t = *(float *)(work + 0x40A4);
    char *worm = work + 0x3D10;
    float v = speed;

    if (t < time)
        v = (v - start) * (t / time) + start;
    setOffsetParamWormCtrlWork(obj, worm, *(int *)(worm + 0xBC), v, *(float *)(worm + 0xC4));
}

void SCRFuncNargaSetPlayerDamage(void *actor, int value)
{
    *(int *)((char *)GetSCRCharaAIWorkPtr(actor) + 0x5AA4) = value;
}

static inline float distanceXZ(float *a, float *b)
{
    float distance;
    __asm__ __volatile__(
        "lqc2 vf5, 0(%1)\n" "lqc2 vf6, 0(%2)\n"
        "vsub.xyzw vf7, vf5, vf6\n"
        "vmul.xz vf7, vf7, vf7\n" "vaddz.x vf7, vf7, vf7z\n"
        "vsqrt Q, vf7x\n" "vwaitq\n" "cfc2 $2, $vi22\n"
        "mtc1 $2, %0\n"
        : "=f"(distance) : "r"(a), "r"(b) : "$2");
    return distance;
}

void SCRFuncNargaSetPlayerAttainmentPos(void *actor, float distance)
{
    VecQ result[5];
    char *work = getSCRDataCtrlWork(actor);
    char *layout = GetLayoutClass(actor);
    void *group;
    void *callback;
    if (getPassageNum(work) == 1) {
        group = getColiGroupByUserPathWork(work);
        callback = getRealColJudgeFunc(work);
        if (ClipCollisionDirectCallBack(result, *(void **)(layout + 0x134),
                *(void **)(*(char **)(work + 0x407C) + 0x134), group,
                0, 0, 0, callback, 0)) {
            if (distanceXZ(*(float **)(*(char **)(work + 0x407C) + 0x134), result[4].f) < distance) {
                setAttainmentPos(work, &result[4]);
                return;
            }
        }
    }
    setAttainmentPos(work, *(void **)(*(char **)(work + 0x407C) + 0x134));
}

int SCRConditionNargaWallCheck(void *actor, int wall)
{
    return wall == *(int *)((char *)GetSCRCharaAIWorkPtr(actor) + 0x5AA0);
}

int SCRConditionNargaPlayerDamage(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x5AA4)) != 0;
}

void SCRFuncNargaWayVolumeMain(void *a, int b, int c, int d, int e, int *h)
{
    char *ai = GetSCRCharaAIWorkPtr(a);
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    int *o = (t != 0 && t != (int *)DldSysUndefSymbol) ? (int *)t[4] : 0;
    void *g;

    if (o != 0 && (g = (void *)o[2]) != 0)
        CheckCollisionInsideOfSurfaceXZ(ai + 0x5AA8, g, *(void **)(GetLayoutClass(a) + 0x134));
}

int SCRConditionNargaWallNear(void *actor, int a, int b, int c, long mask, long value)
{
    return value == (*(long *)(GetSCRCharaAIWorkPtr(actor) + 0x5AA8) & mask);
}

int SCRConditionNargaStruggleStart(void *obj, float dist)
{
    char *w = getSCRDataCtrlWork(obj);
    char *l = GetLayoutClass(obj);
    Vec4 v;
    char buf[0x50];
    void *grp;

    quatFrontAxis(&v, *(void **)(l + 0x13C));
    v.y = 0.0f;
    vu0_normalize3(&v, &v);
    vu0_scale3(&v, &v, dist);
    vu0_add3(&v, &v, *(void **)(l + 0x134));
    v.w = 1.0f;
    grp = getColiGroupByUserPathWork(w);
    if (ClipCollisionDirectCallBack(buf, *(void **)(l + 0x134), &v, grp, 0, 0, 0, getRealColJudgeFunc(w), 0)) {
        if ((nico_GetGeometryPointerAttr(buf) & 0x1E00000) == 0x200000 ||
            (nico_GetGeometryPointerAttr(buf) & 0x1E00000) == 0x800000 ||
            (nico_GetGeometryPointerAttr(buf) & 0x1E00000) == 0xA00000) {
            return 1;
        }
    }
    return 0;
}

void SCRFuncNargaPlayerStop(void)
{
}
