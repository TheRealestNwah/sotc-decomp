/* GAMECORE Source group is_LwsOrientObj .. AI_GetBaseWorkSize (no Original file name known): the path-following
 * AI, its ribbon trails and the death tentacle. Built with -fno-strict-aliasing. */
#include "common.h"
#include "vu0.h"
#include "gamecore/death_tentacle.h"

extern Vec4 YUnitVector;
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern GcGlobal gcGlobalVar;
extern Vec4 ZUnitVector;
extern char *GetLayoutClass(int);
extern Vec4 ZeroPoint;
extern void AI_GetRandomCircleOfsXZ(ActorVec *, float, float);
extern float iosGetRandom(void);
extern void GetGeometryPointerPosition(ActorVec *, char *, int);
extern ActorVec *GetGeometryPointerSurfacePlane(char *);
extern void GetQuaternionFromMatrix(ActorVec *, Mtx *);
extern Vec4 XUnitVector;
extern float iosGetACosfExact(float);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern Vec4 ZeroVector;
extern Vec4 XUnitVectorInv;
extern void *memset(void *, int, unsigned int);
extern void iosSetCameraMatrix(void *, void *, void *, void *);
extern int AI_CalcIntersectionCircleXZ(Vec4 *, Vec4 *, Vec4 *, Vec4 *, float, float);
extern void AI_GetAccelA3XYZ(void *, void *, void *, void *, void *, void *, float);
extern void AI_GetAccelB3XYZ(void *, void *, void *, void *, void *, void *, float);
extern void AI_GetAccelC3XYZ(void *, void *, void *, void *, void *, void *, float);
extern Vec4 ZUnitVectorInv;
extern float AI_GetTimeFromAccelC3(float, float, float, float);
extern void iosGetDRandomVector(void *);
extern Vec4 YUnitVectorInv;
extern int AI_GetSideSignalFromDirLev(void *, void *);
extern void AI_GetNegaVector(void *, void *);
extern int AI_CheckNormZero(void *);
extern void AI_GetPosition3XYZ(void *, void *, void *, void *, void *, void *, float);
extern void AI_GetVelocity3XYZ(void *, void *, void *, void *, void *, float);
extern int AI_UpdateVelocity(void *, float, float);
extern float AI_GetRandomRange(float, float);
extern char *iosgluGetCameraContext(void);
extern void iosCopyMatrix(void *, void *);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void *texSearchMopByName(char *);
extern void *texTransRequest(void *, int, int);
extern void glEnable(int);
extern void glDisable(int);
extern void glBegin(int);
extern void glEnd(void);
extern char *iosGetCurrentDC(void);
extern void glSetReg(int, long);
extern void glBlendFunc(int, int);
extern void glZOffset(float);
extern void glLoadMatrixf(void *);
extern void glNormal3f(float, float, float);
extern void glColor4f(float, float, float, float);
extern void glTexCoord2f(float, float);
extern void glVertex4fv(void *);
extern char UnitMatrix[];
extern Mesh *GetMeshClass(int);
extern void modelResetSurface(int);
extern void gsRegBegin(void);
extern void gsReg(long, long);
extern void gsRegEnd(void);
extern void transMicroCode(int);
extern void meshDisp(void *);
extern void meshFlip(void *);
extern float iosGetCosf(float);
extern void SetQuaternionByCosineAxisRotateVWithNoRegularize(void *, void *, float);
extern void *memcpy(void *, const void *, unsigned int);
extern char rootPtn[];
extern int SCRGetFirstObj(void *);
extern void scrRun(void);
extern void *iosMallocAlign(void *, int, int);
extern int meshCreate(void *, int, int, int, int);
extern int isysGetThisSubThread(void);
extern float AI_GetInterRatio(float, float, float, float, float);
extern void *createScriptObj(void *, int, void *, int, int, int, int, int);
extern void setScriptObjArgument(void *, void *);
extern void SetScriptObjDeleteCallBackFunc(void *, void *, void *);
extern void scrRunM(int);
extern unsigned int iosGetMallocRootPtnRemainSize(void);
extern void GAMEUTIL_set_custom_boss_interest_position(void *);
extern int effectGetDamageWork(void **);
extern void GAMEUTIL_set_auto_get_flag_boss_interest_position(int);
extern void meshObjectFree(void *object);
extern int isysJumpSubThread();

static void func_00046AD0(char *o, char *w);
static void func_0004AFD8(void *unused, MeshSet *set);
static int func_0004B048(int a, int b, int c, int d);
static void func_0004B090(void *arg);
static void T_0004B0B0(void);
static void func_0004B128(BossWork *w);

#define VU_SET_IDENTITY(p) __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(p) : "memory")
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define COPY(d, s) (*(s128 *)(d) = *(s128 *)(s))
#define Q(p, o) (*(s128 *)((char *)(p) + (o)))
#define VADD3(out, a, b) __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n" \
                         "lqc2 vf6, 0x0(%2)\n" \
                         "vadd.xyz vf5, vf5, vf6\n" \
                         "sqc2 vf5, 0x0(%0)\n" \
                         : : "r"(out), "r"(a), "r"(b) : "memory")
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define cell(id, row, col) ((char *)((col) * 0x40 + (int)GetMeshClass(id)->tbl[GetMeshClass(id)->cur]) + (row) * ((GetMeshClass(id)->cols << 6) + 0x10))
#define PTS(p, o) (*(Vec4 **)((char *)(p) + (o)))
#define FABS(x) ((x) < 0.0f ? -(x) : (x))
#define VSUB4(d, a, b)                                  \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"          \
                         "lqc2 vf6, 0x0(%2)\n"          \
                         "vsub.xyzw vf7, vf5, vf6\n"    \
                         "sqc2 vf7, 0x0(%0)\n"          \
                         : : "r"(d), "r"(a), "r"(b) : "memory")
#define VADD4(d, a, b)                                  \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"          \
                         "lqc2 vf6, 0x0(%2)\n"          \
                         "vadd.xyzw vf7, vf5, vf6\n"    \
                         "sqc2 vf7, 0x0(%0)\n"          \
                         : : "r"(d), "r"(a), "r"(b) : "memory")
#define VADD3_49FF8(d, b)                                     \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"          \
                         "lqc2 vf6, 0x0(%1)\n"          \
                         "vadd.xyz vf5, vf5, vf6\n"     \
                         "sqc2 vf5, 0x0(%0)\n"          \
                         : : "r"(d), "r"(b) : "memory")
#define VNORMALIZE3(v)                                  \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"          \
                         "vmul.xyz vf7, vf5, vf5\n"     \
                         "vmulax.w ACC, vf0, vf7x\n"    \
                         "vmadday.w ACC, vf0, vf7y\n"   \
                         "vmaddz.w vf7, vf0, vf7z\n"    \
                         "vrsqrt Q, vf0w, vf7w\n"       \
                         "vwaitq\n"                     \
                         "vmulq.xyz vf5, vf5, Q\n"      \
                         "sqc2 vf5, 0x0(%0)\n"          \
                         : : "r"(v) : "memory")
#define VSCALE4(v, si)                                  \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"          \
                         "qmtc2.ni %1, vf6\n"           \
                         "vmulx.xyzw vf5, vf5, vf6x\n"  \
                         "sqc2 vf5, 0x0(%0)\n"          \
                         : : "r"(v), "r"(si) : "memory")
#define ROW_SIZE ((GetMeshClass(a1)->cols << 6) + 0x10)

int is_LwsOrientObj(void *arg0)
{
    return (*(unsigned char *)((char *)(arg0) + 8)) == 0x16;
}

static inline void initTrack(Track *t)
{
    VU_SET_IDENTITY(&t->points[0]);
    VU_SET_IDENTITY(&t->points[1]);
    VU_SET_IDENTITY(&t->points[2]);
    VU_SET_IDENTITY(&t->points[3]);
    VU_SET_IDENTITY(&t->points[4]);
    VU_SET_IDENTITY(&t->points[5]);
    VU_SET_IDENTITY(&t->points[6]);
    VU_SET_IDENTITY(&t->points[7]);
    VU_SET_IDENTITY(&t->points[8]);
    VU_SET_IDENTITY(&t->points[9]);
    t->count = 0;
    t->rate = 1.0f / 29.97f;
}

/* Clears the three tracks and the three vectors after them. */
static void func_00044BD0(TrackSet *set)
{
    initTrack(&set->tracks[0]);
    initTrack(&set->tracks[1]);
    initTrack(&set->tracks[2]);
    VU_SET_IDENTITY(&set->unknown220);
    VU_SET_IDENTITY(&set->unknown230);
    VU_SET_IDENTITY(&set->unknown210);
    set->unknown240 = 0;
    set->unknown244 = 0;
}

static inline void rotate(void *v0_, void *in, void *q)
{
    register void *v __asm__("$3") = v0_;
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(in), "r"(q));
}

static inline void normalize(void *v, void *in)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(in), "r"(v) : "memory");
}

static inline void qmul(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)
"
                         "lqc2 vf12, 0x0(%2)
"
                         "vmul.xyzw vf13, vf11, vf12
"
                         "vaddy.x vf13, vf13, vf13y
"
                         "vaddz.x vf13, vf13, vf13z
"
                         "vsubx.w vf13, vf13, vf13x
"
                         "vmulw.xyz vf14, vf12, vf11w
"
                         "vmulw.xyz vf15, vf11, vf12w
"
                         "vopmula.xyz ACC, vf12, vf11
"
                         "vopmsub.xyz vf16, vf11, vf12
"
                         "vadd.xyz vf13, vf14, vf15
"
                         "vadd.xyz vf13, vf13, vf16
"
                         "sqc2 vf13, 0x0(%0)
"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void qconj(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)
"
                         "vsubw.x vf5, vf0, vf0w
"
                         "vmulx.xyz vf11, vf11, vf5x
"
                         "sqc2 vf11, 0x0(%0)
