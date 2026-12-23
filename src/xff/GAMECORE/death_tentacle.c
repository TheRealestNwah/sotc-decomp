#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* GAMECORE Source group is_LwsOrientObj .. AI_GetBaseWorkSize (no Original file name known): the path-following
 * AI, its ribbon trails and the death tentacle. Built with -fno-strict-aliasing. */
#include "port.h"
#include "game_object.h"
#include "camera_class.h"
#include "gc_global.h"
#include "object_class.h"
#include "common.h"
#include "vu0.h"
#include "gamecore/death_tentacle.h"

extern Vec4 YUnitVector;
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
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
extern CameraContext *iosgluGetCameraContext(void);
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
extern void glSetReg(int, EE_LONG);
#ifdef TARGET_PC
#define glSetReg(a0, a1) ((void (*)(long long, long long))glSetReg)(a0, a1)
#endif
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
extern void gsReg(EE_LONG, EE_LONG);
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
#ifdef TARGET_PC
#define isysJumpSubThread(...) (((void (*)())isysJumpSubThread)(__VA_ARGS__), 0)
#endif

static void setAttackPath(Strand *o, Spline *w);
static void strandDelete(void *unused, Strand *set);
static int strandStart(int a, int b, int c, int d);
static void swarmStart(void *arg);
static void swarmDelete(void);
static void strandMain(Strand *w);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define COPY(d, s) (*(s128 *)(d) = *(s128 *)(s))
#define Q(p, o) (*(s128 *)((char *)(p) + (o)))
#ifdef TARGET_PC
#define VADD3(out, a, b) { EeReg o0 = EE_REG(out); \
        EeReg o1 = EE_REG(a); \
        EeReg o2 = EE_REG(b); \
        vu0_load(5, EE_ADDR(o1, 0x0)); \
        vu0_load(6, EE_ADDR(o2, 0x0)); \
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6)); \
        vu0_store(EE_ADDR(o0, 0x0), 5); }
#else
#define VADD3(out, a, b) __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n" \
                         "lqc2 vf6, 0x0(%2)\n" \
                         "vadd.xyz vf5, vf5, vf6\n" \
                         "sqc2 vf5, 0x0(%0)\n" \
                         : : "r"(out), "r"(a), "r"(b) : "memory")
#endif
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define cell(id, row, col) ((char *)((col) * 0x40 + (int)GetMeshClass(id)->tbl[GetMeshClass(id)->cur]) + (row) * ((GetMeshClass(id)->cols << 6) + 0x10))
#define PTS(p, o) (*(Vec4 **)((char *)(p) + (o)))
#define FABS(x) ((x) < 0.0f ? -(x) : (x))
#ifdef TARGET_PC
#define VSUB4(d, a, b)                                  \
    { EeReg o0 = EE_REG(d); \
        EeReg o1 = EE_REG(a); \
        EeReg o2 = EE_REG(b); \
        vu0_load(5, EE_ADDR(o1, 0x0)); \
        vu0_load(6, EE_ADDR(o2, 0x0)); \
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6)); \
        vu0_store(EE_ADDR(o0, 0x0), 7); }
#else
#define VSUB4(d, a, b)                                  \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"          \
                         "lqc2 vf6, 0x0(%2)\n"          \
                         "vsub.xyzw vf7, vf5, vf6\n"    \
                         "sqc2 vf7, 0x0(%0)\n"          \
                         : : "r"(d), "r"(a), "r"(b) : "memory")
#endif
#ifdef TARGET_PC
#define VADD3_49FF8(d, b)                                     \
    { EeReg o0 = EE_REG(d); \
        EeReg o1 = EE_REG(b); \
        vu0_load(5, EE_ADDR(o0, 0x0)); \
        vu0_load(6, EE_ADDR(o1, 0x0)); \
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6)); \
        vu0_store(EE_ADDR(o0, 0x0), 5); }
#else
#define VADD3_49FF8(d, b)                                     \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"          \
                         "lqc2 vf6, 0x0(%1)\n"          \
                         "vadd.xyz vf5, vf5, vf6\n"     \
                         "sqc2 vf5, 0x0(%0)\n"          \
                         : : "r"(d), "r"(b) : "memory")
#endif
#ifdef TARGET_PC
#define VSCALE4(v, si)                                  \
    { EeReg o0 = EE_REG(v); \
        EeReg o1 = EE_REG(si); \
        vu0_load(5, EE_ADDR(o0, 0x0)); \
        vu0_qmtc2(6, o1); \
        vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0)); \
        vu0_store(EE_ADDR(o0, 0x0), 5); }
#else
#define VSCALE4(v, si)                                  \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"          \
                         "qmtc2.ni %1, vf6\n"           \
                         "vmulx.xyzw vf5, vf5, vf6x\n"  \
                         "sqc2 vf5, 0x0(%0)\n"          \
                         : : "r"(v), "r"(si) : "memory")
#endif
#define ROW_SIZE ((GetMeshClass(a1)->cols << 6) + 0x10)

int is_LwsOrientObj(void *arg0)
{
    return (*(unsigned char *)((char *)(arg0) + 8)) == 0x16;
}

static inline void initTrack(Spline *t)
{
    vu0_clear(&t->a);
    vu0_clear(&t->b);
    vu0_clear(&t->c);
    vu0_clear(&t->startVel);
    vu0_clear(&t->endVel);
    vu0_clear(&t->startPos);
    vu0_clear(&t->endPos);
    vu0_clear(&t->endAccel);
    vu0_clear(&t->pos);
    vu0_clear(&t->vel);
    t->duration = 0.0f;
    t->elapsed = 1.0f / 29.97f;
}

/* Clears the three tracks and the three vectors after them. */
static void initStrandMotion(Motion *set)
{
    initTrack(&set->path);
    initTrack(&set->offset);
    initTrack(&set->offset2);
    vu0_clear(&set->head);
    vu0_clear(&set->headVel);
    vu0_clear(&set->lastHead);
    set->reached = 0;
    set->headStep = 0.0f;
}

static inline void rotate(void *v0_, void *in, void *q)
{
    register void *v REGPIN("$3") = v0_;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(in);
        EeReg o2 = EE_REG(q);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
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
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
}

static inline void qmul(void *out, void *a, void *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_load(12, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(13), VU0_XYZW, VF(11), VF(12));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 1));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 2));
        vu0_sub(&VF(13), VU0_W, VF(13), vu0_bc(VF(13), 0));
        vu0_mul(&VF(14), VU0_XYZ, VF(12), vu0_bc(VF(11), 3));
        vu0_mul(&VF(15), VU0_XYZ, VF(11), vu0_bc(VF(12), 3));
        vu0_opmula(VF(12), VF(11));
        vu0_opmsub(&VF(16), VF(11), VF(12));
        vu0_add(&VF(13), VU0_XYZ, VF(14), VF(15));
        vu0_add(&VF(13), VU0_XYZ, VF(13), VF(16));
        vu0_store(EE_ADDR(o0, 0x0), 13);
    }
#else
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
#endif
}

static inline void qconj(void *out, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(q);
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_sub(&VF(5), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(11), vu0_bc(VF(5), 0));
        vu0_store(EE_ADDR(o0, 0x0), 11);
    }
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)
"
                         "vsubw.x vf5, vf0, vf0w
"
                         "vmulx.xyz vf11, vf11, vf5x
"
                         "sqc2 vf11, 0x0(%0)
"
                         : : "r"(out), "r"(q) : "memory");
#endif
}

static inline void vadd3(void *out, void *a, void *b0)
{
    register void *b REGPIN("$2") = b0;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vadd.xyz vf5, vf5, vf6
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
#endif
}

static inline float vdist(void *a, void *b)
{
    float d;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[3]);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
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
#endif
    return d;
}

static inline void place(Strand *o, char *dir, char *base, char *out, char *offs)
{
    Vec4 n;
    Vec4 off;
    Vec4 axis;
    Vec4 q;
    Vec4 qi;
    float f;
    Vec4 *ap;

    vu0_normalize3(&n, dir);
    f = o->normal.f[0];
    if (f < 0.0f) {
        if (-0.5f < f)
            ap = &XUnitVector;
        else
            ap = &YUnitVector;
    } else if (f < 0.5f)
        ap = &XUnitVector;
    else
        ap = &YUnitVector;
    { register s128 t REGPIN("$3") = ap->q; axis.q = t; } ASM_BARRIER_VOLATILE("");
    GetDifferencialQuaternionWithNoRegularize(&q, &n, o->normal.f, &axis);
    qmul(&q, &q, o->quat.f);
    qconj(&qi, &q);
    rotate(&off, offs, &q);
    vadd3(out, base, &off);
    F(out, 0xC) = 1.0f;
}

/* Places two points (axis from the normal, differential quaternion, rotated offset plus base), then
 * takes their distance. The rotate asm has no "memory" clobber, so sp+N is recomputed, and the empty volatile asm after
 * the axis copy keeps the sq out of the jal delay slot. The pinned temps give the Original's registers. */
static void updateStrandHead(Strand *o, Motion *w)
{
    place(o, w->path.vel.f, w->path.pos.f, w->head.f, w->offset.pos.f);
    place(o, w->path.vel.f, w->path.vel.f, w->headVel.f, w->offset.vel.f);
    w->headStep = vdist(w->head.f, w->lastHead.f);
}

static inline void rotate_450B8(void *v, void *in, void *q)
{
    register void *axis REGPIN("$4") = in;
    register void *quat REGPIN("$5") = q;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(axis);
        EeReg o2 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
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
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
}

/* State 5 tests the distance to the layout position and the direction relative to the rotated Z axis.
 * State 7 tests speed and distance, and state 9 waits for the group. */
