#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/slow_leg_ctrl.h"

extern int *DldSysUndefSymbol;
extern void analyzeMotionProperty(int, int, void *, void *, void *, float, float);
extern void _setStopCtrlModeBaseMoveWork(char *, int);
static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}
#define R(o) ((int)dldResolve((unsigned int *)((char *)s + (o))))
typedef union { float f; unsigned int u; } U;
#define F(o) (((U *)((char *)w + (o)))->f)
/* Per-frame update of the slow-leg move controller: builds a base-move work block on the stack, turns the character
   quaternion into a matrix and its inverse, steers by direct input, then either keeps the passage target, clears it
   (no target), or checks whether the layout target is reached; when not reached it re-checks from the work position
   with the layout block temporarily swapped, picks the motion with slowLegSelectMode and applies scale. The matrix
   pointer is pinned to v1 so the quaternion pointer takes v0 like the Original. The x1C4 store goes through a union
   with long so it aliases the layout block's ld/sd copy and stays before the restore. */
extern s128 fltMaxVector;
extern void _initBaseMoveTmpWork(void *, SlowLegTmp *, SlowLegCtrl *, Lay *);
extern void iosInverseMatrix(void *, void *);
extern void SCRCharaTurnDirectInput(void *, float);
extern int _compPassagePos(SlowLegTmp *);
static int slowLegSelectMode(SlowLegTmp *, int, int);
extern int setLockPassageWork(Lay *, int);
extern int chkAttainExecLayout(Lay *, s128 *, int, char *);
extern void _setAttainFlagBaseMoveWork(SlowLegCtrl *, int);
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
typedef float Vec4[4] __attribute__((aligned(16)));
typedef int u128 __attribute__((mode(TI)));
typedef struct {
    int x[8];
} __attribute__((aligned(8))) Blk_slowLegCalcDirections;
typedef union {
    u128 q;
    int i[4];
} Q4;
extern char *ScriptCtrlDef_SCRStop;
extern char gcGlobalVar[];
extern int calcAttainPosForAttainRange(char *, int *, float *, float *, void *, int, int);
extern void calcAttainRangeData(void *, void *, int);
extern float iosGetATan2fExact(float, float);
extern void analyzeMotionPropertyFromKey2(char *, int, void *, void *, void *);
extern ObjLayout *GetLayoutClass(int);
extern void GetMotionNodeQuaternionPos(float *, float *, int, int, int);
extern int moveCtrlClipCollisionDirect(float *, float *, void *, int, int);
extern void CharaCtrlSetScriptCtrlStatus(int, int);
extern float calcProgRotRatioForMove2(void *, float);
extern char *ScriptCtrlDef_SCRGoL;
extern char *ScriptCtrlDef_SCRGoR;
/* Root scale ratio update: clamps o->r (0x160) toward the chara's current ratio by a per-frame step, limits it to [p->f58, p->f38], eases it with getValueInterp and, when shrinking, limits it by the two analyzeMotionProperty2 speeds, then hands it to SCRSetRootScaleRatio / SCRSetCharaRootTurnScaleRatio. The analyzeMotionProperty2 prototype lists its float arguments before the pointers so gcc sets them up in the Original order. Mot's elem shares a union with a float so its load stays after the v[1] store, as in the Original. */
typedef struct { char pad0[0x360]; char b360; char pad361[2]; char b363; char pad364[0x20C]; float f570; char pad574[0x1DC]; int i750; }
Chara;
typedef struct { union { char *elem; float f0; } u; int pad4; float f8; float fC; } Mot;
typedef struct { char pad0[0x38]; float f38; char pad3C[0x1C]; float f58; float f5C; float f60; char pad64[8]; int i6C; char pad70[4]; float f74; float f78; char pad7C[0x1C]; int i98; } Prm;
typedef struct { char pad0[8]; int h; char padC[8]; Chara *c; char pad18[4]; Mot *m; char pad20[0xAC]; Prm *p; char padD0[0x74]; float f144; float f148; char pad14C[0x14]; float r; } Obj;
typedef struct { char pad0[0x190]; float f190; } GV;
extern void analyzeMotionProperty2(int, char *, float, float, float, float *, float *, float *);
#ifdef TARGET_PC
#define analyzeMotionProperty2(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((void (*)(int, int, int, int, int, float, float, float))analyzeMotionProperty2)(a0, a1, a5, a6, a7, a2, a3, a4)
#endif
extern float getValueInterp(float, float, float, float);
extern void SCRSetRootScaleRatio(int, float);
extern void SCRSetCharaRootTurnScaleRatio(int, float);
extern float fabsf(float);
typedef struct { int pad0; int status; } ScriptCtrlDef;
extern ScriptCtrlDef *ScriptCtrlDef_SCRAccel;
extern ScriptCtrlDef *ScriptCtrlDef_SCRDash;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStopL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStopR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRFastL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRFastR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRBack;
extern ScriptCtrlDef *ScriptCtrlDef_SCRTransL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRTransR;
extern float adjustAnglePI(float);
extern int _resetBaseMoveWork(int a, char *p);
extern ObjCharacter *GetCharacterClass(int);
typedef unsigned int u_long128 __attribute__((mode(TI)));
typedef union {
    u_long128 q;
    float f[4];
} Vec4_slowLegSetTarget;
extern float calcAngleTime(float, float, float, float);
extern void PredictMotionGeometryPotentialWithScaleElem(void *, float *, int, int, float, float);

