#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/fast_leg_ctrl.h"

typedef union {
    struct { char pad[0x40]; Vec at; } hit;
    Vec v;
} Clip;

typedef struct { char pad0[0x190]; float x190; char pad194[0x238 - 0x194]; char x238[1]; } GcGlobal;

extern GcGlobal gcGlobalVar;
extern int *DldSysUndefSymbol;
extern s128 fltMaxVector;
extern s128 ZeroVector;
extern float chkTime2Int;
extern float RO_00181480;
extern float RO_00181484;
extern float RO_00181488;
extern float RO_0018148C;
extern float RO_00181490;
extern const float RO_001814C0;
extern const float RO_001814C4;
extern ScriptCtrlDef *ScriptCtrlDef_SCRAccel, *ScriptCtrlDef_SCRBack, *ScriptCtrlDef_SCRDash, *ScriptCtrlDef_SCRFastL, *ScriptCtrlDef_SCRFastR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoL, *ScriptCtrlDef_SCRGoR, *ScriptCtrlDef_SCRJump, *ScriptCtrlDef_SCRSlowDown;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStop, *ScriptCtrlDef_SCRStopL, *ScriptCtrlDef_SCRStopR;
extern void setAttainRadPathWork(void *, float);
extern void analyzeMotionProperty(int obj, char *elem, float *len, float *speed, float *yaw, float scale, float from);
extern void _setStopCtrlModeBaseMoveWork(char *, char *);
extern int calcAttainPosForAttainRange(char *, int *, float *, float *, void *, int, int);
extern void calcAttainRangeData(void *, void *, int);
extern float iosGetATan2fExact(float, float);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, void *);
extern float adjustCurveAngleForCollision(void *actor, float angle, float threshold, float distance);
extern float calcTurnTime2(float, void *);
#ifdef TARGET_PC
#define calcTurnTime2(a0, a1) ((float (*)(int, float))calcTurnTime2)(a1, a0)
#endif
extern int analyzeMotionPropertyFromKey2(void *, int, float *, float *, int);
extern void estimateAttainPos2(void *, Vec *, float);
extern int chkAttainExecOffsetRadius(void *, Vec *, void *, void *, float);
extern void setLockPassageWork(void *, int);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, int (*)(void *), void *);
extern int ClipCollisionDirectCallBackDoubleSide(void *, void *, void *, void *, int, int, int, int, int, int);
extern EE_LONG nico_GetGeometryPointerAttr(void *);
extern Vec *GetGeometryPointerSurfacePlane(void *);
extern float calcDownSpeedRatio(float, float, float);
extern int GetMotionResourceFrames(void *);
extern float calcProgRotRatioForMove2(void *, float);
extern void SCRCharaTurnDirectInput(void *, float);
extern float calcNextMotRatio(void *, void *, float, float);
extern void SCRSetCharaRootTurnScaleRatio(void *, float);
extern void _initBaseMoveTmpWork(void *, FastLegTmp *, char *, char *);
extern void iosInverseMatrix(void *, void *);
extern void iosUnitMatrix(void *);
extern float getValueInterp(float, float, float, float);
extern void _initMovePathWork(FastLegTmp *, void *, float);
extern int _compPassagePos(FastLegTmp *);
extern void CalcFootVec(void *, void *, void *, void *);
extern float CalcDistancePointAndLine(void *, void *, void *);
extern int chkAttainExecLayout(char *, void *, void *, void *);
extern void _setAttainFlagBaseMoveWork(char *, int);
extern void forceSetWayFinish(char *);
extern ObjCharacter *GetCharacterClass(PS2_VOID());
extern void _resetBaseMoveWork(int a, char *p);
extern void iosRotMatrixY(float *, float);
extern int chkEstimatCollisionCore(void *, int, void *, float, float, float);
extern EE_LONG *GetCollisionDBAttributeAdr(void *);

static void setupAttainRange(FastLegTmp *w);
static void stepToPassagePoint(Vec *pos, Vec *dir, int flag, int end, int stop, int r, FastLegTmp *w);
static void selectTurnStatus(FastLegTmp *w, int flag, int mode);
static void setStopCommandStatus(FastLegTmp *, int, float);
static void setGoStatus(FastLegTmp *, int);
static void initFastLegCtrlWork(int a, FastLegTmp *p);
static void resetAttainTarget(FastLegTmp *p);
static int isTurnMotion(FastLegTmp *);
static void predictTurnedPos(Vec *, FastLegTmp *);
static int canDash(FastLegTmp *p, int flag);
static int chkRunCollision(FastLegTmp *p, int arg, float a, float b);
static int isNotJumpWall(void *);

#define H(o) ((unsigned int *)((char *)s + (o)))
#define ABS __builtin_fabsf
#define DEG 0.017453293f

static inline char *dldBase(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (char *)t[4] : 0;
}

static inline char *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline char *dldElemReread(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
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

static inline void quatToMatrixPinned(float *out, float *quat)
{
    register float *o REGPIN("$4") = out;
    register float *q REGPIN("$2") = quat;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(o);
        EeReg o1 = EE_REG(q);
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
                         : : "r"(o), "r"(q) : "memory");
#endif
}

static inline void setStatus(FastLegTmp *w, ScriptCtrlDef *d)
{
    CharaCtrlSetScriptCtrlStatus(w->x8, d->status);
}

static inline float restTime(FastLegTmp *w)
{
    char *m = ((char *)w->x1C);
    float t = *(float *)((char *)m + 8);
    float n = GetMotionResourceFrames(*(char **)((char *)m + 0) + 0x50);
    float d;

    m = ((char *)w->x1C);
    d = *(int *)((char *)(*(char **)((char *)m + 0)) + 0x5C);
    return (n - t) * *(float *)((char *)m + 0x2C) / d;
}