"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void vadd3(void *out, void *a, void *b0)
{
    register void *b __asm__("$2") = b0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vadd.xyz vf5, vf5, vf6
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vdist(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void place(char *o, char *dir, char *base, char *out, char *offs)
{
    Vec4 n;
    Vec4 off;
    Vec4 axis;
    Vec4 q;
    Vec4 qi;
    float f;
    Vec4 *ap;

    normalize(&n, dir);
    f = F(o, 0xC0);
    if (f < 0.0f) {
        if (-0.5f < f)
            ap = &XUnitVector;
        else
            ap = &YUnitVector;
    } else if (f < 0.5f)
        ap = &XUnitVector;
    else
        ap = &YUnitVector;
    { register s128 t __asm__("$3") = ap->q; axis.q = t; } __asm__ __volatile__("");
    GetDifferencialQuaternionWithNoRegularize(&q, &n, o + 0xC0, &axis);
    qmul(&q, &q, o + 0xA0);
    qconj(&qi, &q);
    rotate(&off, offs, &q);
    vadd3(out, base, &off);
    F(out, 0xC) = 1.0f;
}

/* Places two points (axis from the direction at 0xC0, differential quaternion, rotated offset plus base), then
 * takes their distance. The rotate asm has no "memory" clobber, so sp+N is recomputed, and the empty volatile asm after
 * the axis copy keeps the sq out of the jal delay slot. The pinned temps give the Original's registers. */
static void func_00044D08(char *o, char *w)
{
    place(o, w + 0x90, w + 0x80, w + 0x220, w + 0x130);
    place(o, w + 0x90, w + 0x90, w + 0x230, w + 0x140);
    F(w, 0x244) = vdist(w + 0x220, w + 0x210);
}

static inline void rotate_450B8(void *v, void *in, void *q)
{
    register void *axis asm("$4") = in;
    register void *quat asm("$5") = q;
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(axis), "r"(quat) : "memory");
}

static inline void normalize_450B8(void *v)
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

static inline float vlen(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

/* State 5 tests the distance to the layout position and the direction relative to the rotated Z axis.
 * State 7 tests speed and distance, and state 9 waits for the group. */
static void func_000450B8(char *o)
{

    switch (I(o, 0x38)) {
    case 1:
        if (F(o, 0x48) >= F(o, 0x44))
            I(o, 0x38) = 2;
        break;
    case 2:
        if (F(o, 0x48) >= F(o, 0x44))
            I(o, 0x38) = 3;
        break;
    case 3:
        if (F(o, 0x48) >= F(o, 0x44))
            I(o, 0x38) = 4;
        break;
    case 4:
        if (F(o, 0x44) <= F(o, 0x48) + gcGlobalVar.dt * F(o, 0x350))
            I(o, 0x38) = 5;
        break;
    case 5: {
        Vec4 pos;
        Vec4 fwd;
        Vec4 dir;
        char *lc;
        Vec4 *fp;
        lc = GetLayoutClass(I(o, 8));
        if (vu0_distSq(*(void **)(lc + 0x134), o + 0x180) < 9.0f) {
            fp = &fwd;
            lc = GetLayoutClass(I(o, 8));
            {
                s128 *pp = *(s128 **)(lc + 0x134);
                pos.q = *pp;
                rotate_450B8(fp, &ZUnitVector, *(void **)(lc + 0x13C));
            }
            __asm__ __volatile__("" : "+r"(fp));
            dir.q = *(s128 *)(o + 0x190);
            normalize_450B8(&dir);
            {
                register Vec4 *f2 asm("$4") = &fwd;
                __asm__("" : "+r"(f2));
                fp = f2;
            }
            if (-0.98480770f < vu0_dot3(&dir, fp))
                I(o, 0x38) = 6;
            else if (dir.f[1] < -0.70710665f)
                I(o, 0x38) = 6;
            else
                I(o, 0x38) = 7;
        }
        break;
    }
    case 6:
        if (F(o, 0x48) >= F(o, 0x44))
            I(o, 0x38) = 7;
        break;
    case 7: {
        char *w;
        char *p180;
        char *p190;
        char *p160;
        float pa, pb, qa, qb;
        int hit;

        w = o + 0x100;
        p180 = o + 0x180;
        p190 = o + 0x190;
        p160 = o + 0x160;
        pb = F(w, 0xA4);
        pa = F(w, 0xA0);
        qa = vdist(p180, p160);
        qb = vlen(p190);
        hit = 1;
        if (!(qa <= qb * (gcGlobalVar.dt * F(o, 0x350))) && !(pa < pb))
            hit = 0;
        if (hit)
            I(o, 0x38) = 8;
        break;
    }
    case 8:
        if (!(I(o, 0x340) < I(o, 0x84)))
            I(o, 0x38) = 9;
        break;
    case 9: {
        char *p;
        int all;

        if (F(o, 0x48) >= F(o, 0x44))
            I(o, 0x4C) = 1;
        all = 1;
        for (p = *(char **)(*(char **)(o + 4) + 0x54); p != 0; p = *(char **)(p + 0x380))
            if (I(p, 0x4C) == 0)
                all = 0;
        if (all)
            I(o, 0x38) = 10;
        break;
    }
    case 10:
        break;
    }
}

static inline void setMatrix(Mtx *m, ActorVec *x, ActorVec *y, ActorVec *z, ActorVec *t)
{
    COPY(&m->r[0], x);
    COPY(&m->r[1], y);
    COPY(&m->r[2], z);
    COPY(&m->r[3], t);
}

static inline void randomDir(ActorVec *d)
{
    d->x = 2.0f * iosGetRandom() - 1.0f;
    d->y = 2.0f * iosGetRandom() - 1.0f;
    d->z = 2.0f * iosGetRandom() - 1.0f;
    d->w = 0.0f;
    normalize_450B8(d);
}

static inline void randomSpot(ActorVec *pos, ActorVec *org)
{
    ActorVec v = { -10.0f, 0.0f, 0.0f, 0.0f };

    AI_GetRandomCircleOfsXZ(&v, 10.0f, 15.0f);
    vu0_add3(pos, org, &v);
}

static inline void lookQuat(ActorVec *q, ActorVec *from, ActorVec *at, ActorVec *up)
{
    Mtx m;
    ActorVec x, y, z;

    COPY(&y, up);
    vu0_sub3(&z, from, at);
    normalize_450B8(&z);
    vu0_cross(&x, &y, &z);
    normalize_450B8(&x);
    vu0_cross(&z, &x, &y);
    x.w = 0.0f;
    y.w = 0.0f;
    z.w = 0.0f;
    setMatrix(&m, &x, &y, &z, (ActorVec *)&ZeroPoint);
    GetQuaternionFromMatrix(q, &m);
}

/* Starts a path actor at a spot next to its source, or at a random one when there is no geometry, and turns it
 * to look at the source. */
static void func_00045458(Actor *o, Src *src, int n)
{
    *(s128 *)&o->org = *(s128 *)&o->top = *(s128 *)&src->pos;
    o->x8C = 1;
    o->x98 = 0;
    o->top.y += 10.0f;
    o->x9C = 0;
    o->x94 = 0;
    o->x90 = 0;
    o->x88 = 0;
    if (src->count > 0) {
        int i = n % src->count;

        GetGeometryPointerPosition(&o->pos, src->geo + i * 0x40, 0x10);
        COPY(&o->up, GetGeometryPointerSurfacePlane(src->geo + i * 0x40));
    } else {
        randomSpot(&o->pos, &o->org);
        randomDir(&o->up);
    }
    lookQuat(&o->quat, &o->pos, &o->top, &o->up);
}

static inline void quatRotA(Vec4 *out0, Vec4 *quat0, Vec4 *vec0)
{
    register Vec4 *out __asm__("$2") = out0;
    Vec4 *vec = vec0;
    register Vec4 *quat __asm__("$3") = quat0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(vec), "r"(quat) : "memory");
}

static inline void quatRotB(Vec4 *out, Vec4 *quat0, Vec4 *vec)
{
    register Vec4 *quat __asm__("$2") = quat0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(vec), "r"(quat) : "memory");
}

/* Builds the rotation that turns the direction at 0xC0 toward the target at 0xE0 (seen from 0xB0), writes the
 * halfway point of the rotated arc to out and the unit direction to the target to dir. The empty asm on half and acs
 * stops gcc keeping 0.5f in $f20 across the acos call. */
static void func_000456D8(char *o, Vec4 *out0, Vec4 *dir)
{
    register Vec4 *out __asm__("$16") = out0;
    Vec4 q;
    Vec4 d;
    Vec4 axis;
    Vec4 dq;
    Vec4 iq;
    float len;
    float dot;
    float half;
    float acs;
    Vec4 *pos = (Vec4 *)(o + 0xB0);
    register Vec4 *fwd __asm__("$18");
    register Vec4 *ax __asm__("$17");

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(&d), "r"(o + 0xE0), "r"(pos) : "memory");
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(&d) : "$2");
    vu0_normalize3(&d, &d);
    fwd = (Vec4 *)(o + 0xC0);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(&d), "r"(fwd) : "$2");
    if (dot < 0.0f ? -0.999f < dot : dot < 0.999f) {
        ax = &axis;
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                             "lqc2 vf6, 0x0(%2)
"
                             "vopmula.xyz ACC, vf5, vf6
"
                             "vopmsub.xyz vf7, vf6, vf5
"
                             "vsub.w vf7, vf7, vf7
"
                             "sqc2 vf7, 0x0(%0)
"
                             : : "r"(ax), "r"(&d), "r"(fwd) : "memory");
        vu0_normalize3(ax, ax);
    } else {
        GetDifferencialQuaternionWithNoRegularize(&dq, &YUnitVector, &d, &XUnitVector);
        __asm__ __volatile__("lqc2 vf11, 0x0(%1)
"
                             "vsubw.x vf5, vf0, vf0w
"
                             "vmulx.xyz vf11, vf11, vf5x
"
                             "sqc2 vf11, 0x0(%0)
"
                             : : "r"(&iq), "r"(&dq) : "memory");
        axis.q = *(s128 *)&ZUnitVector;
        ax = &axis;
        quatRotA(ax, &iq, ax);
    }
    acs = iosGetACosfExact(dot);
    half = 0.5f;
    {
        float ang = acs * half * 32768.0f;
        __asm__("" : "+f"(half), "+f"(acs));
        SetQuaternionByAxisRotateVWithNoRegularize(&q, (int)(ang / 3.14159251f), ax);
    }
    quatRotB(out, &q, fwd);
    {
        float h = len * 0.5f;

        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "qmtc2.ni %1, vf6\n"
                             "vmulx.xyzw vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(out), "r"(h) : "memory");
    }
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%0)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
    dir->q = d.q;
}

static inline void matInverse(float *dst, float *src)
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
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline float vlen_45A20(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2", "memory");
    return d;
}

static inline float vdot(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* Builds a frame from the direction to the target, finds where the circle of radius r around the start is
 * tangent to the target, and fills the acceleration work area at w. The $s1/$s0 pins with an empty asm between them
 * compute w+0x20 first; the $t1 pin sets up the C3 call's sixth argument first. */
static float func_00045A20(char *o, char *w, Vec4 *tgt, float r, float spd)
{
    Vec4 dn;
    Vec4 z;
    Vec4 y;
    Vec4 x;
    Vec4 c;
    Vec4 p1;
    Vec4 d;
    Vec4 p2;
    float cam[16] __attribute__((aligned(16)));
    float inv[16] __attribute__((aligned(16)));
    Vec4 pos;
    Vec4 u;
    char *base;
    float len;
    float a;
    float t;

    memset(&pos, 0, 16);
    pos.f[3] = 1.0f;
    base = o + 0x320;
    vu0_sub3(&d, tgt, base);
    d.f[3] = 1.0f;
    len = vlen_45A20(&d);
    vu0_scale4(&dn, &d, 1.0f / len);
    vu0_normalize3(&z, o + 0x330);
    vu0_cross(&y, &z, &dn);
    vu0_normalize3(&y, &y);
    vu0_cross(&x, &y, &z);
    x.f[3] = 0.0f;
    y.f[3] = 0.0f;
    z.f[3] = 0.0f;
    iosSetCameraMatrix(cam, &pos, &z, &y);
    matInverse(inv, cam);
    if (len < r + r)
        r = len * 0.5f;
    vu0_scale4(&c, &x, r);
    vu0_add3(&c, base, &c);
    vu0_sub3(&d, tgt, &c);
    vu0_apply(&d, cam, &d);
    d.f[1] = 0.0f;
    len = vlen_45A20(&d);
    if (AI_CalcIntersectionCircleXZ(&p1, &p2, &ZeroPoint, &d, r, fsqrt(len * len - r * r)) > 0) {
        vu0_apply(w + 0x60, inv, &p1);
        vu0_add3(w + 0x60, w + 0x60, &c);
        vu0_sub3(w + 0x40, tgt, w + 0x60);
        vu0_scale4(w + 0x40, w + 0x40, spd / vlen_45A20(w + 0x40));
    }
    vu0_normalize3(&u, &p1);
    a = iosGetACosfExact(vdot(&XUnitVectorInv, &u));
    if (u.f[2] < 0.0f)
        a = 6.2831852f - a;
    vu0_scale4(w + 0x30, o + 0x330, F(o, 0x354) / F(o, 0x350));
    Q(w, 0x50) = *(s128 *)base;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(w + 0x70) : "memory");
    t = r * a / spd;
    F(w, 0xA0) = t;
    F(w, 0xA4) = gcGlobalVar.dt * F(o, 0x350);
    if (t < gcGlobalVar.dt * F(o, 0x350))
        F(w, 0xA0) = gcGlobalVar.dt * F(o, 0x350);
    {
    register char *p20 __asm__("$17") = w + 0x20;
    register char *p50 __asm__("$16");
    __asm__ __volatile__("" : : "r"(p20));
    p50 = w + 0x50;
    {
    register char *a5 __asm__("$9") = w + 0x70;
    AI_GetAccelC3XYZ(p20, w + 0x30, w + 0x40, p50, w + 0x60, a5, F(w, 0xA0));
    }
    AI_GetAccelA3XYZ(w, w + 0x30, p50, w + 0x60, w + 0x70, p20, F(w, 0xA0));
    AI_GetAccelB3XYZ(w + 0x10, w + 0x30, w + 0x40, p50, w + 0x60, p20, F(w, 0xA0));
    }
    return F(w, 0xA0);
}

