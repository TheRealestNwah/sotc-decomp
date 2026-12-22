#include "gamecore/horse_ctrl.h"
#include "vu0.h"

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
extern unsigned long *GetCollisionDBAttributeAdr(void *);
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
} RO_00181570 = {{0xFFFFFFFF, 0x7FFFFFFF}}; /* also 0x181574 */

static void calcPassageDirs(char *w);
static void moveToPassagePoint(Vec *pos, Vec *dir, int fast, int slow, int stop, char *w);
static void steerToAttainPoint(char *w, int flag);
static void reactToLayout(HorseWork *w, int command, float angle);
static int canDash(HorseWork *w, int flag);
static void resetHorseCtrl(void *a, HorseCtrl *p);
static void resetAttainPoint(HorseCtrl *p);
static void predictTurnPoint(Vec *out, HorseWork *p);
static int chkCollisionAhead(char *p, int arg, float a, float b);
static void accelHorse(HorseWork *w, int flag);
static int acceptSurface(void *surface);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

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
    return r;
}

/* the same with a "memory" clobber */
static inline float xzlenMem(void *a, void *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

/* vu0_length3 with a "memory" clobber */
static inline float lengthMem(void *v)
{
    float len;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(v) : "$2", "memory");
    return len;
}

/* one operand, unlike vu0_normalize3 */
static inline void normalize3(void *v)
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

/* passes its pointer twice: the Original holds it in two registers */
static inline void normalize3InOut(void *v)
{
    vu0_normalize3(v, v);
}

static inline void unitRowMem(void *d)
{
    __asm__ __volatile__("sqc2 $vf0, 0x0(%0)\n" : : "r"(d) : "memory");
}

static inline void unitRow(float *out)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(out));
}

static inline void quatToMatrix(float *out, float *quat)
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
                         : : "r"(out), "r"(quat));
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

/* scale3 with the float pinned to $2, for the first call in updateHorseCtrlWork */
static inline void scale3r2(void *d, void *a, float s)
{
    register float t __asm__("$2") = s;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(t) : "memory");
}

static inline float dot4(Vec *a, Vec *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni %0, vf15\n"
                         : "=r"(r) : "r"(a), "r"(b));
    return r;
}

/* -1.0f goes through an FPR and then a $3 pin, as in the Original */
static inline void negate4b(Vec *v)
{
    float m0 = -1.0f;
    register float m __asm__("$3");
    __asm__("" : "+f"(m0));
    m = m0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
}

static inline void lerp4(Vec *out, Vec *a, Vec *b, float t)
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

/* also copies *q to b, so the load lands after the first argument setup */
static inline void blend4x(Vec *out, Vec *q, Vec *b, Vec *a, float t)
{
    float dsign;
    { register Vec *qq __asm__("$2") = q; b->q = qq->q; }
    dsign = dot4(a, b);
    __asm__("" : "+m"(dsign));
    if (*(int *)&dsign < 0)
        negate4b(b);
    lerp4(out, a, b, t);
    vu0_normalize4(out);
}

static inline void setStatus(char *w, ScriptDef *d)
{
    CharaCtrlSetScriptCtrlStatus(P(w, 8), d->x4);
}