/* Builds the fast-leg control work from its DLD definition. */
void createFastLegCtrlWork(int obj, FastLegCtrl *w, unsigned int *def, void *path)
{
    char *s = dldBase(def);
    char *e0 = dldElem(H(0x8));
    char *e1 = dldElem(H(0xC));
    char *a;
    char *b;
    float sp[4];

    setAttainRadPathWork(path, 0.087266460f);
    initFastLegCtrlWork(obj, w);
    w->x7C = *(float *)((char *)e0 + 0x0);
    w->x80 = *(float *)((char *)e1 + 0xC);
    w->x84 = *(float *)((char *)e0 + 0x8);
    w->x74 = *(float *)((char *)s + 0x0) * DEG;
    w->x78 = *(float *)((char *)s + 0x4) * DEG;
    w->x88 = *(float *)((char *)s + 0x10);
    w->x9C = *(float *)((char *)s + 0x28) * DEG;
    *(unsigned int *)&w->xA0 = (unsigned int)dldElem(H(0x2C));
    *(unsigned int *)&w->xA4 = (unsigned int)dldElem(H(0x30));
    *(unsigned int *)&w->xAC = (unsigned int)dldElem(H(0x34));
    *(unsigned int *)&w->xB0 = (unsigned int)dldElem(H(0x38));
    *(unsigned int *)&w->xB4 = (unsigned int)dldElem(H(0x3C));
    *(unsigned int *)&w->xB8 = (unsigned int)dldElem(H(0x40));
    *(unsigned int *)&w->xBC = (unsigned int)dldElem(H(0x64));
    w->xC0 = *(float *)((char *)s + 0x68);
    if (*(unsigned int *)&w->xAC != 0)
        analyzeMotionProperty(obj, (char *)*(unsigned int *)&w->xAC, 0, 0, (float *)&w->xA8, 1.0f, 0.0f);
    else
        w->xA8 = 0;
    _setStopCtrlModeBaseMoveWork(w, dldElem(H(0x14)));
    *(unsigned int *)&w->x8C = (unsigned int)dldElem(H(0x18));
    *(unsigned int *)&w->x90 = (unsigned int)dldElem(H(0x1C));
    *(unsigned int *)&w->x94 = (unsigned int)dldElem(H(0x24));
    *(unsigned int *)&w->x98 = (unsigned int)dldElem(H(0x20));
    if (dldElem(H(0x44)) != 0) {
        analyzeMotionProperty(obj, dldElem(H(0x44)), &sp[0], &sp[1], 0, 1.0f, 0.0f);
        w->xC4 = sp[0] / sp[1];
    }
    if (dldElem(H(0x48)) != 0) {
        analyzeMotionProperty(obj, dldElem(H(0x48)), &sp[2], &sp[3], 0, 1.0f, 0.0f);
        w->xC8 = sp[2] / sp[3];
    }
    w->xCC = *(float *)((char *)s + 0x4C);
    w->xD0 = *(float *)((char *)s + 0x50) * DEG;
    w->xD4 = *(float *)((char *)s + 0x54);
    w->xD8 = *(float *)((char *)s + 0x58) * DEG;
    a = dldElem(H(0x5C));
    b = dldElem(H(0x60));
    if (a != 0)
        analyzeMotionProperty(obj, a, (float *)&w->xDC, 0, 0, 1.0f, 0.0f);
    else
        w->xDC = 0;
    if (b != 0)
        analyzeMotionProperty(obj, b, w->xE0.f, 0, 0, 1.0f, 0.0f);
    else
        *(int *)&w->xE0 = 0;
}

/* Nothing to free. */
void deleteFastLegCtrlWork(void)
{

}

