#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "gamecore/horse_ctrl.h"
#include "vu0.h"

#ifdef TARGET_PC
#define PORT_calcTurnTime2_1(a0, a1) ((float (*)(int, float))calcTurnTime2)(a1, a0)
#else
#define PORT_calcTurnTime2_1 ((float (*)(float, void *))calcTurnTime2)
#endif

typedef float Quad[4] __attribute__((aligned(16)));

typedef union { unsigned int w; float f; } CW;

/* The store to p+0x60 goes through a union so it may alias the pointer load from w+0x1C that follows. */
typedef union {
    float f;
    int *q;
} FloatOrPtr;

typedef union {
    s128 q;
    struct { char pad0[0x16]; short h16; char pad18[4]; int x1C; } s;
} Tgt;

typedef struct {
    char pad0[0x3E4];
    float x3E4;
    char pad3E8[0x400 - 0x3E8];
    float x400;
    char pad404[0x470 - 0x404];
    float quat[4];
    char pad480[0x5E4 - 0x480];
    float x5E4;
    char pad5E8[0x750 - 0x5E8];
    int x750;
    char pad754[0xCEC - 0x754];
    signed char xCEC;
} Chr;

typedef struct {
    char pad0[0x134];
    Vec *pos;
    char pad138[4];
    Vec *quat;
} Obj;

/* Horse control's per-frame work, on updateHorseCtrlWork's stack. */
typedef struct {
    char pad0[4];
    int x4;
    void *x8;
    Tgt *target;
    int x10;
    Chr *chr;
    Obj *obj;
    int *x1C;
    float mat[4][4] __attribute__((aligned(16)));
    float inv[4][4] __attribute__((aligned(16)));
    char padA0[0xA4 - 0xA0];
    float xA4;
    char padA8[4];
    float xAC;
    char padB0[0xC0 - 0xB0];
    float xC0;
    int xC4;
    int xC8;
    HorseCtrl *ctrl;
    Vec xD0;
    Vec xE0;
    Vec xF0;
    Vec x100;
    Vec x110;
    Vec x120;
    float x130;
    float x134;
    float x138;
    float x13C;
    char pad140[4];
    int x144;
    char pad148[8];
    Vec x150;
    float x160[4];
} HorseWork;

typedef struct { long long a, b, c, d; } Blk;

typedef struct HorseLayout {
    char pad0[0xE0];
    int xE0;
    char padE4[0x3CC - 0xE4];
    float x3CC;
    char pad3D0[0x10];
    union {
        Blk blk;
        struct { char pad[0x18]; float f; } s;
    } x3E0;
} Lay;

typedef struct { short pad[8]; short h10; short h12; } Line;

typedef struct {
    float m[4][4];
    float ang;
} WallParam;

typedef struct { int pad; int x4; } ScriptDef;

typedef struct { char pad0[0x190]; float x190; char pad194[0x234 - 0x194]; char x234[1]; } GcGlobal;

typedef struct {
    CW rad, unk4, unk8, unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C, unk30, unk34, unk38, unk3C, unk40;
} HorseParam;

extern s128 fltMaxVector;
extern s128 ZeroVector;
extern Vec YUnitVector;
extern float chkTime2Int;
extern GcGlobal gcGlobalVar;
extern int *DldSysUndefSymbol;
extern float RO_0018156C;
extern const float RO_0018159C;
extern const float RO_001815A0;
extern ScriptDef *ScriptCtrlDef_SCRStop, *ScriptCtrlDef_SCRDash, *ScriptCtrlDef_SCRJump, *ScriptCtrlDef_SCRHorseShiftUp;
extern ScriptDef *ScriptCtrlDef_SCRSlowDown, *ScriptCtrlDef_SCRGoR, *ScriptCtrlDef_SCRGoL, *ScriptCtrlDef_SCRFastR, *ScriptCtrlDef_SCRFastL;
extern ScriptDef *ScriptCtrlDef_SCRAccel;
extern void setAttainRadPathWork(void *, float);
extern void _setStopCtrlModeBaseMoveWork(void *, void *);
extern void _resetBaseMoveWork(void *, HorseCtrl *);
extern void analyzeMotionProperty(void *, int, float *, float *, float, float, void *);
#ifdef TARGET_PC
#define analyzeMotionProperty(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, int, int, int, int, float, float))analyzeMotionProperty)(a0, a1, a2, a3, a6, a4, a5)
#endif
extern int analyzeMotionPropertyFromKey2(void *, int, float *, float *, int);
extern int GetMotionResourceFrames(void *);
extern int moveCtrlWallJudgeFunc();
extern void _initBaseMoveTmpWork(void *, HorseWork *, HorseCtrl *, Lay *);
extern void _initMovePathWork(HorseWork *, void *, float);
extern int _compPassagePos(HorseWork *);
extern int calcAttainPosForAttainRange(char *, float *, float *, float *, void *, int, int);
extern void estimateAttainPos2(void *, Vec *, float);
extern int chkAttainExecOffsetRadius(void *, Vec *, void *, void *, float);
extern int chkAttainExecLayout(void *, void *, void *, void *);
extern int chkEstimatCollisionCore(void *, int, void *, float, float, float);
extern float adjustCurveAngleForCollision(void *, float, float, float);
extern float calcDownSpeedRatio(float, float, float);
extern float calcProgRotRatioForMove2(void *, float);
extern float calcTurnTime2(void *, float);
extern void SCRCharaTurnDirectInput(void *, float);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern Line *getLineDataByAreaIdx(Lay *, int, int);
extern void setLockPassageWork(Lay *, int);
extern float getRatioFromInterp(float, float);
extern void GetQuaternionByAxisDirZY(Vec *, Vec *, Vec *);
extern void SetObjectGeoAndUnparent(void *, Vec *, Vec *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, int (*)(), void *);
extern Vec *GetGeometryPointerSurfacePlane(void *);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *);
extern void CalcFootVec(void *, void *, void *, void *);
extern float CalcDistancePointAndLine(void *, void *, void *);
extern void iosCopyMatrix(void *, void *);
extern void iosRotMatrixY(float *, float);
extern float iosGetATan2fExact(float, float);
extern float iosGetCosf(float);
extern int memcmp(void *, void *, int);