static void slowLegCalcDirections(SlowLegTmp *w);
static void slowLegPredictRootScale(SlowLegTmp *o, float *r, float f);
static float slowLegGetTurnTime(SlowLegTmp *a, float x);
static void slowLegUpdateTurn(SlowLegTmp *c, int mode, float ang);
static void slowLegUpdateRootScale(Obj *o);
static void slowLegSetControl(SlowLegTmp *c, int mode);
static void slowLegInitWork(int obj, SlowLegCtrl *w);
static void slowLegClearStop(SlowLegCtrl *p);
static void slowLegSetTarget(SlowLegTmp *p, u_long128 *target);

void createSlowLegCtrlWork(int mot, SlowLegCtrl *w, unsigned int *h)
{
    unsigned int v;
    int off;
    int *t;
    char *s;

    v = *h;
    off = v & 0x3FFFF;
    t = off != 0 ? *(int **)((char *)h - off) : 0;
    s = (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] : 0;
    ((void (*)(int, char *, int *))slowLegInitWork)(mot, w, t);
    analyzeMotionProperty(mot, R(8), &w->x44, &w->x48, 0, 1.0f, 0.0f);
    if (R(0x10) != 0) {
        analyzeMotionProperty(mot, R(0x10), &w->x50, &w->x54, 0, 1.0f, 0.0f);
    } else {
        *(int *)&w->x50 = 0;
        *(int *)&w->x54 = 0;
    }
    F(0x4C) = *(float *)(s + 0) * 0.0174532924f;
    F(0x58) = *(float *)(s + 0x18);
    F(0x38) = 1.0f;
    F(0x5C) = *(float *)(s + 0x1C);
    F(0x60) = *(float *)(s + 0x20);
    analyzeMotionProperty(mot, R(4), 0, 0, &w->x88, 1.0f, 0.0f);
    F(0x88) = __builtin_fabsf(F(0x88));
    _setStopCtrlModeBaseMoveWork(w, R(0x24));
    w->x64 = R(0x2C);
    w->x6C = R(0x28);
    w->x70 = R(0x34);
    if (R(0xC) != 0) {
        w->x7C = 1;
        analyzeMotionProperty(mot, R(0xC), &w->x80, 0, &w->x84, 1.0f, 0.0f);
        F(0x80) = __builtin_fabsf(F(0x80));
        F(0x84) = __builtin_fabsf(F(0x84));
    } else {
        w->x7C = 0;
        F(0x80) = 0.0f;
        F(0x84) = 0.0f;
    }
    if (R(0x14) != 0) {
        analyzeMotionProperty(mot, R(0x14), &w->x8C, 0, &w->x90, 1.0f, 0.0f);
        F(0x90) = __builtin_fabsf(F(0x90));
    } else {
        *(int *)&w->x8C = 0;
        F(0x90) = 0.0f;
    }
    if (R(0x30) != 0) {
        analyzeMotionProperty(mot, R(0x30), &w->x68, 0, 0, 1.0f, 0.0f);
    } else {
        w->x68 = 0;
    }
    F(0xA0) = *(float *)(s + 0x3C);
    {
        unsigned int *hh = (unsigned int *)(s + 0x38);
        unsigned int vv = *hh;
        int oo = vv & 0x3FFFF;
        t = oo != 0 ? *(int **)((char *)hh - oo) : 0;
        *(int *)&w->xA4 = (t != 0 && t != DldSysUndefSymbol) ? (int)((char *)t[4] + ((vv >> 18) & 0xFFF) * ((int *)t[2])[3]) : 0;
    }
}