/* Per-frame control: reversed-walk frame, wall clipping and the attainment check. */
void updateFastLegCtrlWork(void *th, FastLegCtrl *ctrl, char *lay)
{
    FastLegTmp w;
    union {
        float m[4][4];
        struct { Vec a, b, c; } v;
        Blk save;
    } u __attribute__((aligned(16)));
#define a u.v.a
#define b u.v.b
#define c u.v.c
    FastLegTmp *p = &w;
    FastLegTmp *q = &w;
    int arrived = 0;
    int key;

    _initBaseMoveTmpWork(th, p, ctrl, lay);
    {
        float *m = w.mat[0];
        quatToMatrix(m, (float *)(w.chr + 0x470));
        m += 12;
        vu0_clear(m);
    }
    vu0_invert(q->mat[0], q->mat[0]);
    iosInverseMatrix(q->inv, q->mat);
    p->ctrl = (FastLegCtrl *)ctrl;
    setupAttainRange((char *)p);
    if (p->x148 != 0) {
        float len = xzlen(&p->x100, &p->x110);
        float lim = *(float *)((char *)lay + 0x3F4) + *(float *)((char *)lay + 0x3E8);
        if (p->target == 0 || p->x10 != 0 || !(__builtin_fabsf(p->x130) <= 1.5707963f) || !(len < lim)) {
            iosUnitMatrix(u.m);
            u.m[2][2] = -1.0f;
            vu0_mulMatrix(p->mat, u.m, p->mat);
            iosInverseMatrix(p->inv, p->mat);
            setupAttainRange((char *)p);
            p->x144 = 1;
        }
    }
    *(float *)((char *)(p->chr) + 0x5E4) = 1.0f;
    SCRCharaTurnDirectInput(th, 0.0f);
    if (isTurnMotion(p) != 0) {
        float s = ctrl->x110;
        s = (0.0f <= s && s <= 1.0f) ? s : 1.0f;
        SCRSetCharaRootTurnScaleRatio(th, s);
    } else {
        ctrl->x110 = 1.0f;
        SCRSetCharaRootTurnScaleRatio(th, 1.0f);
    }
    ctrl->x114 = getValueInterp(ctrl->x114, p->x140, 0.15f, gcGlobalVar.x190);
    _initMovePathWork(p, &p->xC0, ctrl->x88);
    key = ctrl->xF0;
    if (key != 0 && key != *p->x1C) {
        if (ctrl->xB4 == key || ctrl->xB8 == key)
            arrived = 1;
        ctrl->xF0 = 0;
    }
    if (_compPassagePos(p) != 0) {
        ctrl->x10.q = *(s128 *)((char *)(p->target) + 0);
        resetAttainTarget(ctrl);
    }
    if (ctrl->x70 == RO_00181480)
        ctrl->x70 = p->x130;
    if (ctrl->x4 == 0) {
        ctrl->x10.q = fltMaxVector;
        resetAttainTarget(ctrl);
        return;
    }
    if (p->target == 0)
        return;
    if (p->x10 != 0) {
        struct { char hit[0x40]; Vec at; } col __attribute__((aligned(16)));
        int flag;
        int ok;
        Vec *dir;
        Vec *cp;
        float xl, dt;
        int end;

        if (!(0.0f < p->xA4)) {
            selectTurnStatus((char *)p, 0, 0);
            return;
        }
        flag = 0;
        predictTurnedPos(&a, p);
        ok = 1;
        vu0_apply(&b, p->inv, &a);
        if (ClipCollisionDirectCallBackDoubleSide(&col, *(char **)((char *)(p->obj) + 0x134), &b, gcGlobalVar.x238, 1, 0, 0, 0, 0, 0)) {
            float len;

            vu0_apply(&a, p->mat, &col.at);
            cp = &c;
            CalcFootVec(cp, &a, &p->x100, dir = &p->xD0);
            len = vu0_length3b(cp);
            if (*(float *)((char *)(p->chr) + 0x3E4) <= len) {
                vu0_normalize3(cp, cp);
                vu0_scale3(cp, cp, len - *(float *)((char *)(p->chr) + 0x3E4));
                vu0_add4(&a, &a, cp);
                a.v.w = 1.0f;
            } else {
                ok = 0;
                a.q = p->x100.q;
            }
            vu0_apply(&b, p->inv, &a);
        } else {
            cp = &c;
            dir = &p->xD0;
        }
        if (*(int *)((char *)(p->chr) + 0x750) == ctrl->x94)
            ok = 0;
        if (ok) {
            if (ctrl->xF4 == 0) {
                float dist = CalcDistancePointAndLine(&a, &p->x100, dir);
                if (dist <= p->xC0) {
                    if (ctrl->xE0.f[2] < ctrl->x114) {
                        ctrl->xE0.f[2] = ctrl->x114;
                        ctrl->x100.q = b.q;
                    } else {
                        b.q = ctrl->x100.q;
                        vu0_apply(&a, p->mat, &b);
                    }
                    if (ctrl->xE0.f[1] < p->xAC)
                        ctrl->xE0.f[1] = p->xAC;
                    *(int *)&ctrl->xE0.f[3] = 0;
                } else {
                    float f5 = ctrl->xE0.f[2];
                    if (f5 == RO_00181484) {
                        CalcFootVec(cp, &a, &p->x100, dir);
                        vu0_scale3(cp, cp, (dist - p->xC0) / dist);
                        vu0_add4(&a, &a, cp);
                        a.v.w = 1.0f;
                        vu0_apply(&b, p->inv, &a);
                        flag = 1;
                        ctrl->x100.q = b.q;
                    } else {
                        b.q = ctrl->x100.q;
                        vu0_apply(&a, p->mat, &b);
                        if (f5 < ctrl->x114) {
                            float f4 = ctrl->x114;
                            float f1 = ctrl->xE0.f[3];
                            float lim = f4 * f1 + (f5 - f4) / f1 * 0.5f * f1 * f1;
                            if (vu0_dist3b(&b, *(char **)((char *)(p->obj) + 0x134)) < lim * 1.05f) {
                                if (ctrl->xE0.f[1] < p->xAC * 1.05f || f5 * 1.25f < f4)
                                    flag = 1;
                            }
                        }
                    }
                }
            } else {
                b.q = ctrl->x100.q;
                vu0_apply(&a, p->mat, &b);
            }
        }
        vu0_sub4(cp, &a, &p->x110);
        c.v.y = 0.0f;
        xl = vu0_length3b(cp);
        vu0_scale3(cp, cp, 1.0f / xl);
        dt = vu0_dot3(cp, dir);
        end = ctrl->xF4;
        if (end != 0 || xl < *(float *)((char *)lay + 0x3CC) || dt <= 0.0f || xl < ctrl->x114 * 0.16666666f || !ok) {
            if (ok) {
                ctrl->xF4 = 1;
                end = 1;
            }
            if (p->xC8 == 0)
                stepToPassagePoint(&p->x100, &p->xE0, flag, end, 0, 0, (char *)p);
            else
                stepToPassagePoint(&p->x100, &p->xF0, flag, end, 0, 0, (char *)p);
        } else {
            stepToPassagePoint(&a, dir, flag, 0, 0, 0, (char *)p);
        }
    } else if (arrived == 0) {
        int r = chkAttainExecLayout(lay, p->target, p->obj, p->chr);
        if (*(int *)((char *)lay + 0xE0) == 0)
            setLockPassageWork(lay, 1);
        else if (ctrl->xB4 != ctrl->xF0 && ctrl->xB8 != ctrl->xF0)
            setLockPassageWork(lay, 0);
        if (*(int *)((char *)(p->chr) + 0x750) == ctrl->x20 && isTurnMotion(p) == 0 && r == 1
            && (*(int *)((char *)lay + 0xA8) == 0 || *(int *)((char *)lay + 0xE0) != 0 || __builtin_fabsf(p->x170) < 0.08726646f)) {
            setLockPassageWork(lay, 0);
            _setAttainFlagBaseMoveWork(ctrl, 1);
        } else {
            if (p->x1A0 != 0) {
                Blk *bp = (Blk *)(lay + 0x3E0);
                u.save = *bp;
                *bp = p->x180;
                r = chkAttainExecLayout(lay, &p->x120, p->obj, p->chr);
                *bp = u.save;
            }
            if (!(0.0f < p->xA4)) {
                ctrl->x60.q = p->x120.q;
                ctrl->x70 = p->x130;
                selectTurnStatus((char *)p, 1, r);
            } else if (p->x14C != 0) {
                stepToPassagePoint(&p->x100, &p->x160, 0, 0, 1, r, (char *)p);
            } else {
                stepToPassagePoint(&p->x100, &p->xD0, 0, 0, 1, r, (char *)p);
            }
        }
    } else {
        setLockPassageWork(lay, 0);
        forceSetWayFinish(lay);
    }
}
#undef a
#undef b
#undef c