/* Sentinels, not literals: together they also place the .rodata that follows where the Original has it. */
static const union {
    int i[2];
    float f[2];
} RO_00181570 = {{PS2_MIN_BITS, PS2_MAX_BITS}}; /* also 0x181574 */

static void calcPassageDirs(HorseCtrlTmp *w);
static void moveToPassagePoint(Vec *pos, Vec *dir, int fast, int slow, int stop, HorseCtrlTmp *w);
static void steerToAttainPoint(HorseCtrlTmp *w, int flag);
static void reactToLayout(HorseWork *w, int command, float angle);
static int canDash(HorseWork *w, int flag);
static void resetHorseCtrl(void *a, HorseCtrl *p);
static void resetAttainPoint(HorseCtrl *p);
static void predictTurnPoint(Vec *out, HorseWork *p);
static int chkCollisionAhead(HorseCtrlTmp *p, int arg, float a, float b);
static void accelHorse(HorseWork *w, int flag);
static int acceptSurface(void *surface);

static inline int *dldData(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (int *)t[4] : 0;
}

static inline char *dldResolveRe(CW *h)
{
    int off = h->w & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((h->w >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline float xzlen(void *a, void *b)
{
    float r;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_X | VU0_Z, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[0]);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
#endif
    return r;
}

/* passes its pointer twice: the Original holds it in two registers */
static inline void normalize3InOut(void *v)
{
    vu0_normalize3(v, v);
}

static inline void quatToMatrix(float *out, float *quat)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(quat);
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
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
    }
#else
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
                         : : "r"(out), "r"(quat));
#endif
}

/* scale3 with the float pinned to $2, for the first call in updateHorseCtrlWork */
static inline void scale3r2(void *d, void *a, float s)
{
    register float t REGPIN("$2") = s;
    vu0_scale3(d, a, t);
}

static inline float dot4(Vec *a, Vec *b)
{
    float r;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(14, EE_ADDR(o1, 0x0));
        vu0_load(15, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(15));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        o0 = vu0_qmfc2(15);
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni %0, vf15\n"
                         : "=r"(r) : "r"(a), "r"(b));
#endif
    return r;
}

/* -1.0f goes through an FPR and then a $3 pin, as in the Original */
static inline void negate4b(Vec *v)
{
    float m0 = -1.0f;
    register float m REGPIN("$3");
    ASM_BARRIER("" : "+f"(m0));
    m = m0;
    vu0_mulBy4(v, m);
}

/* also copies *q to b, so the load lands after the first argument setup */
static inline void blend4x(Vec *out, Vec *q, Vec *b, Vec *a, float t)
{
    float dsign;
    { register Vec *qq REGPIN("$2") = q; b->q = qq->q; }
    dsign = dot4(a, b);
    ASM_BARRIER("" : "+m"(dsign));
    if (*(int *)&dsign < 0)
        negate4b(b);
    vu0_lerp4(out, a, b, t);
    vu0_normalize4(out);
}

static inline void setStatus(HorseCtrlTmp *w, ScriptDef *d)
{
    CharaCtrlSetScriptCtrlStatus(w->x008, d->x4);
}

static inline float restTime(HorseCtrlTmp *w)
{
    char *m = w->x01C;
    float t = *(float *)((char *)m + 8);
    float n = GetMotionResourceFrames(*(char **)((char *)m + 0) + 0x50);
    float d;

    m = w->x01C;
    d = *(int *)((char *)(*(char **)((char *)m + 0)) + 0x5C);
    return (n - t) * *(float *)((char *)m + 0x2C) / d;
}

/* Reads the horse control parameters from the layout data and resets the control work. */
void createHorseCtrlWork(void *w, HorseCtrl *ctrl, unsigned int *h, void *path)
{
    HorseParam *o = (HorseParam *)dldData(h);
    float sp[2];

    setAttainRadPathWork(path, 3.14159251f);
    resetHorseCtrl(w, ctrl);
    ctrl->x78 = (float *)dldResolveRe(&o->unk4);
    ctrl->x7C = (float *)dldResolveRe(&o->unk8);
    ctrl->x80 = (float *)dldResolveRe(&o->unkC);
    ctrl->xB0 = (int)dldResolveRe(&o->unk3C);
    ctrl->xB4 = (int)dldResolveRe(&o->unk40);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&ctrl->xC0);
        vu0_store(EE_ADDR(o0, 0), 0);
    }