void updateSlowLegCtrlWork(void *th, SlowLegCtrl *ctrl, Lay *lay, int arg3)
{
    SlowLegTmp w;
    SlowLegTmp *p = &w;
    SlowLegTmp *b = &w;
    Blk save;
    int r;

    _initBaseMoveTmpWork(th, p, ctrl, lay);
    p->x1D8 = arg3;
    p->owner = ctrl;
    {
        register float *m REGPIN("$3") = w.mat[0];
        quatToMatrix(m, (float *)(w.chr + 0x470));
        m += 12;
        vu0_clear(m);
    }
    vu0_invert(b->mat[0], b->mat[0]);
    iosInverseMatrix(b->inv, b->mat);
    ((void (*)(SlowLegTmp *))slowLegCalcDirections)(p);
    SCRCharaTurnDirectInput(th, 0.0f);
    if (_compPassagePos(p) != 0) {
        ctrl->x10 = *b->target;
        ((void (*)(SlowLegCtrl *))slowLegClearStop)(ctrl);
    }
    if (ctrl->x4 == 0) {
        ctrl->x10 = fltMaxVector;
        ((void (*)(SlowLegCtrl *))slowLegClearStop)(ctrl);
        p->x160 = ctrl->x40;
        ctrl->x40 = 1.0f;
    } else if (b->target != 0) {
        if (b->x10 != 0) {
            ((void (*)(SlowLegTmp *, s128 *, int))slowLegSetTarget)(p, &p->pos, 0);
            {
                int m = slowLegSelectMode(p, 0, 0);
                if (0.0f < b->a4)
                    ((void (*)(SlowLegTmp *, int, float))slowLegUpdateTurn)(p, m, p->x158);
                ((void (*)(SlowLegTmp *, int))slowLegSetControl)(p, m);
            }
        } else {
            Blk *bp;
            ((void (*)(SlowLegTmp *, s128 *, int))slowLegSetTarget)(p, &p->pos, 0);
            setLockPassageWork(lay, 1);
            bp = &lay->blk;
            r = chkAttainExecLayout(lay, b->target, b->x18, b->chr);
            if (*(int *)(b->chr + 0x750) == ctrl->x20 && b->a4 == 0.0f && r == 1
                && (lay->xA8 == 0 || lay->xE0 != 0 || __builtin_fabsf(p->x15C) < lay->xE4)) {
                setLockPassageWork(lay, 0);
                _setAttainFlagBaseMoveWork(ctrl, 1);
            } else {
                if (p->x1C0 != 0) {
                    save = *bp;
                    *bp = p->blk;
                    r = chkAttainExecLayout(lay, &p->pos, b->x18, b->chr);
                    ((union { float f; EE_LONG l; } *)&p->x1C4)->f = *(float *)((char *)bp + 0x14);
                    *bp = save;
                } else {
                    p->x1C4 = *(float *)((char *)bp + 0x14);
                }
                {
                    int m = slowLegSelectMode(p, 1, r);
                    ((void (*)(SlowLegTmp *, int))slowLegSetControl)(p, m);
                    if (0.0f < b->a4)
                        ((void (*)(SlowLegTmp *, int, float))slowLegUpdateTurn)(p, m, p->x158);
                }
            }
        }
    } else {
        p->x160 = 1.0f;
    }
    ((void (*)(SlowLegTmp *))slowLegUpdateRootScale)(p);
}