/* Fills the attain target, its angles in the root frame and the judge-volume flag. */
static void setupAttainRange(FastLegTmp *w)
{
    FVec4 d0, d1, d2, d3, p, q;
    char buf[0x60];
    int idx;
    FastLegCtrl *own;
    float a;

    w->x144 = 0;
    w->x148 = 0;
    w->x14C = 0;
    own = w->ctrl;
    vu0_clear((char *)&w->x150);
    w->x1A0 = 0;
    *(Blk *)((char *)w + 0x180) = *(Blk *)(w->x4 + 0x3E0);
    vu0_apply(d3, (char *)w + 0x20, w->obj + 0x30);
    d3[1] = 0.0f;
    w->x140 = vu0_length3b(d3);
    if (w->target == 0)
        return;
    if (*(void **)&w->x10 != 0) {
        (w->x120).q = (((Vec *)w->target))->q;
        vu0_sub4(d0, (char *)&w->x120, w->x4 + 0x30);
        vu0_sub4(d1, *(void **)&w->x10, w->target);
    } else {
        if (calcAttainPosForAttainRange(w, &idx, p, q, w->target, 0, 0)) {
            w->x14C = 1;
            w->x1A0 = 1;
            *(Blk *)((char *)w + 0x180) = *(Blk *)(w->x4 + 0x3E0);
            (w->x150).q = (*(Vec *)q).q;
            (w->x120).q = (*(Vec *)p).q;
            calcAttainRangeData((char *)w + 0x180, w->x4 + 0x3E0, idx);
        } else {
            (w->x120).q = (((Vec *)w->target))->q;
            (w->x150).q = (*(Vec *)(w->x4 + 0xB0)).q;
            w->x14C = *(int *)(w->x4 + 0xA8);
        }
        vu0_sub4(d0, (char *)&w->x120, *(void **)(w->obj + 0x134));
        (*(Vec *)d1).q = (*(Vec *)d0).q;
    }
    d0[3] = 1.0f;
    d1[3] = 1.0f;
    vu0_normalize3(d0, d0);
    vu0_normalize3(d1, d1);
    vu0_add4(d2, d0, d1);
    d2[3] = 1.0f;
    vu0_normalize3(d2, d2);
    vu0_apply((char *)&w->xE0, (char *)w + 0x20, d2);
    vu0_apply((char *)&w->xD0, (char *)w + 0x20, d0);
    vu0_apply((char *)&w->xF0, (char *)w + 0x20, d1);
    vu0_apply((char *)&w->x100, (char *)w + 0x20, (char *)&w->x120);
    vu0_apply((char *)&w->x110, (char *)w + 0x20, *(void **)(w->obj + 0x134));
    w->xE0.f[1] = 0.0f;
    w->xD0.f[1] = 0.0f;
    w->xF0.f[1] = 0.0f;
    vu0_normalize3((char *)&w->xE0, (char *)&w->xE0);
    vu0_normalize3((char *)&w->xD0, (char *)&w->xD0);
    vu0_normalize3((char *)&w->xF0, (char *)&w->xF0);
    a = iosGetATan2fExact(w->xE0.f[0], w->xE0.f[2]);
    w->x130 = iosGetATan2fExact(w->xD0.f[0], w->xD0.f[2]);
    w->x134 = iosGetATan2fExact(w->xF0.f[0], w->xF0.f[2]);
    w->x138 = a - w->x130;
    w->x13C = vu0_distXZb(&w->x110, &w->x100);
    vu0_apply((char *)&w->x160, (char *)w + 0x20, (char *)&w->x150);
    w->x160.f[1] = 0.0f;
    vu0_normalize3((char *)&w->x160, (char *)&w->x160);
    w->x170 = iosGetATan2fExact(w->x160.f[0], w->x160.f[2]);
    if (own->x38 != 0
        || (own->x24 != 0 && dldElemReread(((unsigned int *)own->x24)) != 0
            && CheckPositionInsideOfJudgeVolumeObject(buf, w->x8, own->x24, &w->x120))) {
        w->x148 = 1;
    }
}

