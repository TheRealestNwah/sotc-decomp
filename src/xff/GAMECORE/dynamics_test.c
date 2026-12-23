#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Physics tests (a rolling ball and a pendulum) and the accessors of their parameters. */
#include "gc_global.h"
#include "object_class.h"
#include "common.h"
#include "vu0.h"

typedef union {
    u128 q;
    float f[4];
} Vec4;

extern int *isysGetThisSubThread(void);
extern ObjLayout *GetLayoutClass(int *);
extern void *memset(void *, int, unsigned int);
extern void UpdateLayoutClassPastSimpleGeometry(char *);
extern void UpdateLayoutClassParentSimpleGeometry(char *);
extern int InitCollisionFinder(void *, int, int);
extern void GetCollisionDB(void *, void *, int *, void *, void *, float);
#ifdef TARGET_PC
#define GetCollisionDB(a0, a1, a2, a3, a4, a5) \
    ((void (*)(int, int, float, int, int, int))GetCollisionDB)(a0, a1, a5, a2, a3, a4)
#endif
extern int SlideCollisionFinder4D(void *, void *, void *, float, void *, int, float);
#ifdef TARGET_PC
#define SlideCollisionFinder4D(a0, a1, a2, a3, a4, a5, a6) \
    ((int (*)(int, int, int, float, float, int, int))SlideCollisionFinder4D)(a0, a1, a2, a3, a6, a4, a5)
#endif
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern void UpdateLayoutClassGeometry(char *);
extern void iosTransMatrixF(void *, void *, float, float, float);
extern void charrootdyn_getvelocity(void *, void *, void *, float);
extern void *GetGeometryPointerSurfacePlane(void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
#ifdef TARGET_PC
extern void DebugDispRadiusIndicator(void *, float, int);
#define DebugDispRadiusIndicator(a, b, c) DebugDispRadiusIndicator(a, c, b)
#else
extern void DebugDispRadiusIndicator(void *, int, float);
#endif
extern void glColor4f(float, float, float, float);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void glLoadMatrixf(void *);
extern void glEnable(int);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);
extern void glVertex3fv(void *);
extern void scrRun(void);

extern char UnitMatrix[];
extern char XUnitVector[];
extern char YUnitVector[];
extern int D_0017A9B4;   /* test type */
extern float D_0017A9B8; /* gravity ratio */
extern float D_0017A9BC; /* air resistance ratio */
extern float D_0017A9C0; /* side friction */
static inline void *scale3r(void *d, void *a, float s)
{
    vu0_scale3(d, a, s);
    return d;
}

static inline float invDist(void *d, void *a, void *b)
{
    float r;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg o3 = EE_REG(d);
        EeReg r2 = {{0}};
        vu0_load(15, EE_ADDR(o1, 0x0));
        vu0_load(16, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(18), VU0_XYZW, VF(15), VF(16));
        vu0_mul(&VF(17), VU0_XYZ, VF(18), VF(18));
        vu0_add(&VF(17), VU0_X, VF(17), vu0_bc(VF(17), 1));
        vu0_add(&VF(17), VU0_X, VF(17), vu0_bc(VF(17), 2));
        vu0_rsqrtq(VF(0).f[3], VF(17).f[0]);
        vu0_store(EE_ADDR(o3, 0x0), 18);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf15, 0x0(%1)\n"
                         "lqc2 vf16, 0x0(%2)\n"
                         "vsub.xyzw vf18, vf15, vf16\n"
                         "vmul.xyz vf17, vf18, vf18\n"
                         "vaddy.x vf17, vf17, vf17y\n"
                         "vaddz.x vf17, vf17, vf17z\n"
                         "vrsqrt Q, vf0w, vf17x\n"
                         "sqc2 vf18, 0x0(%3)\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b), "r"(d) : "$2", "memory");
#endif
    return r;
}

static inline void madd3(void *d, void *a, void *b, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(d);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg o3 = EE_REG((float)(s));
        EeReg r8 = {{0}};
        vu0_load(17, EE_ADDR(o1, 0x0));
        vu0_load(15, EE_ADDR(o2, 0x0));
        r8 = o3;
        vu0_qmtc2(16, r8);
        vu0_mul(&VF(15), VU0_XYZ, VF(15), vu0_bc(VF(16), 0));
        vu0_add(&VF(17), VU0_XYZ, VF(17), VF(15));
        vu0_store(EE_ADDR(o0, 0x0), 17);
    }
