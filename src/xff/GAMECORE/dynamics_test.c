/* Physics tests (a rolling ball and a pendulum) and the accessors of their parameters. */
#include "common.h"
#include "vu0.h"

typedef union {
    u128 q;
    float f[4];
} Vec4;

extern int *isysGetThisSubThread(void);
extern char *GetLayoutClass(int *);
extern void *memset(void *, int, unsigned int);
extern void UpdateLayoutClassPastSimpleGeometry(char *);
extern void UpdateLayoutClassParentSimpleGeometry(char *);
extern int InitCollisionFinder(void *, int, int);
extern void GetCollisionDB(void *, void *, int *, void *, void *, float);
extern int SlideCollisionFinder4D(void *, void *, void *, float, void *, int, float);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern void UpdateLayoutClassGeometry(char *);
extern void iosTransMatrixF(void *, void *, float, float, float);
extern void charrootdyn_getvelocity(void *, void *, void *, float);
extern void *GetGeometryPointerSurfacePlane(void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void DebugDispRadiusIndicator(void *, int, float);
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
typedef struct {
    char unk0[0x180];
    float dt;
    float rate; /* 1 / dt */
    char unk188[0xA8];
    char col[1];
} GcGlobalVar;

extern GcGlobalVar gcGlobalVar;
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
    return r;
}

static inline void madd3(void *d, void *a, void *b, float s)
{
    __asm__ __volatile__("lqc2 vf17, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf16\n"
                         "vmulx.xyz vf15, vf15, vf16x\n"
                         "vadd.xyz vf17, vf17, vf15\n"
                         "sqc2 vf17, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b), "f"(s) : "$8", "memory");
}

static inline void *lerpXYZ(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
    return out;
}

static inline float lenSq(void *a)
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

static inline float length3(void *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline void quatRot(void *m, void *q)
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
                         : : "r"(m), "r"(q) : "memory");
}

static inline void setTrans(void *m, void *t)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(t) : "memory");
}