static void slowLegCalcDirections(SlowLegTmp *w)
{
    Vec4 d0, d1, d2, d3, p, q, e, pos, rot, end;
    int idx;
    SlowLegCtrl *own;
    char *m;

    w->x164 = 0;
    own = w->owner;
    vu0_clear(w->x170);
    w->x1C0 = 0;
    *(Blk_slowLegCalcDirections *)((char *)w + 0x1A0) = *(Blk_slowLegCalcDirections *)(w->x4 + 0x3E0);
    if (((void *)w->target) == 0)
        return;
    if (*(void **)&w->x10 != 0) {
        (*(Q4 *)&w->pos).q = (*((Q4 *)w->target)).q;
        vu0_sub4(d0, (char *)&w->pos, w->x4 + 0x30);
        vu0_sub4(d1, *(void **)&w->x10, (char *)&w->pos);
    } else {
        if (calcAttainPosForAttainRange(w, &idx, p, q, ((void *)w->target), own->x3C, 1)) {
            w->x164 = 1;
            w->x1C0 = 1;
            (*(Q4 *)(w->x170)).q = (*(Q4 *)q).q;
            (*(Q4 *)&w->pos).q = (*(Q4 *)p).q;
            calcAttainRangeData((char *)w + 0x1A0, w->x4 + 0x3E0, idx);
        } else {
            (*(Q4 *)&w->pos).q = (*((Q4 *)w->target)).q;
            w->x164 = *(int *)(w->x4 + 0xA8);
            (*(Q4 *)(w->x170)).q = (*(Q4 *)(w->x4 + 0xB0)).q;
        }
        vu0_sub4(d0, (char *)&w->pos, *(void **)(*(char **)&w->x18 + 0x134));
        (*(Q4 *)d1).q = (*(Q4 *)d0).q;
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
    vu0_apply(w->x100, (char *)w + 0x20, (char *)&w->pos);
    vu0_apply(w->x110, (char *)w + 0x20, *(void **)(*(char **)&w->x18 + 0x134));
    vu0_apply(d3, (char *)w + 0x20, *(char **)&w->x18 + 0x30);
    w->xE0.f[1] = 0.0f;
    w->xD0.f[1] = 0.0f;
    w->xF0.f[1] = 0.0f;
    vu0_normalize3((char *)&w->xE0, (char *)&w->xE0);
    vu0_normalize3((char *)&w->xD0, (char *)&w->xD0);
    vu0_normalize3((char *)&w->xF0, (char *)&w->xF0);
    if (w->x164 != 0) {
        vu0_apply((char *)&w->x180, (char *)w + 0x20, w->x170);
        w->x180.f[1] = 0.0f;
        vu0_normalize3((char *)&w->x180, (char *)&w->x180);
        w->x15C = iosGetATan2fExact(w->x180.f[0], w->x180.f[2]);
    } else {
        w->x15C = 0.0f;
    }
    m = w->x1C;
    w->x140 = 0.0f;
    w->x144 = 0.0f;
    w->x148 = 0.0f;
    w->x14C = 0.0f;
    w->x150 = 0.0f;
    analyzeMotionProperty(w->x8, *(int *)m, &w->x140, &w->x144, 0, w->xB0, *(float *)(m + 0xC));
    analyzeMotionPropertyFromKey2(w, *(int *)(ScriptCtrlDef_SCRStop + 4), &w->x14C, &w->x150, 0);
    {
        /* The Original loads w->0x1C into $v1 here. */
        register int *q REGPIN("$3") = ((int *)w->x1C);

        analyzeMotionProperty(w->x8, *q, 0, 0, &w->x148, 1.0f, 0.0f);
    }
    if (own->x30 == 0) {
        w->x1C8 = own->x44;
        w->x1CC = own->x48;
        w->x1D0 = own->x80;
        w->x1D4 = own->x84;
    } else {
        w->x1C8 = own->x50;
        w->x1CC = own->x54;
        w->x1D0 = own->x8C;
        w->x1D4 = own->x90;
    }
    if (w->x1D8 != 0) {
        ObjLayout *l = GetLayoutClass(w->x1D8);
        vu0_sub4(e, (void *)l->worldPos, *(void **)(*(char **)&w->x18 + 0x134));
        e[1] = 0.0f;
        vu0_normalize3(e, e);
        vu0_apply(e, (char *)w + 0x20, e);
        w->x1DC = iosGetATan2fExact(e[0], e[2]);
    } else {
        w->x1DC = 0.0f;
    }
    if (own->xA4 != 0) {
        GetMotionNodeQuaternionPos(rot, pos, w->x8, *(int *)(own->xA4 + 8), 1);
        vu0_axisZ(end, *(void **)(*(char **)&w->x18 + 0x13C));
        vu0_scale4(end, end, own->xA0);
        vu0_add4(end, end, pos);
        w->x1E0 = moveCtrlClipCollisionDirect(pos, end, gcGlobalVar + 0x238, *(int *)&w->chr, w->x18);
    } else {
        w->x1E0 = 0;
    }
}

extern float calcNextMotRatio(int, void *, float, float);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, int, unsigned int *, void *);
static inline char *dldElem(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}
#define X(o) (((U *)((char *)w + (o)))->f)
#define MODE (*(int *)(*(char **)((char *)w + 0x14) + 0x750))
#define MOT (*(void **)((char *)w + 0x1C))
static inline int turnMode(char *w, float dist, float need)
{
    if (need <= dist && X(0x1D4) <= __builtin_fabsf(X(0x158)) && __builtin_fabsf(X(0x158)) <= 1.0471975f)
        return 1;
    return 2;
}
static inline int smallTurn(float ang, float lim)
{
    float a = __builtin_fabsf(ang);

    if (a <= lim || a < 0.104719755f)
        return 0;
    return 2;
}
/* Picks the slow-leg motion mode (0 accelerate, 1 fast turn, 2 stop and turn, 3 keep, 4 back, 5, 6 transition) and the
 * root scale ratio (0x160) from the passage and judge-volume state. The empty asm keeps the branch to the shared
 * return like the Original's. */