static inline float restTime(char *w)
{
    char *m = P(w, 0x1C);
    float t = F(m, 8);
    float n = GetMotionResourceFrames(P(m, 0) + 0x50);
    float d;

    m = P(w, 0x1C);
    d = I(P(m, 0), 0x5C);
    return (n - t) * F(m, 0x2C) / d;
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
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(&ctrl->xC0) : "memory");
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
    char hit[0x40] __attribute__((aligned(16)));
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
        register float *m __asm__("$2") = w.inv[0];
        quatToMatrix(m, w.chr->quat);
        m += 12;
        unitRow(m);
    }
    matInverse(q->mat[0], q->inv[0]);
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
        normalize3(&a);
        d.q = a.q;
        d.v.y = 0.0f;
        GetQuaternionByAxisDirZY(&c, &d, &YUnitVector);
        obj = p->obj;
        t = getRatioFromInterp(1.0f, gcGlobalVar.x190);
        blend4x(&c, obj->quat, &e, &c, t);
        { register float h __asm__("$f0") = ctrl->x88; scale3r2(&a, &a, h * gcGlobalVar.x190); }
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
                normalize3(&c);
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
                                normalize3(&d);
                                normalize3(&e);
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
        normalize3(&c);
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
                normalize3(&c);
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
static void calcPassageDirs(char *w)
{
    Quad d0, d1, d2, t, p, q, r;
    float a;

    *(int *)(w + 0x144) = 0;
    unitRowMem(w + 0x150);
    vu0_apply(t, w + 0x20, *(char **)(w + 0x18) + 0x30);
    t[1] = 0.0f;
    *(float *)(w + 0x140) = lengthMem(t);
    if (*(void **)(w + 0xC) == 0)
        return;
    if (*(void **)(w + 0x10) != 0) {
        *(u128 *)(w + 0x120) = **(u128 **)(w + 0xC);
        vu0_sub4(d0, w + 0x120, *(char **)(w + 4) + 0x30);
        vu0_sub4(d1, *(void **)(w + 0x10), *(void **)(w + 0xC));
    } else {
        if (calcAttainPosForAttainRange(w, r, p, q, *(void **)(w + 0xC), 0, 0)) {
            *(int *)(w + 0x144) = 1;
            *(u128 *)(w + 0x150) = *(u128 *)q;
            *(u128 *)(w + 0x120) = *(u128 *)p;
        } else {
            *(u128 *)(w + 0x120) = **(u128 **)(w + 0xC);
            *(u128 *)(w + 0x150) = *(u128 *)(*(char **)(w + 4) + 0xB0);
            __asm__ __volatile__("" ::: "memory");
            *(int *)(w + 0x144) = *(int *)(*(char **)(w + 4) + 0xA8);
        }
        vu0_sub4(d0, w + 0x120, *(void **)(*(char **)(w + 0x18) + 0x134));
        *(u128 *)d1 = *(u128 *)d0;
    }
    d0[3] = 1.0f;
    d1[3] = 1.0f;
    vu0_normalize3(d0, d0);
    vu0_normalize3(d1, d1);
    vu0_add4(d2, d0, d1);
    d2[3] = 1.0f;
    vu0_normalize3(d2, d2);
    vu0_apply(w + 0xE0, w + 0x20, d2);
    vu0_apply(w + 0xD0, w + 0x20, d0);
    vu0_apply(w + 0xF0, w + 0x20, d1);
    vu0_apply(w + 0x100, w + 0x20, w + 0x120);
    vu0_apply(w + 0x110, w + 0x20, *(void **)(*(char **)(w + 0x18) + 0x134));
    *(float *)(w + 0xE4) = 0.0f;
    *(float *)(w + 0xD4) = 0.0f;
    *(float *)(w + 0xF4) = 0.0f;
    vu0_normalize3(w + 0xE0, w + 0xE0);
    vu0_normalize3(w + 0xD0, w + 0xD0);
    vu0_normalize3(w + 0xF0, w + 0xF0);
    a = iosGetATan2fExact(*(float *)(w + 0xE0), *(float *)(w + 0xE8));
    *(float *)(w + 0x130) = iosGetATan2fExact(*(float *)(w + 0xD0), *(float *)(w + 0xD8));
    *(float *)(w + 0x134) = iosGetATan2fExact(*(float *)(w + 0xF0), *(float *)(w + 0xF8));
    *(float *)(w + 0x138) = a - *(float *)(w + 0x130);
    *(float *)(w + 0x13C) = xzlenMem(w + 0x110, w + 0x100);
}