#else
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(&ctrl->xC0) : "memory");
#endif
    ctrl->xD0 = 0;
    ctrl->x64 = o->rad.f * 0.017453293f;
    ctrl->x84 = o->unk10.f;
    _setStopCtrlModeBaseMoveWork(ctrl, dldResolveRe(&o->unk14));
    ctrl->x90 = (int)dldResolveRe(&o->unk18);
    ctrl->x94 = (int)dldResolveRe(&o->unk1C);
    ctrl->x98 = (int)dldResolveRe(&o->unk20);
    ctrl->x9C = (int)dldResolveRe(&o->unk24);
    ctrl->x68 = o->unk28.f;
    ctrl->x6C = o->unk2C.f;
    ctrl->x70 = o->unk30.f;
    ctrl->x74 = o->unk34.f;
    if (dldResolveRe(&o->unk38) != 0) {
        float r;
        analyzeMotionProperty(w, (int)dldResolveRe(&o->unk38), &sp[0], &sp[1], 1.0f, 0.0f, 0);
        r = sp[0] / sp[1];
        ctrl->x88 = ctrl->x80[3] * r;
        ctrl->x8C = ctrl->x80[0] * r;
    }
}

/* Per-frame horse control: picks the point to move to from the target and drives the horse there. */
void updateHorseCtrlWork(void *th, HorseCtrl *ctrl, Lay *lay)
{
    HorseWork w;
    union {
        struct { Vec a; Vec b; } v;
        Blk save;
    } u;
    Vec c;
    Vec d;
    Vec e;
#ifdef TARGET_PC
    /* A whole ClipHit: the hit point is at 0x40. The PS2's frame had room after it. */
    char hit[0x50] __attribute__((aligned(16)));
#else
    char hit[0x40] __attribute__((aligned(16)));
#endif
    Vec fv;
    WallParam jp __attribute__((aligned(16)));
    float r0;
    float r1;
    int flag;
    int ok;
    Vec *dir;
    HorseWork *p = &w;
    HorseWork *q = &w;
#define a u.v.a
#define b u.v.b

    _initBaseMoveTmpWork(th, p, ctrl, lay);
    {
        register float *m REGPIN("$2") = w.inv[0];
        quatToMatrix(m, w.chr->quat);
        m += 12;
        vu0_clear(m);
    }
    vu0_invert(q->mat[0], q->inv[0]);
    p->ctrl = ctrl;
    calcPassageDirs((char *)p);
    q->chr->x5E4 = 1.0f;
    SCRCharaTurnDirectInput(th, 0.0f);
    analyzeMotionProperty(th, *q->x1C, &r0, &r1, 1.0f, 0.0f, p->x160);
    ctrl->xF0 = r0 / r1 * q->xAC;
    _initMovePathWork(p, &p->xC0, ctrl->x84);
    if (ctrl->xAC != 0 && ctrl->xAC != *p->x1C)
        ctrl->xAC = 0;
    if (_compPassagePos(p) != 0) {
        ctrl->x10 = p->target->q;
        resetAttainPoint(ctrl);
    }
    if (ctrl->x60 == RO_0018156C)
        ctrl->x60 = p->x130;
    if (ctrl->x4 == 0) {
        ctrl->x10 = fltMaxVector;
        resetAttainPoint(ctrl);
        return;
    }
    if (ctrl->x3C != 0)
        return;
    if (p->chr->xCEC == 0) {
        Line *ld;
        Obj *obj;
        float t;

        if (p->target == 0)
            return;
        ld = getLineDataByAreaIdx(lay, p->target->s.h16, p->target->s.x1C);
        if (ld != 0 && (ld->h10 == 0x200 || ld->h12 == 0x200))
            return;
        vu0_sub4(&a, p->target, p->obj->pos);
        vu0_unit3(&a);
        d.q = a.q;
        d.v.y = 0.0f;
        GetQuaternionByAxisDirZY(&c, &d, &YUnitVector);
        obj = p->obj;
        t = getRatioFromInterp(1.0f, gcGlobalVar.x190);
        blend4x(&c, obj->quat, &e, &c, t);
        { register float h REGPIN("$f0") = ctrl->x88; scale3r2(&a, &a, h * gcGlobalVar.x190); }
        vu0_add3(&b, &a, p->obj->pos);
        b.v.w = 1.0f;
        SetObjectGeoAndUnparent(p->x8, &c, &b);
        CharaCtrlSetScriptCtrlStatus(p->x8, ScriptCtrlDef_SCRStop->x4);
        return;
    }
    if (p->target == 0)
        return;
    if (p->x10 != 0) {
        float dist;
        float f21;
        float xl;
        float dt;
        int a3;

        if (!(0.0f < p->xA4)) {
            steerToAttainPoint(p, 0);
            return;
        }
        flag = 0;
        predictTurnPoint(&a, (char *)p);
        ok = 1;
        vu0_apply(&b, p->inv, &a);
        jp.ang = p->chr->x400 * 57.29578f;
        iosCopyMatrix(jp.m, p->mat);
        if (ClipCollisionDirectCallBack(hit, p->obj->pos, &b, gcGlobalVar.x234, 0, 0, 0, moveCtrlWallJudgeFunc, &jp)) {
            float len;

            vu0_apply(&a, p->mat, &fv);
            dir = &p->xD0;
            CalcFootVec(&c, &a, &p->x100, dir);
            len = vu0_length3(&c);
            if (p->chr->x3E4 <= len) {
                vu0_unit3(&c);
                vu0_scale3(&c, &c, len - p->chr->x3E4);
                vu0_add4(&a, &a, &c);
                a.v.w = 1.0f;
            } else {
                ok = 0;
                a.q = p->x100.q;
            }
            vu0_apply(&b, p->inv, &a);
        } else {
            dir = &p->xD0;
        }
        if (ok) {
            if (ctrl->xD4 == 0) {
                dist = CalcDistancePointAndLine(&a, &p->x100, dir);
                if (dist <= p->xC0) {
                    if (ctrl->xA4 < ctrl->xF0) {
                        ctrl->xA4 = ctrl->xF0;
                        ctrl->xE0 = b.q;
                    } else {
                        b.q = ctrl->xE0;
                        vu0_apply(&a, p->mat, &b);
                    }
                    if (ctrl->xA0 < p->xAC)
                        ctrl->xA0 = p->xAC;
                    ctrl->xA8 = 0;
                } else {
                    f21 = ctrl->xA4;
                    if (f21 == RO_00181570.f[0]) {
                        CalcFootVec(&c, &a, &p->x100, dir);
                        vu0_scale3(&c, &c, (dist - p->xC0) / dist);
                        vu0_add4(&a, &a, &c);
                        a.v.w = 1.0f;
                        vu0_apply(&b, p->inv, &a);
                        flag = 1;
                        ctrl->xE0 = b.q;
                    } else {
                        b.q = ctrl->xE0;
                        vu0_apply(&a, p->mat, &b);
                        if (f21 < ctrl->xF0) {
                            float f2 = ctrl->xF0;
                            float f1 = ctrl->xA8;
                            float lim;
                            lim = f2 * f1 + (f21 - f2) / f1 * 0.5f * f1 * f1;

                            if (xzlen(&b, p->obj->pos) < lim * (dist = 1.05f)) {
                                vu0_sub4(&d, &p->x120, &b);
                                vu0_sub4(&e, &b, p->obj->pos);
                                d.v.y = 0.0f;
                                e.v.y = 0.0f;
                                vu0_unit3(&d);
                                vu0_unit3(&e);
                                if (iosGetCosf(0.52359879f) > vu0_dot3(&d, &e)) {
                                    if (ctrl->xA0 < p->xAC * dist || 1.25f * f21 < ctrl->xF0)
                                        flag = 1;
                                }
                            }
                        }
                    }
                }
            } else {
                b.q = ctrl->xE0;
                vu0_apply(&a, p->mat, &b);
            }
        }
        vu0_sub4(&c, &a, &p->x110);
        c.v.y = 0.0f;
        vu0_unit3(&c);
        xl = xzlen(&b, p->obj->pos);
        dt = vu0_dot3(&c, dir);
        a3 = ctrl->xD4;
        if (a3 != 0 || xl < lay->x3CC || dt <= 0.0f || xl < ctrl->xF0 * 0.16666666f || !ok) {
            if (ok && (xl < lay->x3CC || dt <= 0.0f)) {
                ctrl->xD4 = 1;
                a3 = 1;
            }
            if (p->xC8 == 0)
                moveToPassagePoint(&p->x100, &p->xE0, flag, a3, 0, (char *)p);
            else
                moveToPassagePoint(&p->x100, &p->xF0, flag, a3, 0, (char *)p);
        } else {
            moveToPassagePoint(&a, dir, 0, 0, 0, (char *)p);
        }
    } else {
        u.save = lay->x3E0.blk;

        if (lay->xE0 == 0) {
            setLockPassageWork(lay, 1);
            if (0.087266465f < lay->x3E0.s.f)
                lay->x3E0.s.f = 0.087266465f;
        } else {
            setLockPassageWork(lay, 0);
        }
        if (p->chr->x750 == ctrl->x20 && chkAttainExecLayout(lay, p->target, p->obj, p->chr) == 1) {
            setLockPassageWork(lay, 0);
        } else if (0.0f < p->xA4) {
            if (p->x144 != 0) {
                vu0_apply(&c, p->mat, &p->x150);
                c.v.y = 0.0f;
                vu0_unit3(&c);
                moveToPassagePoint(&p->x100, &c, 0, 0, 1, (char *)p);
            } else {
                moveToPassagePoint(&p->x100, &p->xD0, 0, 0, 1, (char *)p);
            }
        } else {
            if (memcmp(&ctrl->x50, p->target, 0xC) != 0) {
                ctrl->x50 = p->target->q;
                ctrl->x60 = p->x130;
            }
            steerToAttainPoint(p, 1);
        }
        if (lay->xE0 == 0)
            lay->x3E0.blk = u.save;
    }
}
#undef a
#undef b