static void updateStrandState(Strand *o)
{

    switch (o->state) {
    case 1:
        if (o->stateAge >= o->stateTime)
            o->state = 2;
        break;
    case 2:
        if (o->stateAge >= o->stateTime)
            o->state = 3;
        break;
    case 3:
        if (o->stateAge >= o->stateTime)
            o->state = 4;
        break;
    case 4:
        if (o->stateTime <= o->stateAge + gcGlobalVar.animeDelta * F(o, 0x350))
            o->state = 5;
        break;
    case 5: {
        Vec4 pos;
        Vec4 fwd;
        Vec4 dir;
        ObjLayout *lc;
        Vec4 *fp;
        lc = GetLayoutClass(o->target);
        if (vu0_distSq(lc->worldPos, o->motion.path.pos.f) < 9.0f) {
            fp = &fwd;
            lc = GetLayoutClass(o->target);
            {
                s128 *pp = (s128 *)lc->worldPos;
                pos.q = *pp;
                rotate_450B8(fp, &ZUnitVector, lc->worldQuat);
            }
            ASM_BARRIER_VOLATILE("" : "+r"(fp));
            dir.q = o->motion.path.vel.q;
            vu0_unit3(&dir);
            {
                register Vec4 *f2 REGPIN("$4") = &fwd;
                ASM_BARRIER("" : "+r"(f2));
                fp = f2;
            }
            if (-0.98480770f < vu0_dot3(&dir, fp))
                o->state = 6;
            else if (dir.f[1] < -0.70710665f)
                o->state = 6;
            else
                o->state = 7;
        }
        break;
    }
    case 6:
        if (o->stateAge >= o->stateTime)
            o->state = 7;
        break;
    case 7: {
        Spline *w;
        char *p180;
        char *p190;
        char *p160;
        float pa, pb, qa, qb;
        int hit;

        w = &o->motion.path;
        p180 = o->motion.path.pos.f;
        p190 = o->motion.path.vel.f;
        p160 = o->motion.path.endPos.f;
        pb = w->elapsed;
        pa = w->duration;
        qa = vu0_dist3b(p180, p160);
        qb = vu0_length3b(p190);
        hit = 1;
        if (!(qa <= qb * (gcGlobalVar.animeDelta * F(o, 0x350))) && !(pa < pb))
            hit = 0;
        if (hit)
            o->state = 8;
        break;
    }
    case 8:
        if (!(o->motion.reached < o->pointCount))
            o->state = 9;
        break;
    case 9: {
        Strand *p;
        int all;

        if (o->stateAge >= o->stateTime)
            o->done = 1;
        all = 1;
        for (p = o->swarm->strands; p != 0; p = p->next)
            if (p->done == 0)
                all = 0;
        if (all)
            o->state = 10;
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
    vu0_unit3(d);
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
    vu0_unit3(&z);
    vu0_cross(&x, &y, &z);
    vu0_unit3(&x);
    vu0_cross(&z, &x, &y);
    x.w = 0.0f;
    y.w = 0.0f;
    z.w = 0.0f;
    setMatrix(&m, &x, &y, &z, (ActorVec *)&ZeroPoint);
    GetQuaternionFromMatrix(q, &m);
}

/* Starts a path actor at a spot next to its source, or at a random one when there is no geometry, and turns it
 * to look at the source. */
static void startStrandPath(Strand *o, Swarm *src, int n)
{
    *(s128 *)&o->center = *(s128 *)&o->above = *(s128 *)&src->pos;
    o->emerging = 1;
    o->outCount = 0;
    o->above.f[1] += 10.0f;
    o->taperEnd = 0;
    o->taperStart = 0;
    o->taperIndex = 0;
    o->taperMoves = 0;
    if (src->spotCount > 0) {
        int i = n % src->spotCount;

        GetGeometryPointerPosition(&o->origin, src->spots + i * 0x40, 0x10);
        COPY(&o->normal, GetGeometryPointerSurfacePlane(src->spots + i * 0x40));
    } else {
        randomSpot(&o->origin, &o->center);
        randomDir(&o->normal);
    }
    lookQuat(&o->quat, &o->origin, &o->above, &o->normal);
}

static inline void quatRotA(Vec4 *out0, Vec4 *quat0, Vec4 *vec0)
{
    register Vec4 *out REGPIN("$2") = out0;
    Vec4 *vec = vec0;
    register Vec4 *quat REGPIN("$3") = quat0;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(vec);
        EeReg o2 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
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
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
}

static inline void quatRotB(Vec4 *out, Vec4 *quat0, Vec4 *vec)
{
    register Vec4 *quat REGPIN("$2") = quat0;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(vec);
        EeReg o2 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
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
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
}

/* Builds the rotation that turns the normal toward the point above the center (seen from the origin), writes the
 * halfway point of the rotated arc to out and the unit direction to the target to dir. The empty asm on half and acs
 * stops gcc keeping 0.5f in $f20 across the acos call. */
static void getStrandTurnTarget(Strand *o, Vec4 *out0, Vec4 *dir)
{
    register Vec4 *out REGPIN("$16") = out0;
    Vec4 q;
    Vec4 d;
    Vec4 axis;
    Vec4 dq;
    Vec4 iq;
    float len;
    float dot;
    float half;
    float acs;
    Vec4 *pos = (Vec4 *)(o->origin.f);
    register Vec4 *fwd REGPIN("$18");
    register Vec4 *ax REGPIN("$17");

    vu0_sub4(&d, o->above.f, pos);
    len = vu0_length3(&d);
    vu0_normalize3(&d, &d);
    fwd = (Vec4 *)(o->normal.f);
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(&d);
        EeReg o2 = EE_REG(fwd);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        r2 = vu0_qmfc2(6);
        o0 = r2;
        EE_OUT(dot, o0);
    }
#else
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
#endif
    if (dot < 0.0f ? -0.999f < dot : dot < 0.999f) {
        ax = &axis;
        vu0_cross(ax, &d, fwd);
        vu0_normalize3(ax, ax);
    } else {
        GetDifferencialQuaternionWithNoRegularize(&dq, &YUnitVector, &d, &XUnitVector);
        vu0_quatConj(&iq, &dq);
        axis.q = *(s128 *)&ZUnitVector;
        ax = &axis;
        quatRotA(ax, &iq, ax);
    }
    acs = iosGetACosfExact(dot);
    half = 0.5f;
    {
        float ang = acs * half * 32768.0f;
        ASM_BARRIER("" : "+f"(half), "+f"(acs));
        SetQuaternionByAxisRotateVWithNoRegularize(&q, (int)(ang / 3.14159251f), ax);
    }
    quatRotB(out, &q, fwd);
    {
        float h = len * 0.5f;

        vu0_mulBy4(out, h);
    }
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(pos);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o0, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%0)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
#endif
    dir->q = d.q;
}

/* Builds a frame from the direction to the target, finds where the circle of radius r around the start is
 * tangent to the target, and fills the acceleration work area at w. The $s1/$s0 pins with an empty asm between them
 * compute w->c's address first; the $t1 pin sets up the C3 call's sixth argument first. */
static float setTangentPath(Strand *o, Spline *w, Vec4 *tgt, float r, float spd)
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
    base = o->motion.head.f;
    vu0_sub3(&d, tgt, base);
    d.f[3] = 1.0f;
    len = vu0_length3b(&d);
    vu0_scale4(&dn, &d, 1.0f / len);
    vu0_normalize3(&z, o->motion.headVel.f);
    vu0_cross(&y, &z, &dn);
    vu0_normalize3(&y, &y);
    vu0_cross(&x, &y, &z);
    x.f[3] = 0.0f;
    y.f[3] = 0.0f;
    z.f[3] = 0.0f;
    iosSetCameraMatrix(cam, &pos, &z, &y);
    vu0_invert(inv, cam);
    if (len < r + r)
        r = len * 0.5f;
    vu0_scale4(&c, &x, r);
    vu0_add3(&c, base, &c);
    vu0_sub3(&d, tgt, &c);
    vu0_apply(&d, cam, &d);
    d.f[1] = 0.0f;
    len = vu0_length3b(&d);
    if (AI_CalcIntersectionCircleXZ(&p1, &p2, &ZeroPoint, &d, r, vu0_sqrt(len * len - r * r)) > 0) {
        vu0_apply(w->endPos.f, inv, &p1);
        vu0_add3(w->endPos.f, w->endPos.f, &c);
        vu0_sub3(w->endVel.f, tgt, w->endPos.f);
        vu0_scale4(w->endVel.f, w->endVel.f, spd / vu0_length3b(w->endVel.f));
    }
    vu0_normalize3(&u, &p1);
    a = iosGetACosfExact(vu0_dot3(&XUnitVectorInv, &u));
    if (u.f[2] < 0.0f)
        a = 6.2831852f - a;
    vu0_scale4(w->startVel.f, o->motion.headVel.f, o->lastSpeed / o->speed);
    w->startPos.q = *(s128 *)base;
    vu0_clear(w->endAccel.f);
    t = r * a / spd;
    w->duration = t;
    w->elapsed = gcGlobalVar.animeDelta * o->speed;
    if (t < gcGlobalVar.animeDelta * o->speed)
        w->duration = gcGlobalVar.animeDelta * o->speed;
    {
    register char *p20 REGPIN("$17") = w->c.f;
    register char *p50 REGPIN("$16");
    ASM_BARRIER_VOLATILE("" : : "r"(p20));
    p50 = w->startPos.f;
    {
    register char *a5 REGPIN("$9") = w->endAccel.f;
    AI_GetAccelC3XYZ(p20, w->startVel.f, w->endVel.f, p50, w->endPos.f, a5, w->duration);
    }
    AI_GetAccelA3XYZ(w, w->startVel.f, p50, w->endPos.f, w->endAccel.f, p20, w->duration);
    AI_GetAccelB3XYZ(w->b.f, w->startVel.f, w->endVel.f, p50, w->endPos.f, p20, w->duration);
    }
    return w->duration;
}