static int slowLegSelectMode(SlowLegTmp *tw, int arg1, int arg2)
{
    char *w = (char *)tw;
    char buf[0x60];
    int mode = 3;
    float speed, goal, unit, base, ratio, angle, a;
    char *chr, *mot, *lay, *cfg;

    speed = X(0x1CC) / X(0xB0);
    goal = X(0x154);
    unit = X(0x1C8);
    chr = *(char **)(w + 0x14);
    mot = MOT;
    lay = *(char **)(w + 4);
    cfg = *(char **)(w + 0xCC);
    base = X(0x140);
    ratio = speed * (goal / unit);
    ratio /= *(float *)(chr + 0x374) * *(float *)(mot + 0x1C) * *(float *)(chr + 0x524);
    angle = X(0x144);
    if (arg1) {
        base += X(0x14C);
        angle += X(0x150);
        if (arg2 == 1) {
            if (X(0xA4) > 0.0f) {
                if (*(int *)(chr + 0x750) == *(int *)(cfg + 0x70)) {
                    slowLegPredictRootScale(w, (float *)(w + 0x130), base);
                    return 3;
                }
                if (*(int *)(chr + 0x750) == *(int *)(cfg + 0x64)) {
                    if (0.0f <= X(0x138))
                        X(0x160) = *(float *)(cfg + 0x58);
                    else
                        X(0x160) = goal / base;
                } else {
                    if (0.0f <= X(0x138))
                        X(0x160) = goal / base;
                    else
                        X(0x160) = *(float *)(cfg + 0x58);
                }
                if (*(int *)(chr + 0x750) == *(int *)(cfg + 0x20)) {
                    if (*(float *)(chr + 0x570) == 0.0f || goal < X(0x1C4) * 0.5f)
                        X(0x158) = X(0x15C);
                }
            } else if (*(int *)(cfg + 0x7C) != 0 && *(int *)(chr + 0x750) != *(int *)(cfg + 0x6C) &&
                       __builtin_fabsf(X(0x148)) > 0.087266467f) {
                float q, r;

                r = calcNextMotRatio(*(int *)(w + 8), mot, X(0x158), X(0xB4));
                q = X(0x154) / X(0x140);
                if (q < r)
                    X(0x160) = q;
                else
                    X(0x160) = r;
            } else {
                X(0x158) = X(0x15C);
                X(0x160) = calcNextMotRatio(*(int *)(w + 8), mot, X(0x158), X(0xB4));
            }
            if (*(float *)(lay + 0xE4) < __builtin_fabsf(X(0x15C)))
                mode = 2;
            else if (MODE == *(int *)(cfg + 0x64) && X(0x138) < 0.0f)
                mode = 5;
            else
                mode = 3;
            return mode;
        }
    }
    if (*(int *)(cfg + 0x34) == 1) {
        if (*(int *)(chr + 0x750) == *(int *)(cfg + 0x70))
            slowLegPredictRootScale(w, (float *)(w + 0x130), base);
        else
            X(0x160) = *(float *)(cfg + 0x58);
        return 6;
    }
    if (*(int *)(cfg + 0x64)) {
        if (*(unsigned int **)(cfg + 0x24) && dldElem(*(unsigned int **)(cfg + 0x24)) && X(0x138) < 0.0f) {
            if (CheckPositionInsideOfJudgeVolumeObject(buf, *(int *)(w + 8), *(unsigned int **)(cfg + 0x24), w + 0x120))
                mode = 4;
        }
    }
    if (mode == 4 && *(int *)(w + 0x164)) {
        if (vu0_dot3(w + 0xD0, w + 0x180) > 0.0f)
            mode = 3;
    }
    if (mode != 4 && *(int *)(cfg + 0x70)) {
        if (*(unsigned int **)(cfg + 0x28) && dldElem(*(unsigned int **)(cfg + 0x28)) && MODE != *(int *)(cfg + 0x6C)) {
            if (CheckPositionInsideOfJudgeVolumeObject(buf, *(int *)(w + 8), *(unsigned int **)(cfg + 0x28), w + 0x120))
                mode = 6;
            if (mode == 6 && *(int *)(w + 0x164) && __builtin_fabsf(X(0x15C)) >= 0.52359875f)
                mode = 3;
        }
    }
    if (mode == 4) {
        float sum = X(0x140) + X(0x14C);

        if (MODE == *(int *)(cfg + 0x64))
            X(0x160) = X(0x154) / sum;
        else if (X(0xA4) > 0.0f)
            X(0x160) = *(float *)(cfg + 0x58);
        else if (*(int *)(cfg + 0x7C) != 0 && MODE != *(int *)(cfg + 0x6C) && __builtin_fabsf(X(0x148)) > 0.087266467f)
            X(0x160) = *(float *)(cfg + 0x58);
        else
            X(0x160) = calcNextMotRatio(*(int *)(w + 8), MOT, -X(0x158), X(0xB4));
    } else if (mode == 6) {
        if (MODE == *(int *)(cfg + 0x70))
            slowLegPredictRootScale(w, (float *)(w + 0x130), base);
        else
            X(0x160) = *(float *)(cfg + 0x58);
    } else if (X(0xA4) > 0.0f) {
        float step = X(0x1CC) / X(0xB0), reach = X(0x1C8), maxRatio, dist;

        if (arg1)
            base += X(0x14C);
        maxRatio = *(float *)(cfg + 0x38);
        dist = X(0x154);
        if (dist <= maxRatio * 0.8f * base || MODE == *(int *)(cfg + 0x20)) {
            X(0x160) = dist / base;
            if (arg1) {
                mode = 2;
                if (slowLegGetTurnTime(w, X(0x158)) <= angle) {
                    ASM_BARRIER("");
                    mode = 3;
                }
            } else if (*(int *)(w + 0x1E0) && 0.17453293f <= X(0x158)) {
                mode = 2;
            } else {
                mode = 2;
                if (slowLegGetTurnTime(w, X(0x158)) <= angle)
                    mode = 0;
            }
        } else {
            float far = base + reach;

            if (dist <= maxRatio * far) {
                if (*(int *)(w + 0x1E0) && 0.17453293f <= X(0x158)) {
                    mode = 2;
                } else {
                    float lim = angle + step;

                    mode = 0;
                    if (slowLegGetTurnTime(w, X(0x158)) <= lim) {
                        X(0x160) = X(0x154) / far;
                    } else {
                        mode = 2;
                        if (!arg1 && *(int *)(cfg + 0x7C) != 0) {
                            if (!(X(0x154) < base + X(0x1C8)) && !(X(0x154) < base + X(0x1D0)))
                                mode = turnMode(w, X(0x154), base + X(0x1D0));
                        }
                    }
                }
            } else if (*(int *)(w + 0x1E0) && 0.17453293f <= X(0x158)) {
                mode = 2;
            } else {
                if (*(int *)(cfg + 0x7C)) {
                    if (arg1) {
                        a = __builtin_fabsf(X(0x158));
                        if (a < __builtin_fabsf(X(0x1D4)) * 0.8f) {
                            X(0x160) = maxRatio;
                            mode = 0;
                        } else {
                            mode = turnMode(w, dist, base + (X(0x1D0) + X(0x1D0)));
                        }
                    } else {
                        a = __builtin_fabsf(X(0x158));
                        if (a < __builtin_fabsf(X(0x1D4))) {
                            X(0x160) = maxRatio;
                            mode = 0;
                        } else {
                            mode = turnMode(w, dist, base + X(0x1D0));
                        }
                    }
                } else {
                    a = __builtin_fabsf(X(0x158));
                    if (a <= ratio * *(float *)(cfg + 0x4C)) {
                        X(0x160) = maxRatio;
                        mode = 0;
                    } else {
                        mode = 2;
                        if (a < __builtin_fabsf(*(float *)(cfg + 0x88)) * *(float *)(cfg + 0x58)) {
                            X(0x160) = *(float *)(cfg + 0x58);
                            mode = 0;
                        }
                    }
                }
            }
        }
    } else if (*(int *)(cfg + 0x7C)) {
        float q, r;

        if (MODE != *(int *)(cfg + 0x6C) && __builtin_fabsf(X(0x148)) > 0.087266467f && *(int *)(w + 0x1E0) && 0.17453293f <= X(0x158)) {
            mode = 2;
        } else if (arg1) {
            if (X(0x140) + (X(0x1D0) + X(0x1D0)) <= X(0x154) && X(0x1D4) <= __builtin_fabsf(X(0x158)) &&
                __builtin_fabsf(X(0x158)) <= 1.0471975f)
                mode = 1;
            else
                mode = smallTurn(X(0x158), ratio * *(float *)(cfg + 0x4C) * 0.8f);
        } else {
            if (X(0x140) + X(0x1D0) <= X(0x154) && X(0x1D4) <= __builtin_fabsf(X(0x158)) &&
                __builtin_fabsf(X(0x158)) <= 1.0471975f)
                mode = 1;
            else
                mode = smallTurn(X(0x158), ratio * *(float *)(cfg + 0x4C));
        }
        r = calcNextMotRatio(*(int *)(w + 8), MOT, X(0x158), X(0xB4));
        q = X(0x154) / X(0x140);
        if (q < r)
            X(0x160) = q;
        else
            X(0x160) = r;
    } else if (arg1) {
        if (__builtin_fabsf(*(float *)(cfg + 0x88)) <= __builtin_fabsf(X(0x158))) {
            X(0x160) = *(float *)(cfg + 0x38);
            mode = 2;
        } else {
            if (__builtin_fabsf(X(0x158)) <= ratio * *(float *)(cfg + 0x4C) * 0.5f || __builtin_fabsf(X(0x158)) < 0.104719755f) {
                mode = 0;
                X(0x160) = calcNextMotRatio(*(int *)(w + 8), MOT, X(0x158), X(0xB4));
            } else {
                mode = 2;
                X(0x160) = calcNextMotRatio(*(int *)(w + 8), MOT, X(0x158), X(0xB4));
            }
        }
    } else {
        if (__builtin_fabsf(*(float *)(cfg + 0x88)) <= __builtin_fabsf(X(0x158))) {
            X(0x160) = *(float *)(cfg + 0x38);
            mode = 2;
        } else {
            if (__builtin_fabsf(X(0x158)) <= ratio * *(float *)(cfg + 0x4C) || __builtin_fabsf(X(0x158)) < 0.104719755f) {
                mode = 0;
                X(0x160) = calcNextMotRatio(*(int *)(w + 8), MOT, X(0x158), X(0xB4));
            } else {
                mode = 2;
                X(0x160) = calcNextMotRatio(*(int *)(w + 8), MOT, X(0x158), X(0xB4));
            }
        }
    }
    return mode;
}
#undef X
#undef MODE
#undef MOT