/* Passage point, and the incoming/outgoing directions and turn angle in the horse's frame. */
static void calcPassageDirs(HorseCtrlTmp *w)
{
    Quad d0, d1, d2, t, p, q, r;
    float a;

    w->x144 = 0;
    vu0_clear(w->x150);
    vu0_apply(t, w->x020, w->x018 + 0x30);
    t[1] = 0.0f;
    w->x140 = vu0_length3(t);
    if (w->x00C == 0)
        return;
    if (w->x010 != 0) {
        *(u128 *)(w->x120) = *((u128 *)w->x00C);
        vu0_sub4(d0, w->x120, w->x004 + 0x30);
        vu0_sub4(d1, w->x010, w->x00C);
    } else {
        if (calcAttainPosForAttainRange(w, r, p, q, w->x00C, 0, 0)) {
            w->x144 = 1;
            *(u128 *)(w->x150) = *(u128 *)q;
            *(u128 *)(w->x120) = *(u128 *)p;
        } else {
            *(u128 *)(w->x120) = *((u128 *)w->x00C);
            *(u128 *)(w->x150) = *(u128 *)(w->x004 + 0xB0);
            ASM_BARRIER_VOLATILE("" ::: "memory");
            w->x144 = *(int *)(w->x004 + 0xA8);
        }
        vu0_sub4(d0, w->x120, *(void **)(w->x018 + 0x134));
        *(u128 *)d1 = *(u128 *)d0;
    }
    d0[3] = 1.0f;
    d1[3] = 1.0f;
    vu0_normalize3(d0, d0);
    vu0_normalize3(d1, d1);
    vu0_add4(d2, d0, d1);
    d2[3] = 1.0f;
    vu0_normalize3(d2, d2);
    vu0_apply((char *)&w->x0E0, w->x020, d2);
    vu0_apply((char *)&w->x0D0, w->x020, d0);
    vu0_apply((char *)&w->x0F0, w->x020, d1);
    vu0_apply(w->x100, w->x020, w->x120);
    vu0_apply(w->x110, w->x020, *(void **)(w->x018 + 0x134));
    w->x0E0.f[1] = 0.0f;
    w->x0D0.f[1] = 0.0f;
    w->x0F0.f[1] = 0.0f;
    vu0_normalize3((char *)&w->x0E0, (char *)&w->x0E0);
    vu0_normalize3((char *)&w->x0D0, (char *)&w->x0D0);
    vu0_normalize3((char *)&w->x0F0, (char *)&w->x0F0);
    a = iosGetATan2fExact(w->x0E0.f[0], w->x0E0.f[2]);
    w->x130 = iosGetATan2fExact(w->x0D0.f[0], w->x0D0.f[2]);
    w->x134 = iosGetATan2fExact(w->x0F0.f[0], w->x0F0.f[2]);
    w->x138 = a - w->x130;
    w->x13C = vu0_distXZ(w->x110, w->x100);
}