static inline void rotate_45F40(void *v, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(q);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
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
        vu0_store(EE_ADDR(o0, 0x0), 10);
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(q) : "memory");
#endif
}

static inline void rotate_nm(void *v, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(q);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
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
        vu0_store(EE_ADDR(o0, 0x0), 10);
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(q) );
#endif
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
    len = vu0_length3b(&tmp);
    vu0_unit3(&tmp);
    vu0_normalize3(&n1, v0);
    vu0_normalize3(&n2, v1);
    a = vu0_length3b(v0) * vu0_dot3(&n1, &tmp);
    b = vu0_length3b(v1) * vu0_dot3(&n2, &tmp);
    return AI_GetTimeFromAccelC3(a, b, len, acc);
}

static inline void vblend(void *out, void *b, int k)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(b);
        EeReg o2 = EE_REG(k);
        vu0_qmtc2(7, o2);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 9);
    }
#else
    __asm__ __volatile__("qmtc2.ni %2, vf7\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(b), "r"(k) : "memory");
#endif
}

/* Path-follow state init: scales the heading by lastSpeed / speed, draws two random unit vectors, sets the
 * end position and the end velocity (blended 0.8/0.2), and sets up the accelerations. The blend factor's bits
 * are pinned to $t0 and the 0.1 store to $f1. */
static void setWanderPath(Strand *o, Spline *w)
{
    Vec4 a;
    Vec4 b;
    float two;
    float t;

    two = 2.0f;
    vu0_scale4(w->startVel.f, w->vel.f, o->lastSpeed / o->speed);
    w->startPos.q = w->pos.q;
    iosGetDRandomVector(&a);
    iosGetDRandomVector(&b);
    a.f[1] = 0.0f;
    vu0_unit3(&a);
    vu0_unit3(&b);
    vu0_scale4(&b, &b, 0.19999999f);
    vu0_add4(w->endPos.f, o->above.f, &b);
    vu0_sub3(w->endVel.f, w->endPos.f, o->origin.f);
    w->endVel.f[1] = 0.0f;
    vu0_unit3(w->endVel.f);
    {
    register int sb REGPIN("$8");
    float k = 0.79999997f;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG((float)(k));
        o0 = o1;
        EE_OUT(sb, o0);
    }
#else
    __asm__("mfc1 %0, %1" : "=r"(sb) : "f"(k));
#endif
    vblend(w->endVel.f, &a, sb);
    }
    { register float c REGPIN("$f1") = 0.1f; w->endVel.f[1] = c; }
    vu0_scale4(w->endVel.f, w->endVel.f, two / vu0_length3b(w->endVel.f));
    vu0_clear(w->endAccel.f);
    t = o->stateTime;
    w->duration = t;
    w->elapsed = gcGlobalVar.animeDelta * o->speed;
    if (t < gcGlobalVar.animeDelta * o->speed)
        w->duration = gcGlobalVar.animeDelta * o->speed;
    {
    register char *a5 REGPIN("$9") = w->endAccel.f;
    AI_GetAccelC3XYZ(w->c.f, w->startVel.f, w->endVel.f, w->startPos.f, w->endPos.f, a5, w->duration);
    }
    AI_GetAccelA3XYZ(w, w->startVel.f, w->startPos.f, w->endPos.f, w->endAccel.f, w->c.f, w->duration);
    AI_GetAccelB3XYZ(w->b.f, w->startVel.f, w->endVel.f, w->startPos.f, w->endPos.f, w->c.f, w->duration);
}

static inline s128 *layoutPos(char *obj)
{
    return (s128 *)((ObjLayout *)GetLayoutClass((int)((GameObject *)obj)->obj))->worldPos;
}

/* The $t1 pin sets up AI_GetAccelC3XYZ's sixth argument first, o is pinned to $s3, new_var breaks the w->endVel
 * CSE and the do/while (0) fixes a store order. Reading the first layout position through an inline helper and a.f[1]
 * through a pointer give the Original's copy order. */
static void setApproachPath(char *o_in, Spline *w)
{
    register Strand *o REGPIN("$19") = o_in;
    Vec4 dir;
    int new_var;
    Vec4 t;
    Vec4 a;
    Vec4 b;
    float sp = o->pathSpeed;
    float len;
    float d;
    float f;
    float lo;
    s128 *pd;
    register char *p70 REGPIN("$22");

    w->startPos.q = w->pos.q;
    ((Vec4 *)(w->endPos.f))->q = *layoutPos(o);
    vu0_scale4(w->startVel.f, w->vel.f, o->lastSpeed / o->speed);
    vu0_sub4(&dir, w->endPos.f, w->startPos.f);
    vu0_unit3(&dir);
    vu0_lerp4(w->endVel.f, &dir, o->drift.f, 0.7f);
    vu0_unit3(w->endVel.f);
    vu0_scale4(w->endVel.f, w->endVel.f, sp);
    len = vu0_length3b(o->targetVel.f);
    if (len > 0.0f)
        vu0_scale4(&t, o->targetVel.f, 1.0f / len);
    d = vu0_dot3(&t, &dir);
    if (d > 0.0f)
        sp += len * d;
    p70 = w->endAccel.f;
    vu0_clear(p70);
    d = vu0_dist3b(w->startPos.f, w->endPos.f);
    lo = 150.0f;
    pd = (s128 *)(o->center.f);
    w->duration = d / sp;
    do {
        new_var = 0x40;
        a.q = *(s128 *)((ObjLayout *)GetLayoutClass(o->target))->worldPos;
        b.q = *pd;
        b.f[1] = 0.0f;
        a.f[1] = 0.0f;
        d = vu0_dist3b(&a, &b);
        if (d <= lo)
            f = 1.0f;
        else if (d >= 200.0f) {
            float *af = a.f;
            f = af[1];
        }
        else
            f = 1.0f - (d - lo) / 50.0f;
        w->duration *= f;
        w->elapsed = gcGlobalVar.animeDelta * o->speed;
        if (w->duration < gcGlobalVar.animeDelta * o->speed)
            w->duration = gcGlobalVar.animeDelta * o->speed;
        {
        register char *a5 REGPIN("$9") = p70;
        AI_GetAccelC3XYZ(w->c.f, w->startVel.f, (char *)w + new_var, w->startPos.f, w->endPos.f, a5, w->duration);
        }
        AI_GetAccelA3XYZ(w, w->startVel.f, w->startPos.f, w->endPos.f, p70, w->c.f, w->duration);
        AI_GetAccelB3XYZ(w->b.f, w->startVel.f, (char *)w + new_var, w->startPos.f, w->endPos.f, w->c.f, w->duration);
    } while (0);
}

static inline void rotateTo(void *out, void *v, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(v);
        EeReg o2 = EE_REG(q);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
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
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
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
    len = vu0_length3b(&tmp);
    vu0_unit3(&tmp);
    vu0_normalize3(&n1, v0);
    vu0_normalize3(&n2, v1);
    a = vu0_length3b(v0) * vu0_dot3(&n1, &tmp);
    b = vu0_length3b(v1) * vu0_dot3(&n2, &tmp);
    return AI_GetTimeFromAccelC3(a, b, len, acc);
}

/* Starts a path that swings past the target at path.pos: turns away from it to the side it isn't on, steps the
 * position, sets the start and end speeds, and gets the travel time and accelerations. */
static void setSwingPastPath(Strand *o, Spline *w)
{
    Vec4 pos;
    Vec4 dir;
    Vec4 step;
    Vec4 vel;
    Vec4 side;
    Vec4 to;
    ObjLayout *lc;
    Vec4 *pd = &dir;
    float dist = 2.0f;
    float d;
    float t;
    float lim;

    lc = GetLayoutClass(o->target);
    pos.q = *(s128 *)lc->worldPos;
    {
        Vec4 *z = &ZUnitVector;

        ASM_BARRIER("" : "+r"(z));
        rotateTo(pd, z, lc->worldQuat);
    }
    vu0_unit3(&dir);
    vu0_sub3(&to, o->motion.path.pos.f, &pos);
    vu0_unit3(&to);
    if ((float)AI_GetSideSignalFromDirLev(&dir, &to) > 0.0f)
        vu0_cross(&side, &YUnitVectorInv, &dir);
    else
        vu0_cross(&side, &YUnitVector, &dir);
    vu0_unit3(&side);
    d = vu0_dot3(&dir, &to);
    if (d >= 0.0f) {
        AI_GetNegaVector(&side, &side);
        d = -d;
    }
    vu0_lerp4(&step, &dir, &side, d * 0.3f + 0.8f);
    vu0_unit3(&step);
    vu0_scale4(&step, &step, dist);
    vu0_add4(&pos, &pos, &step);
    vu0_scale4(&vel, &side, -o->pathSpeed);
    vu0_scale4(w->startVel.f, w->vel.f, o->lastSpeed / o->speed);
    w->startPos.q = w->pos.q;
    w->endVel.q = vel.q;
    w->endPos.q = pos.q;
    vu0_clear(w->endAccel.f);
    t = getTime_46580(w->pos.f, w->startVel.f, w->endPos.f, w->endVel.f, o->pathSpeed);
    w->duration = t;
    w->elapsed = gcGlobalVar.animeDelta * o->speed;
    lim = 18.8495541f / o->pathSpeed;
    if (lim < t)
        w->duration = lim;
    if (w->duration < gcGlobalVar.animeDelta * o->speed)
        w->duration = gcGlobalVar.animeDelta * o->speed;
    {
        register char *a5 REGPIN("$9") = w->endAccel.f;

        AI_GetAccelC3XYZ(w->c.f, w->startVel.f, w->endVel.f, w->startPos.f, w->endPos.f, a5, w->duration);
    }
    AI_GetAccelA3XYZ(w, w->startVel.f, w->startPos.f, w->endPos.f, w->endAccel.f, w->c.f, w->duration);
    AI_GetAccelB3XYZ(w->b.f, w->startVel.f, w->endVel.f, w->startPos.f, w->endPos.f, w->c.f, w->duration);
}