static void slowLegUpdateTurn(SlowLegTmp *c, int mode, float ang)
{
    float v[4] __attribute__((aligned(16)));
    SlowLegCtrl *a = c->owner;
    char *b = c->chr;
    float r = 0.0f;

    if (*(int *)(b + 0x750) == a->x70) {
        if (a->x34 == 1) {
            vu0_apply(v, (char *)c + 0x20, c->x4 + 0xB0);
            v[1] = r;
            vu0_unit3(v);
            ang = iosGetATan2fExact(v[0], v[2]);
        } else if (mode != 3 || *(float *)(b + 0x570) != r) {
            if (ang >= r) {
                if (ang >= 1.5707963f)
                    ang -= 1.5707963f;
                else
                    ang += -1.5707963f;
            } else if (ang <= -1.5707963f) {
                ang -= -1.5707963f;
            } else {
                ang += 1.5707963f;
            }
        }
    } else if ((unsigned)(mode - 4) < 2U) {
        if (ang >= r)
            ang += -3.1415927f;
        else
            ang += 3.1415927f;
    }
    r = calcProgRotRatioForMove2(c, ang);
    if (r != 0.0f) {
        if (ang > 0.0523598775f) {
            CharaCtrlSetScriptCtrlStatus(c->x8, *(int *)(ScriptCtrlDef_SCRGoR + 4));
            ((void (*)(int, float))SCRCharaTurnDirectInput)(c->x8, r);
            return;
        }
        if (ang < -0.0523598775f) {
            CharaCtrlSetScriptCtrlStatus(c->x8, *(int *)(ScriptCtrlDef_SCRGoL + 4));
            ((void (*)(int, float))SCRCharaTurnDirectInput)(c->x8, -r);
        }
    }
}