/* Steers towards a passage point: turn, stop, jump and slow-down commands. */
static void moveToPassagePoint(Vec *pos, Vec *dir, int fast, int slow, int stop, HorseCtrlTmp *w)
{
    Vec local;
    Vec dv;
    Vec d;
    Vec foot;
    Vec e;
    Vec est;
    struct { char hit[0x40]; Vec at; } col __attribute__((aligned(16)));
    float r0;
    float r1;
    float r2;
    int done = 0;
    char *lay = w->x004;
    int run = 0;
    HorseCtrl *c = w->x0CC;
    float dist, ang, time, turn;

    {
        float len, k;
        vu0_sub4(&d, pos, w->x110);
        d.v.y = 0.0f;
        len = vu0_length3(&d);
        normalize3InOut(&d);
        k = vu0_dot3(&d, dir);
        vu0_add4(&e, &d, dir);
        e.v.y = 0.0f;
        normalize3InOut(&e);
        vu0_scale3(&foot, &e, -(len * k / vu0_dot3(&e, dir)));
    }
    local.q = pos->q;
    vu0_sub4(&dv, &local, w->x110);
    dv.v.y = 0.0f;
    dist = vu0_length3(&dv);
    normalize3InOut(&dv);
    ang = adjustCurveAngleForCollision(w, iosGetATan2fExact(dv.v.x, dv.v.z), 1.5707963f, 2.0f);
    vu0_apply((char *)&c->x50, w->x060, &local);
    time = dist / c->xF0;
    c->x60 = ang;
    if (stop == 0 && c->xD4 == 0)
        run = 1;
    else if (PORT_calcTurnTime2_1(ang, w) <= time && __builtin_fabsf(ang) <= w->x0A4 * 0.5f * time)
        run = 1;
    if (stop != 0 && *(int *)((char *)lay + 0xE0) == 0) {
        int key, m;
        r0 = 0.0f;
        r1 = 0.0f;
        key = ScriptCtrlDef_SCRStop->x4;
        m = analyzeMotionPropertyFromKey2(w, key, &r0, &r1, 0);
        if (m != 0) {
            int a, b;
            estimateAttainPos2(w, &est, r1);
            a = chkAttainExecOffsetRadius(lay, &est, w->x018, w->x014, r0 * 0.75f);
            b = chkAttainExecLayout(lay, w->x00C, w->x018, w->x014);
            if (a == 1 || a == 5 || b == 1 || b == 5)
                done = 1;
            if (done) {
                c->xAC = m;
                CharaCtrlSetScriptCtrlStatus(w->x008, key);
            } else if (c->xAC == m) {
                done = 1;
                setStatus(w, ScriptCtrlDef_SCRStop);
            }
        } else if (*(int *)((char *)(w->x01C) + 0) == c->xAC) {
            done = 1;
            setStatus(w, ScriptCtrlDef_SCRStop);
        }
    }
    if (ClipCollisionDirectCallBack(&col, *(char **)((char *)(w->x018) + 0x134), w->x120, gcGlobalVar.x234, 0, 0, 0, acceptSurface, 0)) {
        if (__builtin_fabsf(ang) < 1.0471975430846216 /* 60 degrees */ && xzlen(*(char **)((char *)(w->x018) + 0x134), &col.at) < 5.0f)
            setStatus(w, ScriptCtrlDef_SCRDash);
        setStatus(w, ScriptCtrlDef_SCRJump);
        c->xC0 = GetGeometryPointerSurfacePlane(&col)->q;
        vu0_scale3((char *)&c->xC0, (char *)&c->xC0, -1.0f);
        c->xD0 = 1;
    } else {
        int m, k;
        r2 = 0.0f;
        m = analyzeMotionPropertyFromKey2(w, ScriptCtrlDef_SCRStop->x4, &r2, 0, 0);
        if (c->x38 != 0 && m != 0 && (c->x98 == *(int *)((char *)(w->x014) + 0x750) || c->x9C == *(int *)((char *)(w->x014) + 0x750))) {
            k = chkCollisionAhead(w, stop, r2 * 1.3f, c->x6C);
            switch (k) {
            case 1:
                done = 1;
                setStatus(w, ScriptCtrlDef_SCRStop);
                break;
            case 2:
            case 3:
                if (chkCollisionAhead(w, stop, r2 * 0.5f, c->x6C) != 0) {
                    done = 1;
                    setStatus(w, ScriptCtrlDef_SCRStop);
                }
                break;
            }
        } else if (chkCollisionAhead(w, stop, c->x70 * c->xF0, c->x74) != 0) {
            run = 0;
        }
    }
    if (c->xB0 == *(int *)((char *)(w->x01C) + 0) && c->xD0 != 0) {
        vu0_apply(&dv, w->x020, (char *)&c->xC0);
        dv.v.y = 0.0f;
        normalize3InOut(&dv);
        ang = iosGetATan2fExact(dv.v.x, dv.v.z);
    } else {
        c->xD0 = 0;
    }
    if (!done) {
        turn = PORT_calcTurnTime2_1(ang, w);
        if (c->x44 == 2 && *(float *)((char *)(((char *)c->x7C)) + 0xC) > *(float *)((char *)(w->x014) + 0x5C4)) {
            fast = 0;
            run = 1;
            setStatus(w, ScriptCtrlDef_SCRHorseShiftUp);
        }
        if (fast != 0 || run == 0) {
            char *chr = w->x014;
            float ratio = 1.0f;
            float acc = (*(float *)((char *)chr + 0x5C8) - *(float *)((char *)chr + 0x5C4)) / *(float *)((char *)chr + 0x5D0);
            if (c->x44 == 0) {
                if (*(float *)((char *)(((char *)c->x80)) + 0xC) == *(float *)((char *)chr + 0x5C4) && *(float *)((char *)chr + 0x5DC) < w->x0AC
                           && w->x0AC - *(float *)((char *)chr + 0x5DC) <= -(acc * w->x0A0) && canDash((HorseWork *)w, stop) != 0) {
                    ratio = calcDownSpeedRatio(w->x0AC - *(float *)((char *)(w->x014) + 0x5DC), acc, w->x0A0);
                } else if (*(float *)((char *)(((char *)c->x78)) + 0) < *(float *)((char *)(w->x01C) + 0x1C) + acc * w->x0A0) {
                    if (*(float *)((char *)(((char *)c->x80)) + 0xC) == *(float *)((char *)(w->x014) + 0x5C4)) {
                        float dif = *(float *)((char *)(w->x014) + 0x5DC) - *(float *)((char *)(w->x01C) + 0x1C);
                        float q = dif / acc;
                        if (dif < 0.0f && q + 0.25f < turn) {
                            ratio = dif / restTime(w) / acc;
                            if (ratio < 1.0f)
                                ratio = 1.0f;
                        }
                    } else if (*(float *)((char *)(((char *)c->x78)) + 0) == *(float *)((char *)(w->x014) + 0x5C8)) {
                        if (*(float *)((char *)(w->x014) + 0x5C8) < w->x0AC && w->x0AC - *(float *)((char *)(w->x014) + 0x5C8) <= -(acc * w->x0A0))
                            ratio = calcDownSpeedRatio(w->x0AC - *(float *)((char *)(w->x014) + 0x5C8), acc, w->x0A0);
                        else
                            ratio = 0.0f;
                    }
                }
            } else {
                float lim = *(float *)((char *)(((char *)c->x78)) + 0);
                switch (c->x44) {
                case 1:
                    break;
                case 2:
                    lim = *(float *)((char *)(((char *)c->x7C)) + 0);
                    break;
                case 3:
                    lim = *(float *)((char *)(((char *)c->x80)) + 0);
                    break;
                }
                if (lim < w->x0AC && -(acc * w->x0A0) <= w->x0AC - lim)
                    ratio = calcDownSpeedRatio(w->x0AC - lim, acc, w->x0A0);
                else
                    ratio = 0.0f;
            }
            if (0.0f < ratio) {
                *(float *)((char *)(w->x014) + 0x5E4) = ratio;
                setStatus(w, ScriptCtrlDef_SCRSlowDown);
            }
        } else if (slow == 0 && c->x40 >= w->x0AC) {
            if (*(float *)((char *)(((char *)c->x80)) + 0xC) != *(float *)((char *)(w->x014) + 0x5C4)) {
                float acc = (*(float *)((char *)(w->x014) + 0x5C4) - *(float *)((char *)(w->x014) + 0x5C8)) / *(float *)((char *)(w->x014) + 0x5CC);
                float dif = *(float *)((char *)(w->x014) + 0x5D8) - *(float *)((char *)(w->x01C) + 0x1C);
                float q = dif / acc;
                if (0.0f < dif && q + 2.0f < time - turn) {
                    float ratio = dif / restTime(w) / acc;
                    if (1.0f < ratio)
                        *(float *)((char *)(w->x014) + 0x5E4) = ratio;
                }
            }
            accelHorse((HorseWork *)w, stop);
            {
                float cur = c->xA8;
                if (cur != RO_00181570.f[1])
                    c->xA8 = cur + *(float *)((char *)(w->x014) + 0x5D0) * gcGlobalVar.x190;
            }
        }
    }
    {
        float r = calcProgRotRatioForMove2(w, ang);
        if (r != 0.0f) {
            if (0.052359879f < ang) {
                setStatus(w, ScriptCtrlDef_SCRGoR);
                SCRCharaTurnDirectInput(w->x008, r);
            } else if (ang < -0.052359879f) {
                setStatus(w, ScriptCtrlDef_SCRGoL);
                SCRCharaTurnDirectInput(w->x008, -r);
            }
            if (*(int *)((char *)(w->x014) + 0x750) == c->x90) {
                if (0.52359879f < ang)
                    setStatus(w, ScriptCtrlDef_SCRFastR);
                else if (ang < -0.52359879f)
                    setStatus(w, ScriptCtrlDef_SCRFastL);
            }
        }
    }
}