static const Vec4F sLayoutOffset = {{ -0.02f, 0.1f, 0.0f, 0.0f }};

/* Path-follow init: rotates an offset and ZUnitVectorInv by the layout's quaternion, builds the two control
 * points, gets and clamps the travel time and sets up the accelerations. Register tricks: rotate without the "memory"
 * clobber, the barrier before the worldPos load, the pins, and getTime's argument order (p0, v0, p1, v1). */
static void setAttackPath(Strand *o, Spline *w)
{
    Vec4 pos;
    Vec4 dir;
    Vec4 *pd = &dir;
    register Vec4 *pp REGPIN("$17") = &pos;
    ObjLayout *lc = GetLayoutClass(o->target);
    Vec4F off = sLayoutOffset;
    float t;
    char *w40;
    float lim;
    void *po = &off;

    ASM_BARRIER_VOLATILE("");
    pos.q = *(s128 *)lc->worldPos;
    rotate_nm(po, lc->worldQuat);
    { register void *pa REGPIN("$4") = &off; VADD3(pp, pp, pa); }
    dir.q = ZUnitVectorInv.q;
    rotate_45F40(pd, lc->worldQuat);
    dir.f[1] = 1.0f;
    vu0_unit3(pd);
    vu0_scale4(w->startVel.f, w->vel.f, o->lastSpeed / o->speed);
    vu0_scale4(w->endVel.f, &dir, o->pathSpeed);
    { register s128 a REGPIN("$2") = pos.q;
      w->endPos.q = a; }
    w->startPos.q = w->pos.q;
    w40 = w->endVel.f;
    w->endAccel.q = ZeroVector.q;
    {
        register char *r3 REGPIN("$7") = w40;
        t = getTime_46580(w->pos.f, w->startVel.f, w->endPos.f, r3, o->pathSpeed + o->pathSpeed);
    }
    w->duration = t;
    w->elapsed = gcGlobalVar.animeDelta * o->speed;
    lim = 6.2831852f / o->pathSpeed;
    if (lim < t)
        w->duration = lim;
    if (w->duration < gcGlobalVar.animeDelta * o->speed)
        w->duration = gcGlobalVar.animeDelta * o->speed;
    {
    register char *a5 REGPIN("$9") = w->endAccel.f;
    AI_GetAccelC3XYZ(w->c.f, w->startVel.f, w40, w->startPos.f, w->endPos.f, a5, w->duration);
    }
    AI_GetAccelA3XYZ(w, w->startVel.f, w->startPos.f, w->endPos.f, w->endAccel.f, w->c.f, w->duration);
    AI_GetAccelB3XYZ(w->b.f, w->startVel.f, w->endVel.f, w->startPos.f, w->endPos.f, w->c.f, w->duration);
}

/* Path-follow init like setAttackPath, with the travel time len / pathSpeed. pp is pinned to $s1. */
static void setAttackPathAtSpeed(Strand *o, Spline *w)
{
    Vec4 tmp;
    Vec4 dir;
    Vec4 pos;
    Vec4 *pd = &dir;
    register Vec4 *pp REGPIN("$17") = &pos;
    ObjLayout *lc = GetLayoutClass(o->target);
    Vec4F off = sLayoutOffset;
    float len;
    float a;
    void *po = &off;

    ASM_BARRIER_VOLATILE("");
    pos.q = *(s128 *)lc->worldPos;
    rotate_nm(po, lc->worldQuat);
    { register void *pa REGPIN("$4") = &off; VADD3(pp, pp, pa); }
    dir.q = ZUnitVectorInv.q;
    rotate_45F40(pd, lc->worldQuat);
    dir.f[1] = 1.0f;
    vu0_unit3(pd);
    { register s128 a REGPIN("$2") = pos.q;
      w->endPos.q = a; }
    w->startPos.q = w->pos.q;
    vu0_sub4(&tmp, w->endPos.f, w->startPos.f);
    len = vu0_length3b(&tmp);
    vu0_scale4(&tmp, &tmp, 1.0f / len);
    vu0_scale4(w->endVel.f, &tmp, o->pathSpeed);
    w->startVel.q = w->vel.q;
    w->endAccel.q = ZeroVector.q;
    a = len / o->pathSpeed;
    w->duration = a;
    w->elapsed = gcGlobalVar.animeDelta * o->speed;
    if (a < gcGlobalVar.animeDelta * o->speed)
        w->duration = gcGlobalVar.animeDelta * o->speed;
    {
    register char *a5 REGPIN("$9") = w->endAccel.f;
    AI_GetAccelC3XYZ(w->c.f, w->startVel.f, w->endVel.f, w->startPos.f, w->endPos.f, a5, w->duration);
    }
    AI_GetAccelA3XYZ(w, w->startVel.f, w->startPos.f, w->endPos.f, w->endAccel.f, w->c.f, w->duration);
    AI_GetAccelB3XYZ(w->b.f, w->startVel.f, w->endVel.f, w->startPos.f, w->endPos.f, w->c.f, w->duration);
}

/* Path-follow init like setAttackPathAtSpeed, keeping the travel time at dt * speed or more. pp is pinned to $s1. */
static void setAttackPathMinTime(Strand *o, Spline *w)
{
    Vec4 tmp;
    Vec4 pos;
    Vec4 dir;
    Vec4 *pd = &dir;
    register Vec4 *pp REGPIN("$17") = &pos;
    ObjLayout *lc = GetLayoutClass(o->target);
    Vec4F off = sLayoutOffset;
    float len;
    void *po = &off;

    ASM_BARRIER_VOLATILE("");
    pos.q = *(s128 *)lc->worldPos;
    rotate_nm(po, lc->worldQuat);
    { register void *pa REGPIN("$4") = &off; VADD3(pp, pp, pa); }
    dir.q = ZUnitVectorInv.q;
    rotate_45F40(pd, lc->worldQuat);
    dir.f[1] = 1.0f;
    vu0_unit3(pd);
    { register s128 a REGPIN("$2") = pos.q;
      w->endPos.q = a; }
    vu0_sub4(&tmp, w->endPos.f, w->startPos.f);
    len = vu0_length3b(&tmp);
    vu0_scale4(&tmp, &tmp, 1.0f / len);
    vu0_scale4(w->endVel.f, &tmp, o->pathSpeed);
    w->startVel.q = w->vel.q;
    if (w->duration < gcGlobalVar.animeDelta * o->speed)
        w->duration = gcGlobalVar.animeDelta * o->speed;
    {
    register char *a5 REGPIN("$9") = w->endAccel.f;
    AI_GetAccelC3XYZ(w->c.f, w->startVel.f, w->endVel.f, w->startPos.f, w->endPos.f, a5, w->duration);
    }
    AI_GetAccelA3XYZ(w, w->startVel.f, w->startPos.f, w->endPos.f, w->endAccel.f, w->c.f, w->duration);
    AI_GetAccelB3XYZ(w->b.f, w->startVel.f, w->endVel.f, w->startPos.f, w->endPos.f, w->c.f, w->duration);
}

/* Path-follow state entry: when state changes, resets the per-state fields and sets up the new state. Two
 * function-level Vec4 slots are shared by states 1 and 4; b is a plain s128 so its address isn't CSE'd across calls. */