/* One control step towards a passage point: shortcut past walls, turn, stop, jump, slow down. */
static void stepToPassagePoint(Vec *pos, Vec *dir, int flag, int end, int stop, int r, FastLegTmp *w)
{
    Vec local;
    Vec dv;
    Vec d;
    Vec foot;
    Vec e;
    Vec p;
    Vec pd;
    Vec pl;
    Clip hit __attribute__((aligned(16)));
    Clip hit2 __attribute__((aligned(16)));
    Vec t;
    float r0;
    float r1;
    float r2;
    char *lay = w->x4;
    FastLegCtrl *c = w->ctrl;
    float ang0 = iosGetATan2fExact(dir->v.x, dir->v.z);
    int run = 0;
    int fast = 0;
    int done = 0;
    int avoid = 1;
    int jump;
    float k1, k2, dist0, time0, q, dist, ang, time, turn;

    if (c->x80 == *(float *)((char *)(w->chr) + 0x5C4) && c->x40 != 0 && stop != 0 && *(int *)((char *)lay + 0xE0) == 0)
        avoid = w->x14C == 0;
    vu0_sub4(&d, pos, (char *)&w->x110);
    d.v.y = 0.0f;
    dist0 = vu0_length3b(&d);
    time0 = dist0 / c->x114;
    vu0_normalize3(&d, &d);
    k1 = vu0_dot3(&d, dir);
    vu0_add4(&e, &d, dir);
    vu0_normalize3(&e, &e);
    q = dist0 * k1 / vu0_dot3(&e, dir);
    vu0_scale3(&foot, &e, -q);
    local.q = pos->q;
    q = ABS(q);
    if (avoid) {
        float s;
        for (s = 0.2f; s <= 0.8f; s += 0.1f) {
            float len = q * s;
            float tm = len / c->x114;
            if (tm < 1.0f || time0 - tm < 1.0f || dist0 - len < 1.0f)
                continue;
            vu0_scale3(&p, &foot, s);
            vu0_add4(&p, &p, pos);
            vu0_apply(&pl, (char *)w + 0x60, &p);
            if (ClipCollisionDirectCallBack(&hit, *(char **)((char *)(w->obj) + 0x134), &pl, gcGlobalVar.x238, 0, 0, 0, isNotJumpWall, 0))
                continue;
            vu0_sub4(&pd, &p, (char *)&w->x110);
            pd.v.y = 0.0f;
            vu0_normalize3(&pd, &pd);
            if (calcTurnTime2(iosGetATan2fExact(pd.v.x, pd.v.z) - ang0, w) < tm) {
                local.q = p.q;
                local.v.w = 1.0f;
                break;
            }
        }
    }
    vu0_sub4(&dv, &local, (char *)&w->x110);
    dv.v.y = 0.0f;
    dist = vu0_length3b(&dv);
    vu0_normalize3(&dv, &dv);
    ang = iosGetATan2fExact(dv.v.x, dv.v.z);
    if (c->x48 != 0)
        ang = adjustCurveAngleForCollision(w, ang, 1.5707962f, 2.0f);
    vu0_apply((char *)&c->x60, (char *)w + 0x60, &local);
    time = dist / c->x114;
    c->x70 = ang;
    if (calcTurnTime2(ang, w) <= time) {
        if (c->x74 == w->xA4) {
            if (!(ABS(ang) <= c->x78 * 0.5f) || !(ABS(ang) <= time * c->x78))
                fast = 1;
        } else if (w->xA4 <= ABS(ang)) {
            if (c->x80 == *(float *)((char *)(w->chr) + 0x5C4) || c->x44 != 0)
                fast = 1;
        }
        if (ABS(ang) <= w->xA4 * 0.5f * time)
            run = 1;
    } else if (!(time < chkTime2Int * 10.0f) || !(ABS(ang) <= w->xA4 * time)) {
        if (c->x80 == *(float *)((char *)(w->chr) + 0x5C4) || (c->x44 != 0 && 1.0471975f <= ABS(ang)))
            fast = 1;
    }
    if (fast && c->x80 != *(float *)((char *)(w->chr) + 0x5C4) && canDash(w, stop) != 0 && c->x44 == 0) {
        fast = 0;
        run = 0;
    }
    if (c->x50 < w->xAC)
        run = 0;
    if (stop != 0) {
        if (*(int *)((char *)lay + 0xE0) == 0) {
            int key, m, a;
            r0 = 0.0f;
            r1 = 0.0f;
            key = ScriptCtrlDef_SCRStop->status;
            if (c->x80 == *(float *)((char *)(w->chr) + 0x5C4) && c->x40 != 0 && w->x14C != 0) {
                if (c->x4C < ang0)
                    key = ScriptCtrlDef_SCRStopR->status;
                else if (ang0 < -c->x4C)
                    key = ScriptCtrlDef_SCRStopL->status;
            }
            m = analyzeMotionPropertyFromKey2(w, key, &r0, &r1, 0);
            if (m != 0) {
                estimateAttainPos2(w, &hit.v, r1);
                a = chkAttainExecOffsetRadius(lay, &hit.v, w->obj, w->chr, r0 * 0.75f);
                if (a == 1 || a == 5)
                    done = 1;
                if (done) {
                    c->xF0 = m;
                    if (ScriptCtrlDef_SCRStop->status != key) {
                        c->x110 = RO_00181488;
                        setLockPassageWork(lay, 1);
                    }
                    CharaCtrlSetScriptCtrlStatus(w->x8, key);
                } else if (c->xF0 == m) {
                    done = 1;
                }
            } else if (*(int *)((char *)(((char *)w->x1C)) + 0) == m) {
                done = 1;
            }
        } else if (*(int *)((char *)lay + 0xE0) == 1) {
            if (c->x80 == *(float *)((char *)(w->chr) + 0x5C4) && c->x40 != 0) {
                if (c->x4C < ang)
                    setStatus(w, ScriptCtrlDef_SCRStopR);
                else if (ang < -c->x4C)
                    setStatus(w, ScriptCtrlDef_SCRStopL);
            }
        }
    }
    jump = 0;
    if (c->xC0 == 0.0f) {
        if (ClipCollisionDirect(&hit, *(char **)((char *)(w->obj) + 0x134), &w->x120, gcGlobalVar.x238)) {
            jump = 1;
            if ((nico_GetGeometryPointerAttr(&hit) & 0x7C000000) != 0x34000000)
                jump = 0;
        }
        if (!jump && stop != 0 && ClipCollisionDirect(&hit, *(char **)((char *)(w->obj) + 0x134), w->target, gcGlobalVar.x238)
            && (nico_GetGeometryPointerAttr(&hit) & 0x7C000000) == 0x34000000)
            jump = 1;
    } else if (ClipCollisionDirect(&hit, *(char **)((char *)(w->obj) + 0x134), w->target, gcGlobalVar.x238)) {
        EE_LONG at = nico_GetGeometryPointerAttr(&hit) & 0x7C000000;
        if (at == 0x34000000 && xzlen(&hit.hit.at, *(char **)((char *)(w->obj) + 0x134)) <= c->xC0) {
            vu0_sub4(&t, w->target, &hit.hit.at);
            t.v.y = 0.0f;
            vu0_normalize3(&t, &t);
            vu0_scale3(&t, &t, 0.05f);
            vu0_add3(&t, &t, &hit.hit.at);
            t.v.w = 1.0f;
            if (ClipCollisionDirectCallBackDoubleSide(&hit2, &t, w->target, gcGlobalVar.x238, 1, 0, 0, 0, 0, 0)) {
                jump = 1;
                if ((nico_GetGeometryPointerAttr(&hit2) & 0x7C000000) != at)
                    jump = 0;
            }
        }
    }
    if (jump) {
        c->x120.q = GetGeometryPointerSurfacePlane(&hit)->q;
        c->x120.f[1] = 0.0f;
        vu0_normalize3((char *)&c->x120, (char *)&c->x120);
        vu0_scale3((char *)&c->x120, (char *)&c->x120, -1.0f);
        vu0_apply(&hit2.v, (char *)w + 0x20, (char *)&c->x120);
        if (!(ABS(iosGetATan2fExact(hit2.v.v.x, hit2.v.v.z)) < 1.3962634f))
            setStatus(w, ScriptCtrlDef_SCRStop);
        else
            setStatus(w, ScriptCtrlDef_SCRJump);
    } else {
        r2 = 0.0f;
        if (analyzeMotionPropertyFromKey2(w, ScriptCtrlDef_SCRStop->status, &r2, 0, 0) != 0) {
            switch (chkRunCollision(w, stop, r2 * 1.3f, c->xD0)) {
            case 1:
                done = 1;
                setStatus(w, ScriptCtrlDef_SCRStop);
                break;
            case 2:
            case 3:
                if (chkRunCollision(w, stop, r2 * 0.5f, c->xD0) != 0) {
                    done = 1;
                    setStatus(w, ScriptCtrlDef_SCRStop);
                }
                break;
            }
        } else if (chkRunCollision(w, stop, c->xD4 * c->x114, c->xD8) != 0) {
            run = 0;
        }
    }
    if (!done) {
        turn = calcTurnTime2(ang, w);
        if (w->x148 == 0 && *(int *)((char *)(w->chr) + 0x750) == c->x94) {
            setGoStatus((FastLegTmp *)w, stop);
        } else if (flag != 0 || run == 0) {
            char *chr = w->chr;
            float ratio = 1.0f;
            float acc = (*(float *)((char *)chr + 0x5C8) - *(float *)((char *)chr + 0x5C4)) / *(float *)((char *)chr + 0x5D0);
            if (c->x80 == *(float *)((char *)chr + 0x5C4) && *(float *)((char *)chr + 0x5DC) < w->xAC
                && w->xAC - *(float *)((char *)chr + 0x5DC) <= -(acc * w->xA0) && canDash(w, stop) != 0) {
                ratio = calcDownSpeedRatio(w->xAC - *(float *)((char *)(w->chr) + 0x5DC), acc, w->xA0);
            } else if (c->x7C < *(float *)((char *)(((char *)w->x1C)) + 0x1C) + acc * w->xA0) {
                if (c->x7C != *(float *)((char *)(w->chr) + 0x5C8)) {
                    float dif = *(float *)((char *)(w->chr) + 0x5DC) - *(float *)((char *)(((char *)w->x1C)) + 0x1C);
                    float qq = dif / acc;
                    if (dif < 0.0f && qq + 0.25f < turn) {
                        ratio = dif / restTime(w) / acc;
                        if (ratio < 1.0f)
                            ratio = 1.0f;
                    }
                } else if (*(float *)((char *)(w->chr) + 0x5C8) < w->xAC && w->xAC - *(float *)((char *)(w->chr) + 0x5C8) <= -(acc * w->xA0)) {
                    ratio = calcDownSpeedRatio(w->xAC - *(float *)((char *)(w->chr) + 0x5C8), acc, w->xA0);
                } else {
                    ratio = 0.0f;
                }
            }
            if (0.0f < ratio) {
                *(float *)((char *)(w->chr) + 0x5E4) = ratio;
                setStatus(w, ScriptCtrlDef_SCRSlowDown);
            }
        } else if (end == 0 && c->x50 >= w->xAC) {
            if (c->x80 != *(float *)((char *)(w->chr) + 0x5C4)) {
                float acc = (*(float *)((char *)(w->chr) + 0x5C4) - *(float *)((char *)(w->chr) + 0x5C8)) / *(float *)((char *)(w->chr) + 0x5CC);
                float dif = *(float *)((char *)(w->chr) + 0x5D8) - *(float *)((char *)(((char *)w->x1C)) + 0x1C);
                float qq = dif / acc;
                if (0.0f < dif && qq + 2.0f < time - turn) {
                    float ratio = dif / restTime(w) / acc;
                    if (1.0f < ratio)
                        *(float *)((char *)(w->chr) + 0x5E4) = ratio;
                }
            }
            setGoStatus((FastLegTmp *)w, stop);
            {
                float cur = c->xE0.f[3];
                if (cur != RO_0018148C)
                    c->xE0.f[3] = cur + *(float *)((char *)(w->chr) + 0x5D0) * gcGlobalVar.x190;
            }
        }
    } else {
        fast = 0;
    }
    {
        float a = ang;
        float rot;
        if (*(int *)((char *)lay + 0xE0) == 0 && r == 1 && w->x14C != 0)
            a = ang0;
        if (c->xBC == *(int *)((char *)(((char *)w->x1C)) + 0)) {
            vu0_apply(&hit.v, (char *)w + 0x20, (char *)&c->x120);
            a = iosGetATan2fExact(hit.v.v.x, hit.v.v.z);
        }
        rot = calcProgRotRatioForMove2(w, a);
        if (rot != 0.0f) {
            if (*(int *)((char *)(w->chr) + 0x750) == c->x94 && w->x144 != 0)
                rot = -rot;
            if (0.052359875f < a) {
                setStatus(w, ScriptCtrlDef_SCRGoR);
                SCRCharaTurnDirectInput(w->x8, rot);
                if (fast)
                    setStatus(w, ScriptCtrlDef_SCRFastR);
            } else if (a < -0.052359875f) {
                setStatus(w, ScriptCtrlDef_SCRGoL);
                SCRCharaTurnDirectInput(w->x8, -rot);
                if (fast)
                    setStatus(w, ScriptCtrlDef_SCRFastL);
            }
        }
    }
}

