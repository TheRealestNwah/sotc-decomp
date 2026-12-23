/* Human control work: the per-frame driver that moves a human character (guards,
   the shaman) along a passage or toward an attain target, turning and accelerating it
   through script control statuses. The work holds the character matrix built from its
   quaternion and its inverse, the target direction in character space and the turn
   target positions. */

#include "vu0.h"
#include "gamecore/human_ctrl.h"

extern Vec4 fltMaxVector;
extern int *DldSysUndefSymbol;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStop;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRAccel;
extern ScriptCtrlDef *ScriptCtrlDef_SCRDash;
extern void _initBaseMoveTmpWork(int, HumanWork *, char *, char *);
extern void iosInverseMatrix(Vec4 *, Vec4 *);
extern void SCRCharaTurnDirectInput(int, float);
extern void _initMovePathWork(HumanWork *, float, void *);
extern int _compPassagePos(HumanWork *);
extern void setLockPassageWork(char *, int);
extern int chkAttainExecLayout(void *, int, int, void *);
extern int calcAttainPosForAttainRange(char *, Vec4 *, Vec4 *, Vec4 *, void *, int, int);
extern float iosGetATan2fExact(float, float);
extern void CharaCtrlSetScriptCtrlStatus(int, void *);
extern float calcProgRotRatioForMove2(HumanWork *, float);
extern void setAttainRadPathWork(void *, float);
extern void _setStopCtrlModeBaseMoveWork(void *, void *);
extern void _resetBaseMoveWork(void *, char *);

static void func_0010AE08(char *w);
static void func_0010B200(Vec4 *pos, Vec4 *dir, int noTurn, int check, HumanWork *w);
static void func_0010B680(void *a, char *p);
static void func_0010B6B0(char *p);
static void func_0010B6B8(HumanWork *w, int check);

/* The quatToMatrix/unitRow/matInverse inlines are shared with updateSlowLegCtrlWork in
   slow_leg_ctrl.c. */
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

static inline int *dldData(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (int *)t[4] : 0;
}