static void enterStrandState(Strand *o)
{
  Vec4 a;
  s128 b;
  if (o->state == o->lastState)
  {
    return;
  }
  o->stateAge = 0.0f;
  switch (o->state)
  {
    case 1:
    {
      Motion *w;
      float t;
      s128 *src;
      s128 *dst;
      int i;
      float h;
      o->outCount = 0;
      o->emerging = 1;
      o->taperEnd = 0.0f;
      o->taperStart = 0.0f;
      o->taperIndex = 0;
      o->taperMoves = 0;
      w = &o->motion;
      initStrandMotion(w);
      o->done = 0;
      o->x80 = 2;
      o->lastSpeed = (o->speed = 0.1f);
      o->stateTime = 5.0f;
      a.q = o->normal.q;
      o->pathSpeed = 0.0f;
      o->offsetSpeed = 0.0f;
      o->offsetSize = 0.0f;
      src = (s128 *)o->points;
      dst = (s128 *)o->lastPoints;
      vu0_scale4(&a, &a, -o->spacing);
      h = 0.5f;
      *src = o->origin.q;
      ((float *) src)[3] = h;
      i = 1;
      goto check;
      loop:
    vu0_add4(src, src - 1, &a);

      ((float *) src)[3] = h;
      i++;
      check:
    *(dst++) = *(src++);

      if (i < o->pointCount)
    {
      goto loop;
    }
      w->path.startVel.q = o->normal.q;
      w->path.startPos.q = o->origin.q;
      vu0_clear(o->motion.path.endAccel.f);
      getStrandTurnTarget(o, o->motion.path.endPos.f, &b);
      vu0_scale4(o->motion.path.endVel.f, &b, 2.0f);
      w->path.pos.q = o->origin.q;
      w->path.vel.q = ZeroVector.q;
      t = o->stateTime;
      w->path.duration = t;
      w->path.elapsed = gcGlobalVar.animeDelta * o->speed;
      if (t < gcGlobalVar.animeDelta * o->speed)
    {
      w->path.duration = gcGlobalVar.animeDelta * o->speed;
    }
      {
        register char *a5 REGPIN("$9") = o->motion.path.endAccel.f;
      AI_GetAccelC3XYZ(o->motion.path.c.f, o->motion.path.startVel.f, o->motion.path.endVel.f,
          o->motion.path.startPos.f, o->motion.path.endPos.f, a5, w->path.duration);
      }
      AI_GetAccelA3XYZ(w, o->motion.path.startVel.f, o->motion.path.startPos.f, o->motion.path.endPos.f,
          o->motion.path.endAccel.f, o->motion.path.c.f, w->path.duration);
      AI_GetAccelB3XYZ(o->motion.path.b.f, o->motion.path.startVel.f, o->motion.path.endVel.f,
          o->motion.path.startPos.f, o->motion.path.endPos.f, o->motion.path.c.f, w->path.duration);
      o->motion.lastHead.q = o->motion.path.pos.q;
      break;
    }

    case 2:
      o->stateTime = 5.0f;
      setWanderPath(o, &o->motion.path);
      return;

    case 3:
    {
      Spline *p;
      o->taperMoves = 1;
      if (o->emerging)
    {
      o->taperIndex = o->motion.reached;
    }
      o->speed = 3.0f;
      o->offsetSpeed = 3.0f;
      o->stateTime = 5.0f;
      updateStrandHead(o, &o->motion);
      p = &o->motion.offset;
      vu0_clear(p);
      vu0_clear(o->motion.offset.b.f);
      vu0_clear(o->motion.offset.c.f);
      vu0_clear(o->motion.offset.startVel.f);
      vu0_clear(o->motion.offset.endVel.f);
      vu0_clear(o->motion.offset.startPos.f);
      vu0_clear(o->motion.offset.endPos.f);
      vu0_clear(o->motion.offset.endAccel.f);
      vu0_clear(o->motion.offset.pos.f);
      vu0_clear(o->motion.offset.vel.f);
      p->duration = 0.0f;
      p->elapsed = 0.0333667f;
      o->motion.path.vel.q = o->motion.headVel.q;
      o->motion.path.pos.q = o->motion.head.q;
      break;

    }
    case 4:
    {
      Spline *w4 = &o->motion.path;

      o->speed = 3.0f;
      o->offsetSpeed = 3.0f;
      a.q = o->motion.path.pos.q;
      b = *(*((s128 **) (GetLayoutClass(o->target) + 0x134)));
      o->stateTime = setTangentPath(o, w4, &b, 2.0f, 3.0f);
      a.q = o->motion.path.pos.q;
      break;
    }
    case 5:
      o->speed = 1.0f;
      o->stateTime = 5.0f;
      o->emerging = 0;
      o->offsetSize = 0.0f;
      o->offsetSpeed = 0.0f;
      o->pathSpeed = vu0_length3b(o->motion.headVel.f) * o->lastSpeed;
      break;

    case 6:
      o->speed = 1.0f;
      o->stateTime = o->motion.path.duration;
      break;

    case 7:
    {
      Spline *p;
      o->stateTime = o->motion.path.duration;
      o->speed = 1.0f;
      updateStrandHead(o, &o->motion);
      p = &o->motion.offset;
      vu0_clear(p);
      vu0_clear(o->motion.offset.b.f);
      vu0_clear(o->motion.offset.c.f);
      vu0_clear(o->motion.offset.startVel.f);
      vu0_clear(o->motion.offset.endVel.f);
      vu0_clear(o->motion.offset.startPos.f);
      vu0_clear(o->motion.offset.endPos.f);
      vu0_clear(o->motion.offset.endAccel.f);
      vu0_clear(o->motion.offset.pos.f);
      vu0_clear(o->motion.offset.vel.f);
      p->duration = 0.0f;
      p->elapsed = 0.0333667f;
      o->motion.path.vel.q = o->motion.headVel.q;
      o->motion.path.pos.q = o->motion.head.q;
      break;

    }
    case 8:
      break;

    case 9:
      o->stateTime = 0.0f;
      break;

    case 10:
      o->stateTime = 3.0f;
      break;

  }

}

/* Path-follow state update: when A0 < A4 re-derives the heading, randomises it by f21, scales it and refreshes
 * the accelerations, then updates position and velocity. The floats go straight into the qmtc2 asm as "r" operands, so
 * gcc schedules the mfc1 itself. Setting s5 after the second accel call fixes most argument-move order. */
static void resteerPath(Strand *o, Spline *p, float f21, float f22, float f20)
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

    float a4 = p->elapsed;

    if (p->duration < a4) {
        L.n.q = p->vel.q;
        L.n.x = 0.0f;
        L.n.y = 0.0f;
        if (AI_CheckNormZero(&L.n) != 0) {
            vu0_unit3(&L.n);
        } else {
            L.n.q = ZUnitVector.q;
        }
        vu0_clear(&L.k);
        L.k.x = (2.0f * iosGetRandom() - 1.0f) * f21;
        {
            float nf = -f20;

            vu0_scale4(&L.t, &L.n, nf);
        }
        p->endPos.q = L.k.q;
        p->endVel.q = L.t.q;
        s7 = p->endAccel.f;
        vu0_clear(s7);
        s3 = p->startVel.f;
        ratio = o->lastSpeed / o->speed;
        fp = p->vel.f;
        vu0_scale4(s3, fp, ratio);
        p->duration = f22;
        p->startPos.q = p->pos.q;
        p->elapsed = gcGlobalVar.animeDelta * o->speed;
        lim = gcGlobalVar.animeDelta * o->speed;
        if (f22 < lim)
            p->duration = lim;
        s6 = p->c.f;
        s4 = p->startPos.f;
        s0 = p->endPos.f;
        s1 = p->endVel.f;
        { register char *t1 REGPIN("$9") = s7; AI_GetAccelC3XYZ(s6, s3, s1, s4, s0, t1, p->duration); }
        AI_GetAccelA3XYZ(p, s3, s4, s0, s7, s6, p->duration);
        s5 = p->b.f;
        AI_GetAccelB3XYZ(s5, s3, s1, s4, s0, s6, p->duration);
    } else {
        s3 = p->startVel.f;
        fp = p->vel.f;
        s6 = p->c.f;
        s4 = p->startPos.f;
        s5 = p->b.f;
    }
    AI_GetPosition3XYZ(p->pos.f, p, s5, s6, s4, s3, p->elapsed);
    AI_GetVelocity3XYZ(fp, p, s5, s6, s3, p->elapsed);
}

static int stepPath(Strand *ai)
{
    float *key = (float *)(ai->motion.path.a.f);

    if (key[0xA4 / 4] <= key[0xA0 / 4]) {
        AI_GetPosition3XYZ((float *)(ai->motion.path.pos.f), key, (float *)(ai->motion.path.b.f),
            (float *)(ai->motion.path.c.f),
                           (float *)(ai->motion.path.startPos.f), (float *)(ai->motion.path.startVel.f), key[0xA4 / 4]);
        AI_GetVelocity3XYZ((float *)(ai->motion.path.vel.f), key, (float *)(ai->motion.path.b.f),
            (float *)(ai->motion.path.c.f),
                           (float *)(ai->motion.path.startVel.f), key[0xA4 / 4]);
        return 1;
    }
    AI_GetPosition3XYZ((float *)(ai->motion.path.pos.f), key, (float *)(ai->motion.path.b.f),
        (float *)(ai->motion.path.c.f),
                       (float *)(ai->motion.path.startPos.f), (float *)(ai->motion.path.startVel.f), key[0xA0 / 4]);
    AI_GetVelocity3XYZ((float *)(ai->motion.path.vel.f), key, (float *)(ai->motion.path.b.f),
        (float *)(ai->motion.path.c.f),
                       (float *)(ai->motion.path.startVel.f), key[0xA0 / 4]);
    return 0;
}

/* Path-follow step: updates velocity, advances the path cursor (reached) and, when it changes, scans the path
 * for the next point that fits, picks a random duration and calls resteerPath. The scan loop has its own qa2/lim2,
 * the pointer its asm reads is an explicit copy qc (kept distinct by an empty "+r" asm), and gv sits in a do/while (0)
 * to schedule that copy. */