static inline int isTurnMotInline(FastLegTmp *w)
{
    FastLegCtrl *q = w->ctrl;
    int m = *w->x1C;
    if (q->xA0 == m || q->xA4 == m || q->xAC == m || q->xB0 == m
        || q->xB4 == m || q->xB8 == m)
        return 1;
    return 0;
}
/* Picks a turn status while standing, or updates the ratio of the current turn. */
static void selectTurnStatus(FastLegTmp *w, int flag, int mode)
{
    FVec4 d;
    FVec4 d2;
    FastLegCtrl *p;
    char *lay;
    int *cp;
    int ok;
    int in;
    int r;
    register float len REGPIN("$f23");
    register float ratio REGPIN("$f24");
    register float sel REGPIN("$f0");
    float ang, dang, lim;

    p = w->ctrl;
    lay = w->x4;
    vu0_sub4(d, (char *)&p->x60, *(void **)(w->obj + 0x134));
    d[3] = 1.0f;
    vu0_apply(d, (char *)w + 0x20, d);
    d[1] = 0.0f;
    len = vu0_length3b(d);
    vu0_normalize3(d, d);
    if (flag != 0 && w->x14C != 0 && mode == 1)
        ang = w->x170;
    else
        ang = iosGetATan2fExact(d[0], d[2]);
    if (p->x48 != 0)
        ang = adjustCurveAngleForCollision(w, ang, 1.5707962f, 2.0f);
    dang = (ang - p->x70) / *(float *)((char *)&gcGlobalVar + 0x190);
    dang *= w->xA0;

    if (p->x84 > p->x50)
        sel = p->xC8;
    else
        sel = p->xC4;
    ratio = len / (sel / w->xB0);

    ASM_BARRIER("" ::: "memory");
    p->x70 = ang;
    in = isTurnMotInline(w);
    cp = w->x1C;
    if (in == 0) {
        lim = 0.0523598716f;
        if (w->x148 != 0 && w->x144 != 0) {
            CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRBack->status);
            return;
        }
        if (flag == 0)
            lim = p->x78 * 0.5f;
        if (canDash(w, flag))
            sel = p->xE0.f[0];
        else
            sel = *(float *)&p->xDC;
        r = chkRunCollision(w, flag, sel * 1.3f, p->xD0);
        ok = r == 0;
        if (__builtin_fabsf(ang) / p->x78 < ratio && (flag == 0 || *(float *)(lay + 0x3F4) < len)
            && *(int *)(w->chr + 0x750) == p->x20 && ok) {
            setGoStatus((FastLegTmp *)w, flag);
            return;
        }
        if (p->x3C == 0) {
            if (p->x9C < ang) {
                p->x110 = RO_00181490;
                CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRFastR->status);
                return;
            }
            if (ang < -p->x9C) {
                p->x110 = RO_00181490;
                CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRFastL->status);
                return;
            }
        }
        if (*(int *)(w->chr + 0x750) == p->x20 && lim < ang && ang < *(float *)&p->xA8) {
            p->x110 = RO_00181490;
            CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRStopR->status);
            return;
        }
        if (*(int *)(w->chr + 0x750) == p->x20 && ang < -lim && -*(float *)&p->xA8 < ang) {
            p->x110 = RO_00181490;
            CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRStopL->status);
            return;
        }
        if (lim < ang && -lim <= ang + dang) {
            CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRGoR->status);
            return;
        }
        if (ang < -lim && ang + dang <= lim) {
            CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRGoL->status);
            return;
        }
        if (flag != 0) {
            if (*(int *)(lay + 0xE0) == 0 && mode == 1) {
                CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRStop->status);
                return;
            }
            setStopCommandStatus((FastLegTmp *)w, mode, ang);
            return;
        }
        if (*(int *)(w->chr + 0x750) == p->x20
            || *(int *)(w->chr + 0x750) == p->x98)
            setGoStatus((FastLegTmp *)w, 0);
    } else {
        if (p->x110 == RO_00181490) {
            if (p->xF0 == *cp) {
                register char *v REGPIN("$2") = lay + 0xB0;
                register void *dst REGPIN("$3") = d2;

                /* Set up both vectors before recomputing the matrix address. */
                ASM_BARRIER("" : "+r"(w) : "r"(v), "r"(dst));
                vu0_apply(dst, (char *)w + 0x20, v);
                d2[1] = 0.0f;
                vu0_normalize3(d2, d2);
                ang = iosGetATan2fExact(d2[0], d2[2]);
            }
            p->x110 = calcNextMotRatio(w->x8, ((void *)w->x1C), ang, w->xB4);
        }
        SCRSetCharaRootTurnScaleRatio(w->x8, p->x110);
    }
}