/* Turns the horse towards the saved attain point. */
static void steerToAttainPoint(HorseCtrlTmp *w, int flag)
{
    Quad d;
    HorseCtrl *p;
    char *lay;
    char *tgt;
    int r;
    float len, ang, dang, ratio, lim, spd;

    p = w->x0CC;
    lay = w->x004;
    tgt = (char *)&p->x50;
    vu0_sub4(d, tgt, *(void **)(w->x018 + 0x134));
    d[3] = 1.0f;
    vu0_apply(d, w->x020, d);
    d[1] = 0.0f;
    len = vu0_length3(d);
    vu0_unit3(d);
    ang = iosGetATan2fExact(d[0], d[2]);
    ang = adjustCurveAngleForCollision(w, ang, 1.5707963f, 2.0f);
    dang = (ang - p->x60) / gcGlobalVar.x190;
    spd = w->x0A0;
    ((FloatOrPtr *)&p->x60)->f = ang;
    lim = 0.0523598753f;
    ratio = len / p->x88;
    dang *= spd;
    if (p->xB0 == *((int *)w->x01C)) {
        if (1.3962634f < ang) {
            CharaCtrlSetScriptCtrlStatus(w->x008, ScriptCtrlDef_SCRFastR->x4);
        } else if (ang < -1.3962634f) {
            CharaCtrlSetScriptCtrlStatus(w->x008, ScriptCtrlDef_SCRFastL->x4);
        }
        return;
    } else {
        if (__builtin_fabsf(ang) / p->x64 < ratio
            && (flag == 0 || *(float *)(lay + 0x3F4) < len)
            && *(int *)(w->x014 + 0x750) == p->x20) {
            accelHorse((HorseWork *)w, flag);
            return;
        }
        if ((lim < ang && -lim <= ang + dang)
            || (0.523598731f < w->x160 && 2.35619426f < __builtin_fabsf(ang))) {
            CharaCtrlSetScriptCtrlStatus(w->x008, ScriptCtrlDef_SCRGoR->x4);
            if (canDash((HorseWork *)w, flag) != 0)
                CharaCtrlSetScriptCtrlStatus(w->x008, ScriptCtrlDef_SCRDash->x4);
            return;
        } else if ((ang < -lim && ang + dang <= lim)
                   || (w->x160 < -0.523598731f && 2.35619426f < __builtin_fabsf(ang))) {
            CharaCtrlSetScriptCtrlStatus(w->x008, ScriptCtrlDef_SCRGoL->x4);
            if (canDash((HorseWork *)w, flag) != 0)
                CharaCtrlSetScriptCtrlStatus(w->x008, ScriptCtrlDef_SCRDash->x4);
            return;
        } else if (flag != 0) {
            r = chkAttainExecLayout(lay, tgt, w->x018, w->x014);
            if (*(int *)(lay + 0xE0) == 0 && r == 1) {
                CharaCtrlSetScriptCtrlStatus(w->x008, ScriptCtrlDef_SCRStop->x4);
                return;
            } else {
                reactToLayout((HorseWork *)w, r, ang);
                return;
            }
        } else {
            if (*(int *)(w->x014 + 0x750) == p->x20)
                accelHorse((HorseWork *)w, 0);
            return;
        }
    }
}