static void stepOffsetPath(Strand *o)
{
    Spline *w;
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

    w = &o->motion.path;
    old = o->motion.reached;
    AI_UpdateVelocity(&o->pathSpeed, 25.0f, 10.0f);
    p180 = o->motion.path.pos.f;
    p190 = o->motion.path.vel.f;
    p160 = o->motion.path.endPos.f;
    pb = w->elapsed;
    pa = w->duration;
    qa = vu0_dist3b(p180, p160);
    qb = vu0_length3b(p190);
    lim = *(float *)&gcGlobalVar.animeDelta * o->speed;
    hit = 1;
    if (!(qa <= qb * lim) && !(pa < pb))
        hit = 0;
    if (hit != 0)
        o->motion.reached = o->motion.reached + 1;
    cur = o->motion.reached;
    if (!(cur < o->pointCount))
        return;
    if (cur != old) {
        w->startVel.q = w->vel.q;
        if (!(o->motion.reached < o->pointCount))
            return;
        q50 = w->startPos.f;
        do { gv = (char *)&gcGlobalVar; } while (0);
        qc = q50; ASM_BARRIER("" : "+r"(qc));
        p60 = w->endPos.f;
        do {
            w->startPos.q = *(s128 *)((cur << 4) + (int)o->points);
            qa2 = vu0_dist3b(qc, p60);
            qa2 = qa2 / o->pathSpeed;
            w->duration = qa2;
            lim2 = ((GcGlobalVar *)gv)->animeDelta * o->speed;
            w->elapsed = lim2;
            if (lim2 <= qa2)
                goto found;
            o->motion.reached = o->motion.reached + 1;
            cur = o->motion.reached;
        } while (cur < o->pointCount);
    found:
        if (!(o->motion.reached < o->pointCount))
            return;
        o->motion.lastHead.q = *(s128 *)q50;
        ((void (*)(char *, char *, char *, char *))setAttackPathMinTime)(o, w, w->endPos.f, qc);
    } else {
        setAttackPathAtSpeed(o, w);
    }
    stepPath(o);
    r = AI_GetRandomRange(0.3f, 0.6f);
    {
        float k = 20.0f;
        resteerPath(o, &o->motion.offset2, r, r * 3.1415927f / k, k);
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
static void execStrandMotion(Strand *o)
{
    Vec4 p;
    Vec4 d;
    Spline *w;
    float A;
    float B;
    float C;

    updateStrandState(o);
    enterStrandState(o);
    switch (o->state) {
    case 1:
        B = RR(0.7f, 0.9f);
        UV(&o->speed, 3.0f, 10.0f);
        if (o->speed < 0.1f)
            o->speed = 0.1f;
        stepPath(o);
        UV(&o->offsetSpeed, 2.0f, 2.0f);
        A = o->offsetSpeed;
        UV(&o->offsetSize, B, 1.0f);
        B = o->offsetSize;
        resteerPath(o, &o->motion.offset, B, B * 3.1415926f / A, A);
        o->interest.q = o->center.q;
        o->interest.f[1] = o->motion.path.pos.f[1];
        break;
    case 2:
        B = RR(0.5f, 1.0f);
        UV(&o->offsetSpeed, 2.5f, 3.0f);
        A = o->offsetSpeed;
        UV(&o->speed, 3.0f, 10.0f);
        if (o->speed < 0.1f)
            o->speed = 0.1f;
        stepPath(o);
        resteerPath(o, &o->motion.offset, B, B * 3.1415926f / A, A);
        o->interest.q = o->center.q;
        o->interest.f[1] = o->motion.path.pos.f[1];
        break;
    case 3:
        B = RR(1.3f, 1.3f);
        w = &o->motion.path;
        C = o->offsetSpeed;
        if (w->elapsed > w->duration) {
            A = B * 6.0f;
            vu0_sub3(&d, o->above.f, o->motion.head.f);
            if (vu0_length3b(&d) < A)
                iosGetDRandomVector(&p);
            else
                p.q = d.q;
            vu0_scale4(&p, &p, A / vu0_length3b(&p));
            vu0_add3(&p, o->motion.head.f, &p);
            p.f[3] = 1.0f;
            setTangentPath(o, w, &p, B, C);
        }
        stepPath(o);
        o->interest.q = o->center.q;
        o->interest.f[1] = o->motion.path.pos.f[1];
        break;
    case 4:
        stepPath(o);
        o->interest.q = o->center.q;
        o->interest.f[1] = o->motion.path.pos.f[1];
        break;
    case 5: {
        float A, B, D;
        RR(0.8f, 1.0f);
        UV(&o->offsetSize, 1.0f, 3.0f);
        A = o->offsetSize;
        UV(&o->offsetSpeed, 15.0f, 50.0f);
        B = o->offsetSpeed;
        UV(&o->pathSpeed, 25.0f, 3.0f);
        setApproachPath(o, &o->motion.path);
        stepPath(o);
        D = A * 3.1415926f;
        resteerPath(o, &o->motion.offset, A, D / B, B);
        o->interest.q = o->motion.path.pos.q;
        break;
    }
    case 6: {
        float A, B, D;
        B = 20.0f;
        A = RR(0.3f, 0.6f);
        UV(&o->pathSpeed, 25.0f, 10.0f);
        setSwingPastPath(o, &o->motion.path);
        stepPath(o);
        D = A * 3.1415926f;
        resteerPath(o, &o->motion.offset, A, D / B, B);
        break;
    }
    case 7: {
        float A, B, D;
        B = 20.0f;
        A = RR(0.3f, 0.6f);
        UV(&o->pathSpeed, 25.0f, 10.0f);
        setAttackPath(o, &o->motion.path);
        stepPath(o);
        D = A * 3.1415926f;
        resteerPath(o, &o->motion.offset2, A, D / B, B);
        break;
    }
    case 8:
        stepOffsetPath(o);
        break;
    }
    updateStrandHead(o, &o->motion);
}

static inline void scale(StripVec *out, StripVec *v, float f)
{
    int bits;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG((float)(f));
        o0 = o1;
        EE_OUT(bits, o0);
    }
#else
    __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(f));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(bits);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_qmtc2(6, o1);
        vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         : : "r"(v), "r"(bits));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("sqc2 vf5, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

/* Ribbon strip builder: transforms each path point by the camera matrix and writes two vertices per point,
 * offset sideways by half the point width (w), with the depth of the transformed point. */
static void buildStrandStrip(Strand *o, StripVec *out)
{
    StripVec cur;
    StripVec a;
    StripVec b;
    StripVec c;
    StripVec dir;
    StripVec side;
    StripVec m[4];
    int count = o->pointCount;
    StripVec *pts = *(StripVec**)&o->points;
    float depth;
    int i;

    iosCopyMatrix(m, (float *)iosgluGetCameraContext()->view);
    cur.q = pts[0].q;
    cur.f.w = 1.0f;
    vu0_apply(&a, m, &cur);
    depth = a.f.z;
    a.f.z = 0.0f;
    for (i = 0; i < count; i++) {
        float next;
        int j;

        if (i == count - 1) {
            StripVec d;

            vu0_sub3(&d, &pts[i], &pts[i - 1]);
            vu0_add3(&cur, &pts[i], &d);
        } else {
            cur.q = pts[i + 1].q;
        }
        cur.f.w = 1.0f;
        vu0_apply(&c, m, &cur);
        next = c.f.z;
        c.f.z = 0.0f;
        vu0_sub3(&dir, &a, &c);
        vu0_normalize3(&dir, &dir);
        vu0_cross(&side, &ZUnitVector, &dir);
        scale(&side, &side, pts[i].f.w * 0.5f);
        for (j = 0; j < 2; j++) {
            if (j == 0)
                vu0_add3(&out[i * 3 + j], &a, &side);
            else
                vu0_sub3(&out[i * 3 + j], &a, &side);
            out[i * 3 + j].f.z = depth;
        }
        b.q = a.q;
        b.f.z = 0.0f;
        a.q = c.q;
        depth = next;
    }
}

static const char sBossWorm[] = "boss_worm";

static void drawStrandStrip(Strand *o, char *v)
{
    float m[16] __attribute__((aligned(16)));
    int s;
    int n;
    int i;
    int k;
    float *al;
    float *ap;
    register float one REGPIN("$f20");
    char *p;
    float *t;
    char *q;

    n = o->motion.reached;
    al = o->swarm->alphas;
    if (n > 0)
        s = n - 1;
    else
        s = 0;
    if (n < o->outCount) {
        vu0_invert(m, (float *)iosgluGetCameraContext()->view);
        iosDlPushLayer(0x17);
        i = s;
        texTransRequest(texSearchMopByName(sBossWorm), 0, 0);
        glEnable(3);
        glBegin(8);
        glSetReg(0x4E, *(int *)(iosGetCurrentDC() + 0x164) | 0x31000000 | 0x100000000LL);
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
        if (!(o->outCount < i)) {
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
            if (!(o->outCount < i)) goto loop;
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
static void buildStrandMesh(Strand *o, int mesh, int prev, int next, int start)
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
    Vec4 *pt = (Vec4 *)o->points + start;
    float *alpha = (float *)o->swarm->alphas + start;
    float z;
    float nextZ;
    float full = 128.0f;
    int j;

    iosCopyMatrix(m, (float *)iosgluGetCameraContext()->view);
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
        vu0_unit3(&dir);
        vu0_cross(&side, &ZUnitVector, &dir);
        vu0_scale4(&side, &side, pt[i].f[3] * 0.5f);
        if (i == 0 && prev != 0) {
            float none = 0.0f;

            for (j = 0; j < 2; j++) {
                ASM_BARRIER("" : "+f"(none)); /* keeps 0.0f in a register */
                if (start < o->motion.reached - 2) {
                    F(cell(mesh, j, 0), 0xEC) = none;
                } else if (start <= o->outCount) {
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
                ASM_BARRIER("" : "+f"(none));
                if (start + i < o->motion.reached - 2) {
                    F(cell2(mesh, j, i), 0xEC) = none;
                } else if (start + i <= o->outCount) {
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

static void updateStrandMeshes(Strand *w, int a1, int a2, int level)
{
    int i;
    int n;

    if (level >= w->pointCount)
        return;
    if (w->flat == 0) {
        int ofs = 0;
        void *prev = 0;

        n = w->swarm->meshCount;
        for (i = 0; i < n; i++) {
            void *next;
            int more;

            if (i == n - 1) {
                next = 0;
                more = 0;
            } else {
                next = w->meshes[i + 1];
                more = 1;
            }
            if (w->meshes[i] != 0)
                ((void (*)(Strand *, void *, void *, void *, int, int))buildStrandMesh)(w, w->meshes[i], prev, next,
                    ofs, more);
            prev = w->meshes[i];
            ofs += 0x1D;
        }
        for (i = 0; i < n; i++) {
            void *m = w->meshes[i];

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
    } else if (w->flat == 1) {
        buildStrandStrip(w, w->vertices);
        drawStrandStrip(w, w->vertices);
    }
}

static inline void rotateTo_49350(void *out, void *v, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        vu0_load(8, EE_ADDR(o0, 0x0));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         : : "r"(v));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(q);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o0, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
    }
#else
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
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
#endif
}

static inline void place_49350(Vec4 *out, Strand *o, void *base, void *v, void *ofs)
{
    Vec4 n;
    Vec4 rot;
    Vec4 up;
    Vec4 q;
    Vec4 inv;

    vu0_normalize3(&n, v);
    if (FABS(o->normal.f[0]) < 0.5f)
        up.q = XUnitVector.q;
    else
        up.q = YUnitVector.q;
    GetDifferencialQuaternionWithNoRegularize(&q, &n, o->normal.f, &up);
    vu0_quatMul(&q, &q, o->quat.f);
    vu0_quatConj(&inv, &q);
    rotateTo_49350(&rot, ofs, &q);
    vu0_add3(out, base, &rot);
    out->f[3] = 1.0f;
}

/* Moves the points of an AI trail: each follows the one before it at a fixed distance and turns towards it by a
 * limited angle. The count + 1 points come from the object's path or its point history. */
static void moveStrandPoints(Strand *o, int count)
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
    float raw = gcGlobalVar.animeDelta * o->speed;
    float step;
    Vec4 *pts = o->points;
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
        step = o->speed * 0.0333666988f;
    turnBase = 10000.0f;
    minTurn = 0.45f;
    turnCap = 900.0f;
    k = 0.1f;
    speedCap = 1.1f;
    frame = 0.0333666988f;
    for (i = 0; i < count; i++)
        o->points[i].q = o->motion.path.endPos.q;
    if (count >= o->pointCount)
        return;
    if (count > 0)
        pts[count - 1].q = o->motion.path.endPos.q;
    head.q = o->motion.head.q;
    vu0_sub4(&vel, &head, &pts[count]);
    vu0_scale4(&vel, &vel, 1.0f / step);
    pts[count].q = head.q;
    n = o->motion.headStep / o->spacing - (float)zero;
    for (i = count + 1; i < o->pointCount; i++) {
        if (i >= n) {
            if (n > 0)
                pts[i].q = o->lastPoints[i - n].q;
        } else if (n > 0) {
            register int next REGPIN("$2"); /* i + 1, kept apart from the loop's own i + 1 */
            float t;
            Spline *a = &o->motion.path;
            Spline *off = &o->motion.offset;
            Vec4 pos;
            Vec4 ofs;
            Vec4 v;

            next = i;
            next++;
            t = step * (float)next / (float)(n + 1);
            memset(&pos, 0, 0x10);
            AI_GetPosition3XYZ(&pos, a, a->b.f, a->c.f, a->startPos.f, a->startVel.f, a->elapsed - t);
            AI_GetVelocity3XYZ(&v, a, a->b.f, a->c.f, a->startVel.f, a->elapsed - t);
            if (off->duration > 0.0f)
                AI_GetPosition3XYZ(&ofs, off, off->b.f, off->c.f, off->startPos.f, off->startVel.f, off->elapsed - t);
            else
                vu0_clear(&ofs);
            place_49350(&pts[i], o, &pos, &v, &ofs);
        }
        old.q = pts[i].q;
        vu0_sub4(&move, &pts[i], &pts[i - 1]);
        vu0_normalize3(&dir, &move);
        vu0_scale4(&move, &dir, o->spacing);
        vu0_add4(&pts[i], &pts[i - 1], &move);
        if (i == count + 1) {
            if (o->state >= 8)
                place_49350(&prev, o, &ZeroVector, o->motion.path.endVel.f, o->motion.offset2.vel.f);
            else
                prev.q = o->motion.headVel.q;
            vu0_unit3(&prev);
            prev.f[0] = -prev.f[0];
            prev.f[1] = -prev.f[1];
            prev.f[2] = -prev.f[2];
        } else {
            vu0_sub4(&prev, &pts[i - 1], &pts[i - 2]);
            vu0_unit3(&prev);
        }
        cur.q = dir.q;
        d = vu0_dot3(&prev, &cur);
        ang = iosGetACosfExact(d);
        d = minTurn + (1.0f - minTurn) * d;
        turn = turnBase * (1.0f - (d + 1.0f) * 0.5f);
        s = (o->state >= 5 ? vu0_length3b(o->motion.path.vel.f) * o->speed : o->pathSpeed * o->speed) * k;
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
                vu0_clear(&axis);
                lim = 0.0f;
            } else {
                vu0_cross(&axis, &prev, &cur);
                vu0_unit3(&axis);
            }
        }
        if (ang < lim)
            lim = ang;
        SetQuaternionByCosineAxisRotateVWithNoRegularize(&rot, &axis, iosGetCosf(lim));
        rotateTo_49350(&turned, &move, &rot);
        vu0_add4(&pts[i], &pts[i - 1], &turned);
        vu0_sub4(&vel, &pts[i], &old);
        vu0_scale4(&vel, &vel, 1.0f / step);
    }
}

static inline void rotate_49DA0(void *out, void *quat, void *v)
{
    void *outEnd;
    void *quatEnd;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(quat);
        EeReg o2 = EE_REG(v);
        vu0_load(8, EE_ADDR(o2, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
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
        vu0_store(EE_ADDR(o0, 0x0), 10);
        EE_OUT(outEnd, o0);
        EE_OUT(quatEnd, o1);
    }
#else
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
#endif
}

/* Advances the animation cursors along the key list. With emerging clear, moves the fractional cursors on by one
 * step, clamped to the key count, and returns the next key. Otherwise walks the keys from n until one lies behind the
 * object (y < 0): *p gets how far. */
static int findStrandExitPoint(Strand *o, float *p, int n)
{
    Vec v[1];
    s128 quat[1];
    s128 *keys = (s128 *)o->points;
    char *origin;
    int count;

    GetDifferencialQuaternionWithNoRegularize(quat, &YUnitVector, o->normal.f, &XUnitVector);
    if (o->emerging == 0) {
        float step = o->motion.headStep / o->spacing;
        float cursor = o->taperEnd;

        o->taperEnd = cursor + step;
        n = 1;
        if (cursor - (float)(int)cursor == 0.0f)
            n = 0;
        n += (int)o->taperEnd;
        count = o->pointCount;
        if (count < n)
            n = count;
        o->taperStart += step;
        if ((float)o->pointCount < o->taperEnd)
            o->taperEnd = (float)o->pointCount;
        if ((float)o->pointCount < o->taperStart)
            o->taperStart = (float)o->pointCount;
        return n;
    }
    *(int *)p = 0;
    origin = o->origin.f;
    goto test;
    do {
        float step;

        vu0_sub3(v, keys + n, origin);
        v->w = 1.0f;
        rotate_49DA0(v, quat, v);
        step = v->y / o->spacing;
        o->taperEnd = (float)n + step;
        o->taperStart = (float)o->taperIndex + step;
        if (v->y < 0.0f) {
            *p = -v->y;
            goto out;
        }
        if (o->taperMoves != 0)
            o->taperIndex++;
        if (o->taperIndex == o->pointCount)
            o->taperIndex = o->pointCount - 1;
        n++;
    test:;
    } while (n < (count = o->pointCount));
    o->emerging = 0;
out:
    return n;
}

static inline void add4(float *d, float *a, float *b)
{
    vu0_add4(d, a, b);
}

/* The VU0 blocks are written at the call site so the pinned register variables reach the asm operands. */
static void emergeStrandPoints(Strand *p)
{
    float t[4] __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));
    float s;
    float u[4] __attribute__((aligned(16)));
    int idx = findStrandExitPoint(p, u, p->outCount);
    register char *base REGPIN("$6");
    int i;

    p->outCount = idx;
    if (idx < p->pointCount && idx > 0 && p->emerging) {
        register float *pd REGPIN("$2") = d;
        base = p->points;
        {
            register float *cur REGPIN("$3") = (float *)(base + idx * 16);
            register float *prv REGPIN("$4") = cur - 4;
            VSUB4(pd, prv, cur);
        }
        vu0_unit3(pd);
        {
            register int si REGPIN("$3");
#ifdef TARGET_PC
            {
                EeReg o0 = {{0}};
                EeReg o1 = EE_REG((float)(u[0]));
                o0 = o1;
                EE_OUT(si, o0);
            }
#else
            __asm__ __volatile__("mfc1 %0, %1" : "=r"(si) : "f"(u[0]));
#endif
            VSCALE4(pd, si);
        }
        {
            register float *pq REGPIN("$5") = q;
            register float *cur REGPIN("$3") = (float *)((p->outCount << 4) + (int)base);
            vu0_add4(pq, cur, pd);
            {
                register float *src REGPIN("$4") = (float *)(p->origin.f);
                VSUB4(t, src, pq);
            }
        }
        {
            register float *a REGPIN("$2") = (float *)(p->motion.path.startPos.f);
            VADD3_49FF8(a, t);
        }
        {
            register float *a REGPIN("$3") = (float *)(p->motion.path.pos.f);
            VADD3_49FF8(a, t);
        }
        {
            register float *a REGPIN("$2") = (float *)(p->motion.head.f);
            VADD3_49FF8(a, t);
        }
        {
            float *c = (float *)base;
            i = 0;
            {
                register int n REGPIN("$3") = p->pointCount;
                ASM_BARRIER("" : "+r"(n));
                if (i >= n)
                    goto out;
            }
            do {
                add4(c, c, t);
                i++, c += 4;
            } while (i < p->pointCount);
        out:;
        }
    }
}

/* Ribbon update: when the frame time is nonzero, computes the direction to the layout position, moves and
 * rebuilds the points, sets each point's width (0.1 up to the start, 0.5 past the end, linear between) and advances the
 * timers. */
static int updateStrand(Strand *o)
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

    if (gcGlobalVar.animeDelta != 0.0f) {
        ObjLayout *lay = GetLayoutClass(o->target);

        lp = lay->worldPos;
        k = gcGlobalVar.animeDelta * o->speed;
        vu0_sub4(&o->targetVel, lp, &o->targetPos);
        if (0.0f < k) {
            inv = 1.0f / k;
#ifdef TARGET_PC
            {
                EeReg o0 = {{0}};
                EeReg o1 = EE_REG((float)(inv));
                o0 = o1;
                EE_OUT(bits, o0);
            }
#else
            __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(inv));
#endif
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(&o->targetVel);
                EeReg o1 = EE_REG(bits);
                vu0_load(5, EE_ADDR(o0, 0x0));
                vu0_qmtc2(6, o1);
                vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
                vu0_store(EE_ADDR(o0, 0x0), 5);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "qmtc2.ni %1, vf6\n"
                                 "vmulx.xyzw vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 :
                                 : "r"(&o->targetVel), "r"(bits)
                                 : "memory");
#endif
        } else {
            vu0_clear(&o->targetVel);
        }
        execStrandMotion(o);
        moveStrandPoints(o, o->motion.reached);
        emergeStrandPoints(o);
        pts = o->points;
        bi = (int)o->taperStart;
        t0 = bi + 1;
        if (!(t0 < o->pointCount))
            t0 = bi;
        end = o->outCount;
        g = o->motion.reached;
        for (i = 0; i < o->pointCount; i++) {
            if (i < t0) {
                pts[i * 4 + 3] = 0.1f;
            } else if (i < end) {
                f2 = o->taperStart;
                t = ((float)i - f2) / (o->taperEnd - f2);
                pts[i * 4 + 3] = t * 0.5f + (1.0f - t) * 0.1f;
            } else {
                pts[i * 4 + 3] = 0.5f;
            }
        }
        g = o->motion.reached;
    } else
        g = o->motion.reached;
    updateStrandMeshes(o, o->points, o->pointCount, g);
    if (gcGlobalVar.animeDelta == 0.0f)
        return 0;
    memcpy(o->lastPoints, o->points, o->pointCount << 4);
    {
        float sp;

        o->lastState = o->state;
        sp = o->speed;
        o->lastSpeed = sp;
        o->stateAge = o->stateAge + gcGlobalVar.animeDelta * sp;
        o->time = o->time + gcGlobalVar.animeDelta * sp;
    }
    o->targetPos.q = *(s128 *)((ObjLayout *)GetLayoutClass(o->target))->worldPos;
    {
        float d = gcGlobalVar.animeDelta * o->speed;
        Motion *b = &o->motion;

        b->lastHead.q = b->head.q;
        b->path.elapsed += d;
        b->offset.elapsed += d;
        b->offset2.elapsed += d;
    }
    if (o->state == 7)
        return 1;
    ASM_BARRIER_VOLATILE("");
    return 0;
}