#else
    __asm__ __volatile__("lqc2 vf17, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf16\n"
                         "vmulx.xyz vf15, vf15, vf16x\n"
                         "vadd.xyz vf17, vf17, vf15\n"
                         "sqc2 vf17, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b), "f"(s) : "$8", "memory");
#endif
}

static inline void *lerpXYZ(void *out, void *a, void *b, float t)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg o3 = EE_REG((float)(t));
        EeReg r8 = {{0}};
        r8 = o3;
        vu0_qmtc2(7, r8);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZ, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(5), VU0_XYZ, VF(6), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
#endif
    return out;
}

static inline void quatToMatrix(void *m, void *t, void *q)
{
    vu0_quatToRotation(m, q);
    vu0_setTrans(m, t);
}

/* Pulls p back to 1 / k from base; d gets the arm. */
static inline void limitLen(void *out, void *p, void *base, void *d, float k)
{
    float s = invDist(d, p, base) * k;

    if (s > 1.0f) {
        void *dd = d;

        madd3(out, base, dd, s);
    }
}

static inline void rotQuat(Vec4 *q, int angle, void *axis)
{
    Vec4 r;

    SetQuaternionByAxisRotateVWithNoRegularize(&r, angle, axis);
    vu0_quatMul(q, q, &r);
}

/* Drops the object as a ball that falls, slides and rolls. */
void nico_balltest(void)
{
    char finder[0x20];
    Vec4 up;
    Vec4 step;
    Vec4 res[8];
    Vec4 rot;
    float spin = 0.0f;
    int *th = isysGetThisSubThread();
    ObjLayout *lc = GetLayoutClass(th);
    int i;

    memset(&up, 0, 16);
    up.f[2] = 1.0f;
    UpdateLayoutClassPastSimpleGeometry(lc);
    InitCollisionFinder(finder, *th, 0x80);
    i = 300;
    while (--i != -1) {
        float dt;

        dt = gcGlobalVar.gameDelta;
        UpdateLayoutClassPastSimpleGeometry(lc);
        lc->vel[1] += D_0017A9B8 * -14.6999989f * dt;
        vu0_scale3(&step, lc->vel, dt);
        vu0_add3((char *)lc->worldPos, (char *)lc->worldPos, &step);
        ((Vec4 *)lc->worldPos)->f[1] += D_0017A9B8 * -14.6999989f * 0.5f * dt * dt;
        GetCollisionDB(finder, &gcGlobalVar.collisionGroups[OBJ_PLAYER], th, lc->worldPos, lc->lastWorldPos, 0.5f);
        if (SlideCollisionFinder4D(res, lc->lastWorldPos, lc->worldPos, 0.5f, finder, 0, 0.001f) != 0) {
            Vec4 diff;
            Vec4 q;
            float len;

            ((Vec4 *)lc->worldPos)->q = res[0].q;
            vu0_sub4(&diff, (char *)lc->worldPos, (char *)lc->lastWorldPos);
            len = vu0_length3b(&diff);
            len += len;
            vu0_normalize3(&diff, &diff);
            vu0_cross(&rot, &diff, YUnitVector);
            SetQuaternionByAxisRotateVWithNoRegularize(&q, (int)(len * 32768.0f / 3.14159262f), &rot);
            vu0_quatMul((char *)lc->worldQuat, &q, (char *)lc->worldQuat);
            up.q = rot.q;
            spin = len * gcGlobalVar.gameRate;
        } else {
            SetQuaternionByAxisRotateVWithNoRegularize(&rot, (int)(spin * gcGlobalVar.gameDelta * 32768.0f / 3.14159262f),
                                                      &up);
            vu0_quatMul((char *)lc->worldQuat, &rot, (char *)lc->worldQuat);
        }
        vu0_normalize4((char *)lc->worldQuat);
        charrootdyn_getvelocity(lc->vel, lc->worldPos, lc->lastWorldPos, gcGlobalVar.gameRate);
        UpdateLayoutClassSimpleGeometry(lc, gcGlobalVar.gameRate);
        iosTransMatrixF(lc->matrices, lc->matrices, 0.0f, 0.5f, 0.0f);
        UpdateLayoutClassGeometry(lc);
        scrRun();
    }
}