/* Picks a command from the chkAttainExecLayout result. */
static void reactToLayout(HorseWork *w, int command, float angle)
{
    switch (command) {
    case 3:
        CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRStop->x4);
        return;
    case 0:
        if (!(1.5707963f < __builtin_fabsf(angle))) {
            accelHorse(w, 1);
            return;
        }
        if (0 <= angle || (2.3561944f < __builtin_fabsf(angle) && 0.523598776f < w->x160[0])) {
            CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRGoR->x4);
            return;
        }
        CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRGoL->x4);
        return;
    case 2:
        accelHorse(w, 1);
        return;
    case 5:
        if (0 <= angle) {
            CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRGoR->x4);
            return;
        }
        CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRGoL->x4);
        break;
    case 1:
    case 4:
        break;
    }
}

/* Whether the angles and distance to the passage points allow a dash. */
static int canDash(HorseWork *w, int flag)
{
    HorseCtrl *p = w->ctrl;
    float r;

    if (p->x34 != 0) {
        if (w->xC4 != 0 && p->x64 * 0.5f < __builtin_fabsf(w->x130))
            return 0;
        if (w->xC8 != 0 && w->x13C / p->x88 < 1.0f && p->x64 * 0.5f < __builtin_fabsf(w->x134))
            return 0;
        if (flag == 0) {
            if (w->x13C / p->x88 < 1.0f && p->x64 * 0.5f < __builtin_fabsf(w->x134))
                return 0;
            return 1;
        }
        if (p->x30 == 0)
            return 1;
        r = w->x13C / p->x88;
        if (9.0f < w->x13C && __builtin_fabsf(w->x130) / p->x64 < r)
            return 1;
    }
    return 0;
}