/* Sets the script status for a stop command from chkAttainExecLayout. */
static void setStopCommandStatus(FastLegTmp *c, int command, float angle)
{
    switch (command) {
    case 3:
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRStop->status);
        return;
    case 0:
        if (!(1.5707962f < __builtin_fabsf(angle))) {
            setGoStatus(c, 1);
            return;
        }
        if (!(0 <= angle)) {
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRGoL->status);
            return;
        }
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRGoR->status);
        return;
    case 2:
        setGoStatus(c, 1);
        return;
    case 5:
        if (0 <= angle) {
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRGoR->status);
            return;
        }
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRGoL->status);
        break;
    case 1:
    case 4:
        break;
    }
}

static inline int canDashInline(FastLegTmp *c, int check)
{
    FastLegCtrl *p = c->ctrl;
    int r;

    if (p->x34 == 0) {
        r = 0;
    } else if (c->xC4 != 0 && p->x78 * 0.5f < ABS(c->x130)) {
        r = 0;
    } else if (c->xC8 != 0 && c->x13C / p->xC4 < 1.0f && p->x78 * 0.5f < ABS(c->x134)) {
        r = 0;
    } else {
        r = 1;
        if (check != 0 && p->x30 != 0 && !(c->x13C / p->xC4 > ABS(c->x130) / p->x78))
            r = 0;
    }
    return r;
}
/* Accelerate, dash if allowed, or back. */
static void setGoStatus(FastLegTmp *c, int check)
{
    FastLegCtrl *p = c->ctrl;

    if (c->x148 == 0) {
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRAccel->status);
        if (canDashInline(c, check)) {
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRDash->status);
        } else if (p->x50 < c->xAC) {
            *(int *)(c->chr + 0x5E4) = 0;
        }
    } else {
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRBack->status);
    }
}

/* all-ones compared as a float: no motion ratio yet */
static const int RO_001814B8 = -1;
#define RO_F (*(float *)&RO_001814B8)