static void slowLegUpdateRootScale(Obj *o)
{
    float v[3];
    Prm *p = o->p;
    float cur = o->c->f570;
    float r, step, t, d;
    Chara *c;

    ((void (*)(int, char *, float *, float *, float *, float, float))analyzeMotionProperty)(o->h, o->m->u.elem, 0, 0, v, 1.0f, 0.0f);
    if (!((*(unsigned int *)(o->m->u.elem + 0x68) >> 4) & 1)) {
        o->r = 1.0f;
    } else {
        c = o->c;
        if (c->b360 == 0 && c->b363 != 0 && v[0] != 0.0f) {
            if (p->f78 != o->r && fabsf(p->f78 - o->r) <= 0.02f)
                o->r = p->f78;
        }
    }
    p->f78 = o->r;
    if (o->r != cur) {
        step = p->f5C * (*(GV *)&gcGlobalVar).f190;
        if (cur < o->r) {
            if (o->c->i750 == p->i6C && fabsf(o->f148) > 0.052359877f && o->f144 > 0.01f) {
                t = fabsf(o->r - cur) / o->f144 * (*(GV *)&gcGlobalVar).f190;
                if (t < step)
                    step = t;
            }
            if (step < o->r - cur)
                o->r = cur + step;
        } else if (o->r < cur && -step > o->r - cur) {
            o->r = cur - step;
        }
    }
    if (p->f38 < o->r)
        o->r = p->f38;
    else if (o->r < p->f58)
        o->r = p->f58;
    o->r = getValueInterp(p->f74, o->r - cur, p->f60, (*(GV *)&gcGlobalVar).f190) + cur;
    if (p->f38 < o->r)
        o->r = p->f38;
    else if (o->r < p->f58)
        o->r = p->f58;
    d = o->r - cur;
    if (d < 0.0f && (p->i98 != 0 || o->c->b363 != 0)) {
        if (o->m->fC != 0.0f) {
            if (v[0] != 0.0f) {
            analyzeMotionProperty2(o->h, o->m->u.elem, 1.0f, 0.0f, o->m->fC, 0, 0, &v[1]);
            v[1] *= cur;
            analyzeMotionProperty2(o->h, o->m->u.elem, 1.0f, 0.0f, o->m->f8, 0, 0, &v[2]);
            {
                float rr = o->r, a = v[1], b = v[2];
                float t = b * rr;
                if ((a > 0.0f && t < a) || (a < 0.0f && a < t)) {
                    if (b != 0.0f)
                        o->r = fabsf(a / b);
                    else
                        o->r = cur;
                }
            }
            if (p->f38 < o->r)
                o->r = p->f38;
            }
        } else {
            o->r = cur;
        }
        d = o->r - cur;
    }
    p->f74 = d;
    ASM_BARRIER_VOLATILE("" ::: "memory");
    p->i98 = o->c->b363;
    ASM_BARRIER_VOLATILE("" ::: "memory");
    SCRSetRootScaleRatio(o->h, o->r);
    SCRSetCharaRootTurnScaleRatio(o->h, o->r);
}