static inline char *cellAt(int a1, int pass, int r, int c)
{
    int off = c * 0x40;

    return (char *)(off + (int)GetMeshClass(a1)->tbl[pass]) + r * ROW_SIZE;
}

/* Sets up both row tables of a ribbon mesh: v is the row, u alternates between the columns, and the normal is +z. */
static void initStrandMeshTexCoord(int unused, int a1, int a2)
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
static void initStrand(Strand *o, int heap, Swarm *d, int lev)
{
    Vec4 step;
    int i;
    s128 *t;
    float r;
    float h;
    while ((o->target = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER])) == 0)
    {
        scrRun();
    }

    o->heap = heap;
    {
        int c = d->pointCount;
        o->x80 = 0;
        o->pointCount = c;
    }
    o->points = iosMallocAlign((void *)heap, o->pointCount * 16, 16);
    t = iosMallocAlign((void *)heap, o->pointCount * 16, 16);
    o->finished = 0;
    o->lastPoints = t;
    o->spacing = 0.5f;
    do {
        o->done = 0;
        o->swarm = d;
        o->xC = d->target;
        o->targetPos.q = *(*((s128 **) (GetLayoutClass(o->target) + 0x134)));
        vu0_clear(&o->targetVel);
        if (lev < d->flatCount) {
            int n = d->meshCount;
            int *p;
            o->flat = 1;
            if (n > 0) {
                p = o->meshes;
                do {
                    n--;
                    *(p++) = 0;
                } while (n != 0);
            }
            o->vertices = d->vertices;
        } else {
            int rest;
            int m;
            int n;
            int j;
            int k;

            rest = o->pointCount * 2;
            k = 0;
            n = d->meshCount;
            o->flat = 0;
            m = (int)rootPtn;
            for (j = 0; j < n; j++, k += 29) {
                if (j == n - 1) {
                    m = meshCreate(rootPtn, 2, rest / 2, 1, 0);
                } else {
                    rest -= 58;
                    m = meshCreate(rootPtn, 2, 30, 1, 0);
                }
                if (m != 0)
                    initStrandMeshTexCoord(o, m, k);
                o->meshes[j] = m;
            }
            o->vertices = 0;
        }
        startStrandPath(o, d, lev);
        o->interest.q = o->center.q;
        o->interest.f[1] = o->origin.f[1];
        o->drift.f[0] = (2.0f * iosGetRandom()) - 1.0f;
        o->drift.f[1] = (2.0f * iosGetRandom()) - 1.0f;
        o->drift.f[2] = (2.0f * iosGetRandom()) - 1.0f;
        vu0_unit3(&o->drift);
        r = 2.0f * iosGetRandom();
        o->state = 1;
        o->stateTime = 10.0f;
        o->lastState = 0;
        o->drift.f[3] = r - 1.0f;
        o->time = 0;
        o->stateAge = 0;
        o->speed = 1.0f;
        step.q = o->normal.q;
        {
            Vec4 *A = (Vec4 *)o->points;
            Vec4 *B = (Vec4 *)o->lastPoints;
            Vec4 *P;
            vu0_scale4(&step, &step, -o->spacing);
            h = 0.5f;
            A->q = o->origin.q;
            A->f[3] = h;
            i = 1;
            goto check;
            loop:
            ASM_BARRIER_VOLATILE("");
            P = A - 1;
            vu0_add4(A, P, &step);
            A->f[3] = h;
            i++;
            check:
            (B++)->q = (A++)->q;
            if (i < o->pointCount) goto loop;
        }
    } while (0);
}