/* Stops towards target, turning left or right when it is more than thr radians off. */
int sendStopKeyFastLegCtrlWork(int obj, FastLegCtrl *w0, char *target, float thr)
{
    register char *w REGPIN("$18") = w0;
    FVec4 v;
    FVec4 m[4];
    ObjCharacter *cc;
    float ang;
    char *cr;

    cc = GetCharacterClass(PS2_IMPLICIT(obj));
    cr = (char *)cc + 0x1C0;
    if (*(int *)(w + 4) != 0)
        return 0;
    vu0_sub4(v, target, (char *)cc->worldPos);
    vu0_normalize3(v, v);
    v[3] = 1.0f;
    quatToMatrixPinned(m[0], (float *)(cc->motionQuat));
    { register float *p3 REGPIN("$3") = m[3]; 
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(p3);
        vu0_store(EE_ADDR(o0, 0x0), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)
" : : "r"(p3));
#endif
 }
    { register float *mm REGPIN("$2") = m[0]; ASM_BARRIER("" : "+r"(mm)); vu0_invert(mm, mm); vu0_apply(v, mm, v); }
    ang = iosGetATan2fExact(v[0], v[2]);
    if (cc->controlMode == *(int *)(w + 0x20)) {
        if (*(float *)(w + 0x110) == RO_F)
            *(float *)(w + 0x110) = calcNextMotRatio((void *)obj, cr, ang, *(float *)((char *)cc + 0x574));
        return 1;
    }
    CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRStop->status);
    {
        register int a REGPIN("$4");
        register ScriptCtrlDef *s REGPIN("$2");

        if (thr < ang) {
            a = obj;
            s = ScriptCtrlDef_SCRStopR;
        } else if (ang < -thr) {
            a = obj;
            s = ScriptCtrlDef_SCRStopL;
        } else
            return 0;
        CharaCtrlSetScriptCtrlStatus((void *)a, s->status);
    }
    *(float *)(w + 0x110) = RO_F;
    ASM_BARRIER_VOLATILE("");
    return 0;
}

void setDashFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x34)) = arg1;
}

void setFinalAttainWalkFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x30)) = arg1;
}

void setAllowMaxSpeedFastLegCtrlWork(void *arg0, float fparg0)
{
    if ((*(float *)((char *)(arg0) + 0x7C)) < fparg0) {
        (*(float *)((char *)(arg0) + 0x50)) = fparg0;
    }
}

void setBackFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x38)) = arg1;
}

void setNotFastTurnFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3C)) = arg1;
}

void setRunStopTurnFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x40)) = arg1;
}

void setWalkStopTurnFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x44)) = arg1;
}

void setCurveCollisionFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x48)) = arg1;
}

float getChkColWidth(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0xCC));
}

/* Takes degrees. */
void setRunStopTurnAngleFastLegCtrlWork(FastLegCtrl *p, float f)
{
    p->x4C = f * 0.0174532925f;
}

/* all-ones, stored as the float "unset" value; an int so .rodata keeps 4-byte alignment */
static const int RO_001814BC = PS2_MAX_BITS;

/* Resets the work to its defaults. */
static void initFastLegCtrlWork(int a, FastLegTmp *p)
{
    _resetBaseMoveWork(a, p);
    *(float *)((char *)p + 0x50) = *(const float *)&RO_001814BC;
    *(int *)((char *)p + 0x114) = 0;
    *(int *)((char *)p + 0x34) = 0;
    *(int *)((char *)p + 0x30) = 1;
    *(int *)((char *)p + 0x38) = 0;
    *(int *)((char *)p + 0x3C) = 0;
    *(int *)((char *)p + 0x40) = 0;
    *(int *)((char *)p + 0x44) = 1;
    *(int *)((char *)p + 0xF0) = 0;
    *(int *)((char *)p + 0x48) = 1;
    *(float *)((char *)p + 0x4C) = 3.14159251f;
    p->x110.f[0] = 1.0f;
    vu0_clear((char *)&p->x120);
    resetAttainTarget(p);
}

/* Restarts the attain state from the current target. */
static void resetAttainTarget(FastLegTmp *p)
{
    *(s128 *)((char *)p + 0x60) = *(s128 *)((char *)p + 0x10);
    *(float *)((char *)p + 0x70) = RO_001814C0;
    *(int *)((char *)p + 0xE4) = 0;
    p->xE0.f[2] = RO_001814C4;
    p->xE0.f[3] = RO_001814C0;
    *(int *)((char *)p + 0xF4) = 0;
    p->x100.q = fltMaxVector;
}

/* Whether the current motion is one of the six turn motions. */
static int isTurnMotion(FastLegTmp *o)
{
    FastLegCtrl *s = o->ctrl;

    if (s->xA0 == *o->x1C || s->xA4 == *o->x1C || s->xAC == *o->x1C || s->xB0 == *o->x1C
        || s->xB4 == *o->x1C || s->xB8 == *o->x1C)
        return 1;
    return 0;
}

/* Where the current step ends up if the turn continues. */
static void predictTurnedPos(Vec *out, FastLegTmp *p)
{
    Vec m[4];
    Vec step;
    float t = 0.0f;
    float vel = p->x138;
    FastLegCtrl *s = p->ctrl;
    float n = __builtin_fabsf(vel) / s->x74;
    float dt = chkTime2Int;

    if (0.0f <= vel)
        iosRotMatrixY(m[0].f, -s->x74 * dt);
    else
        iosRotMatrixY(m[0].f, s->x74 * dt);
    out->q = ZeroVector;
    step.q = p->xE0.q;
    vu0_scale3(step.f, step.f, s->x114);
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

/* Whether the angles to the target still allow dashing. */
static int canDash(FastLegTmp *p, int flag)
{
    FastLegCtrl *c = p->ctrl;

    if (c->x34 != 0) {
        if (p->xC4 != 0 && c->x78 * 0.5f < ABS(p->x130))
            return 0;
        if (p->xC8 != 0 && p->x13C / c->xC4 < 1.0f
            && c->x78 * 0.5f < ABS(p->x134))
            return 0;
        if (flag == 0)
            return 1;
        if (c->x30 == 0)
            return 1;
        if (p->x13C / c->xC4 > ABS(p->x130) / c->x78)
            return 1;
    }
    return 0;
}

/* Collision estimate, only while in one of the two run motions. */
static int chkRunCollision(FastLegTmp *p, int arg, float a, float b)
{
    int id = *(int *)(p->chr + 0x750);
    FastLegCtrl *c = p->ctrl;

    if (id != c->x8C && id != c->x90)
        return 0;
    return chkEstimatCollisionCore(p, arg, &p->x120, a, b, c->xCC);
}

/* Clip filter: skip surfaces of the jumpable attribute. */
static int isNotJumpWall(void *collision)
{
    return (*GetCollisionDBAttributeAdr(collision) & 0x7C000000) != 0x34000000;
}