static inline void rotate_45F40(void *v, void *q)
{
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(q) : "memory");
}

static inline void rotate_nm(void *v, void *q)
{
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(q) );
}

static inline float getTime(void *p1, void *p0, void *v0, void *v1, float acc)
{
    Vec4 n1;
    Vec4 n2;
    Vec4 tmp;
    float len;
    float a;
    float b;

    vu0_sub4(&tmp, p1, p0);
    len = vlen_45A20(&tmp);
    normalize_450B8(&tmp);
    vu0_normalize3(&n1, v0);
    vu0_normalize3(&n2, v1);
    a = vlen_45A20(v0) * vdot(&n1, &tmp);
    b = vlen_45A20(v1) * vdot(&n2, &tmp);
    return AI_GetTimeFromAccelC3(a, b, len, acc);
}

static inline void vblend(void *out, void *b, int k)
{
    __asm__ __volatile__("qmtc2.ni %2, vf7\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(b), "r"(k) : "memory");
}

static inline void vzero(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

/* Path-follow state init: scales the heading by o+0x354 / o+0x350, draws two random unit vectors, sets the
 * point w+0x60 and the follow vector w+0x40 (blended 0.8/0.2), and sets up the accelerations. The blend factor's bits
 * are pinned to $t0 and the 0.1 store to $f1. */
static void func_00045F40(char *o, char *w)
{
    Vec4 a;
    Vec4 b;
    float two;
    float t;

    two = 2.0f;
    vu0_scale4(w + 0x30, w + 0x90, F(o, 0x354) / F(o, 0x350));
    *(s128 *)(w + 0x50) = *(s128 *)(w + 0x80);
    iosGetDRandomVector(&a);
    iosGetDRandomVector(&b);
    a.f[1] = 0.0f;
    normalize_450B8(&a);
    normalize_450B8(&b);
    vu0_scale4(&b, &b, 0.19999999f);
    vu0_add4(w + 0x60, o + 0xE0, &b);
    vu0_sub3(w + 0x40, w + 0x60, o + 0xB0);
    F(w, 0x44) = 0.0f;
    normalize_450B8(w + 0x40);
    {
    register int sb __asm__("$8");
    float k = 0.79999997f;
    __asm__("mfc1 %0, %1" : "=r"(sb) : "f"(k));
    vblend(w + 0x40, &a, sb);
    }
    { register float c __asm__("$f1") = 0.1f; F(w, 0x44) = c; }
    vu0_scale4(w + 0x40, w + 0x40, two / vlen_45A20(w + 0x40));
    vzero(w + 0x70);
    t = F(o, 0x44);
    F(w, 0xA0) = t;
    F(w, 0xA4) = gcGlobalVar.dt * F(o, 0x350);
    if (t < gcGlobalVar.dt * F(o, 0x350))
        F(w, 0xA0) = gcGlobalVar.dt * F(o, 0x350);
    {
    register char *a5 __asm__("$9") = w + 0x70;
    AI_GetAccelC3XYZ(w + 0x20, w + 0x30, w + 0x40, w + 0x50, w + 0x60, a5, F(w, 0xA0));
    }
    AI_GetAccelA3XYZ(w, w + 0x30, w + 0x50, w + 0x60, w + 0x70, w + 0x20, F(w, 0xA0));
    AI_GetAccelB3XYZ(w + 0x10, w + 0x30, w + 0x40, w + 0x50, w + 0x60, w + 0x20, F(w, 0xA0));
}

static inline void lerp(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline float vdist_461E8(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

static inline s128 *layoutPos(char *obj)
{
    return *(s128 **)(GetLayoutClass(*(int *)(obj + 8)) + 0x134);
}

/* The $t1 pin sets up AI_GetAccelC3XYZ's sixth argument first, o is pinned to $s3, new_var breaks the w+0x40
 * CSE and the do/while (0) fixes a store order. Reading the first layout position through an inline helper and a.f[1]
 * through a pointer give the Original's copy order. */
static void func_000461E8(char *o_in, char *w)
{
    register char *o __asm__("$19") = o_in;
    Vec4 dir;
    int new_var;
    Vec4 t;
    Vec4 a;
    Vec4 b;
    float sp = F(o, 0x358);
    float len;
    float d;
    float f;
    float lo;
    s128 *pd;
    register char *p70 __asm__("$22");

    *(s128 *)(w + 0x50) = *(s128 *)(w + 0x80);
    ((Vec4 *)(w + 0x60))->q = *layoutPos(o);
    vu0_scale4(w + 0x30, w + 0x90, F(o, 0x354) / F(o, 0x350));
    vu0_sub4(&dir, w + 0x60, w + 0x50);
    normalize_450B8(&dir);
    lerp(w + 0x40, &dir, o + 0xF0, 0.7f);
    normalize_450B8(w + 0x40);
    vu0_scale4(w + 0x40, w + 0x40, sp);
    len = vlen_45A20(o + 0x60);
    if (len > 0.0f)
        vu0_scale4(&t, o + 0x60, 1.0f / len);
    d = vdot(&t, &dir);
    if (d > 0.0f)
        sp += len * d;
    p70 = w + 0x70;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(p70) : "memory");
    d = vdist_461E8(w + 0x50, w + 0x60);
    lo = 150.0f;
    pd = (s128 *)(o + 0xD0);
    F(w, 0xA0) = d / sp;
    do {
        new_var = 0x40;
        a.q = **(s128 **)(GetLayoutClass(*(int *)(o + 8)) + 0x134);
        b.q = *pd;
        b.f[1] = 0.0f;
        a.f[1] = 0.0f;
        d = vdist_461E8(&a, &b);
        if (d <= lo)
            f = 1.0f;
        else if (d >= 200.0f) {
            float *af = a.f;
            f = af[1];
        }
        else
            f = 1.0f - (d - lo) / 50.0f;
        F(w, 0xA0) *= f;
        F(w, 0xA4) = gcGlobalVar.dt * F(o, 0x350);
        if (F(w, 0xA0) < gcGlobalVar.dt * F(o, 0x350))
            F(w, 0xA0) = gcGlobalVar.dt * F(o, 0x350);
        {
        register char *a5 __asm__("$9") = p70;
        AI_GetAccelC3XYZ(w + 0x20, w + 0x30, w + new_var, w + 0x50, w + 0x60, a5, F(w, 0xA0));
        }
        AI_GetAccelA3XYZ(w, w + 0x30, w + 0x50, w + 0x60, p70, w + 0x20, F(w, 0xA0));
        AI_GetAccelB3XYZ(w + 0x10, w + 0x30, w + new_var, w + 0x50, w + 0x60, w + 0x20, F(w, 0xA0));
    } while (0);
}

static inline void rotateTo(void *out, void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(q));
}

static inline float getTime_46580(void *p0, void *v0, void *p1, void *v1, float acc)
{
    Vec4 n1;
    Vec4 n2;
    Vec4 tmp;
    float len;
    float a;
    float b;

    vu0_sub4(&tmp, p1, p0);
    len = vlen_45A20(&tmp);
    normalize_450B8(&tmp);
    vu0_normalize3(&n1, v0);
    vu0_normalize3(&n2, v1);
    a = vlen_45A20(v0) * vdot(&n1, &tmp);
    b = vlen_45A20(v1) * vdot(&n2, &tmp);
    return AI_GetTimeFromAccelC3(a, b, len, acc);
}

/* Starts a path that swings past the target at o+0x180: turns away from it to the side it isn't on, steps the
 * position, sets the start and end speeds, and gets the travel time and accelerations. */
static void func_00046580(char *o, char *w)
{
    Vec4 pos;
    Vec4 dir;
    Vec4 step;
    Vec4 vel;
    Vec4 side;
    Vec4 to;
    char *lc;
    Vec4 *pd = &dir;
    float dist = 2.0f;
    float d;
    float t;
    float lim;

    lc = GetLayoutClass(*(int *)(o + 8));
    pos.q = **(s128 **)(lc + 0x134);
    {
        Vec4 *z = &ZUnitVector;

        __asm__("" : "+r"(z));
        rotateTo(pd, z, *(void **)(lc + 0x13C));
    }
    normalize_450B8(&dir);
    vu0_sub3(&to, o + 0x180, &pos);
    normalize_450B8(&to);
    if ((float)AI_GetSideSignalFromDirLev(&dir, &to) > 0.0f)
        vu0_cross(&side, &YUnitVectorInv, &dir);
    else
        vu0_cross(&side, &YUnitVector, &dir);
    normalize_450B8(&side);
    d = vdot(&dir, &to);
    if (d >= 0.0f) {
        AI_GetNegaVector(&side, &side);
        d = -d;
    }
    lerp(&step, &dir, &side, d * 0.3f + 0.8f);
    normalize_450B8(&step);
    vu0_scale4(&step, &step, dist);
    vu0_add4(&pos, &pos, &step);
    vu0_scale4(&vel, &side, -F(o, 0x358));
    vu0_scale4(w + 0x30, w + 0x90, F(o, 0x354) / F(o, 0x350));
    *(s128 *)(w + 0x50) = *(s128 *)(w + 0x80);
    *(s128 *)(w + 0x40) = vel.q;
    *(s128 *)(w + 0x60) = pos.q;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(w + 0x70) : "memory");
    t = getTime_46580(w + 0x80, w + 0x30, w + 0x60, w + 0x40, F(o, 0x358));
    F(w, 0xA0) = t;
    F(w, 0xA4) = gcGlobalVar.dt * F(o, 0x350);
    lim = 18.8495541f / F(o, 0x358);
    if (lim < t)
        F(w, 0xA0) = lim;
    if (F(w, 0xA0) < gcGlobalVar.dt * F(o, 0x350))
        F(w, 0xA0) = gcGlobalVar.dt * F(o, 0x350);
    {
        register char *a5 __asm__("$9") = w + 0x70;

        AI_GetAccelC3XYZ(w + 0x20, w + 0x30, w + 0x40, w + 0x50, w + 0x60, a5, F(w, 0xA0));
    }
    AI_GetAccelA3XYZ(w, w + 0x30, w + 0x50, w + 0x60, w + 0x70, w + 0x20, F(w, 0xA0));
    AI_GetAccelB3XYZ(w + 0x10, w + 0x30, w + 0x40, w + 0x50, w + 0x60, w + 0x20, F(w, 0xA0));
}

static const Vec4F sLayoutOffset = {{ -0.02f, 0.1f, 0.0f, 0.0f }};

/* Path-follow init: rotates an offset and ZUnitVectorInv by the layout's quaternion, builds the two control
 * points, gets and clamps the travel time and sets up the accelerations. Register tricks: rotate without the "memory"
 * clobber, the barrier before the lc+0x134 load, the pins, and getTime's argument order (p0, v0, p1, v1). */
static void func_00046AD0(char *o, char *w)
{
    Vec4 pos;
    Vec4 dir;
    Vec4 *pd = &dir;
    register Vec4 *pp __asm__("$17") = &pos;
    char *lc = GetLayoutClass(*(int *)(o + 8));
    Vec4F off = sLayoutOffset;
    float t;
    char *w40;
    float lim;
    void *po = &off;

    __asm__ __volatile__("");
    pos.q = **(s128 **)(lc + 0x134);
    rotate_nm(po, *(void **)(lc + 0x13C));
    { register void *pa __asm__("$4") = &off; VADD3(pp, pp, pa); }
    dir.q = ZUnitVectorInv.q;
    rotate_45F40(pd, *(void **)(lc + 0x13C));
    dir.f[1] = 1.0f;
    normalize_450B8(pd);
    vu0_scale4(w + 0x30, w + 0x90, F(o, 0x354) / F(o, 0x350));
    vu0_scale4(w + 0x40, &dir, F(o, 0x358));
    { register s128 a __asm__("$2") = pos.q;
      *(s128 *)(w + 0x60) = a; }
    *(s128 *)(w + 0x50) = *(s128 *)(w + 0x80);
    w40 = w + 0x40;
    *(s128 *)(w + 0x70) = ZeroVector.q;
    {
        register char *r3 __asm__("$7") = w40;
        t = getTime_46580(w + 0x80, w + 0x30, w + 0x60, r3, F(o, 0x358) + F(o, 0x358));
    }
    F(w, 0xA0) = t;
    F(w, 0xA4) = gcGlobalVar.dt * F(o, 0x350);
    lim = 6.2831852f / F(o, 0x358);
    if (lim < t)
        F(w, 0xA0) = lim;
    if (F(w, 0xA0) < gcGlobalVar.dt * F(o, 0x350))
        F(w, 0xA0) = gcGlobalVar.dt * F(o, 0x350);
    {
    register char *a5 __asm__("$9") = w + 0x70;
    AI_GetAccelC3XYZ(w + 0x20, w + 0x30, w40, w + 0x50, w + 0x60, a5, F(w, 0xA0));
    }
    AI_GetAccelA3XYZ(w, w + 0x30, w + 0x50, w + 0x60, w + 0x70, w + 0x20, F(w, 0xA0));
    AI_GetAccelB3XYZ(w + 0x10, w + 0x30, w + 0x40, w + 0x50, w + 0x60, w + 0x20, F(w, 0xA0));
}

/* Path-follow init like func_00046AD0, with the travel time len / o+0x358. pp is pinned to $s1. */
static void func_00046F48(char *o, char *w)
{
    Vec4 tmp;
    Vec4 dir;
    Vec4 pos;
    Vec4 *pd = &dir;
    register Vec4 *pp __asm__("$17") = &pos;
    char *lc = GetLayoutClass(*(int *)(o + 8));
    Vec4F off = sLayoutOffset;
    float len;
    float a;
    void *po = &off;

    __asm__ __volatile__("");
    pos.q = **(s128 **)(lc + 0x134);
    rotate_nm(po, *(void **)(lc + 0x13C));
    { register void *pa __asm__("$4") = &off; VADD3(pp, pp, pa); }
    dir.q = ZUnitVectorInv.q;
    rotate_45F40(pd, *(void **)(lc + 0x13C));
    dir.f[1] = 1.0f;
    normalize_450B8(pd);
    { register s128 a __asm__("$2") = pos.q;
      *(s128 *)(w + 0x60) = a; }
    *(s128 *)(w + 0x50) = *(s128 *)(w + 0x80);
    vu0_sub4(&tmp, w + 0x60, w + 0x50);
    len = vlen_45A20(&tmp);
    vu0_scale4(&tmp, &tmp, 1.0f / len);
    vu0_scale4(w + 0x40, &tmp, F(o, 0x358));
    *(s128 *)(w + 0x30) = *(s128 *)(w + 0x90);
    *(s128 *)(w + 0x70) = ZeroVector.q;
    a = len / F(o, 0x358);
    F(w, 0xA0) = a;
    F(w, 0xA4) = gcGlobalVar.dt * F(o, 0x350);
    if (a < gcGlobalVar.dt * F(o, 0x350))
        F(w, 0xA0) = gcGlobalVar.dt * F(o, 0x350);
    {
    register char *a5 __asm__("$9") = w + 0x70;
    AI_GetAccelC3XYZ(w + 0x20, w + 0x30, w + 0x40, w + 0x50, w + 0x60, a5, F(w, 0xA0));
    }
    AI_GetAccelA3XYZ(w, w + 0x30, w + 0x50, w + 0x60, w + 0x70, w + 0x20, F(w, 0xA0));
    AI_GetAccelB3XYZ(w + 0x10, w + 0x30, w + 0x40, w + 0x50, w + 0x60, w + 0x20, F(w, 0xA0));
}

/* Path-follow init like func_00046F48, keeping the travel time at dt * o+0x350 or more. pp is pinned to $s1. */
static void func_00047278(char *o, char *w)
{
    Vec4 tmp;
    Vec4 pos;
    Vec4 dir;
    Vec4 *pd = &dir;
    register Vec4 *pp __asm__("$17") = &pos;
    char *lc = GetLayoutClass(*(int *)(o + 8));
    Vec4F off = sLayoutOffset;
    float len;
    void *po = &off;

    __asm__ __volatile__("");
    pos.q = **(s128 **)(lc + 0x134);
    rotate_nm(po, *(void **)(lc + 0x13C));
    { register void *pa __asm__("$4") = &off; VADD3(pp, pp, pa); }
    dir.q = ZUnitVectorInv.q;
    rotate_45F40(pd, *(void **)(lc + 0x13C));
    dir.f[1] = 1.0f;
    normalize_450B8(pd);
    { register s128 a __asm__("$2") = pos.q;
      *(s128 *)(w + 0x60) = a; }
    vu0_sub4(&tmp, w + 0x60, w + 0x50);
    len = vlen_45A20(&tmp);
    vu0_scale4(&tmp, &tmp, 1.0f / len);
    vu0_scale4(w + 0x40, &tmp, F(o, 0x358));
    *(s128 *)(w + 0x30) = *(s128 *)(w + 0x90);
    if (F(w, 0xA0) < gcGlobalVar.dt * F(o, 0x350))
        F(w, 0xA0) = gcGlobalVar.dt * F(o, 0x350);
    {
    register char *a5 __asm__("$9") = w + 0x70;
    AI_GetAccelC3XYZ(w + 0x20, w + 0x30, w + 0x40, w + 0x50, w + 0x60, a5, F(w, 0xA0));
    }
    AI_GetAccelA3XYZ(w, w + 0x30, w + 0x50, w + 0x60, w + 0x70, w + 0x20, F(w, 0xA0));
    AI_GetAccelB3XYZ(w + 0x10, w + 0x30, w + 0x40, w + 0x50, w + 0x60, w + 0x20, F(w, 0xA0));
}

inline static void vadd4(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vadd.xyzw vf7, vf5, vf6
"
                         "sqc2 vf7, 0x0(%0)
"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

inline static void vzero_47570(void *v)
{
__asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v) : "memory");
}