static void slowLegSetControl(SlowLegTmp *c, int mode)
{
    SlowLegCtrl *s = c->owner;
    float a;
    float b;
    float d;

    switch (mode) {
    case 0:
        if (*(int *)(c->chr + 0x750) != s->x20)
            return;
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRAccel->status);
        if (s->x30 != 0)
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRDash->status);
        return;
    case 2:
        a = c->x158;
        b = -a;
        d = adjustAnglePI(c->x1DC - a);
        if (s->x9C != 0 && fabsf(c->x158) > 1.5707963f &&
            fabsf(d - b) >= 3.1415927f)
            a = c->x1DC;
        if (0.0f <= a)
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRStopR->status);
        else
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRStopL->status);
        return;
    case 1:
        if (0.0f <= c->x158)
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRFastR->status);
        else
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRFastL->status);
        return;
    case 3:
        CharaCtrlSetScriptCtrlStatus(c->x8, (*(ScriptCtrlDef * *)&ScriptCtrlDef_SCRStop)->status);
        return;
    case 4:
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRBack->status);
        return;
    case 5:
        CharaCtrlSetScriptCtrlStatus(c->x8, (*(ScriptCtrlDef * *)&ScriptCtrlDef_SCRStop)->status);
        return;
    case 6:
        if (0.0f <= c->x130.f[0]) {
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRTransR->status);
            return;
        } else
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRTransL->status);

    }
}

void setDashSlowLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x30)) = arg1;
}

void setStabilizeYSlowLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3C)) = arg1;
}

void setMoveModeSlowLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x34)) = arg1;
}

void setMotScaleMaxSlowLegCtrlWork(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0x38)) = fparg0;
}

void setAttainMotScaleSlowLegCtrlWork(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0x40)) = fparg0;
}

void setGuardModeSlowLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x9C)) = arg1;
}

void deleteSlowLegCtrlWork(void)
{

}

static void slowLegInitWork(int obj, SlowLegCtrl *w)
{
    _resetBaseMoveWork(obj, w);
    w->x30 = 0;
    w->x40 = 1.0f;
    w->x9C = 0;
    w->x34 = 0;
    w->x74 = 0;
    w->x78 = 0;
    w->x3C = 0;
    slowLegClearStop(w);
    w->x98 = *(signed char *)((char *)GetCharacterClass(obj) + 0x363);
}

static void slowLegClearStop(SlowLegCtrl *p)
{
    p->x94 = 0;
}

static void slowLegSetTarget(SlowLegTmp *p, u_long128 *target)
{
    Vec4_slowLegSetTarget d;

    *(u_long128 *)(p->x120) = *target;
    vu0_apply((char *)&p->x130, (char *)p + 0x20, target);
    vu0_sub4((char *)&p->x130, (char *)&p->x130, p->x110);
    d.q = *(u_long128 *)&p->x130;
    d.f[3] = 1.0f;
    d.f[1] = 0;
    p->x154 = vu0_length3(&d);
    vu0_unit3(&d);
    p->x158 = iosGetATan2fExact(d.f[0], d.f[2]);
}

static float slowLegGetTurnTime(SlowLegTmp *a, float x)
{
    return calcAngleTime(x, a->xA8, a->a4,
                         *(float *)(*((char **)a->x1C) + 0x78));
}

static void slowLegPredictRootScale(SlowLegTmp *o, float *r, float f)
{
    struct {
        float out;
        s128 v;
    } t;
    SlowLegCtrl *c = o->owner;
    char *m = o->x1C;

    PredictMotionGeometryPotentialWithScaleElem(&t.v, &t.out, o->x8, *(int *)m, *(float *)(m + 0xC), -1.0f);
    if ((0.0f <= t.out && 0.0f <= *r) || (t.out <= 0.0f && *r <= 0.0f)) {
        o->x160 = o->x154 / f;
    } else {
        o->x160 = c->x58;
    }
}