/* Steers towards a passage point: turn, stop, jump and slow-down commands. */
static void moveToPassagePoint(Vec *pos, Vec *dir, int fast, int slow, int stop, char *w)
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
    char *lay = P(w, 4);
    int run = 0;
    char *c = P(w, 0xCC);
    float dist, ang, time, turn;

    {
        float len, k;
        vu0_sub4(&d, pos, w + 0x110);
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
    vu0_sub4(&dv, &local, w + 0x110);
    dv.v.y = 0.0f;
    dist = vu0_length3(&dv);
    normalize3InOut(&dv);
    ang = adjustCurveAngleForCollision(w, iosGetATan2fExact(dv.v.x, dv.v.z), 1.5707963f, 2.0f);
    vu0_apply(c + 0x50, w + 0x60, &local);
    time = dist / F(c, 0xF0);
    F(c, 0x60) = ang;
    if (stop == 0 && I(c, 0xD4) == 0)
        run = 1;
    else if (((float (*)(float, void *))calcTurnTime2)(ang, w) <= time && __builtin_fabsf(ang) <= F(w, 0xA4) * 0.5f * time)
        run = 1;
    if (stop != 0 && I(lay, 0xE0) == 0) {
        int key, m;
        r0 = 0.0f;
        r1 = 0.0f;
        key = ScriptCtrlDef_SCRStop->x4;
        m = analyzeMotionPropertyFromKey2(w, key, &r0, &r1, 0);
        if (m != 0) {
            int a, b;
            estimateAttainPos2(w, &est, r1);
            a = chkAttainExecOffsetRadius(lay, &est, P(w, 0x18), P(w, 0x14), r0 * 0.75f);
            b = chkAttainExecLayout(lay, P(w, 0xC), P(w, 0x18), P(w, 0x14));
            if (a == 1 || a == 5 || b == 1 || b == 5)
                done = 1;
            if (done) {
                I(c, 0xAC) = m;
                CharaCtrlSetScriptCtrlStatus(P(w, 8), key);
            } else if (I(c, 0xAC) == m) {
                done = 1;
                setStatus(w, ScriptCtrlDef_SCRStop);
            }
        } else if (I(P(w, 0x1C), 0) == I(c, 0xAC)) {
            done = 1;
            setStatus(w, ScriptCtrlDef_SCRStop);
        }
    }
    if (ClipCollisionDirectCallBack(&col, P(P(w, 0x18), 0x134), w + 0x120, gcGlobalVar.x234, 0, 0, 0, acceptSurface, 0)) {
        if (__builtin_fabsf(ang) < 1.0471975430846216 /* 60 degrees */ && xzlen(P(P(w, 0x18), 0x134), &col.at) < 5.0f)
            setStatus(w, ScriptCtrlDef_SCRDash);
        setStatus(w, ScriptCtrlDef_SCRJump);
        *(s128 *)(c + 0xC0) = GetGeometryPointerSurfacePlane(&col)->q;
        vu0_scale3(c + 0xC0, c + 0xC0, -1.0f);
        I(c, 0xD0) = 1;
    } else {
        int m, k;
        r2 = 0.0f;
        m = analyzeMotionPropertyFromKey2(w, ScriptCtrlDef_SCRStop->x4, &r2, 0, 0);
        if (I(c, 0x38) != 0 && m != 0 && (I(c, 0x98) == I(P(w, 0x14), 0x750) || I(c, 0x9C) == I(P(w, 0x14), 0x750))) {
            k = chkCollisionAhead(w, stop, r2 * 1.3f, F(c, 0x6C));
            switch (k) {
            case 1:
                done = 1;
                setStatus(w, ScriptCtrlDef_SCRStop);
                break;
            case 2:
            case 3:
                if (chkCollisionAhead(w, stop, r2 * 0.5f, F(c, 0x6C)) != 0) {
                    done = 1;
                    setStatus(w, ScriptCtrlDef_SCRStop);
                }
                break;
            }
        } else if (chkCollisionAhead(w, stop, F(c, 0x70) * F(c, 0xF0), F(c, 0x74)) != 0) {
            run = 0;
        }
    }
    if (I(c, 0xB0) == I(P(w, 0x1C), 0) && I(c, 0xD0) != 0) {
        vu0_apply(&dv, w + 0x20, c + 0xC0);
        dv.v.y = 0.0f;
        normalize3InOut(&dv);
        ang = iosGetATan2fExact(dv.v.x, dv.v.z);
    } else {
        I(c, 0xD0) = 0;
    }
    if (!done) {
        turn = ((float (*)(float, void *))calcTurnTime2)(ang, w);
        if (I(c, 0x44) == 2 && F(P(c, 0x7C), 0xC) > F(P(w, 0x14), 0x5C4)) {
            fast = 0;
            run = 1;
            setStatus(w, ScriptCtrlDef_SCRHorseShiftUp);
        }
        if (fast != 0 || run == 0) {
            char *chr = P(w, 0x14);
            float ratio = 1.0f;
            float acc = (F(chr, 0x5C8) - F(chr, 0x5C4)) / F(chr, 0x5D0);
            if (I(c, 0x44) == 0) {
                if (F(P(c, 0x80), 0xC) == F(chr, 0x5C4) && F(chr, 0x5DC) < F(w, 0xAC)
                           && F(w, 0xAC) - F(chr, 0x5DC) <= -(acc * F(w, 0xA0)) && canDash((HorseWork *)w, stop) != 0) {
                    ratio = calcDownSpeedRatio(F(w, 0xAC) - F(P(w, 0x14), 0x5DC), acc, F(w, 0xA0));
                } else if (F(P(c, 0x78), 0) < F(P(w, 0x1C), 0x1C) + acc * F(w, 0xA0)) {
                    if (F(P(c, 0x80), 0xC) == F(P(w, 0x14), 0x5C4)) {
                        float dif = F(P(w, 0x14), 0x5DC) - F(P(w, 0x1C), 0x1C);
                        float q = dif / acc;
                        if (dif < 0.0f && q + 0.25f < turn) {
                            ratio = dif / restTime(w) / acc;
                            if (ratio < 1.0f)
                                ratio = 1.0f;
                        }
                    } else if (F(P(c, 0x78), 0) == F(P(w, 0x14), 0x5C8)) {
                        if (F(P(w, 0x14), 0x5C8) < F(w, 0xAC) && F(w, 0xAC) - F(P(w, 0x14), 0x5C8) <= -(acc * F(w, 0xA0)))
                            ratio = calcDownSpeedRatio(F(w, 0xAC) - F(P(w, 0x14), 0x5C8), acc, F(w, 0xA0));
                        else
                            ratio = 0.0f;
                    }
                }
            } else {
                float lim = F(P(c, 0x78), 0);
                switch (I(c, 0x44)) {
                case 1:
                    break;
                case 2:
                    lim = F(P(c, 0x7C), 0);
                    break;
                case 3:
                    lim = F(P(c, 0x80), 0);
                    break;
                }
                if (lim < F(w, 0xAC) && -(acc * F(w, 0xA0)) <= F(w, 0xAC) - lim)
                    ratio = calcDownSpeedRatio(F(w, 0xAC) - lim, acc, F(w, 0xA0));
                else
                    ratio = 0.0f;
            }
            if (0.0f < ratio) {
                F(P(w, 0x14), 0x5E4) = ratio;
                setStatus(w, ScriptCtrlDef_SCRSlowDown);
            }
        } else if (slow == 0 && F(c, 0x40) >= F(w, 0xAC)) {
            if (F(P(c, 0x80), 0xC) != F(P(w, 0x14), 0x5C4)) {
                float acc = (F(P(w, 0x14), 0x5C4) - F(P(w, 0x14), 0x5C8)) / F(P(w, 0x14), 0x5CC);
                float dif = F(P(w, 0x14), 0x5D8) - F(P(w, 0x1C), 0x1C);
                float q = dif / acc;
                if (0.0f < dif && q + 2.0f < time - turn) {
                    float ratio = dif / restTime(w) / acc;
                    if (1.0f < ratio)
                        F(P(w, 0x14), 0x5E4) = ratio;
                }
            }
            accelHorse((HorseWork *)w, stop);
            {
                float cur = F(c, 0xA8);
                if (cur != RO_00181570.f[1])
                    F(c, 0xA8) = cur + F(P(w, 0x14), 0x5D0) * gcGlobalVar.x190;
            }
        }
    }
    {
        float r = calcProgRotRatioForMove2(w, ang);
        if (r != 0.0f) {
            if (0.052359879f < ang) {
                setStatus(w, ScriptCtrlDef_SCRGoR);
                SCRCharaTurnDirectInput(P(w, 8), r);
            } else if (ang < -0.052359879f) {
                setStatus(w, ScriptCtrlDef_SCRGoL);
                SCRCharaTurnDirectInput(P(w, 8), -r);
            }
            if (I(P(w, 0x14), 0x750) == I(c, 0x90)) {
                if (0.52359879f < ang)
                    setStatus(w, ScriptCtrlDef_SCRFastR);
                else if (ang < -0.52359879f)
                    setStatus(w, ScriptCtrlDef_SCRFastL);
            }
        }
    }
}