inline static void vscale4_nm(void *out, void *v, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "qmtc2.ni %2, vf6
"
                         "vmulx.xyzw vf5, vf5, vf6x
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(out), "r"(v), "r"(s));
}

/* Path-follow state entry: when o+0x38 changes, resets the per-state fields and sets up the new state. Two
 * function-level Vec4 slots are shared by states 1 and 4; b is a plain s128 so its address isn't CSE'd across calls. */
static void func_00047570(char *o)
{
  Vec4 a;
  s128 b;
  if ((*((int *) (((char *) o) + 0x38))) == (*((int *) (((char *) o) + 0x3C))))
  {
    return;
  }
  *((int *) (((char *) o) + 0x48)) = 0;
  switch (*((int *) (((char *) o) + 0x38)))
  {
    case 1:
    {
      char *w;
      float t;
      s128 *src;
      s128 *dst;
      int i;
      float h;
      *((int *) (((char *) o) + 0x98)) = 0;
      *((int *) (((char *) o) + 0x8C)) = 1;
      *((int *) (((char *) o) + 0x9C)) = 0;
      *((int *) (((char *) o) + 0x94)) = 0;
      *((int *) (((char *) o) + 0x90)) = 0;
      *((int *) (((char *) o) + 0x88)) = 0;
      w = o + 0x100;
      func_00044BD0(w);
      *((int *) (((char *) o) + 0x4C)) = 0;
      *((int *) (((char *) o) + 0x80)) = 2;
      *((float *) (((char *) o) + 0x354)) = (*((float *) (((char *) o) + 0x350)) = 0.1f);
      *((float *) (((char *) o) + 0x44)) = 5.0f;
      a.q = *((s128 *) (((char *) o) + 0xC0));
      *((float *) (((char *) o) + 0x358)) = 0.0f;
      *((float *) (((char *) o) + 0x35C)) = 0.0f;
      *((float *) (((char *) o) + 0x360)) = 0.0f;
      src = *((s128 **) (o + 0x70));
      dst = *((s128 **) (o + 0x74));
      vu0_scale4(&a, &a, -(*((float *) (((char *) o) + 0x7C))));
      h = 0.5f;
      *src = *((s128 *) (((char *) o) + 0xB0));
      ((float *) src)[3] = h;
      i = 1;
      goto check;
      loop:
    vadd4(src, src - 1, &a);

      ((float *) src)[3] = h;
      i++;
      check:
    *(dst++) = *(src++);

      if (i < (*((int *) (((char *) o) + 0x84))))
    {
      goto loop;
    }
      *((s128 *) (((char *) w) + 0x30)) = *((s128 *) (((char *) o) + 0xC0));
      *((s128 *) (((char *) w) + 0x50)) = *((s128 *) (((char *) o) + 0xB0));
      vzero_47570(o + 0x170);
      func_000456D8(o, o + 0x160, &b);
      vu0_scale4(o + 0x140, &b, 2.0f);
      *((s128 *) (((char *) w) + 0x80)) = *((s128 *) (((char *) o) + 0xB0));
      *((s128 *) (((char *) w) + 0x90)) = ZeroVector.q;
      t = *((float *) (((char *) o) + 0x44));
      *((float *) (((char *) w) + 0xA0)) = t;
      *((float *) (((char *) w) + 0xA4)) = gcGlobalVar.dt * (*((float *) (((char *) o) + 0x350)));
      if (t < (gcGlobalVar.dt * (*((float *) (((char *) o) + 0x350)))))
    {
      *((float *) (((char *) w) + 0xA0)) = gcGlobalVar.dt * (*((float *) (((char *) o) + 0x350)));
    }
      {
        register char *a5 __asm__("$9") = o + 0x170;
      AI_GetAccelC3XYZ(o + 0x120, o + 0x130, o + 0x140, o + 0x150, o + 0x160, a5, *((float *) (((char *) w) + 0xA0)));
      }
      AI_GetAccelA3XYZ(w, o + 0x130, o + 0x150, o + 0x160, o + 0x170, o + 0x120, *((float *) (((char *) w) + 0xA0)));
      AI_GetAccelB3XYZ(o + 0x110, o + 0x130, o + 0x140, o + 0x150, o + 0x160, o + 0x120, *((float *) (((char *) w) + 0xA0)));
      *((s128 *) (((char *) o) + 0x310)) = *((s128 *) (((char *) o) + 0x180));
      break;
    }

    case 2:
      *((float *) (((char *) o) + 0x44)) = 5.0f;
      func_00045F40(o, o + 0x100);
      return;

    case 3:
    {
      char *p;
      *((int *) (((char *) o) + 0x88)) = 1;
      if (*((int *) (((char *) o) + 0x8C)))
    {
      *((int *) (((char *) o) + 0x90)) = *((int *) (((char *) o) + 0x340));
    }
      *((float *) (((char *) o) + 0x350)) = 3.0f;
      *((float *) (((char *) o) + 0x35C)) = 3.0f;
      *((float *) (((char *) o) + 0x44)) = 5.0f;
      func_00044D08(o, o + 0x100);
      p = o + 0x1B0;
      vzero_47570(p);
      vzero_47570(o + 0x1C0);
      vzero_47570(o + 0x1D0);
      vzero_47570(o + 0x1E0);
      vzero_47570(o + 0x1F0);
      vzero_47570(o + 0x200);
      vzero_47570(o + 0x210);
      vzero_47570(o + 0x220);
      vzero_47570(o + 0x230);
      vzero_47570(o + 0x240);
      *((float *) (((char *) p) + 0xA0)) = 0.0f;
      *((float *) (((char *) p) + 0xA4)) = 0.0333667f;
      *((s128 *) (((char *) o) + 0x190)) = *((s128 *) (((char *) o) + 0x330));
      *((s128 *) (((char *) o) + 0x180)) = *((s128 *) (((char *) o) + 0x320));
      break;

    }
    case 4:
    {
      char *w4 = o + 0x100;

      *((float *) (((char *) o) + 0x350)) = 3.0f;
      *((float *) (((char *) o) + 0x35C)) = 3.0f;
      a.q = *((s128 *) (o + 0x180));
      b = *(*((s128 **) (GetLayoutClass(*((int *) (((char *) o) + 8))) + 0x134)));
      *((float *) (((char *) o) + 0x44)) = func_00045A20(o, w4, &b, 2.0f, 3.0f);
      a.q = *((s128 *) (o + 0x180));
      break;
    }
    case 5:
      *((float *) (((char *) o) + 0x350)) = 1.0f;
      *((float *) (((char *) o) + 0x44)) = 5.0f;
      *((int *) (((char *) o) + 0x8C)) = 0;
      *((float *) (((char *) o) + 0x360)) = 0.0f;
      *((float *) (((char *) o) + 0x35C)) = 0.0f;
      *((float *) (((char *) o) + 0x358)) = vlen_45A20(o + 0x330) * (*((float *) (((char *) o) + 0x354)));
      break;

    case 6:
      *((float *) (((char *) o) + 0x350)) = 1.0f;
      *((float *) (((char *) o) + 0x44)) = *((float *) (((char *) o) + 0x1A0));
      break;

    case 7:
    {
      char *p;
      *((float *) (((char *) o) + 0x44)) = *((float *) (((char *) o) + 0x1A0));
      *((float *) (((char *) o) + 0x350)) = 1.0f;
      func_00044D08(o, o + 0x100);
      p = o + 0x1B0;
      vzero_47570(p);
      vzero_47570(o + 0x1C0);
      vzero_47570(o + 0x1D0);
      vzero_47570(o + 0x1E0);
      vzero_47570(o + 0x1F0);
      vzero_47570(o + 0x200);
      vzero_47570(o + 0x210);
      vzero_47570(o + 0x220);
      vzero_47570(o + 0x230);
      vzero_47570(o + 0x240);
      *((float *) (((char *) p) + 0xA0)) = 0.0f;
      *((float *) (((char *) p) + 0xA4)) = 0.0333667f;
      *((s128 *) (((char *) o) + 0x190)) = *((s128 *) (((char *) o) + 0x330));
      *((s128 *) (((char *) o) + 0x180)) = *((s128 *) (((char *) o) + 0x320));
      break;

    }
    case 8:
      break;

    case 9:
      *((float *) (((char *) o) + 0x44)) = 0.0f;
      break;

    case 10:
      *((float *) (((char *) o) + 0x44)) = 3.0f;
      break;

  }

}