/* Swings the layout object on a pendulum around its position, sliding along what it hits, and draws the arm. */
void nico_pendulumtest(void)
{
    char finder[0x20];
    Vec4 pos;
    Vec4 vel;
    Vec4 tmp;
    Vec4 arm;
    Vec4 prev;
    Vec4 step;
    Vec4 res[8];
    Vec4 diff;
    Vec4 mix;
    Vec4 fric;
    Vec4 quat;
    Vec4 dir;
    void *geo;
    Vec4 *hitPlane;
    int hit = 0;
    int *th = isysGetThisSubThread();
    ObjLayout *lc = GetLayoutClass(th);
    float *plane;

    UpdateLayoutClassParentSimpleGeometry(lc);
    InitCollisionFinder(finder, *th, 0x80);
    geo = (char *)lc + 0xC0;
    GetCollisionDB(finder, &gcGlobalVar.collisionGroups[OBJ_PLAYER], th, lc->worldPos, lc->worldPos, 1.6499999f);
    memset(&vel, 0, 16);
    plane = GetGeometryPointerSurfacePlane(geo);
    memset(&arm, 0, 16);
    vu0_scale3(&tmp, plane, 1.1f);
    vu0_add3(&pos, lc->worldPos, &tmp);
    for (;;) {
        float dt;
        float s;

        prev.q = pos.q;
        dt = gcGlobalVar.gameDelta;
        UpdateLayoutClassPastSimpleGeometry(lc);
        UpdateLayoutClassParentSimpleGeometry(lc);
        UpdateLayoutClassSimpleGeometry(lc, gcGlobalVar.gameRate);
        vel.f[1] += D_0017A9B8 * -14.6999989f * dt;
        vu0_add3(&pos, &pos, scale3r(&step, &vel, dt));
        pos.f[1] += D_0017A9B8 * -14.6999989f * 0.5f * dt * dt;
        hitPlane = &res[1];
        if (SlideCollisionFinder4D(res, &prev, &pos, 0.2f, finder, 0, 0.001f) != 0) {
            if (hit != 0) {
                float t = -GetPointDistanceFromPlane(hitPlane, &pos) / vu0_lengthSq3(hitPlane);
                t = 1.0f - D_0017A9C0 * 10.0f * t;
                t = (t < 0.0f) ? 0.0f : t;
                vu0_sub3(&diff, &res[0], lc->worldPos);
                vu0_add3(&pos, lc->worldPos, lerpXYZ(&mix, &diff, &arm, t));
            }
            if (SlideCollisionFinder4D(res, &prev, &pos, 0.2f, finder, 0, 0.001f) != 0) {
                pos.q = res[0].q;
            }
            hit = 1;
        } else {
            hit = 0;
        }
        {
            Vec4 *out = &pos;
            void *base = (void *)lc->worldPos;

            limitLen(out, &pos, base, &fric, 1.1f);
            vu0_sub3(&arm, &pos, base);
        }
        vu0_sub3(&vel, &pos, &prev);
        vu0_scale3(&vel, &vel, gcGlobalVar.gameRate);
        if (hit == 0) {
            float f = vu0_length3b(&vel) * D_0017A9BC;
            f = (1.0f < f) ? 1.0f : f;
            vu0_scale3(&fric, &vel, f);
            vu0_sub3(&vel, &vel, &fric);
        }
        if (hit != 0) {
            glColor4f(0.3f, 0.4f, 0.6f, 0.1f);
        } else {
            glColor4f(0.3f, 0.6f, 0.4f, 0.1f);
        }
        iosDlPushLayer(0x17);
        glLoadMatrixf(UnitMatrix);
        glEnable(3);
        glBegin(8);
        glBlendFunc(5, 1);
        glEnd();
        glBegin(1);
        glVertex3fv(&pos);
        glVertex3fv(lc->worldPos);
        glEnd();
        iosDlPopLayer();
        glBegin(8);
        glBlendFunc(5, 1);
        glEnd();
        glEnable(3);
        DebugDispRadiusIndicator(&pos, 0, 0.2f);
        memset(&quat, 0, 16);
        quat.f[3] = 1.0f;
        vu0_sub3(&dir, &pos, lc->worldPos);
        vu0_normalize3(&dir, &dir);
        {
            void *axis = GetGeometryPointerSurfacePlane(geo);

            GetQuaternionByAxisDirZY(&quat, &dir, axis);
        }
        rotQuat(&quat, 0x4000, XUnitVector);
        rotQuat(&quat, -0x8000, YUnitVector);
        quatToMatrix(lc->matrices, lc->worldPos, &quat);
        UpdateLayoutClassGeometry(lc);
        scrRun();
    }
}

int *getDynamicsTestType(void)
{
    return &D_0017A9B4;
}

float *getPendulumGravityRatio(void)
{
    return &D_0017A9B8;
}

float *getPendulumAirResistRatio(void)
{
    return &D_0017A9BC;
}

float *getPendulumSideFriction(void)
{
    return &D_0017A9C0;
}