static inline char *dldResolveRe(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((*h >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

void updateHumanCtrlWork(int obj, char *st, char *path)
{
    HumanWork w;
    HumanWork *p = &w;
    HumanWork *q = &w;
    Vec4 tmp;
    Save save;

    _initBaseMoveTmpWork(obj, p, st, path);
    {
        register float *m __asm__("$3") = (float *)w.mtx;
        quatToMatrix(m, (float *)(w.chr + 0x470));
        m += 12;
        vu0_clear(m);
    }
    vu0_invert((float *)q->mtx, (float *)q->mtx);
    iosInverseMatrix(q->inv, q->mtx);
    p->st = st;
    func_0010AE08((char *)p);
    SCRCharaTurnDirectInput(obj, 0.0f);
    _initMovePathWork(p, *(float *)(st + 0x34), p->mp);
    if (_compPassagePos(p)) {
        *(u128 *)(st + 0x10) = *(u128 *)q->w0;
        func_0010B6B0(st);
    }
    if (*(int *)(st + 4) == 0) {
        *(u128 *)(st + 0x10) = *(u128 *)&fltMaxVector;
        func_0010B6B0(st);
        return;
    }
    if (q->w0 == 0)
        return;
    if (q->w1 != 0) {
        float len;
        vu0_sub4(&tmp, &p->f100, &p->f110);
        tmp.y = 0.0f;
        len = vu0_length3b(&tmp);
        vu0_scale3(&tmp, &tmp, 1.0f / len);
        vu0_dot3(&tmp, &p->fD0);
        if (p->fC8 == 0)
            func_0010B200(&p->f100, &p->fE0, 0, 0, p);
        else
            func_0010B200(&p->f100, &p->fF0, 0, 0, p);
        return;
    }
    save = *(Save *)(path + 0x3E0);
    if (*(int *)(path + 0xE0) == 0)
        setLockPassageWork(path, 1);
    else
        setLockPassageWork(path, 0);
    if (*(int *)(q->chr + 0x750) == *(int *)(st + 0x20) && chkAttainExecLayout(path, q->w0, q->layout, q->chr) == 1) {
        setLockPassageWork(path, 0);
    } else if (p->f144 != 0) {
        vu0_apply(&tmp, q->mtx, &p->f150);
        tmp.y = 0.0f;
        vu0_unit3(&tmp);
        func_0010B200(&p->f100, &tmp, 0, 1, p);
    } else {
        func_0010B200(&p->f100, &p->fD0, 0, 1, p);
    }
    if (*(int *)(path + 0xE0) == 0)
        *(Save *)(path + 0x3E0) = save;
}

static void func_0010AE08(char *w)
{
    Vec4 d0, d1, d2, t, p, q, r;
    float a;

    *(int *)(w + 0x144) = 0;
    vu0_clear(w + 0x150);
    vu0_apply(&t, w + 0x20, *(char **)(w + 0x18) + 0x30);
    t.y = 0.0f;
    *(float *)(w + 0x140) = vu0_length3(&t);
    if (*(void **)(w + 0xC) == 0)
        return;
    if (*(void **)(w + 0x10) != 0) {
        *(u128 *)(w + 0x120) = **(u128 **)(w + 0xC);
        vu0_sub4(&d0, w + 0x120, *(char **)(w + 4) + 0x30);
        vu0_sub4(&d1, *(void **)(w + 0x10), *(void **)(w + 0xC));
    } else {
        if (calcAttainPosForAttainRange(w, &r, &p, &q, *(void **)(w + 0xC), 0, 0)) {
            *(int *)(w + 0x144) = 1;
            *(u128 *)(w + 0x150) = *(u128 *)&q;
            *(u128 *)(w + 0x120) = *(u128 *)&p;
        } else {
            *(u128 *)(w + 0x120) = **(u128 **)(w + 0xC);
            *(u128 *)(w + 0x150) = *(u128 *)(*(char **)(w + 4) + 0xB0);
            __asm__ __volatile__("" ::: "memory");
            *(int *)(w + 0x144) = *(int *)(*(char **)(w + 4) + 0xA8);
        }
        vu0_sub4(&d0, w + 0x120, *(void **)(*(char **)(w + 0x18) + 0x134));
        *(u128 *)&d1 = *(u128 *)&d0;
    }
    d0.w = 1.0f;
    d1.w = 1.0f;
    vu0_normalize3(&d0, &d0);
    vu0_normalize3(&d1, &d1);
    vu0_add4(&d2, &d0, &d1);
    d2.w = 1.0f;
    vu0_normalize3(&d2, &d2);
    vu0_apply(w + 0xE0, w + 0x20, &d2);
    vu0_apply(w + 0xD0, w + 0x20, &d0);
    vu0_apply(w + 0xF0, w + 0x20, &d1);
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
    *(float *)(w + 0x13C) = vu0_distXZ(w + 0x110, w + 0x100);
}

static void func_0010B200(Vec4 *pos, Vec4 *dir, int noTurn, int check, HumanWork *w)
{
    Vec4 p;
    Vec4 d3;
    Vec4 d1;
    Vec4 v;
    Vec4 d2;
    char *path;
    int stop;
    float len, dot1, dot2, ang, a, r;

    stop = 0;
    path = w->path;
    vu0_sub4(&d1, pos, &w->f110);
    d1.y = 0.0f;
    len = vu0_length3b(&d1);
    vu0_unit3(&d1);
    dot1 = vu0_dot3(&d1, dir);
    vu0_add4(&d2, &d1, dir);
    vu0_unit3(&d2);
    dot2 = vu0_dot3(&d2, dir);
    vu0_scale3(&v, &d2, -(len * dot1 / dot2));
    *(u128 *)&p = *(u128 *)pos;
    vu0_sub4(&d3, &p, &w->f110);
    d3.y = 0.0f;
    vu0_length3b(&d3);
    vu0_unit3(&d3);
    ang = iosGetATan2fExact(d3.x, d3.z);
    if (check && *(int *)(path + 0xE0) == 0 && chkAttainExecLayout(path, w->w0, w->layout, w->chr) == 1) {
        CharaCtrlSetScriptCtrlStatus(w->obj, ScriptCtrlDef_SCRStop->ctrl);
        stop = 1;
    }
    if (!stop && !noTurn)
        func_0010B6B8(w, check);
    a = ang;
    if (a > 2.7925268173217774f && *(float *)(w->chr + 0x72C) > 0.0f)
        a = -3.141592597961426f;
    else if (ang < -2.7925268173217774f && *(float *)(w->chr + 0x72C) < 0.0f)
        a = 3.141592597961426f;
    r = calcProgRotRatioForMove2(w, a);
    if (r != 0.0f) {
        if (a > 0.1396263301372528f) {
            CharaCtrlSetScriptCtrlStatus(w->obj, ScriptCtrlDef_SCRGoR->ctrl);
            SCRCharaTurnDirectInput(w->obj, r);
        } else if (a < -0.1396263301372528f) {
            CharaCtrlSetScriptCtrlStatus(w->obj, ScriptCtrlDef_SCRGoL->ctrl);
            SCRCharaTurnDirectInput(w->obj, -r);
        }
    }
}

void createHumanCtrlWork(void *w, char *ctrl, unsigned int *h, void *path)
{
    float *o = (float *)dldData(h);

    setAttainRadPathWork(path, 3.1415926f);
    func_0010B680(w, ctrl);
    _setStopCtrlModeBaseMoveWork(ctrl, dldResolveRe((unsigned int *)o));
    *(float *)(ctrl + 0x34) = o[1];
}

void deleteHumanCtrlWork(void)
{
}

void setDashHumanCtrlWork(void *st, int dash)
{
    *(int *)((char *)st + 0x30) = dash;
}

static void func_0010B680(void *a, char *p)
{
    _resetBaseMoveWork(a, p);
    *(int *)(p + 0x30) = 0;
    func_0010B6B0(p);
}

static void func_0010B6B0(char *p)
{
}

static void func_0010B6B8(HumanWork *w, int check)
{
    CharaCtrlSetScriptCtrlStatus(w->obj, ScriptCtrlDef_SCRAccel->ctrl);
    if (*(int *)(w->st + 0x30))
        CharaCtrlSetScriptCtrlStatus(w->obj, ScriptCtrlDef_SCRDash->ctrl);
}