/* Path-follow state update: when A0 < A4 re-derives the heading, randomises it by f21, scales it and refreshes
 * the accelerations, then updates position and velocity. The floats go straight into the qmtc2 asm as "r" operands, so
 * gcc schedules the mfc1 itself. Setting s5 after the second accel call fixes most argument-move order. */
static void func_000479F0(char *o, char *p, float f21, float f22, float f20)
{
    struct {
        Vec n;
        Vec t;
        Vec k;
    } L __attribute__((aligned(16)));
    char *s3;
    char *fp;
    char *s5;
    char *s6;
    char *s4;
    char *s7;
    char *s0;
    char *s1;
    float lim;
    float ratio;

    float a4 = *(float *)(p + 0xA4);

    if (*(float *)(p + 0xA0) < a4) {
        L.n.q = *(s128 *)(p + 0x90);
        L.n.x = 0.0f;
        L.n.y = 0.0f;
        if (AI_CheckNormZero(&L.n) != 0) {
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
                                 : "r"(&L.n)
                                 : "memory");
        } else {
            L.n.q = ZUnitVector.q;
        }
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&L.k) : "memory");
        L.k.x = (2.0f * iosGetRandom() - 1.0f) * f21;
        {
            float nf = -f20;


            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "qmtc2.ni %1, vf6\n"
                                 "vmulx.xyzw vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%2)\n"
                                 :
                                 : "r"(&L.n), "r"(nf), "r"(&L.t)
                                 : "memory");
        }
        *(s128 *)(p + 0x60) = L.k.q;
        *(s128 *)(p + 0x40) = L.t.q;
        s7 = p + 0x70;
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(s7) : "memory");
        s3 = p + 0x30;
        ratio = *(float *)(o + 0x354) / *(float *)(o + 0x350);
        fp = p + 0x90;
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "qmtc2.ni %1, vf6\n"
                             "vmulx.xyzw vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%2)\n"
                             :
                             : "r"(fp), "r"(ratio), "r"(s3)
                             : "memory");
        *(float *)(p + 0xA0) = f22;
        *(s128 *)(p + 0x50) = *(s128 *)(p + 0x80);
        *(float *)(p + 0xA4) = gcGlobalVar.dt * *(float *)(o + 0x350);
        lim = gcGlobalVar.dt * *(float *)(o + 0x350);
        if (f22 < lim)
            *(float *)(p + 0xA0) = lim;
        s6 = p + 0x20;
        s4 = p + 0x50;
        s0 = p + 0x60;
        s1 = p + 0x40;
        { register char *t1 asm("$9") = s7; AI_GetAccelC3XYZ(s6, s3, s1, s4, s0, t1, *(float *)(p + 0xA0)); }
        AI_GetAccelA3XYZ(p, s3, s4, s0, s7, s6, *(float *)(p + 0xA0));
        s5 = p + 0x10;
        AI_GetAccelB3XYZ(s5, s3, s1, s4, s0, s6, *(float *)(p + 0xA0));
    } else {
        s3 = p + 0x30;
        fp = p + 0x90;
        s6 = p + 0x20;
        s4 = p + 0x50;
        s5 = p + 0x10;
    }
    AI_GetPosition3XYZ(p + 0x80, p, s5, s6, s4, s3, *(float *)(p + 0xA4));
    AI_GetVelocity3XYZ(fp, p, s5, s6, s3, *(float *)(p + 0xA4));
}

static int func_00047C78(char *ai)
{
    float *key = (float *)(ai + 0x100);

    if (key[0xA4 / 4] <= key[0xA0 / 4]) {
        AI_GetPosition3XYZ((float *)(ai + 0x180), key, (float *)(ai + 0x110), (float *)(ai + 0x120),
                           (float *)(ai + 0x150), (float *)(ai + 0x130), key[0xA4 / 4]);
        AI_GetVelocity3XYZ((float *)(ai + 0x190), key, (float *)(ai + 0x110), (float *)(ai + 0x120),
                           (float *)(ai + 0x130), key[0xA4 / 4]);
        return 1;
    }
    AI_GetPosition3XYZ((float *)(ai + 0x180), key, (float *)(ai + 0x110), (float *)(ai + 0x120),
                       (float *)(ai + 0x150), (float *)(ai + 0x130), key[0xA0 / 4]);
    AI_GetVelocity3XYZ((float *)(ai + 0x190), key, (float *)(ai + 0x110), (float *)(ai + 0x120),
                       (float *)(ai + 0x130), key[0xA0 / 4]);
    return 0;
}

/* Path-follow step: updates velocity, advances the path cursor at +0x340 and, when it changes, scans the path
 * for the next point that fits, picks a random duration and calls func_000479F0. The scan loop has its own qa2/lim2,
 * the pointer its asm reads is an explicit copy qc (kept distinct by an empty "+r" asm), and gv sits in a do/while (0)
 * to schedule that copy. */
static void func_00047D88(char *o)
{
    char *w;
    int old;
    int cur;
    int hit;
    float qa;
    float qb;
    float lim;
    float qa2;
    float lim2;
    float r;
    float pa;
    float pb;
    char *p180;
    char *p190;
    char *p160;
    char *q50;
    char *gv;
    char *p60;
    char *qc;

    w = o + 0x100;
    old = *(int *)(o + 0x340);
    AI_UpdateVelocity(o + 0x358, 25.0f, 10.0f);
    p180 = o + 0x180;
    p190 = o + 0x190;
    p160 = o + 0x160;
    pb = *(float *)(w + 0xA4);
    pa = *(float *)(w + 0xA0);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(qa)
                         : "r"(p180), "r"(p160)
                         : "$2", "memory");
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(qb)
                         : "r"(p190)
                         : "$2", "memory");
    lim = *(float *)((char *)&gcGlobalVar + 0x190) * *(float *)(o + 0x350);
    hit = 1;
    if (!(qa <= qb * lim) && !(pa < pb))
        hit = 0;
    if (hit != 0)
        *(int *)(o + 0x340) = *(int *)(o + 0x340) + 1;
    cur = *(int *)(o + 0x340);
    if (!(cur < *(int *)(o + 0x84)))
        return;
    if (cur != old) {
        *(s128 *)(w + 0x30) = *(s128 *)(w + 0x90);
        if (!(*(int *)(o + 0x340) < *(int *)(o + 0x84)))
            return;
        q50 = w + 0x50;
        do { gv = (char *)&gcGlobalVar; } while (0);
        qc = q50; __asm__("" : "+r"(qc));
        p60 = w + 0x60;
        do {
            *(s128 *)(w + 0x50) = *(s128 *)((cur << 4) + *(int *)(o + 0x70));
            qa2 = vdist_461E8(qc, p60);
            qa2 = qa2 / *(float *)(o + 0x358);
            *(float *)(w + 0xA0) = qa2;
            lim2 = *(float *)(gv + 0x190) * *(float *)(o + 0x350);
            *(float *)(w + 0xA4) = lim2;
            if (lim2 <= qa2)
                goto found;
            *(int *)(o + 0x340) = *(int *)(o + 0x340) + 1;
            cur = *(int *)(o + 0x340);
        } while (cur < *(int *)(o + 0x84));
    found:
        if (!(*(int *)(o + 0x340) < *(int *)(o + 0x84)))
            return;
        *(s128 *)(o + 0x310) = *(s128 *)q50;
        ((void (*)(char *, char *, char *, char *))func_00047278)(o, w, w + 0x60, qc);
    } else {
        func_00046F48(o, w);
    }
    func_00047C78(o);
    r = AI_GetRandomRange(0.3f, 0.6f);
    {
        float k = 20.0f;
        func_000479F0(o, o + 0x260, r, r * 3.1415927f / k, k);
    }
}

static inline float RR(float a, float b)
{
    return AI_GetRandomRange(a, b);
}

static inline void UV(char *p, float a, float b)
{
    AI_UpdateVelocity((float *)p, a, b);
}

/* Per-state AI update: picks random timings, steers the velocity work areas and in state 3 aims a random point
 * around the target. The inline wrappers keep gcc from holding float constants across calls; cases 5-7 have their own
 * locals. */
static void func_00048008(char *o)
{
    Vec4 p;
    Vec4 d;
    char *w;
    float A;
    float B;
    float C;

    func_000450B8(o);
    func_00047570(o);
    switch (*(int *)(o + 0x38)) {
    case 1:
        B = RR(0.7f, 0.9f);
        UV(o + 0x350, 3.0f, 10.0f);
        if (F(o, 0x350) < 0.1f)
            F(o, 0x350) = 0.1f;
        func_00047C78(o);
        UV(o + 0x35C, 2.0f, 2.0f);
        A = F(o, 0x35C);
        UV(o + 0x360, B, 1.0f);
        B = F(o, 0x360);
        func_000479F0(o, o + 0x1B0, B, B * 3.1415926f / A, A);
        Q(o, 0x370) = Q(o, 0xD0);
        F(o, 0x374) = F(o, 0x184);
        break;
    case 2:
        B = RR(0.5f, 1.0f);
        UV(o + 0x35C, 2.5f, 3.0f);
        A = F(o, 0x35C);
        UV(o + 0x350, 3.0f, 10.0f);
        if (F(o, 0x350) < 0.1f)
            F(o, 0x350) = 0.1f;
        func_00047C78(o);
        func_000479F0(o, o + 0x1B0, B, B * 3.1415926f / A, A);
        Q(o, 0x370) = Q(o, 0xD0);
        F(o, 0x374) = F(o, 0x184);
        break;
    case 3:
        B = RR(1.3f, 1.3f);
        w = o + 0x100;
        C = F(o, 0x35C);
        if (F(w, 0xA4) > F(w, 0xA0)) {
            A = B * 6.0f;
            vu0_sub3(&d, o + 0xE0, o + 0x320);
            if (vlen_45A20(&d) < A)
                iosGetDRandomVector(&p);
            else
                p.q = d.q;
            vu0_scale4(&p, &p, A / vlen_45A20(&p));
            vu0_add3(&p, o + 0x320, &p);
            p.f[3] = 1.0f;
            func_00045A20(o, w, &p, B, C);
        }
        func_00047C78(o);
        Q(o, 0x370) = Q(o, 0xD0);
        F(o, 0x374) = F(o, 0x184);
        break;
    case 4:
        func_00047C78(o);
        Q(o, 0x370) = Q(o, 0xD0);
        F(o, 0x374) = F(o, 0x184);
        break;
    case 5: {
        float A, B, D;
        RR(0.8f, 1.0f);
        UV(o + 0x360, 1.0f, 3.0f);
        A = F(o, 0x360);
        UV(o + 0x35C, 15.0f, 50.0f);
        B = F(o, 0x35C);
        UV(o + 0x358, 25.0f, 3.0f);
        func_000461E8(o, o + 0x100);
        func_00047C78(o);
        D = A * 3.1415926f;
        func_000479F0(o, o + 0x1B0, A, D / B, B);
        Q(o, 0x370) = Q(o, 0x180);
        break;
    }
    case 6: {
        float A, B, D;
        B = 20.0f;
        A = RR(0.3f, 0.6f);
        UV(o + 0x358, 25.0f, 10.0f);
        func_00046580(o, o + 0x100);
        func_00047C78(o);
        D = A * 3.1415926f;
        func_000479F0(o, o + 0x1B0, A, D / B, B);
        break;
    }
    case 7: {
        float A, B, D;
        B = 20.0f;
        A = RR(0.3f, 0.6f);
        UV(o + 0x358, 25.0f, 10.0f);
        func_00046AD0(o, o + 0x100);
        func_00047C78(o);
        D = A * 3.1415926f;
        func_000479F0(o, o + 0x260, A, D / B, B);
        break;
    }
    case 8:
        func_00047D88(o);
        break;
    }
    func_00044D08(o, o + 0x100);
}