/* set when the tentacle could not be created */
static int D_0017A9B0 = 0;

static void swarmMain(Swarm *c)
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
    Strand *s;
    Strand *t;
    Strand *q;
    ScrObj *obj;
    int size;
    int sum;

    thr = isysGetThisSubThread();
    D_0017A9B0 = 0;
    one = 1.0f;
    n = c->pointCount;
    p = c->alphas;
    lim = (float)n - (float)n * 0.1f;
    for (i = 0; i < n; i++, p++) {
        if ((float)i < lim)
            *p = one;
        else
            *p = AI_GetInterRatio((float)i, lim, (float)(n - 1), 1.0f, 0.0f);
    }
    if (c->flatCount > 0) {
        Vtx *v = c->vertices;
        int m;
        for (j = 0; j < 2; j++) {
            for (m = 0; m < c->pointCount; m++) {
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
    while (k < c->wantedCount) {
        n = c->pointCount * 32 + 0x429;
        size = n;
        if (k >= c->flatCount)
            size += c->meshWorkSize;
        if (k >= 3 && iosGetMallocRootPtnRemainSize() <= 0xFFFFF)
            break;
        obj = createScriptObj(strandStart, 0, rootPtn, 0x2000, size, 8, thr, 0);
        if (obj == 0)
            break;
        t = c->strands;
        s = iosMallocAlign(obj->f0, sizeof(Strand), 0x10);
        s->next = 0;
        if (t == 0) {
            c->strands = s;
        } else {
            while (t->next)
                t = t->next;
            t->next = s;
        }
        initStrand(s, obj->f0, c, k);
        setScriptObjArgument(obj, s);
        SetScriptObjDeleteCallBackFunc(obj, strandDelete, s);
        scrRunM(1);
        k++;
    }
    c->strandCount = k;
    c->ready = 1;
    if (k == 0) {
        D_0017A9B0 = 1;
        for (;;)
            scrRunM(1);
    }
    cnt = (float)k;
    for (;;) {
        q = c->strands;
        sum = 0;
        vu0_clear(&c->interest);
        for (; q; q = q->next) {
            sum += q->finished;
            vu0_add3(&c->interest, &c->interest, &q->interest);
        }
        vu0_scale4(&c->interest, &c->interest, 1.0f / cnt);
        c->interest.f[3] = 1.0f;
        GAMEUTIL_set_custom_boss_interest_position(&c->interest);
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
  Swarm *w;
  int new_var2;
  dw = 0;
  calcPair(&pr, 0xCA, 0x3C, 0x3A);
  new_var2 = 0x65;
  dmg = effectGetDamageWork(&dw);
  obj = createScriptObj(swarmStart, 0, rootPtn, 0x2000, 0x26A, 8, target, 0);
  if (obj == 0)
  {
    D_0017A9B0 = 1;
    return;
  }
  D_0017A9B0 = 0;
  w = iosMallocAlign(*obj, sizeof(Swarm), 0x10);
  w->alphas = iosMallocAlign(*obj, 101 * sizeof(float), 0x10);
  w->vertices = 0;
  w->wantedCount = 10;
  w->pointCount = new_var2;
  w->spotCount = dmg;
  w->target = target;
  w->strandCount = 0;
  w->flatCount = 0;
  *(Pair *)&w->meshWorkSize = pr;
  w->spots = dw;
  w->strands = 0;
  w->ready = 0;
  w->interest.q = (w->pos.q = *(*((s128 **) (GetLayoutClass(target) + (new_var = 0x134)))));
  SetScriptObjDeleteCallBackFunc(obj, swarmDelete, w);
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

static void strandDelete(void *unused, Strand *set)
{
    Swarm *swarm = set->swarm;
    int i;

    for (i = 0; i < swarm->meshCount; i++) {
        if (set->meshes[i] != 0) {
            meshObjectFree(set->meshes[i]);
        }
    }
}

static int strandStart(int a, int b, int c, int d)
{
    return isysJumpSubThread((int)strandMain, a, c, d);
}

int AI_GetDeathTentWorkSize(Swarm *arg0, int arg1)
{
    int var_v1;

    var_v1 = ((arg0->pointCount) << 5) + 0x429;
    if (arg1 >= arg0->flatCount) {
        var_v1 += arg0->meshWorkSize;
    }
    return var_v1;
}

static void swarmStart(void *arg)
{
    isysJumpSubThread(swarmMain, arg);
}

static void swarmDelete(void)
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

static void strandMain(Strand *w)
{
    Swarm *c = w->swarm;

    while (c->ready == 0)
        scrRunM(1);
    for (;;) {
        w->finished = updateStrand(w);
        scrRunM(1);
    }
}