/* Nothing to free. */
void deleteHorseCtrlWork(void)
{
}

/* Sets the dash flag. */
void setDashHorseCtrlWork(HorseCtrl *ctrl, int value)
{
    ctrl->x34 = value;
}

/* Sets the wall stop flag. */
void setWallStopHorseCtrlWork(HorseCtrl *ctrl, int value)
{
    ctrl->x38 = value;
}

/* Sets the speed limit mode. */
void setLimitModeHorseCtrlWork(HorseCtrl *ctrl, int value)
{
    ctrl->x44 = value;
}

/* Sets the final attain walk flag. */
void setFinalAttainWalkHorseCtrlWork(HorseCtrl *ctrl, int value)
{
    ctrl->x30 = value;
}

/* Sets the allowed max speed, if above the walk parameter. */
void setAllowMaxSpeedHorseCtrlWork(HorseCtrl *ctrl, float speed)
{
    if (*ctrl->x78 < speed)
        ctrl->x40 = speed;
}

/* Sets the freeze flag. */
void setFreezeHorseCtrlWork(HorseCtrl *ctrl, int value)
{
    ctrl->x3C = value;
}

static const union {
    int i;
    float f;
} RO_00181598 = {PS2_MAX_BITS};

/* Resets the control work. */
static void resetHorseCtrl(void *a, HorseCtrl *p)
{
    _resetBaseMoveWork(a, p);
    p->x40 = RO_00181598.f;
    p->xF0 = 0;
    p->x34 = 0;
    p->x38 = 1;
    p->xAC = 0;
    p->x30 = 1;
    p->x3C = 0;
    resetAttainPoint(p);
}

/* Restarts from the current passage point. */
static void resetAttainPoint(HorseCtrl *p)
{
    p->x50 = p->x10;
    p->x60 = RO_0018159C;
    p->xA0 = 0.0f;
    p->xA4 = RO_001815A0;
    p->xA8 = RO_0018159C;
    p->xD4 = 0;
    p->xE0 = fltMaxVector;
}

/* Where the horse would be after turning by the current angle difference. */
static void predictTurnPoint(Vec *out, HorseWork *p)
{
    Vec m[4];
    Vec step;
    float t = 0.0f;
    float vel = p->x138;
    HorseCtrl *s = p->ctrl;
    float n = __builtin_fabsf(vel) / s->x64;
    float dt = chkTime2Int;

    if (0.0f <= vel)
        iosRotMatrixY(m[0].f, -s->x64 * dt);
    else
        iosRotMatrixY(m[0].f, s->x64 * dt);
    out->q = ZeroVector;
    step.q = p->xE0.q;
    vu0_scale3(step.f, step.f, s->xF0);
    step.f[0] = -step.f[0];
    step.f[2] = -step.f[2];
    step.f[3] = 1.0f;
    vu0_scale3(step.f, step.f, dt);
    while (t < n) {
        vu0_add4(out->f, out->f, step.f);
        t += dt;
        vu0_apply(step.f, m, step.f);
    }
    vu0_add4(out->f, out->f, p->x100.f);
    out->f[3] = 1.0f;
}

/* Estimated collision towards the passage point. */
static int chkCollisionAhead(HorseCtrlTmp *p, int arg, float a, float b)
{
    return chkEstimatCollisionCore(p, arg, p->x120, a, b, *(float *)(p->x0CC + 0x68));
}

/* Accelerate, or dash if allowed. */
static void accelHorse(HorseWork *w, int flag)
{
    HorseCtrl *p = w->ctrl;

    CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRAccel->x4);
    if (canDash(w, flag) != 0) {
        CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRDash->x4);
        return;
    }
    if (p->x40 < w->xAC) {
        *(int *)&w->chr->x5E4 = 0;
    }
}

/* Collision filter that accepts every surface. */
static int acceptSurface(void *surface)
{
    GetCollisionDBAttributeAdr(surface);
    return 1;
}