static inline void addXYZ(StripVec *out, StripVec *a, StripVec *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void subXYZ(StripVec *out, StripVec *a, StripVec *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void transform(StripVec *out, StripVec *m, StripVec *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(out) : "memory");
}

static inline void crossXYZ(StripVec *out, StripVec *a, StripVec *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void scale(StripVec *out, StripVec *v, float f)
{
    int bits;

    __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(f));
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         : : "r"(v), "r"(bits));
    __asm__ __volatile__("sqc2 vf5, 0x0(%0)\n" : : "r"(out) : "memory");
}

/* Ribbon strip builder: transforms each path point by the camera matrix and writes two vertices per point,
 * offset sideways by half the point width (w), with the depth of the transformed point. */
static void func_00048558(char *o, StripVec *out)
{
    StripVec cur;
    StripVec a;
    StripVec b;
    StripVec c;
    StripVec dir;
    StripVec side;
    StripVec m[4];
    int count = *(int *)(o + 0x84);
    StripVec *pts = *(StripVec **)(o + 0x70);
    float depth;
    int i;

    iosCopyMatrix(m, iosgluGetCameraContext() + 0x1A0);
    cur.q = pts[0].q;
    cur.f.w = 1.0f;
    transform(&a, m, &cur);
    depth = a.f.z;
    a.f.z = 0.0f;
    for (i = 0; i < count; i++) {
        float next;
        int j;

        if (i == count - 1) {
            StripVec d;

            subXYZ(&d, &pts[i], &pts[i - 1]);
            addXYZ(&cur, &pts[i], &d);
        } else {
            cur.q = pts[i + 1].q;
        }
        cur.f.w = 1.0f;
        transform(&c, m, &cur);
        next = c.f.z;
        c.f.z = 0.0f;
        subXYZ(&dir, &a, &c);
        normalize(&dir, &dir);
        crossXYZ(&side, &ZUnitVector, &dir);
        scale(&side, &side, pts[i].f.w * 0.5f);
        for (j = 0; j < 2; j++) {
            if (j == 0)
                addXYZ(&out[i * 3 + j], &a, &side);
            else
                subXYZ(&out[i * 3 + j], &a, &side);
            out[i * 3 + j].f.z = depth;
        }
        b.q = a.q;
        b.f.z = 0.0f;
        a.q = c.q;
        depth = next;
    }
}

static const char sBossWorm[] = "boss_worm";

static void func_000487E0(char *o, char *v)
{
    float m[16] __attribute__((aligned(16)));
    int s;
    int n;
    int i;
    int k;
    float *al;
    float *ap;
    register float one __asm__("$f20");
    char *p;
    float *t;
    char *q;

    n = *(int *)(o + 0x340);
    al = *(float **)(*(char **)(o + 4) + 0x44);
    if (n > 0)
        s = n - 1;
    else
        s = 0;
    if (n < *(int *)(o + 0x98)) {
        matInverse(m, (float *)(iosgluGetCameraContext() + 0x1A0));
        iosDlPushLayer(0x17);
        i = s;
        texTransRequest(texSearchMopByName(sBossWorm), 0, 0);
        glEnable(3);
        glBegin(8);
        glSetReg(0x4E, *(int *)(iosGetCurrentDC() + 0x164) | 0x31000000 | 0x100000000L);
        glBlendFunc(5, 6);
        glDisable(4);
        glEnd();
        one = 1.0f;
        glZOffset(one);
        glDisable(8);
        glEnable(7);
        glEnable(0);
        glLoadMatrixf(m);
        glBegin(5);
        glNormal3f(0.0f, 0.0f, one);
        if (!(*(int *)(o + 0x98) < i)) {
            ap = (float *)(i * 4 + (int)al);
loop:
                glColor4f(one, one, one, *ap);
                p = (char *)(i * 0x30 + (int)v);
                t = (float *)(p + 0x24);
                for (k = 0; k < 2; k++) {
                    glTexCoord2f(t[-1], t[0]);
                    t += 2;
                    q = p;
                    p += 0x10;
                    glVertex4fv(q);
                }
                i++;
                ap++;
            if (!(*(int *)(o + 0x98) < i)) goto loop;
        }
        glEnd();
        glDisable(0);
        glBegin(8);
        glSetReg(0x4E, *(int *)(iosGetCurrentDC() + 0x164) | 0x31000000);
        glBlendFunc(5, 6);
        glEnd();
        iosDlPopLayer();
    }
}

static inline char *cell2(int id, int row, int col)
{
    int off = col * 0x40;

    return (char *)(off + (int)GetMeshClass(id)->tbl[GetMeshClass(id)->cur]) + row * ((GetMeshClass(id)->cols << 6) + 0x10);
}

/* Rebuilds a ribbon mesh along the point list of an AI trail object, facing the camera; prev and next are the
 * neighbouring meshes and start is the first point. */
static void func_00048A78(char *o, int mesh, int prev, int next, int start)
{
    Vec4 p;
    Vec4 cur;
    Vec4 nxt;
    Vec4 old;
    Vec4 dir;
    Vec4 side;
    float m[4][4] __attribute__((aligned(16)));
    int i;
    Mesh *prevMesh = 0;
    int n = GetMeshClass(mesh)->cols;
    Vec4 *pt = (Vec4 *)P(o, 0x70) + start;
    float *alpha = (float *)P(P(o, 4), 0x44) + start;
    float z;
    float nextZ;
    float full = 128.0f;
    int j;

    iosCopyMatrix(m, iosgluGetCameraContext() + 0x1A0);
    if (prev != 0)
    prevMesh = GetMeshClass(prev);
    if (next != 0)
    GetMeshClass(next);
    p.q = pt->q;
    p.f[3] = 1.0f;
    vu0_apply(&cur, m, &p);
    z = cur.f[2];
    cur.f[2] = 0.0f;
    for (i = 0; i < n; i++) {
        if (i == n - 1 && next == 0) {
            Vec4 d;

            vu0_sub3(&d, &pt[i], &pt[i - 1]);
            vu0_add3(&p, &pt[i], &d);
        } else {
            p.q = pt[i + 1].q;
        }
        p.f[3] = 1.0f;
        vu0_apply(&nxt, m, &p);
        nextZ = nxt.f[2];
        nxt.f[2] = 0.0f;
        vu0_sub3(&dir, &cur, &nxt);
        normalize_450B8(&dir);
        vu0_cross(&side, &ZUnitVector, &dir);
        vu0_scale4(&side, &side, pt[i].f[3] * 0.5f);
        if (i == 0 && prev != 0) {
            float none = 0.0f;

            for (j = 0; j < 2; j++) {
                __asm__("" : "+f"(none)); /* keeps 0.0f in a register */
                if (start < I(o, 0x340) - 2) {
                    F(cell(mesh, j, 0), 0xEC) = none;
                } else if (start <= I(o, 0x98)) {
                    F(cell(mesh, j, 0), 0xEC) = F(cell(prev, j, prevMesh->cols - 1), 0xEC);
                } else {
                    F(cell(mesh, j, 0), 0xEC) = none;
                }
                *(s128 *)(cell(mesh, j, 0) + 0xB0) = *(s128 *)(cell(prev, j, prevMesh->cols - 1) + 0xB0);
            }
        } else {
            Vec4 last;
            float none = 0.0f;

            for (j = 0; j < 2; j++) {
                __asm__("" : "+f"(none));
                if (start + i < I(o, 0x340) - 2) {
                    F(cell2(mesh, j, i), 0xEC) = none;
                } else if (start + i <= I(o, 0x98)) {
                    F(cell2(mesh, j, i), 0xEC) = alpha[i] * full;
                } else {
                    F(cell2(mesh, j, i), 0xEC) = none;
                }
                if (j == 0)
                vu0_add3(cell2(mesh, j, i) + 0xB0, &cur, &side);
                else
                vu0_sub3(cell2(mesh, j, i) + 0xB0, &cur, &side);
                F(cell2(mesh, j, i), 0xB8) = z;
            }
            last.q = side.q;
        }
        z = nextZ;
        old.q = cur.q;
        cur.q = nxt.q;
        cur.f[2] = 0.0f;
    }
    iosCopyMatrix(GetMeshClass(mesh)->tbl[GetMeshClass(mesh)->cur] + 0x40, UnitMatrix);
}

static void func_00049198(Worm *w, int a1, int a2, int level)
{
    int i;
    int n;

    if (level >= w->limit)
        return;
    if (w->mode == 0) {
        int ofs = 0;
        void *prev = 0;

        n = *(int *)(w->model + 0x50);
        for (i = 0; i < n; i++) {
            void *next;
            int more;

            if (i == n - 1) {
                next = 0;
                more = 0;
            } else {
                next = w->seg[i + 1];
                more = 1;
            }
            if (w->seg[i] != 0)
                ((void (*)(Worm *, void *, void *, void *, int, int))func_00048A78)(w, w->seg[i], prev, next, ofs, more);
            prev = w->seg[i];
            ofs += 0x1D;
        }
        for (i = 0; i < n; i++) {
            void *m = w->seg[i];

            if (m != 0) {
                iosDlPushLayer(0x12);
                modelResetSurface(0x12);
                texTransRequest(texSearchMopByName(sBossWorm), 0, 0);
                gsRegBegin();
                gsReg(0x47, 0x51001);
                gsReg(0x42, 0x8000000044);
                gsRegEnd();
                transMicroCode(10);
                meshDisp(m);
                meshFlip(m);
                iosDlPopLayer();
            }
        }
    } else if (w->mode == 1) {
        func_00048558(w, w->anim);
        func_000487E0(w, w->anim);
    }
}

static inline void rotateTo_49350(void *out, void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         : : "r"(v));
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
                         : : "r"(q));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

static inline void vsub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%1)\n"
                         : : "r"(a), "r"(out), "r"(b) : "memory");
}

static inline void quatInverse(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(d), "r"(q) : "memory");
}

static inline void place_49350(Vec4 *out, char *o, void *base, void *v, void *ofs)
{
    Vec4 n;
    Vec4 rot;
    Vec4 up;
    Vec4 q;
    Vec4 inv;

    vu0_normalize3(&n, v);
    if (FABS(F(o, 0xC0)) < 0.5f)
        up.q = XUnitVector.q;
    else
        up.q = YUnitVector.q;
    GetDifferencialQuaternionWithNoRegularize(&q, &n, o + 0xC0, &up);
    vu0_quatMul(&q, &q, o + 0xA0);
    quatInverse(&inv, &q);
    rotateTo_49350(&rot, ofs, &q);
    vu0_add3(out, base, &rot);
    out->f[3] = 1.0f;
}