static inline void quatToMatrix(void *m, void *t, void *q)
{
    quatRot(m, q);
    setTrans(m, t);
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
    char *lc = GetLayoutClass(th);
    int i;

    memset(&up, 0, 16);
    up.f[2] = 1.0f;
    UpdateLayoutClassPastSimpleGeometry(lc);
    InitCollisionFinder(finder, *th, 0x80);
    i = 300;
    while (--i != -1) {
        float dt;

        dt = gcGlobalVar.dt;
        UpdateLayoutClassPastSimpleGeometry(lc);
        *(float *)(lc + 0x34) += D_0017A9B8 * -14.6999989f * dt;
        vu0_scale3(&step, lc + 0x30, dt);
        vu0_add3(*(char **)(lc + 0x134), *(char **)(lc + 0x134), &step);
        (*(Vec4 **)(lc + 0x134))->f[1] += D_0017A9B8 * -14.6999989f * 0.5f * dt * dt;
        GetCollisionDB(finder, gcGlobalVar.col, th, *(void **)(lc + 0x134), *(void **)(lc + 0x138), 0.5f);
        if (SlideCollisionFinder4D(res, *(void **)(lc + 0x138), *(void **)(lc + 0x134), 0.5f, finder, 0, 0.001f) != 0) {
            Vec4 diff;
            Vec4 q;
            float len;

            (*(Vec4 **)(lc + 0x134))->q = res[0].q;
            vu0_sub4(&diff, *(char **)(lc + 0x134), *(char **)(lc + 0x138));
            len = length3(&diff);
            len += len;
            vu0_normalize3(&diff, &diff);
            vu0_cross(&rot, &diff, YUnitVector);
            SetQuaternionByAxisRotateVWithNoRegularize(&q, (int)(len * 32768.0f / 3.14159262f), &rot);
            vu0_quatMul(*(char **)(lc + 0x13C), &q, *(char **)(lc + 0x13C));
            up.q = rot.q;
            spin = len * gcGlobalVar.rate;
        } else {
            SetQuaternionByAxisRotateVWithNoRegularize(&rot, (int)(spin * gcGlobalVar.dt * 32768.0f / 3.14159262f),
                                                      &up);
            vu0_quatMul(*(char **)(lc + 0x13C), &rot, *(char **)(lc + 0x13C));
        }
        vu0_normalize4(*(char **)(lc + 0x13C));
        charrootdyn_getvelocity(lc + 0x30, *(void **)(lc + 0x134), *(void **)(lc + 0x138), gcGlobalVar.rate);
        UpdateLayoutClassSimpleGeometry(lc, gcGlobalVar.rate);
        iosTransMatrixF(*(void **)(lc + 0x158), *(void **)(lc + 0x158), 0.0f, 0.5f, 0.0f);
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
    char *lc = GetLayoutClass(th);
    float *plane;

    UpdateLayoutClassParentSimpleGeometry(lc);
    InitCollisionFinder(finder, *th, 0x80);
    geo = lc + 0xC0;
    GetCollisionDB(finder, gcGlobalVar.col, th, *(void **)(lc + 0x134), *(void **)(lc + 0x134), 1.6499999f);
    memset(&vel, 0, 16);
    plane = GetGeometryPointerSurfacePlane(geo);
    memset(&arm, 0, 16);
    vu0_scale3(&tmp, plane, 1.1f);
    vu0_add3(&pos, *(void **)(lc + 0x134), &tmp);
    for (;;) {
        float dt;
        float s;

        prev.q = pos.q;
        dt = gcGlobalVar.dt;
        UpdateLayoutClassPastSimpleGeometry(lc);
        UpdateLayoutClassParentSimpleGeometry(lc);
        UpdateLayoutClassSimpleGeometry(lc, gcGlobalVar.rate);
        vel.f[1] += D_0017A9B8 * -14.6999989f * dt;
        vu0_add3(&pos, &pos, scale3r(&step, &vel, dt));
        pos.f[1] += D_0017A9B8 * -14.6999989f * 0.5f * dt * dt;
        hitPlane = &res[1];
        if (SlideCollisionFinder4D(res, &prev, &pos, 0.2f, finder, 0, 0.001f) != 0) {
            if (hit != 0) {
                float t = -GetPointDistanceFromPlane(hitPlane, &pos) / lenSq(hitPlane);
                t = 1.0f - D_0017A9C0 * 10.0f * t;
                t = (t < 0.0f) ? 0.0f : t;
                vu0_sub3(&diff, &res[0], *(void **)(lc + 0x134));
                vu0_add3(&pos, *(void **)(lc + 0x134), lerpXYZ(&mix, &diff, &arm, t));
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
            void *base = *(void **)(lc + 0x134);

            limitLen(out, &pos, base, &fric, 1.1f);
            vu0_sub3(&arm, &pos, base);
        }
        vu0_sub3(&vel, &pos, &prev);
        vu0_scale3(&vel, &vel, gcGlobalVar.rate);
        if (hit == 0) {
            float f = length3(&vel) * D_0017A9BC;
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
        glVertex3fv(*(void **)(lc + 0x134));
        glEnd();
        iosDlPopLayer();
        glBegin(8);
        glBlendFunc(5, 1);
        glEnd();
        glEnable(3);
        DebugDispRadiusIndicator(&pos, 0, 0.2f);
        memset(&quat, 0, 16);
        quat.f[3] = 1.0f;
        vu0_sub3(&dir, &pos, *(void **)(lc + 0x134));
        vu0_normalize3(&dir, &dir);
        {
            void *axis = GetGeometryPointerSurfacePlane(geo);

            GetQuaternionByAxisDirZY(&quat, &dir, axis);
        }
        rotQuat(&quat, 0x4000, XUnitVector);
        rotQuat(&quat, -0x8000, YUnitVector);
        quatToMatrix(*(void **)(lc + 0x158), *(void **)(lc + 0x134), &quat);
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