/* Turns the horse towards the saved attain point. */
static void steerToAttainPoint(char *w, int flag)
{
    Quad d;
    char *p;
    char *lay;
    char *tgt;
    int r;
    float len, ang, dang, ratio, lim, spd;

    p = *(char **)(w + 0xCC);
    lay = *(char **)(w + 4);
    tgt = p + 0x50;
    vu0_sub4(d, tgt, *(void **)(*(char **)(w + 0x18) + 0x134));
    d[3] = 1.0f;
    vu0_apply(d, w + 0x20, d);
    d[1] = 0.0f;
    len = vu0_length3(d);
    normalize3(d);
    ang = iosGetATan2fExact(d[0], d[2]);
    ang = adjustCurveAngleForCollision(w, ang, 1.5707963f, 2.0f);
    dang = (ang - *(float *)(p + 0x60)) / gcGlobalVar.x190;
    spd = *(float *)(w + 0xA0);
    ((FloatOrPtr *)(p + 0x60))->f = ang;
    lim = 0.0523598753f;
    ratio = len / *(float *)(p + 0x88);
    dang *= spd;
    if (*(int *)(p + 0xB0) == **(int **)(w + 0x1C)) {
        if (1.3962634f < ang) {
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRFastR->x4);
        } else if (ang < -1.3962634f) {
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRFastL->x4);
        }
        return;
    } else {
        if (__builtin_fabsf(ang) / *(float *)(p + 0x64) < ratio
            && (flag == 0 || *(float *)(lay + 0x3F4) < len)
            && *(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x20)) {
            accelHorse((HorseWork *)w, flag);
            return;
        }
        if ((lim < ang && -lim <= ang + dang)
            || (0.523598731f < *(float *)(w + 0x160) && 2.35619426f < __builtin_fabsf(ang))) {
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRGoR->x4);
            if (canDash((HorseWork *)w, flag) != 0)
                CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRDash->x4);
            return;
        } else if ((ang < -lim && ang + dang <= lim)
                   || (*(float *)(w + 0x160) < -0.523598731f && 2.35619426f < __builtin_fabsf(ang))) {
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRGoL->x4);
            if (canDash((HorseWork *)w, flag) != 0)
                CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRDash->x4);
            return;
        } else if (flag != 0) {
            r = chkAttainExecLayout(lay, tgt, *(void **)(w + 0x18), *(void **)(w + 0x14));
            if (*(int *)(lay + 0xE0) == 0 && r == 1) {
                CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRStop->x4);
                return;
            } else {
                reactToLayout((HorseWork *)w, r, ang);
                return;
            }
        } else {
            if (*(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x20))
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
} RO_00181598 = {0x7FFFFFFF};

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
static int chkCollisionAhead(char *p, int arg, float a, float b)
{
    return chkEstimatCollisionCore(p, arg, p + 0x120, a, b, *(float *)(*(char **)(p + 0xCC) + 0x68));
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