/* Moves the points of an AI trail: each follows the one before it at a fixed distance and turns towards it by a
 * limited angle. The count + 1 points come from the object's path or its point history. */
static void func_00049350(char *o, int count)
{
    Vec4 dir;
    Vec4 move;
    Vec4 turned;
    Vec4 old;
    Vec4 head;
    Vec4 prev;
    Vec4 cur;
    Vec4 vel;
    Vec4 axis;
    Vec4 rot;
    float turnBase;
    float minTurn;
    float turn;
    float capped;
    float turnCap;
    float k;
    float speedCap;
    float frame;
    float raw = gcGlobalVar.dt * F(o, 0x350);
    float step;
    Vec4 *pts = PTS(o, 0x70);
    int i;
    int zero = 0;
    int n;
    float d;
    float ang;
    float lim;
    float s;

    if (raw != 0.0f)
        step = raw;
    else
        step = F(o, 0x350) * 0.0333666988f;
    turnBase = 10000.0f;
    minTurn = 0.45f;
    turnCap = 900.0f;
    k = 0.1f;
    speedCap = 1.1f;
    frame = 0.0333666988f;
    for (i = 0; i < count; i++)
        PTS(o, 0x70)[i].q = Q(o, 0x160);
    if (count >= I(o, 0x84))
        return;
    if (count > 0)
        pts[count - 1].q = Q(o, 0x160);
    head.q = Q(o, 0x320);
    vsub4(&vel, &head, &pts[count]);
    vu0_scale4(&vel, &vel, 1.0f / step);
    pts[count].q = head.q;
    n = F(o, 0x344) / F(o, 0x7C) - (float)zero;
    for (i = count + 1; i < I(o, 0x84); i++) {
        if (i >= n) {
            if (n > 0)
                pts[i].q = PTS(o, 0x74)[i - n].q;
        } else if (n > 0) {
            register int next __asm__("$2"); /* i + 1, kept apart from the loop's own i + 1 */
            float t;
            char *a = o + 0x100;
            char *off = o + 0x1B0;
            Vec4 pos;
            Vec4 ofs;
            Vec4 v;

            next = i;
            next++;
            t = step * (float)next / (float)(n + 1);
            memset(&pos, 0, 0x10);
            AI_GetPosition3XYZ(&pos, a, a + 0x10, a + 0x20, a + 0x50, a + 0x30, F(a, 0xA4) - t);
            AI_GetVelocity3XYZ(&v, a, a + 0x10, a + 0x20, a + 0x30, F(a, 0xA4) - t);
            if (F(off, 0xA0) > 0.0f)
                AI_GetPosition3XYZ(&ofs, off, off + 0x10, off + 0x20, off + 0x50, off + 0x30, F(off, 0xA4) - t);
            else
                __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&ofs) : "memory");
            place_49350(&pts[i], o, &pos, &v, &ofs);
        }
        old.q = pts[i].q;
        vsub4(&move, &pts[i], &pts[i - 1]);
        vu0_normalize3(&dir, &move);
        vu0_scale4(&move, &dir, F(o, 0x7C));
        vu0_add4(&pts[i], &pts[i - 1], &move);
        if (i == count + 1) {
            if (I(o, 0x38) >= 8)
                place_49350(&prev, o, &ZeroVector, o + 0x140, o + 0x2F0);
            else
                prev.q = Q(o, 0x330);
            normalize_450B8(&prev);
            prev.f[0] = -prev.f[0];
            prev.f[1] = -prev.f[1];
            prev.f[2] = -prev.f[2];
        } else {
            vsub4(&prev, &pts[i - 1], &pts[i - 2]);
            normalize_450B8(&prev);
        }
        cur.q = dir.q;
        d = vdot(&prev, &cur);
        ang = iosGetACosfExact(d);
        d = minTurn + (1.0f - minTurn) * d;
        turn = turnBase * (1.0f - (d + 1.0f) * 0.5f);
        s = (I(o, 0x38) >= 5 ? vlen_45A20(o + 0x190) * F(o, 0x350) : F(o, 0x358) * F(o, 0x350)) * k;
        if (s < 1.0f)
            s = 1.0f;
        turn *= s > speedCap ? 1.1f : s;
        do {
            capped = 900.0f;
        } while (0);
        if (!(turn > turnCap))
            capped = turn;
        lim = capped * 0.5f * frame * frame;
        if (d != 1.0f) {
            if (d == -1.0f) {
                __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&axis) : "memory");
                lim = 0.0f;
            } else {
                vu0_cross(&axis, &prev, &cur);
                normalize_450B8(&axis);
            }
        }
        if (ang < lim)
            lim = ang;
        SetQuaternionByCosineAxisRotateVWithNoRegularize(&rot, &axis, iosGetCosf(lim));
        rotateTo_49350(&turned, &move, &rot);
        vu0_add4(&pts[i], &pts[i - 1], &turned);
        vsub4(&vel, &pts[i], &old);
        vu0_scale4(&vel, &vel, 1.0f / step);
    }
}

static inline void rotate_49DA0(void *out, void *quat, void *v)
{
    void *outEnd;
    void *quatEnd;

    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : "=&r"(outEnd), "=&r"(quatEnd) : "r"(v), "0"(out), "1"(quat) : "memory");
}

/* Advances the animation cursors along the key list. With +0x8C clear, moves the fractional cursors on by one
 * step, clamped to the key count, and returns the next key. Otherwise walks the keys from n until one lies behind the
 * object (y < 0): *p gets how far. */
static int func_00049DA0(char *o, float *p, int n)
{
    Vec v[1];
    s128 quat[1];
    s128 *keys = *(s128 **)(o + 0x70);
    char *origin;
    int count;

    GetDifferencialQuaternionWithNoRegularize(quat, &YUnitVector, o + 0xC0, &XUnitVector);
    if (I(o, 0x8C) == 0) {
        float step = F(o, 0x344) / F(o, 0x7C);
        float cursor = F(o, 0x9C);

        F(o, 0x9C) = cursor + step;
        n = 1;
        if (cursor - (float)(int)cursor == 0.0f)
            n = 0;
        n += (int)F(o, 0x9C);
        count = I(o, 0x84);
        if (count < n)
            n = count;
        F(o, 0x94) += step;
        if ((float)I(o, 0x84) < F(o, 0x9C))
            F(o, 0x9C) = (float)I(o, 0x84);
        if ((float)I(o, 0x84) < F(o, 0x94))
            F(o, 0x94) = (float)I(o, 0x84);
        return n;
    }
    *(int *)p = 0;
    origin = o + 0xB0;
    goto test;
    do {
        float step;

        subXYZ(v, keys + n, origin);
        v->w = 1.0f;
        rotate_49DA0(v, quat, v);
        step = v->y / F(o, 0x7C);
        F(o, 0x9C) = (float)n + step;
        F(o, 0x94) = (float)I(o, 0x90) + step;
        if (v->y < 0.0f) {
            *p = -v->y;
            goto out;
        }
        if (I(o, 0x88) != 0)
            I(o, 0x90)++;
        if (I(o, 0x90) == I(o, 0x84))
            I(o, 0x90) = I(o, 0x84) - 1;
        n++;
    test:;
    } while (n < (count = I(o, 0x84)));
    I(o, 0x8C) = 0;
out:
    return n;
}

static inline void add4(float *d, float *a, float *b)
{
    VADD4(d, a, b);
}

/* The VU0 blocks are written at the call site so the pinned register variables reach the asm operands. */
static void func_00049FF8(char *p)
{
    float t[4] __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));
    float s;
    float u[4] __attribute__((aligned(16)));
    int idx = func_00049DA0(p, u, *(int *)(p + 0x98));
    register char *base __asm__("$6");
    int i;

    *(int *)(p + 0x98) = idx;
    if (idx < *(int *)(p + 0x84) && idx > 0 && *(int *)(p + 0x8C)) {
        register float *pd __asm__("$2") = d;
        base = *(char **)(p + 0x70);
        {
            register float *cur __asm__("$3") = (float *)(base + idx * 16);
            register float *prv __asm__("$4") = cur - 4;
            VSUB4(pd, prv, cur);
        }
        VNORMALIZE3(pd);
        {
            register int si __asm__("$3");
            __asm__ __volatile__("mfc1 %0, %1" : "=r"(si) : "f"(u[0]));
            VSCALE4(pd, si);
        }
        {
            register float *pq __asm__("$5") = q;
            register float *cur __asm__("$3") = (float *)((*(int *)(p + 0x98) << 4) + (int)base);
            VADD4(pq, cur, pd);
            {
                register float *src __asm__("$4") = (float *)(p + 0xB0);
                VSUB4(t, src, pq);
            }
        }
        {
            register float *a __asm__("$2") = (float *)(p + 0x150);
            VADD3_49FF8(a, t);
        }
        {
            register float *a __asm__("$3") = (float *)(p + 0x180);
            VADD3_49FF8(a, t);
        }
        {
            register float *a __asm__("$2") = (float *)(p + 0x320);
            VADD3_49FF8(a, t);
        }
        {
            float *c = (float *)base;
            i = 0;
            {
                register int n __asm__("$3") = *(int *)(p + 0x84);
                __asm__("" : "+r"(n));
                if (i >= n)
                    goto out;
            }
            do {
                add4(c, c, t);
                i++, c += 4;
            } while (i < *(int *)(p + 0x84));
        out:;
        }
    }
}

/* Ribbon update: when the frame time is nonzero, computes the direction to the layout position, moves and
 * rebuilds the points, sets each point's width (0.1 up to the start, 0.5 past the end, linear between) and advances the
 * timers. */
static int func_0004A150(Ribbon *o)
{
    int i;
    int t0;
    int end;
    int bi;
    float k;
    float inv;
    float f2;
    float t;
    int bits;
    int g;
    float *lp;
    float *pts;

    if (gcGlobalVar.dt != 0.0f) {
        char *lay = GetLayoutClass(o->owner);

        lp = *(float **)(lay + 0x134);
        k = gcGlobalVar.dt * o->f350;
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "sqc2 vf7, 0x0(%0)\n"
                             :
                             : "r"(&o->dir), "r"(lp), "r"(&o->pos)
                             : "memory");
        if (0.0f < k) {
            inv = 1.0f / k;
            __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(inv));
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "qmtc2.ni %1, vf6\n"
                                 "vmulx.xyzw vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 :
                                 : "r"(&o->dir), "r"(bits)
                                 : "memory");
        } else {
            __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&o->dir) : "memory");
        }
        func_00048008(o);
        func_00049350(o, o->g340);
        func_00049FF8(o);
        pts = o->pts;
        bi = (int)o->fA;
        t0 = bi + 1;
        if (!(t0 < o->count))
            t0 = bi;
        end = o->iB;
        g = o->g340;
        for (i = 0; i < o->count; i++) {
            if (i < t0) {
                pts[i * 4 + 3] = 0.1f;
            } else if (i < end) {
                f2 = o->fA;
                t = ((float)i - f2) / (o->fC - f2);
                pts[i * 4 + 3] = t * 0.5f + (1.0f - t) * 0.1f;
            } else {
                pts[i * 4 + 3] = 0.5f;
            }
        }
        g = o->g340;
    } else
        g = o->g340;
    func_00049198(o, o->pts, o->count, g);
    if (gcGlobalVar.dt == 0.0f)
        return 0;
    memcpy(o->prev, o->pts, o->count << 4);
    {
        float sp;

        o->state2 = o->state;
        sp = o->f350;
        o->f354 = sp;
        o->f48 = o->f48 + gcGlobalVar.dt * sp;
        o->f40 = o->f40 + gcGlobalVar.dt * sp;
    }
    o->pos = *(s128 *)*(float **)(GetLayoutClass(o->owner) + 0x134);
    {
        float d = gcGlobalVar.dt * o->f350;
        char *b = (char *)o + 0x100;

        *(s128 *)(b + 0x210) = *(s128 *)(b + 0x220);
        *(float *)(b + 0xA4) += d;
        *(float *)(b + 0x154) += d;
        *(float *)(b + 0x204) += d;
    }
    if (o->state == 7)
        return 1;
    __asm__ volatile("");
    return 0;
}

static inline char *cellAt(int a1, int pass, int r, int c)
{
    int off = c * 0x40;

    return (char *)(off + (int)GetMeshClass(a1)->tbl[pass]) + r * ROW_SIZE;
}

/* Sets up both row tables of a ribbon mesh: v is the row, u alternates between the columns, and the normal is +z. */
static void func_0004A3D0(int unused, int a1, int a2)
{
    union { float f[4]; s128 q; } col = { { 255.0f, 255.0f, 255.0f, 127.0f } };
    int pass, r, c;
    Mesh *m = GetMeshClass(a1);

    for (pass = 0; pass < 2; pass++) {
        for (r = 0; r < m->rows; r++) {
            for (c = 0; c < m->cols; c++) {
                if (c == 0 && a2 == 0) {
                    *(float *)(cellAt(a1, pass, r, c) + 0xD0) = (float)r;
                    *(float *)(cellAt(a1, pass, r, c) + 0xD4) = 0.0f;
                    *(float *)(cellAt(a1, pass, r, c) + 0xD8) = 1.0f;
                    *(float *)(cellAt(a1, pass, r, c) + 0xDC) = 0.0f;
                } else {
                    *(float *)(cellAt(a1, pass, r, c) + 0xD0) = (float)r;
                    *(float *)(cellAt(a1, pass, r, c) + 0xD4) = 0.99f - (float)((c + a2) % 2) * 0.5f;
                    *(float *)(cellAt(a1, pass, r, c) + 0xD8) = 1.0f;
                    *(float *)(cellAt(a1, pass, r, c) + 0xDC) = 0.0f;
                }
                *(s128 *)(cellAt(a1, pass, r, c) + 0xE0) = col.q;
                *(s128 *)(cellAt(a1, pass, r, c) + 0xC0) = ZUnitVector.q;
            }
        }
    }
}

/* Starts an AI trail object: waits for the first object, allocates its two point lists, builds the ribbon meshes
 * and fills the points along a random direction. m starts as the rootPtn address: the store is dead, but it places the
 * address load as in the Original. */
static void func_0004A760(Trail *o, int heap, Def *d, int lev)
{
    Vec4 step;
    int i;
    s128 *t;
    float r;
    float h;
    while ((o->f8 = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0)) == 0)
    {
        scrRun();
    }

    o->f0 = heap;
    {
        int c = d->f14;
        o->f80 = 0;
        o->f84 = c;
    }
    o->f70 = iosMallocAlign((void *)heap, o->f84 * 16, 16);
    t = iosMallocAlign((void *)heap, o->f84 * 16, 16);
    o->f384 = 0;
    o->f74 = t;
    o->f7C = 0.5f;
    do {
        o->f4C = 0;
        *(int *)&o->f4 = (int)d;
        o->fC = d->f10;
        o->f50 = *(*((s128 **) (GetLayoutClass(o->f8) + 0x134)));
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&o->f60) : "memory");
        if (lev < d->f1C) {
            int n = d->f50;
            int *p;
            o->f10 = 1;
            if (n > 0) {
                p = o->f14;
                do {
                    n--;
                    *(p++) = 0;
                } while (n != 0);
            }
            o->f34 = d->f48;
        } else {
            int rest;
            int m;
            int n;
            int j;
            int k;

            rest = o->f84 * 2;
            k = 0;
            n = d->f50;
            o->f10 = 0;
            m = (int)rootPtn;
            for (j = 0; j < n; j++, k += 29) {
                if (j == n - 1) {
                    m = meshCreate(rootPtn, 2, rest / 2, 1, 0);
                } else {
                    rest -= 58;
                    m = meshCreate(rootPtn, 2, 30, 1, 0);
                }
                if (m != 0)
                    func_0004A3D0(o, m, k);
                o->f14[j] = m;
            }
            o->f34 = 0;
        }
        func_00045458(o, d, lev);
        o->f370 = o->fD0;
        *((float *) (((char *) o) + 0x374)) = *((float *) (((char *) o) + 0xB4));
        o->fF0.f[0] = (2.0f * iosGetRandom()) - 1.0f;
        o->fF0.f[1] = (2.0f * iosGetRandom()) - 1.0f;
        o->fF0.f[2] = (2.0f * iosGetRandom()) - 1.0f;
        normalize_450B8(&o->fF0);
        r = 2.0f * iosGetRandom();
        o->f38 = 1;
        o->f44 = 10.0f;
        o->f3C = 0;
        o->fF0.f[3] = r - 1.0f;
        o->f40 = 0;
        o->f48 = 0;
        o->f350 = 1.0f;
        step.q = o->fC0.q;
        {
            Vec4 *A = (Vec4 *)o->f70;
            Vec4 *B = (Vec4 *)o->f74;
            Vec4 *P;
            vu0_scale4(&step, &step, -o->f7C);
            h = 0.5f;
            A->q = o->fB0.q;
            A->f[3] = h;
            i = 1;
            goto check;
            loop:
            __asm__ __volatile__("");
            P = A - 1;
            vu0_add4(A, P, &step);
            A->f[3] = h;
            i++;
            check:
            (B++)->q = (A++)->q;
            if (i < o->f84) goto loop;
        }
    } while (0);
}

/* set when the tentacle could not be created */
static int D_0017A9B0 = 0;

static void func_0004AA98(Ctl *c)
{
    int thr;
    int i;
    int j;
    int n;
    int k;
    int done = 0;
    float *p;
    float lim;
    float cnt;
    float one;
    Seg *s;
    Seg *t;
    Seg *q;
    ScrObj *obj;
    int size;
    int sum;

    thr = isysGetThisSubThread();
    D_0017A9B0 = 0;
    one = 1.0f;
    n = c->f14;
    p = c->f44;
    lim = (float)n - (float)n * 0.1f;
    for (i = 0; i < n; i++, p++) {
        if ((float)i < lim)
            *p = one;
        else
            *p = AI_GetInterRatio((float)i, lim, (float)(n - 1), 1.0f, 0.0f);
    }
    if (c->f1C > 0) {
        Vtx *v = c->f48;
        int m;
        for (j = 0; j < 2; j++) {
            for (m = 0; m < c->f14; m++) {
                if (m == 0) {
                    v[m].uv[j * 2].f = (float)j;
                    v[m].uv[j * 2 + 1].i = 0;
                } else {
                    v[m].uv[j * 2].f = (float)j;
                    v[m].uv[j * 2 + 1].f = 1.0f - (float)(m % 2) * 0.5f;
                }
            }
        }
    }
    k = 0;
    while (k < c->f40) {
        n = c->f14 * 32 + 0x429;
        size = n;
        if (k >= c->f1C)
            size += c->f4C;
        if (k >= 3 && iosGetMallocRootPtnRemainSize() <= 0xFFFFF)
            break;
        obj = createScriptObj(func_0004B048, 0, rootPtn, 0x2000, size, 8, thr, 0);
        if (obj == 0)
            break;
        t = c->f54;
        s = iosMallocAlign(obj->f0, 0x390, 0x10);
        s->f380 = 0;
        if (t == 0) {
            c->f54 = s;
        } else {
            while (t->f380)
                t = t->f380;
            t->f380 = s;
        }
        func_0004A760(s, obj->f0, c, k);
        setScriptObjArgument(obj, s);
        SetScriptObjDeleteCallBackFunc(obj, func_0004AFD8, s);
        scrRunM(1);
        k++;
    }
    c->f18 = k;
    c->f58 = 1;
    if (k == 0) {
        D_0017A9B0 = 1;
        for (;;)
            scrRunM(1);
    }
    cnt = (float)k;
    for (;;) {
        q = c->f54;
        sum = 0;
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&c->f30) : "memory");
        for (; q; q = q->f380) {
            sum += q->f384;
            vu0_add3(&c->f30, &c->f30, &q->f370);
        }
        vu0_scale4(&c->f30, &c->f30, 1.0f / cnt);
        c->f30.f[3] = 1.0f;
        GAMEUTIL_set_custom_boss_interest_position(&c->f30);
        if (sum > 0 && !done) {
            D_0017A9B0 = 1;
            done = 1;
        }
        scrRunM(1);
    }
}

inline static void calcPair(Pair *p, int t, int lim, int step)
{
  int n = 1;
  while (t > lim)
  {
    t -= step;
    n++;
  }

  p->b = n;
  p->a = 0;
}

void CreateDeathTentacle(int target)
{
  Pair pr;
  void *dw;
  int dmg;
  int t;
  int n;
  int new_var;
  void **obj;
  Tentacle *w;
  int new_var2;
  dw = 0;
  calcPair(&pr, 0xCA, 0x3C, 0x3A);
  new_var2 = 0x65;
  dmg = effectGetDamageWork(&dw);
  obj = createScriptObj(func_0004B090, 0, rootPtn, 0x2000, 0x26A, 8, target, 0);
  if (obj == 0)
  {
    D_0017A9B0 = 1;
    return;
  }
  D_0017A9B0 = 0;
  w = iosMallocAlign(*obj, 0x60, 0x10);
  w->buf = (int) iosMallocAlign(*obj, 0x194, 0x10);
  w->pad48 = 0;
  w->cnt = 10;
  w->kind = new_var2;
  w->dmg = dmg;
  w->target = target;
  w->pad18 = 0;
  w->pad1C = 0;
  w->pr = pr;
  w->work = dw;
  w->pad54 = 0;
  w->pad58 = 0;
  w->interest = (w->pos = *(*((s128 **) (GetLayoutClass(target) + (new_var = 0x134)))));
  SetScriptObjDeleteCallBackFunc(obj, T_0004B0B0, w);
  setScriptObjArgument(obj, w);
  GAMEUTIL_set_auto_get_flag_boss_interest_position(0);
  GAMEUTIL_set_custom_boss_interest_position(&w->interest);
}

int CheckDeathTentacle(void)
{
    if (D_0017A9B0 != 0) {
        D_0017A9B0 = 0;
        return 0;
    }
    return 1;
}

static void func_0004AFD8(void *unused, MeshSet *set)
{
    MeshCount *mesh = set->mesh;
    int i;

    for (i = 0; i < mesh->count; i++) {
        if (set->objs[i] != 0) {
            meshObjectFree(set->objs[i]);
        }
    }
}

static int func_0004B048(int a, int b, int c, int d)
{
    return isysJumpSubThread((int)func_0004B128, a, c, d);
}

int AI_GetDeathTentWorkSize(void *arg0, int arg1)
{
    int var_v1;

    var_v1 = ((*(int *)((char *)(arg0) + 0x14)) << 5) + 0x429;
    if (arg1 >= (*(int *)((char *)(arg0) + 0x1C))) {
        var_v1 += (*(int *)((char *)(arg0) + 0x4C));
    }
    return var_v1;
}

static void func_0004B090(void *arg)
{
    isysJumpSubThread(func_0004AA98, arg);
}

static void T_0004B0B0(void)
{
    GAMEUTIL_set_auto_get_flag_boss_interest_position(1);
}

void GetMeshObjInfo(void *arg0, int arg1, int arg2)
{
    int var_a2;
    int var_a3;

    var_a2 = arg2;
    var_a3 = 1;
    if (arg1 < var_a2) {
        do {
            var_a2 = (var_a2 - arg1) + 2;
            var_a3 += 1;
        } while (arg1 < var_a2);
    }
    (*(int *)((char *)(arg0) + 4)) = var_a3;
    (*(int *)((char *)(arg0) + 0)) = 0;
}

int AI_GetBaseWorkSize(int arg0, int arg1)
{
    int var_v1;

    var_v1 = (arg0 * 4) + 0xD6;
    if (arg1 > 0) {
        var_v1 = var_v1 + (arg0 * 0x30) + 0x33;
    }
    return var_v1;
}

static void func_0004B128(BossWork *w)
{
    BossCore *c = w->core;

    while (c->ready == 0)
        scrRunM(1);
    for (;;) {
        w->state = func_0004A150(w);
        scrRunM(1);
    }
}
