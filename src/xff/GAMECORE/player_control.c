/* The player's operation: the per-frame control callbacks, torch, aiming, weapon change and motion shift
 * callbacks.
 *
 * player_control.c, player_script.c and player_motion_shift.c reference each other's statics section-relative, like
 * one Original source file, but some of the calls between them are by name, which one C file cannot reproduce. */

#include "gamecore/player_operation.h"

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(void **)((char *)(p) + (o)))
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define WI(o) (*(int *)(w + (o)))
#define WF(o) (*(float *)(w + (o)))
#define ALIGNED __attribute__((aligned(16)))
#define CP(p, o) (*(char **)((char *)(p) + (o)))
#define L(p, o) (*(long *)((char *)(p) + (o)))
#define FABS(x) __builtin_fabsf(x)
/* A rate of the motion now playing, or 0 without one. */
#define MOTION_RATE(o, off)                                                                                            \
    (*((char **(*)(void *))GetAnimationClass)(o) != 0 ? F(*((char **(*)(void *))GetAnimationClass)(o), off) : 0.0f)
/* The same block as mulMat4, as a macro, so a pinned pointer keeps its register. */
#define XFORM(dst_, vec_, mat_) \
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n" \
                         "lqc2 vf14, 0x0(%2)\n" \
                         "lqc2 vf15, 0x10(%2)\n" \
                         "lqc2 vf16, 0x20(%2)\n" \
                         "lqc2 vf17, 0x30(%2)\n" \
                         "vmulax.xyzw ACC, vf14, vf8x\n" \
                         "vmadday.xyzw ACC, vf15, vf8y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf8z\n" \
                         "vmaddw.xyzw vf10, vf17, vf8w\n" \
                         "sqc2 vf10, 0x0(%0)\n" \
                         : : "r"(dst_), "r"(vec_), "r"(mat_) : "memory")

static int func_00075BA0(void *obj);
static void func_00075D08(FaintWork *w);
static void func_00075EF0(char *o);
static void func_00076180(char *w);
static void func_00076338(char *obj);
static void func_000764B0(char *self);
static void func_00076698(AccessWork *w);
static void func_000767D0(TorchWork *w);
static void func_00076A80(void *p, char *work);
static int func_00076CE8(void *obj, int *p);
static void T_00077088(void *obj);
static void func_00078168(char *w);
static void func_00078C58(void *o);
static void T_00078DA0(void *obj);
static void func_00078F30(void *ctx, char *c);
static void func_00079060(Vec4 *out, char *w, void *th);
extern void *ScriptAnimationObjDef_ARROW_START;
extern void *ScriptAnimationObjDef_ARROW_SOUND_START;
extern void *ScriptAnimationObjDef_ARROW_EXP_START;
extern void *ScriptAnimationObjDef_BOW_START;
static void func_00079220(void *ctx, char *c);
static void T_00079668(void *obj);
static void T_00079800(void *obj);
static void T_00079AA8(void *obj);
static void T_00079BD8(void *p);
static void T_00079CA0(void *p);
static void T_00079D68(void *o);
static void T_00079ED8(void *o);
static void T_0007A038(void *o);
static void T_0007A198(void *o);
static void T_0007A2F8(void *o);
static void func_0007A670(int obj);
static void func_0007A8F0(void *obj, int old);
static void T_0007AA48(void *obj);
static int func_0007ABA0(s128 *out, char *w, void *obj);
extern int func_0007BC80(void *surface);
extern int func_0007BE98(void *self, void *g);
extern void func_0007BFD8(void *obj);
extern void func_0007C0D0(void *obj);
extern void func_0007C1C0(void *c, char *o);
extern void func_0007C700(void);
extern int func_0007C828(char *obj, int *db);

static inline void transform(void *out, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void quatToMatrix(void *m, void *q)
{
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         :
                         : "r"(q), "r"(m));
}

static inline void quatPosMatrix(void *m, void *q, void *position)
{
    quatToMatrix(m, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(position)
                         : "memory");
}

static inline void sub4(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void add4(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void quatMul(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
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
                         : "=f"(d) : "r"(v) : "$2", "memory");
    return d;
}

static inline void vscale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline void turnQuat(void *out, void *q, float angle)
{
    Vec4 turn;

    SetQuaternionByAxisRotateVWithNoRegularize(
        &turn, (int)-((unsigned int)(int)(angle * 32768.0f / 180.0f) << 16) >> 16, &(*(Vec4 *)YUnitVector));
    quatMul(out, q, &turn);
}

static inline int *dldObj(int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (int *)t[4] : 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline float distSq1(float *a, float *b)
{
    register float *pa_ __asm__("$4") = a;
    register float *pb_ __asm__("$3") = b;
    int bits;
    float f;

    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         "mtc1 %0, %1\n"
                         : "=&r"(bits), "=f"(f)
                         : "r"(pa_), "r"(pb_)
                         : "memory");
    return f;
}

static inline float distSq2(float *a, float *b)
{
    register float *pa_ __asm__("$3") = a;
    register float *pb_ __asm__("$4") = b;
    int bits;
    float f;

    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         "mtc1 %0, %1\n"
                         : "=&r"(bits), "=f"(f)
                         : "r"(pa_), "r"(pb_)
                         : "memory");
    return f;
}

static inline char *dldResolveIf(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

static inline float distanceXZ(void *a, void *b)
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
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

/* No horse, or one whose stage area isn't loaded */
static inline void updateHorseExist(void *th)
{
    char *chr = GetCharacterClass(th);
    int none = 0;
    void *horse = nico_GetPlayerCharacterRidingHorseObject(th);

    if (horse == 0 || *(int *)(GetCharacterClass(horse) + 0x1170) == 0 ||
        StageManagerCheckAreaExist(*(void **)(GetLayoutClass(horse) + 0x134)) != 0)
        none = 1;
    chr[0x534] = none;
}

static inline void updateCollision(void *self, char *w, char *hist)
{
    int jump = 1;
    void *th;
    int mode;

    MVHIST_Update(hist, self);
    th = isysGetThisSubThread();
    mode = *(int *)(GetCharacterClass(th) + 0x750);
    if (mode != ControlMode_PLAYER_JUMP_ATTACK && mode != ControlMode_PLAYER_JUMP &&
        mode != ControlMode_PLAYER_RUN_FALL && mode != ControlMode_PLAYER_HANG_AFTER_FALL)
        jump = mode == ControlMode_PLAYER_JUMP_WATER;
    ColCont_Update(w + 0xDC0, th, jump);
    ColCont2_Update(w + 0xDD0, th);
    D_0017AE80 = *(long *)(w + 0xDD0);
    D_0017AE88 = *(int *)(w + 0xDE0);
}

static inline void updateFlyWeaponLock(void *th, char *w)
{
    if (WI(0x188) == 1) {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerLockBeginFlyWeapon[1]);
        if (GAMEUTIL_is_push_or_down_1p_button(0, *(int *)(GetPlayerControlButtonContext() + 0xC)) == 0)
            WI(0x188) = 0;
    } else {
        CharaCtrlResetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerLockBeginFlyWeapon[1]);
    }
}

static inline void updateNodePos(void *th, char *w)
{
    char *kind = GAMEUTIL_get_motion_kind(th);

    if (kind != 0 && ((MotionKind *)kind)->fixed == 1)
        GetMotionNodeQuaternionPos(w + 0x490, w + 0x4A0, th, 0x10000, 1);
}

static inline void updatePickUp(char *w)
{
    void *th = isysGetThisSubThread();
    int index = 0;
    float dist;

    if (chkPossessWeapon(9) == 0) {
        void *obj = SearchNearestObjByGroup(gcGlobalVar + 0x290, *(void **)(GetLayoutClass(th) + 0x134), &index, &dist);

        if (obj != 0) {
            float range = *(float *)(*(char **)(w + 0x184) + 0x74);

            register void *self __asm__("$4") = th;

            if (dist < range * range) {
                *(void **)(w + 0xD90) = obj;
                CharaCtrlSetScriptCtrlStatus(self, ScriptCtrlDef_SCRPlayerPickUp[1]);
            }
        }
    }
}

static inline void updateSwordExtract(char *w)
{
    void *th = isysGetThisSubThread();
    AnimationClass *anim = GetAnimationClass(th);
    int n = SH_SwordExtractMotListDEFAULT.count;
    MotListItem *item = SH_SwordExtractMotListDEFAULT.items;
    int i;

    for (i = 0; i < n; i++, item++) {
        if (anim->motion == dldResolveIf(&item->ref)) {
            float rate = anim->rate;
            float start = anim->prevFrame * rate;
            float end = anim->frame * rate;

            if (start < item->time && item->time <= end) {
            ExecEff(ScriptRequestEffectDef_SWORDEXTRACT, 0, th, 0, w + 0xA0);
            return;
            }
        }
    }
}

static inline int isButtonPushed(char *g, PadManager *pad)
{
    int bit = 1 << *(int *)(g + 0x31C);

    return pad->push & bit;
}

static inline void updateAvoid(char *w)
{
    void *th = isysGetThisSubThread();
    PadManager *pad = &(*(PadManager *)&padManagerData);
    char *g = gcGlobalVar;
    int bit = 1 << *(int *)(g + 0x32C);

    if (pad->push & bit) {
        WF(0x164) = 0.2f;
    } else if (pad->down & bit) {
        WF(0x164) -= *(float *)(g + 0x180);
        WF(0x164) = WF(0x164) <= 0.0f ? 0.0f : WF(0x164);
    } else {
        WF(0x164) = 0.0f;
    }
    if (!(__gameMode & 1) && WF(0x164) > 0.0f && isButtonPushed(gcGlobalVar, &(*(PadManager *)&padManagerData)))
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerAvoid[1]);
}

static inline void updateJump(char *w)
{
    void *th = isysGetThisSubThread();
    float *prm = *(float **)(w + 0x184);

    if (updatePowerWork(th, prm[6], prm[7], prm[8])) {
        if (getAttackPowerRatio() < 0.33f)
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerJumpLow[1]);
        else if (getAttackPowerRatio() < 0.66f)
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerJumpMiddle[1]);
        else
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerJumpHigh[1]);
    }
}

static inline void updateBoss(void)
{
    void *th = isysGetThisSubThread();
    void *obj = SCRGetFirstObj(gcGlobalVar + 0x2B8);

    if (obj != 0 && bossStatBootChk() > 0) {
        char *boss = bossStatGetActiveBoss();

        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerBossExist[1]);
        if (boss != 0) {
            char *me = GetLayoutClass(th);
            char *it = GetLayoutClass(obj);

            if (distanceXZ(*(void **)(me + 0x134), *(void **)(it + 0x134)) <= *(float *)(boss + 0xDC))
                CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerBossNear[1]);
        }
    }
}

static inline void updateParachute(void)
{
    void *th = isysGetThisSubThread();

    if (_omakeSelectFlagChk(0x18))
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerParachute[1]);
}

static inline void updateWhistle(void *th)
{
    void *obj = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    void *cam = get_game_camera(get_main_cameraman());
    int mode = get_object_interest_mode_target_game_camera(cam);

    if (obj == 0 || func_00075BA0(th) == 0) {
        if (mode == 1)
            set_object_interest_mode_target_game_camera(cam, 0);
    } else {
        if (mode == 0)
            set_object_interest_mode_target_game_camera(cam, 1);
        CharaCtrlSetOutsideScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerWhistle[1]);
    }
}

static inline void vecScale(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline void vecAdd(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void vecSub(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline float vecLength(float *v)
{
    float len;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(v) : "$2");
    return len;
}

static inline void setAccess(AccessWork *w, int on)
{
    if (w->obj0 != 0) {
        if (!w->force0) {
            if (w->lock0 == 0)
                SetScriptAnimationObjAccessSwitch(w->obj0, on);
        } else
            SetScriptAnimationObjAccessSwitch(w->obj0, on);
    }
    if (w->obj1 != 0) {
        if (!w->force1) {
            if (w->lock1 == 0)
                SetScriptAnimationObjAccessSwitch(w->obj1, on);
        } else
            SetScriptAnimationObjAccessSwitch(w->obj1, on);
    }
}

static inline void torchReset(Torch *t)
{
    t->lit = 0;
    t->time = 0.0f;
    t->limit = 0.0f;
    t->out = 0;
    if (t->lws != 0) {
        isysRequestDeleteObj(t->lws);
        t->lws = 0;
    }
    t->pending = 0;
}

static inline void vecNormalize(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "memory");
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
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
                         : : "r"(out), "r"(quat) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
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

static inline void matApply(float *out, float *m, float *v)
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

static inline void vecSubXyz(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vecScaleK(float *d, float *s, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(s), "r"(k) : "memory");
}

static inline char *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol)
               ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
               : 0;
}

static inline void mulMat4(void *dst, void *vec, void *mat)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(dst), "r"(vec), "r"(mat) : "memory");
}

static inline void matInverseAny(void *dst, void *src)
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

static inline void placementMatrix(void *m, void *q, void *position)
{
    register void *place __asm__("$5") = position;

    quatToMatrix(m, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(place)
                         : "memory");
}

static inline void normalize3(void *out, void *v)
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
                         : : "r"(v), "r"(out) : "memory");
}

static inline void add3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scale3(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline void scale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline float len2xz(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

static inline char *dldResolveTernary(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* Turns the layout's root to face against a world direction. */
static inline void turnAgainst(char *layout, void *dir)
{
    FMatrix m ALIGNED;
    FVec4 local ALIGNED;
    FVec4 turn ALIGNED;

    quatToMatrix(&m, CP(layout, 0x13C));
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&m.row[3]) : "memory");
    matInverseAny(&m, &m);
    mulMat4(&local, dir, &m);
    local.f[1] = 0.0f;
    normalize3(&local, &local);
    scale3(&local, &local, -1.0f);
    GetYRotQuaternionFromDir(&turn, &local);
    quatMul(&turn, CP(layout, 0x13C), &turn);
    SetLayoutClassRootQuaternion(layout, &turn);
}

static inline void geometryPlacement(FVec4 *at, void *geometry) { GetGeometryPointerQuatPos(at, geometry); }

static inline int checkUnder(FVec4 *top, FVec4 *bottom) {
    return CheckUnderVariableXZSurface(0, top, bottom, (*(GcGlobal *)gcGlobalVar).collision);
}

static inline void updateGeoDynamics(void *obj)
{
    char *work = GetSCRCharaAIWorkPtr(obj);
    char *cc = GetCharacterClass(obj);

    if (I(work, 0x1C78) != 0 && I(cc, 0x124) != 0 && (L(work, 0x1C80) & 1) == 1 && (L(cc, 0x690) & 1) != 1)
        ResetCharacterObjGeoDynamics(obj);
    I(work, 0x1C78) = I(cc, 0x124);
    L(work, 0x1C80) = L(cc, 0x690);
}

static inline int dldsym(char *h)
{
    int res = 0;
    int *t;
    unsigned int v = *(unsigned int *)h;
    int off = v & 0x3FFFF;
    if (off != 0)
        t = *(int **)(h - off);
    else
        t = 0;
    if (t != 0 && t != DldSysUndefSymbol)
        res = t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return res;
}

static inline void quatMulInto(float *d, void *a, float *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(d) : "memory");
}

static inline void vecCross(float *out, float *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecNormalizeInPlace(float *v)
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

static inline float fsqrt(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void rotQuatZ(float *d, void *a, short ang)
{
    float r[4] __attribute__((aligned(16)));

    SetQuaternionByAxisRotateVWithNoRegularize(r, ang, ((char *)&ZUnitVector));
    quatMulInto(d, a, r);
}

static inline char *dldBase(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (char *)t[4] : 0;
}

static inline float dist3(Vec4 *a, Vec4 *b)
{
    float f;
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
                         : "=f"(f) : "r"(a), "r"(b) : "$2");
    return f;
}

static inline void scale3Vec(Vec4 *out, Vec4 *a, float s)
{
    __asm__ __volatile__("mfc1 $2, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "f"(s) : "$2", "memory");
}

static inline void lerp3(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    register int ti __asm__("$8");
    __asm__("mfc1 %0, %1" : "=r"(ti) : "f"(t));
    __asm__ __volatile__("qmtc2.ni %3, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "r"(ti) : "memory");
}

static inline float distSq3(Vec4 *a, Vec4 *b)
{
    int bits;
    float f;
    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         "mtc1 %0, %1\n"
                         : "=&r"(bits), "=f"(f)
                         : "r"(a), "r"(b)
                         : "memory");
    return f;
}

inline static void vecSubNormalize(float *out, float *a, float *b)
{
__asm__ __volatile__(".set noreorder\n"
        "lqc2 vf5, 0x0(%1)\n"
        "lqc2 vf6, 0x0(%2)\n"
        "vsub.xyzw vf7, vf5, vf6\n"
        "sqc2 vf7, 0x0(%0)\n"
        "lqc2 vf5, 0x0(%0)\n"
        "vmul.xyz vf7, vf5, vf5\n"
        "vmulax.w ACC, vf0, vf7x\n"
        "vmadday.w ACC, vf0, vf7y\n"
        "vmaddz.w vf7, vf0, vf7z\n"
        "vrsqrt Q, vf0w, vf7w\n"
        "vwaitq\n"
        "vmulq.xyz vf5, vf5, Q\n"
        "sqc2 vf5, 0x0(%0)\n"
        ".set reorder\n"
        : "+r"(out) : "r"(a), "r"(b) : "memory");
}

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        return *(char **)(module + 0x10) + index * *(int *)(*(char **)(module + 8) + 0xC);
    }
    return 0;
}

static inline char *dldResolveChar(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol)
               ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
               : 0;
}

static inline unsigned int motionAttr(void *obj)
{
    char *m = GAMEUTIL_get_motion_kind(obj);

    return m != 0 ? (*(unsigned int *)(m + 0x6C) >> 15) & 7 : 0;
}

static inline void vsub(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void vadd(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

/* A test ball that rolls after the player's arrow, or after the player when no arrow is flying. */
void physicalOp(void)
{
    int me = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x33);
    char *target = 0;
    float speed = 0.0f;
    float accel = 3.0f;
    char *script;
    char *layout;
    int player;
    int ball;
    Vec4 pos;
    Vec4 goal;
    Vec4 diff;
    Vec4 local;
    Vec4 step;
    Matrix m;
    Matrix inv;
    Vec4 quat;

    I(GetScriptLayoutClass(me), 0x2D4) = part;
    SetScriptLayoutObjLetterProcMode(me, 1);
    script = GetScriptLayoutClass(me);
    P(script, 0x2D8) = _SCRMallocAlign(part, 0, 0x10);
    scrRunM(1);
    player = SCRGetFirstObj(&(*(struct {
                                 char pad0[0x178];
                                 float time;
                                 char pad17C[4];
                                 float dt;
                                 char pad184[0x2B0 - 0x184];
                                 int objects;
                             } *)gcGlobalVar)
                                 .objects);
    SCRPlayerGetWeapon(5);
    SCRPlayerGetWeapon(4);
    SCRPlayerGetWeapon(1);
    ball = _SCRSetupLWS(ScriptAnimationObjDef_BALL_STOP, 0, P(GetLayoutClass(me), 0x134), P(GetLayoutClass(me), 0x13C),
                        me);
    layout = GetLayoutClass(ball);
    pos.q = *(s128 *)P(layout, 0x134);
    quat.q = *(s128 *)P(layout, 0x13C);
    _SCRStartLWS(ball, -1, 2, 0);
    if (player != 0)
        target = GetLayoutClass(player);
    for (;;) {
        if (player != 0) {
            float dist;
            float limit;
            float angle;
            float turn;

            if (sendArrowInfo(player) == 1) {
                sendArrowPos(&goal, player);
                dist = 100.0f;
            } else {
                goal.q = *(s128 *)P(target, 0x134);
                dist = vlen(target + 0x30);
            }
            sub4(&diff, &goal, &pos);
            if (speed < dist * ScrParam_maxSpeed->value && dist > 0.5f)
                speed += accel * (*(struct {
                                     char pad0[0x178];
                                     float time;
                                     char pad17C[4];
                                     float dt;
                                     char pad184[0x2B0 - 0x184];
                                     int objects;
                                 } *)gcGlobalVar)
                                     .dt;
            else {
                speed += -accel * (*(struct {
                                      char pad0[0x178];
                                      float time;
                                      char pad17C[4];
                                      float dt;
                                      char pad184[0x2B0 - 0x184];
                                      int objects;
                                  } *)gcGlobalVar)
                                      .dt;
                if (speed < 0.0f)
                    speed = 0.0f;
            }
            quatPosMatrix(&m, P(layout, 0x13C), &pos);
            __asm__("");
            vscale4(&step, &ZUnitVector,
                    speed * (*(struct {
                                char pad0[0x178];
                                float time;
                                char pad17C[4];
                                float dt;
                                char pad184[0x2B0 - 0x184];
                                int objects;
                            } *)gcGlobalVar)
                                .dt);
            step.f[3] = 0.0f;
            transform(&step, &m, &step);
            add4(&pos, &step, &pos);
            iosInverseMatrix(&inv, &m);
            transform(&local, &inv, &diff);
            limit = ScrParam_rotateAngleMax->value;
            angle = SCRGetXZAngle(&local) * 180.0f / 3.1415927f;
            if (ABS(angle) > limit * (*(struct {
                                         char pad0[0x178];
                                         float time;
                                         char pad17C[4];
                                         float dt;
                                         char pad184[0x2B0 - 0x184];
                                         int objects;
                                     } *)gcGlobalVar)
                                         .dt) {
                turn = limit * (*(struct {
                                   char pad0[0x178];
                                   float time;
                                   char pad17C[4];
                                   float dt;
                                   char pad184[0x2B0 - 0x184];
                                   int objects;
                               } *)gcGlobalVar)
                                   .dt;
                if (angle < 0.0f)
                    turn = -turn;
            } else
                turn = angle * (*(struct {
                                   char pad0[0x178];
                                   float time;
                                   char pad17C[4];
                                   float dt;
                                   char pad184[0x2B0 - 0x184];
                                   int objects;
                               } *)gcGlobalVar)
                                   .dt;
            turnQuat(&quat, P(layout, 0x13C), turn);
        }
        pos.f[1] = 0.5f + ABS(iosGetSinf((*(struct {
                                             char pad0[0x178];
                                             float time;
                                             char pad17C[4];
                                             float dt;
                                             char pad184[0x2B0 - 0x184];
                                             int objects;
                                         } *)gcGlobalVar)
                                             .time *
                                         8.0f) *
                              0.25f * speed);
        SCRSetLWSGeometry(ball, 0, &pos, &quat);
        scrRunM(1);
    }
}

/* Whether the player's position is inside the active boss's judge volume. */
static int func_00075BA0(void *obj)
{
    char work[0x60];
    char *boss = bossStatGetActiveBoss();

    if (boss != 0 && dldObj((int *)(boss + 0xE0)) != 0) {
        int *vol = dldObj((int *)(boss + 0xE0));

        if (vol[2] != 0 && dldResolve((unsigned int *)(boss + 0xE4)) != 0)
            return CheckPositionInsideOfJudgeVolumeObject(work, (void *)vol[2], boss + 0xE4,
                                                          *(void **)(GetLayoutClass(obj) + 0x134));
    }
    return 0;
}

/* Fainted player: counts left stick reversals. */
static void func_00075D08(FaintWork *w)
{
    float x, y;
    int *faint = &ControlMode_PLAYER_FAINT;
    void *thread = isysGetThisSubThread();
    PadData *pad;

    GAMEUTIL_get_1p_left_analog_input(&x, &y);
    if (*faint == ((CharaClass *)GetCharacterClass(thread))->controlMode) {
        if (w->lastX * x <= 0.0f && __builtin_fabsf(x) > 0.7f) {
            w->lastX = x;
            w->count++;
            w->lastY = y;
        }
        if (w->lastY * y <= 0.0f && __builtin_fabsf(y) > 0.7f) {
            w->lastX = x;
            w->lastY = y;
            w->count++;
        }
        pad = &padManagerData;
        if (pad->trig & 0x40)
            w->count++;
        if (pad->trig & 0x10)
            w->count++;
        if (pad->trig & 0x80)
            w->count++;
        if (pad->trig & 0x20)
            w->count++;
        w->time += *(float *)(gcGlobalVar + 0x180);
        if (!(w->param->limit < w->time + (float)w->count * w->param->rate))
            CharaCtrlSetScriptCtrlStatus(thread, ScriptCtrlDef_SCRPlayerFaintLoop->status);
    } else {
        w->lastX = x;
        w->lastY = y;
        w->time = 0.0f;
        w->count = 0;
    }
}

/* Picks the nearest pickup within squared range 1.0 of the player: first over the item group, then, when none was
   found, over fruit-group members whose control mode is FRUIT_LAND or GEX_TAIL_DEATH. The loops must be
   `for (; g; g = next(g)) { cur = *g; ... }` (the exit loads the last cur for isysGroupForExit); the pointers are
   pinned to s0/s1. The distance is one VU0 asm (early-clobber output, mtc1 inside it so c.lt.s follows right
   after), in two copies with operands pinned to a0/v1 and v1/a0. */
static void func_00075EF0(char *o)
{
    int cur = 0;
    int best = 0;
    int self;
    float bd;
    register int *g __asm__("$17");
    register Layout *l __asm__("$16");
    float d;
    float *pa;
    float *pb;
    register int *g2 __asm__("$16");
    register Layout *l2 __asm__("$17");

    self = isysGetThisSubThread();
    bd = RO_0017E224;
    g = isysGroupForFirst(gcGlobalVar + 0x2A4, 0);
    for (; g != 0; g = isysGroupForNext(g, 0)) {
        {
            cur = *g;
            l = GetLayoutClass(cur);
            pb = ((Layout *)GetLayoutClass(self))->pos;
            pa = l->pos;
            d = distSq1(pa, pb);
            if (d < 1.0f && d < bd) {
                bd = d;
                best = cur;
            }
        }
    }
    if (cur != 0)
        isysGroupForExit(cur, 0);
    if (best != 0) {
        *(int *)(o + 0x148) = best;
        CharaCtrlSetScriptCtrlStatus(self, ScriptCtrlDef_SCRPlayerItemPickUp->status);
        return;
    }
    cur = 0;
    g2 = isysGroupForFirst(gcGlobalVar + 0x2A0, 0);
    for (; g2 != 0; g2 = isysGroupForNext(g2, 0)) {
        {
            cur = *g2;
            l2 = GetLayoutClass(cur);
            if (l2->flag != 0 && (ControlMode_FRUIT_LAND == ((CharaClass *)GetCharacterClass(cur))->controlMode ||
                                  ControlMode_GEX_TAIL_DEATH == ((CharaClass *)GetCharacterClass(cur))->controlMode)) {
                d = distSq2(l2->pos, ((Layout *)GetLayoutClass(self))->pos);
                if (d < 1.0f && d < bd) {
                    bd = d;
                    best = cur;
                }
            }
        }
    }
    if (cur != 0)
        isysGroupForExit(cur, 0);
    if (best != 0) {
        *(int *)(o + 0x148) = best;
        CharaCtrlSetScriptCtrlStatus(self, ScriptCtrlDef_SCRPlayerFruitPickUp->status);
    }
}

/* Weapon change: while a weapon-change motion plays, the next and previous buttons step the chosen weapon (w + 0x7C)
   and play the cursor sound; afterwards the choice becomes the current weapon (w + 0x70). The explicit returns after
   the final calls give the sibling-call `j`. nico_player1's delay slots depend on this function being defined first. */
static void func_00076180(char *w)
{
    void *t = isysGetThisSubThread();
    int *anim = (int *)GetAnimationClass(t);
    int played;

    if (chkMotionList(anim[0], SH_WeaponChangeMotList2DEFAULT) != 0) {
        int pad;
        int one;
        char *g;

        if (*(int *)(w + 0x80) != 0)
            return;
        g = gcGlobalVar;
        pad = (*(PadManager *)&padManagerData).push;
        one = 1;
        played = 0;
        if (pad & (one << *(int *)(g + 0x318))) {
            char *s = w + 0x190;

            if (is_doing_nico_sight_on(s) == one)
                end_nico_sight_on(s);
            *(int *)(w + 0x7C) = selectWeaponNext(*(int *)(w + 0x7C));
            played = 1;
        } else if (pad & (one << *(int *)(g + 0x314))) {
            char *s = w + 0x190;

            if (is_doing_nico_sight_on(s) == one)
                end_nico_sight_on(s);
            *(int *)(w + 0x7C) = selectWeaponBefore(*(int *)(w + 0x7C));
            played = 1;
        }
        CharaCtrlSetScriptCtrlStatus(t, ScriptCtrlDef_SCRPlayerWeaponChangeExec[1]);
        if (played) {
            sePlaySystemSound(SeList_cursor);
            return;
        }
    } else {
        int old;

        *(int *)(w + 0x80) = 0;
        if (GetCharacterClass(t)[0x360] == 0)
            return;
        if (chkMotionList(anim[1], SH_WeaponChangeMotList2DEFAULT) == 0)
            return;
        if (chkMotionList(anim[0], SH_WeaponChangeMotList2DEFAULT) != 0)
            return;
        old = *(int *)(w + 0x70);
        *(int *)(w + 0x70) = *(int *)(w + 0x7C);
        func_0007A8F0(t, old);
        return;
    }
}

/* While the player jumps or falls, probes the collision around the current position. */
static void func_00076338(char *obj)
{
    float v[4] __attribute__((aligned(16)));
    struct {
        char pad[0x40];
        float pos[4];
    } hit __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));
    char col[0x40] __attribute__((aligned(16)));
    void *th;
    int mode;
    float len;
    float *pos;
    float r;

    th = isysGetThisSubThread();
    mode = *(int *)(GetCharacterClass(th) + 0x750);
    if (mode == ControlMode_PLAYER_JUMP || mode == ControlMode_PLAYER_RUN_FALL) {
        vecScale(v, YUnitVector, -*(float *)(*(char **)(obj + 0x184) + 0x34));
        vecAdd(v, v, *(float **)(GetLayoutClass(th) + 0x134));
        v[3] = 1.0f;
        if (CheckUnderVariableXZSurface(&hit, *(void **)(GetLayoutClass(th) + 0x134), v, gcGlobalVar + 0x230)) {
            pos = hit.pos;
            vecSub(d, pos, *(float **)(GetLayoutClass(th) + 0x134));
            len = vecLength(d);
            r = *(float *)(*(char **)(obj + 0x184) + 0x38);
            if (r * r < len) {
                if (SCRGetCollision(col, *(void **)(GetLayoutClass(th) + 0x134), hit.pos, gcGlobalVar + 0x230) == 0)
                    CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerDive[1]);
            }
        }
    }
}

/* Sets the player's horse-near control status from the distance to the horse. */
static void func_000764B0(char *self)
{
    int th = isysGetThisSubThread();
    int horse = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    char *l1;
    char *l2;
    float dist;
    char *cfg;

    if (horse != 0) {
    l1 = GetLayoutClass(th);
    l2 = GetLayoutClass(horse);
    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dist) : "r"(*(char **)(l2 + 0x134)), "r"(*(char **)(l1 + 0x134)) : "$2", "memory");
    cfg = *(char **)(self + 0x184);
    if (dist <= *(float *)(cfg + 0x50)) {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorseNear->status);
    } else if (dist <= *(float *)(cfg + 0x4C)) {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorseMiddleDistance->status);
    } else {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorseFar->status);
    }
    if (dist < 3.0f && ControlMode_HORSE_DEFAULT == *(int *)(GetCharacterClass(horse) + 0x750)) {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorsePat->status);
    }
    if (ControlMode_HORSE_DEATH == *(int *)(GetCharacterClass(horse) + 0x750) ||
        ControlMode_HORSE_DEATH_DOWN == *(int *)(GetCharacterClass(horse) + 0x750)) {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorseDead->status);
    }
    } else {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorseFar->status);
    }
}

/* Turns script-animation access off (when omake select flag 7 is set) or on for both linked objects. */
static void func_00076698(AccessWork *w)
{
    isysGetThisSubThread();
    if (_omakeSelectFlagChk(7))
        setAccess(w, 0);
    else
        setAccess(w, 1);
}

/* Per-frame torch update: burn time, lighting and going out. */
static void func_000767D0(TorchWork *w)
{
    s128 buf[4];
    s128 geo2[1];
    s128 pos[1];
    QV top;
    s128 quat[1];
    void *th = isysGetThisSubThread();

    if (w->torch.out != 0 && w->torch.pending != 0) {
        w->torch.lit = 0;
        w->torch.time = 0.0f;
        w->torch.out = 0;
        w->torch.lws = 0;
    }
    if (0.0f < w->torch.time) {
        w->torch.time += *(float *)(gcGlobalVar + 0x180);
    }
    if (w->torch.lit == 0) {
        if (0.0f < w->torch.time && w->type == 9) {
            w->torch.lws = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_TORCH_LOOP, th,
                                                            (int)((int *)SkelFocusDef_PLAYER_SWORD));
            _SCRStartLWS(w->torch.lws, -1, 5, 0);
            w->torch.lit = 1;
        }
    }
    if (w->torch.lit == 0) {
        return;
    }
    if (w->torch.out == 0) {
        if (w->torch.limit - *(float *)(w->obj + 0x70) <= w->torch.time || GAMEUTIL_is_swimming_now(th)) {
            torchExtinguished(th);
        } else {
            if (w->layout == 0) {
                GetMotionNodeQuaternionPos(quat, pos, th, ((int *)SkelFocusDef_PLAYER_SWORDTOP)[2], 1);
            } else {
                pos[0] = **(s128 **)(GetLayoutClass(w->layout) + 0x134);
            }
            top.q = pos[0];
            top.f[1] += 20.0f;
            if (CheckUnderVariableXZSurface(buf, &top, pos, gcGlobalVar + 0x230)) {
                torchExtinguished(th);
            }
        }
    }
    if (w->torch.lws != 0) {
        if (w->layout != 0) {
            SetGeometryPointerNodePosState(buf, w->layout, 0, ((char *)IdentityQuaternion), ((char *)ZeroPoint));
            SCRSetLWSGeometry(w->torch.lws, buf, ((char *)ZeroPoint), ((char *)IdentityQuaternion));
        } else if (w->type != 9) {
            torchReset(&w->torch);
        } else {
            s128 *g = geo2;
            SetGeometryPointerNodePosState(g, th, ((int *)SkelFocusDef_PLAYER_SWORD)[2], ((char *)IdentityQuaternion),
                                           ((char *)ZeroPoint));
            SCRSetLWSGeometry(w->torch.lws, g, ((char *)ZeroPoint), ((char *)IdentityQuaternion));
        }
    }
}

/* Ray test along the sword bones and handling of what it hits. */
static void func_00076A80(void *p, char *work)
{
    char *w = work + 0xA0;
    unsigned long attr;
    void *obj;
    int dmg;
    int dmg2;

    if (*(int *)(work + 0x170))
        *(int *)(work + 0x170) = 0;
    else
        *(long *)(work + 0x178) = 0;
    if (!_SCRGetCollisionTwoBoneRay(w, *(int *)(SkelFocusDef_PLAYER_SWORD + 8),
                                    *(int *)(SkelFocusDef_PLAYER_SWORDTOP + 8), gcGlobalVar + 0x230, p, func_0007BC80,
                                    0))
        return;
    attr = GetGeometryPointerCharColAttr(w);
    if ((attr & 8) || (attr & 0x7C00) == 0x2000 || (attr & 0x7C00) == 0x3800 ||
        (attr & (0xFE00UL << 38)) == (0x9000UL << 38)) {
        if (*(int *)(w + 0x40) == 1) {
            obj = GetGeometryPointerObject(w);
            SendCharaAttackMsg(p, obj, w, 0, (float)getSelectWeapon());
            *(int *)(w + 0x40) = 0;
        }
        CharaCtrlSetScriptCtrlStatus(p, *(int *)(ScriptCtrlDef_SCRPlayerAttackSuccess + 4));
        obj = GetGeometryPointerObject(w);
        if (obj != SCRGetFirstObj(gcGlobalVar + 0x2B8))
            return;
        dmg = SCRGetBossPartsDamageFromColAttr(attr, obj);
        dmg2 = SCRGetBackStageBossPartsDamageFromColAttr(attr, obj);
        if (dmg != 0 && IsBossDeathNextAttack(obj, SCRGetBossWork(obj), dmg, dmg2, 0)) {
            CopyGeometryPointer(work + 0xF0, w);
            CharaCtrlSetScriptCtrlStatus(p, *(int *)(ScriptCtrlDef_SCRPlayerFinishAttack + 4));
        }
        return;
    }
    if ((attr & 0xF80000008UL) == (0xE000UL << 19))
        CharaCtrlSetScriptCtrlStatus(p, *(int *)(ScriptCtrlDef_SCRPlayerAttackFail2 + 4));
    CharaCtrlSetScriptCtrlStatus(p, *(int *)(ScriptCtrlDef_SCRPlayerAttackFail + 4));
}

/* Moves the node of the dld element at p[0x14] with the object's geometry pointer. */
static int func_00076CE8(void *obj, int *p)
{
    Quad res;
    Quad m[4];
    Quad inv[4];
    Quad qp[2];
    V4 v;
    V4 w;
    char *e;
    char *lc;

    if (p[0] != 1 || p[0x14] == 0)
        return -1;
    e = dldElem((unsigned int *)(p[0x14] + 0x24));
    if (e == 0)
        return 0;
    lc = GetLayoutClass(obj);
    GetGeometryPointerQuatPos(qp[0], p + 4);
    {
        float *mp = m[0];
        __asm__("" : "=r"(mp) : "0"(mp));
        quatPosToMatrix(mp, qp[0], qp[1]);
    }
    matInverse(inv[0], m[0]);
    switch (*(int *)e) {
    case 2:
        w.x = *(float *)(e + 4);
        w.y = *(float *)(e + 8);
        w.z = *(float *)(e + 0xC);
        w.w = 0.0f;
        v = w;
        ExchangeLWVector(&v, &v);
        matApply(res, m[0], &v.x);
        return 0;
    case 3:
        vecSubXyz(res, *(float **)(lc + 0x134), m[3]);
        vecNormalize(res, res);
        vecScaleK(res, res, *(float *)(e + 0xC));
        return 0;
    case 4:
        vecSubXyz(res, *(float **)(lc + 0x134), m[3]);
        res[3] = 0.0f;
        matApply(&w.x, inv[0], res);
        w.y = 0.0f;
        vecNormalize(&w.x, &w.x);
        vecScaleK(&w.x, &w.x, *(float *)(e + 0xC));
        w.y = *(float *)(e + 8);
        matApply(res, m[0], &w.x);
        return 0;
    }
    return -1;
}

/* The player's control callback: takes the damage received, then updates health and grip. */
static void T_00077088(void *obj)
{
    FVec4 pos ALIGNED;
    FVec4 a ALIGNED;
    FVec4 b ALIGNED;
    char *work = GetSCRCharaAIWorkPtr(obj);
    char *damage;
    float hp;
    int resting;

    func_00076A80(obj, work);
    hp = getPlayerHp();
    I(work, 0x180) = 0;
    damage = GetDamageClass(obj);
    switch (I(damage, 0)) {
    case 2:
        if (I(damage, 0x60) == -3) {
            float height = F(damage, 0x5C);
            char *param = CP(work, 0x184);

            if (F(param, 0x30) <= height)
                setPlayerHp(0.0f);
            else if (F(param, 0x2C) < height)
                addPlayerHp(-(height - F(param, 0x2C)) * 100.0f / (F(param, 0x30) - F(param, 0x2C)));
        } else if (I(damage, 0x60) == -4)
            addPlayerHp(-F(damage, 0x5C));
        break;
    case 1: {
        char *layout = GetLayoutClass(obj);

        GetGeometryPointerPosition(&pos, damage + 0x10);
        sub4(&a, CP(layout, 0x134), &pos);
        normalize3(&b, &a);
        scale3(&a, &b, F(damage, 0x64) * F(CP(work, 0x184), 0x3C) + 1.0f);
        if (GetDamagerClassDamageSheetType(damage) == 2)
            setPlayerHp(0.0f);
        else if (CP(damage, 0x50) != 0 && 0.0f < F(damage, 0x64)) {
            char *cc = GetCharacterClass(obj);
            int type;

            addPlayerHp(-F(damage, 0x64));
            if (dldResolveTernary((unsigned int *)(CP(damage, 0x50) + 0x28)) != 0)
                ExecEff(CP(damage, 0x50) + 0x28, obj, obj, 0, 0);
            if (I(work, 0xD98) == 0 && I(cc, 0x750) != ControlMode_PLAYER_PRAY) {
                FVec4 *axis;

                switch (I(CP(damage, 0x50), 0x20)) {
                case 0x21:
                    if (0.01f * 0.01f < len2xz(&a)) {
                        turnAgainst(layout, &b);
                        I(work, 0x180) = 1;
                    }
                    break;
                case 0x26: axis = &(*(FVec4 *)&ZUnitVector); goto turn;
                case 0x27: axis = &ZUnitVectorInv; goto turn;
                case 0x24: axis = &(*(FVec4 *)YUnitVector); goto turn;
                case 0x25: axis = &YUnitVectorInv; goto turn;
                case 0x22: axis = &XUnitVector; goto turn;
                case 0x23: axis = &XUnitVectorInv;
                turn: {
                    FVec4 dir ALIGNED;
                    FMatrix m ALIGNED;
                    FVec4 at[2] ALIGNED;
                    register FVec4 *world __asm__("$4");

                    do {
                        geometryPlacement(at, damage + 0x10);
                    } while (0);
                    placementMatrix(&m, &at[0], &at[1]);
                    world = &dir;
                    XFORM(world, axis, &m);
                    turnAgainst(layout, &dir);
                    I(work, 0x180) = 1;
                    break;
                }
                }
            }
            type = GetDamagerClassDamageSheetType(damage);
            if (type >= 10)
                switch (type) {
                case 13:
                    addPlayerHp(-F(damage, 0x64) * (*(GcGlobal *)gcGlobalVar).dt);
                    break;
                }
        }
        ((void (*)(void *, char *, float))func_00076CE8)(obj, damage, F(CP(work, 0x184), 0x40));
        break;
    }
    }
    if (I(work, 0x134) == 0 && getPlayerHp() <= 0.0f) {
        if (playerEnableDeath != 0) {
            I(work, 0x134) = 1;
            gameflowGameOver();
        } else
            setPlayerHp(0.01f);
    }
    if (getPlayerHp() <= 0.0f && playerEnableDeath != 0)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerLifeEmpty[1]);
    if (0.0f < getPlayerHp()) {
        if (MOTION_RATE(obj, 0xB4) < 0.0f || getPlayerHp() < hp)
            F(work, 0x13C) = 0.0f;
        else
            F(work, 0x13C) += (*(GcGlobal *)gcGlobalVar).dt;
        if (0.0f < MOTION_RATE(obj, 0xB4)) {
            if (F(CP(work, 0x184), 0x5C) < F(work, 0x13C))
                addPlayerHp(MOTION_RATE(obj, 0xB4) * F(CP(work, 0x184), 0x58) * (*(GcGlobal *)gcGlobalVar).dt);
        } else if (MOTION_RATE(obj, 0xB4) < 0.0f)
            addPlayerHp(MOTION_RATE(obj, 0xB4) * F(CP(work, 0x184), 0x60) * (*(GcGlobal *)gcGlobalVar).dt);
    }
    if (getPlayerHpRatio() <= F(CP(work, 0x184), 0xC) && nico_GetPlayerCharacterRidingHorseObject(obj) == 0) {
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerBreathless[1]);
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerBreathlessEndStop[1]);
    }
    resting = 0;
    if (F(work, 0x138) < 0.0f) {
        addPlayerGrip(F(work, 0x138) * F(CP(work, 0x184), 0));
        if (getPlayerGrip() == 0.0f)
            F(work, 0x140) = F(CP(work, 0x184), 8);
    }
    if (*(signed char *)(GetCharacterClass(obj) + 0x362) != 0) {
        float height;

        SCRGetCharNodePos(&pos, obj, SkelFocusDef_PLAYER_HEAD);
        scale4(&a, &(*(FVec4 *)YUnitVector), F(CP(work, 0x184), 0x24));
        add3(&a, &a, &pos);
        a.f[3] = 1.0f;
        height = 3.0f;
        if (MOTION_RATE(obj, 0xB8) < 0.0f) {
            if (ClipCollisionVariableXZSurface(0, &a, &pos, (*(GcGlobal *)gcGlobalVar).collision) != 0 ||
                height <= F(GetCharacterClass(obj), 0x10CC)) {
                resting = 1;
                I(work, 0x16C) = resting;
                addPlayerGrip(MOTION_RATE(obj, 0xB8) * (*(GcGlobal *)gcGlobalVar).dt);
            }
        } else {
            scale4(&b, &(*(FVec4 *)YUnitVector), F(CP(work, 0x184), 0x28));
            add3(&b, &b, &pos);
            b.f[3] = 1.0f;
            if (checkUnder(&a, &b) != 0 ||
                height <= F(GetCharacterClass(obj), 0x10CC)) {
                resting = 1;
                I(work, 0x16C) = resting;
                addPlayerGrip(-FABS(F(CP(work, 0x184), 0x10)) * (*(GcGlobal *)gcGlobalVar).dt);
            }
        }
    }
    if (0.0f < F(work, 0x140)) {
        F(work, 0x140) -= (*(GcGlobal *)gcGlobalVar).dt;
        if (F(work, 0x140) < 0.0f)
            F(work, 0x140) = 0.0f;
    }
    if (resting == 0) {
        if (MOTION_RATE(obj, 0xB0) < 0.0f) {
            addPlayerGrip((*(GcGlobal *)gcGlobalVar).dt * MOTION_RATE(obj, 0xB0) * F(CP(work, 0x184), 0));
            if (getPlayerGrip() == 0.0f)
                F(work, 0x140) = F(CP(work, 0x184), 8);
        } else if (getPlayerGrip() <= getPlayerMaxGrip()) {
            if (I(work, 0x16C) != 0) {
                addPlayerGrip(FABS(F(CP(work, 0x184), 0x14)) * (*(GcGlobal *)gcGlobalVar).dt);
                F(work, 0x140) = 0.0f;
                if (getPlayerGrip() == getPlayerMaxGrip())
                    I(work, 0x16C) = 0;
            } else if (0.0f < MOTION_RATE(obj, 0xB0) && 0.0f <= F(work, 0x138))
                addPlayerGrip(MOTION_RATE(obj, 0xB0) * F(CP(work, 0x184), 4) * (*(GcGlobal *)gcGlobalVar).dt);
        }
    }
    F(work, 0x138) = 0.0f;
    if (getPlayerGrip() <= 0.0f)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerJump[1]);
    setrollup(getNowPowerRatio());
    player_updateSlipEffect(obj, work + 0x1C68);
    if (is_hit_leave_plane_game_camera(get_game_camera(get_main_cameraman())) != 0) {
        char *cc = GetCharacterClass(obj);

        F(cc, 0x51C) = 1000.0f;
        F(cc, 0x520) = 1000.0f;
        *(s128 *)(cc + 0x10B0) = *(s128 *)CP(cc, 0x134);
        F(cc, 0x10B4) += 1000.0f;
    }
    updateGeoDynamics(obj);
    player_AvoidDangerCliff(obj, work + 0x1BB0);
    player_updateAttrStatusAndFindHangPosWithFallDown(obj, work + 0x1AC0, I(work, 0xD98));
}

/* Builds the player's parachute: unloads the previous one, reads its stage layout entry (position, Euler rotation,
   geometry), fills the load descriptor and loads the object. The 0x30 load is pinned to $f1, and dldsym's t is set
   in an if/else so its zero follows res's like the Original. */
void nico_createPlayerParachute(int chara)
{
    struct { LoadDesc d; char pad[4]; char geo[0x40]; Quad v80; Quad q90; VU a0; VU vb0; } L;
    char *work = GetSCRCharaAIWorkPtr(chara);
    char *lay;
    char *h;
    int res;
    int *slot;
    unsigned int v;
    int off;
    int *t;

    slot = (int *)(GetSCRCharaAIWorkPtr(chara) + 0x1C60);
    if (*slot != 0) {
        unloadObj(*slot);
        *slot = 0;
    }
    nico_ResetCharacterObjFallDownInfo(chara);
    lay = StageLayout_PLAYER_PARACHUTE;
    getStageLayoutGeometryPointer(L.geo, chara, lay + 0x10);
    { register float x __asm__("$f1") = *(float *)(lay + 0x30); L.vb0.f[0] = x; }
    L.vb0.f[1] = *(float *)(lay + 0x34);
    L.vb0.f[2] = *(float *)(lay + 0x38);
    L.vb0.f[3] = 1.0f;
    L.a0 = L.vb0;
    L.v80[0] = -*(float *)(lay + 0x18);
    L.v80[1] = *(float *)(lay + 0x1C);
    L.v80[2] = -*(float *)(lay + 0x20);
    L.v80[3] = 1.0f;
    GetQuaternionByDegEulerYXZ(L.q90, *(float *)(lay + 0x24), -*(float *)(lay + 0x28), *(float *)(lay + 0x2C));
    h = lay + 4;
    L.d.p4 = L.v80;
    L.d.pC = &L.a0;
    L.d.p8 = L.q90;
    L.d.p20 = L.geo;
    L.d.w0 = 0;
    L.d.w10 = *(int *)(lay + 8);
    L.d.w14 = 0;
    L.d.f18 = *(float *)(lay + 0x40);
    L.d.w1C = *(int *)(lay + 0x44);
    L.d.w24 = dldsym(h);
    L.d.w2C = 1;
    L.d.w28 = 0;
    L.d.w30 = *(int *)(lay + 0x14);
    L.d.w34 = 0;
    L.d.w38 = 0;
    *(int *)(work + 0x1C60) = loadObj(h, &L.d, rootPtn, 0, 0, 4);
    nico_ResetCharacterObjFallDownInfo(chara);
}

/* Player state initialiser: health and grip, weapon setup, parent-judge callbacks, spring interpolation, IK interest,
   collision work and control callbacks. The 0x4B0 clear goes through an int/TImode union so it stays after the
   ZeroPoint copy; playerEnableDeath is set first and the two alerts in one chained assignment, for the global store
   order. In the w + 0x84 clear the 0xC store is last: the scheduler emits the store that ends v's life first. */
static void func_00078168(char *w)
{
  void *th = isysGetThisSubThread();
  char *c;
  setPlayerHp(getPlayerMaxHp());
  setPlayerGrip(getPlayerMaxGrip());
  *((int *) (w + 0x20)) = 0;
  {
    char *p = w + 0x60;
    *((int *) (p + 0xC)) = 1;
    *((int *) (p + 0x8)) = 1;
    p[0x15] = 0;
    *((int *) (p + 0x0)) = 0;
    *((int *) (p + 0x4)) = 0;
    p[0x14] = 0;
  }
  *((int *) (w + 0x70)) = 1;
  *((int *) (w + 0x7C)) = 1;
  *((int *) (w + 0x80)) = 0;
  *((int *) (w + 0x78)) = SCRSetupWeaponPlayer(th, 1);
  SetCharacterObjParentPointXZFitGpChangeJudgeFunc(th, func_0007BE98, 2);
  SetCharacterObjParentPlaneDiscontinuousJudgeFunc(th, D_0007C180);
  c = GetCharacterClass(th);
  *((void **) (c + 0xCC0)) = nico_hydePlayerByNearClip;
  *((int *) (w + 0x170)) = 0;
  *((long *) (w + 0x178)) = 0;
  *((int *) (w + 0x164)) = 0;
  *((int *) (w + 0x13C)) = 0;
  *((int *) (w + 0x144)) = 0;
  *((int *) (w + 0x148)) = 0;
  *((int *) (w + 0x14C)) = 0;
  *((int *) (w + 0x150)) = 0;
  *((int *) (w + 0x140)) = 0;
  *((int *) (w + 0x16C)) = 0;
  *((int *) (w + 0x180)) = 0;
  *((int *) (w + 0x138)) = 0;
  *((int *) (w + 0x134)) = 0;
  playerEnableDeath = 1;
  dispCompleteAlertHard = dispCompleteAlertNormal = 0;
  *((int *) (w + 0x68)) = 0;
  *((int *) (w + 0x6C)) = 0;
  initWeapon();
  SCRPlayerGetWeapon(1);
  *((int *) (w + 0x184)) = getEditWorkInitData(*((int *) (GetScriptClass(th) + 0x40)));
  *((int *) (w + 0x188)) = 0;
  constructor_nico_sight_on(w + 0x190);
  constructor_double_spring_interp_cntrl(w + 0x470, 0.0001f);
  set_param_double_spring_interp_common(w + 0x470, 4.0f, -1.0f, 2.0f, -1.0f);
  reset_double_spring_interp_cntrl(w + 0x470, 1.0f);
  *((QWord *) (w + 0x490)) = *((QWord *) IdentityQuaternion);
  *((QWord *) (w + 0x4A0)) = *((QWord *) ZeroPoint);
  ((QI *) (w + 0x4B0))->i[0] = 0;
  constructor_motion_ik_interest(w + 0x4C0);
  constructor_motion_ik_interest(w + 0x550);
  init_player_expression(th);
  *((int *) (w + 0xD8C)) = 0;
  DirectTurn_Reset(w + 0xDA0);
  ColCont_Reset(w + 0xDC0);
  ColCont2_Init(w + 0xDD0);
  SetScriptCharacterObjReleaseCallBackFunc(th, func_0007BFD8, th);
  *((int *) (w + 0xD90)) = 0;
  w[0xD9C] = 0;
  w[0xD9D] = 0;
  *((int *) (w + 0xD94)) = 0;
  {
    char *v = w + 0x84;
    char *v1 = w + 0x30;
    v1[0x20] = 0;
    v1[0x21] = 0;
    *((int *) (w + 0xE0)) = 0;
    v[0x10] = 0;
    *((int *) (v + 0x4)) = 0;
    *((int *) (v + 0x0)) = 0;
    v[0x11] = 0;
    *((int *) (v + 0x8)) = 0;
    *((int *) (v + 0xC)) = 0;
  }
  D_0017AE8C = 0;
  initPowerWork();
  SetCharacterObjControlCallBackFunc(th, T_00077088);
  *((int *) (w + 0x1C78)) = 0;
  *((long *) (w + 0x1C80)) = 0;
}

/* The player's main loop: refreshes the control status flags every frame. */
void nico_player1(char *w)
{
    void *th = isysGetThisSubThread();

    func_00078168(w);
    for (;;) {
        char *hist = w + 0xE00;

        updateHorseExist(th);
        updateCollision(th, w, hist);
        func_000767D0(w);
        updateFlyWeaponLock(th, w);
        updateNodePos(th, w);
        func_0007C1C0(th, w);
        updatePickUp(w);
        func_00075EF0(w);
        func_00075D08(w);
        updateSwordExtract(w);
        updateAvoid(w);
        func_00076180(w);
        func_00078F30(th, w);
        func_00076338(w);
        isysGetThisSubThread();
        updateJump(w);
        updateBoss();
        func_000764B0(w);
        updateParachute();
        func_00076698(w);
        updateWhistle(th);
        scrRunM(1);
        CharaCtrlResetAllScriptCtrlStatus(th);
    }
}

/* Turns the player by a random angle about Z and re-aligns the player to the bounding on landing. */
void SCRPlayerLandingRotateBounding(void *obj)
{
    float tmp[4] __attribute__((aligned(16)));
    char *lc = GetLayoutClass(obj);
    short ang;

    ang = ((float)(rand() & 0xFFFF) / 32767.0f - 1.0f) * 8192.0f;
    rotQuatZ(tmp, ((char *)IdentityQuaternion), -ang);
    quatMulInto(*(float **)(lc + 0x13C), tmp, *(float **)(lc + 0x13C));
    vecCross((float *)(*(char **)(lc + 0x19C) + 0x40), (float *)(lc + 0x30), ((char *)YUnitVector));
    vecNormalizeInPlace((float *)(*(char **)(lc + 0x19C) + 0x40));
    *(float *)(*(char **)(lc + 0x19C) + 0x50) =
        fsqrt(*(float *)(lc + 0x30) * *(float *)(lc + 0x30) + *(float *)(lc + 0x38) * *(float *)(lc + 0x38));
    *(float *)(lc + 0x34) *= -0.3f;
    *(float *)(lc + 0x30) *= 0.8f;
    *(float *)(lc + 0x38) *= 0.8f;
}

/* Motion shift callback: deletes the held weapon object and marks the slot empty. */
static void func_00078C58(void *o)
{
    char *w = GetSCRCharaAIWorkPtr(o);
    char *e = w + 0x60;

    if (*(void **)(e + 0x4) != 0) {
        if (*(unsigned char *)(e + 0x15) == 0) {
            if (*(int *)(e + 0xC) == 0)
                isysRequestDeleteObj(*(void **)(e + 0x4));
        } else {
            isysRequestDeleteObj(*(void **)(e + 0x4));
        }
        *(void **)(e + 0x4) = 0;
        *(int *)(e + 0xC) = 1;
        *(unsigned char *)(e + 0x15) = 0;
    }
    if (*(void **)(e + 0x0) != 0) {
        if (*(unsigned char *)(e + 0x14) == 0) {
            if (*(int *)(e + 0x8) == 0)
                isysRequestDeleteObj(*(void **)(e + 0x0));
        } else {
            isysRequestDeleteObj(*(void **)(e + 0x0));
        }
        *(void **)(e + 0x0) = 0;
        *(int *)(e + 0x8) = 1;
        *(unsigned char *)(e + 0x14) = 0;
    }
    if (*(int *)(GetCharacterClass(o) + 0x111C) != ScrParam_player_weapon_none && *(int *)(e + 0x18) == 0)
        *(int *)(e + 0x18) = SCRSetupWeaponPlayer(o, *(int *)(e + 0x10));
    e = w + 0x190;
    if (is_doing_nico_sight_on(e) == 1)
        end_nico_sight_on(e);
}

/* Motion shift callback: applies the eaten item's maximum health and grip bonuses. */
static void T_00078DA0(void *obj)
{
    char *ai = GetSCRCharaAIWorkPtr(obj);
    float *p = (float *)dldBase(*(unsigned int **)(GetScriptClass(*(void **)(ai + 0x14C)) + 0x48));
    char *node;
    float d;
    int *mode;

    if (p != 0) {
        if (p[0] != 0.0f)
            sePlaySystemSound(SeList_hp_max);
        if (p[1] != 0.0f)
            sePlaySystemSound(SeList_grip_max);
        addPlayerMaxHp(p[0]);
        d = 100.0f - getPlayerMaxHp();
        if (0.0f < d)
            addPlayerMaxHp(d);
        addPlayerMaxGrip(p[1]);
        addPlayerHp(p[2]);
        addPlayerGrip(p[3]);
    }
    mode = &ControlMode_GEX_TAIL_DEATH;
    if (*mode != *(int *)(GetCharacterClass(*(void **)(ai + 0x14C)) + 0x750)) {
        nico_setFruitsFlag(*(void **)(ai + 0x14C));
        isysRequestDeleteObj(*(void **)(ai + 0x14C));
        *(void **)(ai + 0x14C) = 0;
    } else {
        node = getSObjNodeBySubObj(*(void **)(ai + 0x14C));
        SetLayoutObjAccessSwitch(*(void **)(ai + 0x14C), 0);
        CharaCtrlSetOutsideScriptCtrlStatus(*(void **)(ai + 0x14C), *(int *)(ScriptCtrlDef_SCREnd + 0x4));
        do {
            if (node != 0) {
                tailsFlagSet(*(short *)(node + 0x50), *(int *)(node + 0xC));
                setTailCutTime();
            }
        } while (0);
        *(void **)(ai + 0x14C) = 0;
    }
    *(int *)(ai + 0x148) = 0;
}

/* Updates the sight-on (aiming) state and the weapon marker. */
static void func_00078F30(void *ctx, char *c)
{
    float in[2];
    int on;

    *(s128 *)(c + 0x40) = *(s128 *)(c + 0x30);
    c[0x51] = c[0x50];
    on = is_doing_nico_sight_on(c + 0x190);
    if (on == 1) {
        GAMEUTIL_get_1p_left_analog_input_extend(in, in + 1, 0, 0.3f);
        if (*(int *)(c + 0x180) == 0) {
            func_00079220(ctx, c);
            doit_nico_sight_on(c + 0x190, GetWeaponRange(), in[0], in[1]);
        }
        func_00079060((float *)(c + 0x30), c, ctx);
        c[0x50] = on;
        sprWeaponSetMarker(c + 0x30, *(void **)(GetLayoutClass(ctx) + 0x134), 1);
        *(int *)(c + 0x188) = on;
    } else {
        reset_double_spring_interp_cntrl(c + 0x470, 1.0f);
        {
            s128 z = (*(s128 *)ZeroPoint);
            c[0x50] = 0;
            *(s128 *)(c + 0x30) = z;
        }
        sprWeaponSetMarker(0, 0, 0);
    }
}

/* Works out the aim point from the sight-on direction and collision. */
static void func_00079060(Vec4 *out, char *w, void *th)
{
    Vec4 res;
    Vec4 tmp;
    Vec4 hit;
    Vec4 dir;
    float yaw;
    float r;
    char *sight = w + 0x190;
    register Vec4 *pos __asm__("$4");

    yaw = 0.0f;
    r = 1.0f;
    if (!is_enable_reach_src_yaw_nico_sight_on(&yaw, sight, get_merge_yaw_nico_yaw_pitch_cntrl(w + 0x19C))) {
        float a = yaw;
        if (a < 0.0f)
            a = -a;
        r = r - GAMEUTIL_get_dist_ratio(a, 0.17453292012214661f, 0.61086518f);
    }
    doit_double_spring_interp_cntrl(w + 0x470, 0, r, *(float *)(gcGlobalVar + 0x180));
    get_predict_hit_position_nico_sight_on(&hit, sight);
    get_radiate_direction_nico_sight_on(&dir, sight);
    pos = (Vec4 *)(w + 0x4A0);
    scale3Vec(&dir, &dir, dist3(pos, &hit));
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&tmp), "r"(pos), "r"(&dir) : "memory");
    lerp3(&res, &hit, &tmp, *(float *)(w + 0x48C));
    if (distSq3(pos, &res) < 0.01f)
        res.q = hit.q;
    out->q = res.q;
    out->f[3] = 1.0f;
}

/* Fills the sight-on parameters from the player's expression settings. */
static void func_00079220(void *ctx, char *c)
{
    float *P = *(float **)(c + 0x184);
    float f12 = 0.0f;
    float h = P[0x80 / 4] * 0.5f;
    float v = P[0xB4 / 4] * 0.5f;
    int a = 0;
    int b = 0;
    int d = 0;
    float f0 = 0.0f;
    float f1 = 0.0f;
    float f2 = 0.0f;
    float f3 = 0.0f;
    float f4 = 0.0f;
    float f5 = 0.0f;
    float f6 = 0.0f;
    int i0 = 0;
    int i1 = 0;
    int i2 = 0;
    float f7 = 0.0f;
    float f8 = 0.0f;
    float f9 = 0.0f;
    float f10 = 0.0f;
    float f11 = 0.0f;
    int lr, ud;

    get_sight_on_cntrl_param_player_expression(&a, &b, &d, &f0, &f1, &f2, &f3, &f4, &f5, &f6, &i0, &i1, &i2, &f7, &f8,
                                               &f9, &f10, &f11, &f12, ctx);
    set_parameter_nico_sight_on(c + 0x190,
        a,
        b,
        d,
        f0,
        f1,
        f2,
        f3,
        f4,
        f5,
        f6,
        i0,
        i1,
        i2,
        f7,
        f8,
        f9,
        f10,
        f11,
        (*(float **)(c + 0x184))[0x78 / 4],
        (*(float **)(c + 0x184))[0x7C / 4],
        f12,
        h,
        -h,
        (*(float **)(c + 0x184))[0x84 / 4],
        (*(float **)(c + 0x184))[0x88 / 4],
        (*(float **)(c + 0x184))[0x8C / 4],
        (*(float **)(c + 0x184))[0x90 / 4],
        (*(float **)(c + 0x184))[0x94 / 4],
        (*(float **)(c + 0x184))[0x98 / 4],
        (*(float **)(c + 0x184))[0x9C / 4],
        (*(float **)(c + 0x184))[0xA0 / 4],
        (*(float **)(c + 0x184))[0xA4 / 4],
        (*(float **)(c + 0x184))[0xA8 / 4],
        (*(float **)(c + 0x184))[0xAC / 4],
        (*(float **)(c + 0x184))[0xB0 / 4],
        v,
        -v,
        (*(float **)(c + 0x184))[0xB8 / 4],
        (*(float **)(c + 0x184))[0xBC / 4],
        (*(float **)(c + 0x184))[0xC0 / 4],
        (*(float **)(c + 0x184))[0xC4 / 4],
        (*(float **)(c + 0x184))[0xC8 / 4],
        (*(float **)(c + 0x184))[0xCC / 4],
        1,
        1,
        (*(float **)(c + 0x184))[0xD0 / 4],
        (*(float **)(c + 0x184))[0xD4 / 4],
        (*(float **)(c + 0x184))[0xD8 / 4],
        (*(float **)(c + 0x184))[0xDC / 4],
        (*(float **)(c + 0x184))[0xE0 / 4],
        (*(float **)(c + 0x184))[0xE4 / 4]);
    lr = GAMEUTIL_get_sight_on_reverse_cntrlLR_bool();
    ud = GAMEUTIL_get_sight_on_reverse_cntrlUD_bool();
    set_option_parameter_nico_sight_on(c + 0x190, lr, ud, GAMEUTIL_get_sight_on_angle_vel_ratio_float());
}

/* Deletes the harpoon objects and starts the arrow and bow animations. */
static void func_000794E0(void *obj)
{
    char *w = GetSCRCharaAIWorkPtr(obj);
    HarpoonLws *h = (HarpoonLws *)(w + 0x60);

    if (h->c != 0) {
        isysRequestDeleteObj(h->c);
        h->c = 0;
    }
    if (h->b != 0) {
        if (h->b_own == 0) {
            if (h->b_kept == 0)
                isysRequestDeleteObj(h->b);
        } else {
            isysRequestDeleteObj(h->b);
        }
        h->b = 0;
        h->b_kept = 1;
        h->b_own = 0;
    }
    if (h->a != 0) {
        if (h->a_own == 0) {
            if (h->a_kept == 0)
                isysRequestDeleteObj(h->a);
        } else {
            isysRequestDeleteObj(h->a);
        }
        h->a = 0;
        h->a_kept = 1;
        h->a_own = 0;
    }
    if (*(int *)(w + 0x70) == 4)
        *(void **)(w + 0x60) =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_START, obj, SkelFocusDef_PLAYER_HAND_A_R);
    else if (*(int *)(w + 0x70) == 6)
        *(void **)(w + 0x60) =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_SOUND_START, obj,
                                             SkelFocusDef_PLAYER_HAND_A_R);
    else
        *(void **)(w + 0x60) =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_EXP_START, obj, SkelFocusDef_PLAYER_HAND_A_R);
    *(void **)(w + 0x64) =
        _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_BOW_START, obj, SkelFocusDef_PLAYER_HAND_A_L);
    _SCRStartLWS(*(void **)(w + 0x60), -1, 3, w + 0x68);
    _SCRStartLWS(*(void **)(w + 0x64), -1, 3, w + 0x6C);
    func_00076698(w);
}

/* Motion shift callback: deletes the harpoon objects and their LWS handles. */
static void T_00079668(void *obj)
{
    char *w = GetSCRCharaAIWorkPtr(obj);
    HarpoonLws *h = (HarpoonLws *)(w + 0x60);

    if (h->c != 0) {
        isysRequestDeleteObj(h->c);
        h->c = 0;
    }
    if (h->b != 0) {
        if (h->b_own == 0) {
            if (h->b_kept == 0)
                isysRequestDeleteObj(h->b);
        } else {
            isysRequestDeleteObj(h->b);
        }
        h->b = 0;
        h->b_kept = 1;
        h->b_own = 0;
    }
    if (h->a != 0) {
        if (h->a_own == 0) {
            if (h->a_kept == 0)
                isysRequestDeleteObj(h->a);
        } else {
            isysRequestDeleteObj(h->a);
        }
        h->a = 0;
        h->a_kept = 1;
        h->a_own = 0;
    }
    if (*(int *)(w + 0x70) == 4)
        *(void **)(w + 0x60) =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_LOOP, obj, SkelFocusDef_PLAYER_HAND_A_R);
    else if (*(int *)(w + 0x70) == 6)
        *(void **)(w + 0x60) =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_SOUND_LOOP, obj, SkelFocusDef_PLAYER_HAND_A_R);
    else
        *(void **)(w + 0x60) =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_EXP_LOOP, obj, SkelFocusDef_PLAYER_HAND_A_R);
    *(void **)(w + 0x64) =
        _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_BOW_LOOP, obj, SkelFocusDef_PLAYER_HAND_A_L);
    _SCRStartLWS(*(void **)(w + 0x60), -1, 5, w + 0x68);
    _SCRStartLWS(*(void **)(w + 0x64), -1, 5, w + 0x6C);
    w[0x74] = 1;
    w[0x75] = 1;
    func_00076698(w);
}

/* Motion shift callback: releases the harpoon objects toward the aim target. */
static void T_00079800(void *obj)
{
  char *w = GetSCRCharaAIWorkPtr(obj);
  HarpoonLws *h;
  float v[4];
  float *pos;
  void *new_var;
  float *tgt = (float *) (w + 0x4A0);
  { register float *p __asm__("$3") = (float *) (w + 0x30); /* pinned to the original's $v1 */
    __asm__("" : "+r"(p));
    vecSubNormalize(v, p, tgt); }
  h = (HarpoonLws *) (w + 0x60);
  pos = h->b;
  if (pos != 0)
  {
    if (h->b_own == 0)
    {
      if (h->b_kept == 0)
      {
        isysRequestDeleteObj(h->b);
      }
    }
    else
    {
      isysRequestDeleteObj(h->b);
    }
    h->b = 0;
    h->b_kept = 1;
    h->b_own = 0;
  }
  new_var = h->a;
  if (h->a != 0)
  {
    if (h->a_own == 0)
    {
      if (h->a_kept == 0)
      {
        isysRequestDeleteObj(h->a);
      }
    }
    else
    {
      isysRequestDeleteObj(new_var);
    }
    h->a = 0;
    h->a_kept = 1;
    h->a_own = 0;
  }
  *(void **)(w + 0x64) =
      _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_BOW_END, obj, SkelFocusDef_PLAYER_HAND_A_L);
  _SCRStartLWS(*(void **)(w + 0x64), -1, 4, w + 0x6C);
  w[0x75] = 1;
  func_00076698(w);
  SCRSetupArrow1ByPlayer2(obj, *((int *) (w + 0x70)), v, tgt);
}

/* Motion shift callback: as T_00079668, for the harpoon loop. */
static void T_00079AA8(void *obj)
{
    char *w = GetSCRCharaAIWorkPtr(obj);
    HarpoonLws *h = (HarpoonLws *)(w + 0x60);

    if (h->c != 0) {
        isysRequestDeleteObj(h->c);
        h->c = 0;
    }
    if (h->b != 0) {
        if (h->b_own == 0) {
            if (h->b_kept == 0)
                isysRequestDeleteObj(h->b);
        } else {
            isysRequestDeleteObj(h->b);
        }
        h->b = 0;
        h->b_kept = 1;
        h->b_own = 0;
    }
    if (h->a != 0) {
        if (h->a_own == 0) {
            if (h->a_kept == 0)
                isysRequestDeleteObj(h->a);
        } else {
            isysRequestDeleteObj(h->a);
        }
        h->a = 0;
        h->a_kept = 1;
        h->a_own = 0;
    }
    *(void **)(w + 0x60) =
        _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_HARPOON_LOOP, obj, SkelFocusDef_PLAYER_HAND_A_R);
    _SCRStartLWS(*(void **)(w + 0x60), -1, 5, w + 0x68);
    w[0x74] = 1;
    func_00076698(w);
}

/* Motion shift callback: sword hit test, then sends the attack message to what was hit. */
static void T_00079BD8(void *p)
{
    char *w = ((char *(*)())GetSCRCharaAIWorkPtr)() + 0xA0;
    void *g;

    _SCRGetCollisionTwoBoneRay(w, *(int *)(SkelFocusDef_PLAYER_SWORD + 8), *(int *)(SkelFocusDef_PLAYER_SWORDTOP + 8),
                               gcGlobalVar + 0x230, p, func_0007BC80, 0);
    if (!(GetGeometryPointerCharColAttr(w) & 8)) {
        resetAttackPower();
    }
    *(int *)(w + 0x40) = 1;
    g = GetGeometryPointerObject(w);
    SendCharaAttackMsg(p, g, w, 0, (float)getSelectWeapon());
    *(int *)(w + 0x40) = 0;
}

/* Motion shift callback: sword hit test for the dive attack. */
static void T_00079CA0(void *p)
{
    char *w = ((char *(*)())GetSCRCharaAIWorkPtr)() + 0xA0;
    void *g;

    _SCRGetCollisionTwoBoneRay(w, *(int *)(SkelFocusDef_PLAYER_SWORD + 8), *(int *)(SkelFocusDef_PLAYER_SWORDTOP + 8),
                               gcGlobalVar + 0x230, p, func_0007BC80, 0);
    if (!(GetGeometryPointerCharColAttr(w) & 8)) {
        resetAttackPower();
    }
    *(int *)(w + 0x40) = 1;
    g = GetGeometryPointerObject(w);
    SendCharaAttackMsg(p, g, w, 5, (float)getSelectWeapon());
    *(int *)(w + 0x40) = 0;
}

/* Motion shift callback: sword hit effect and sound on a death blow. */
static void T_00079D68(void *o)
{
    char *w = GetSCRCharaAIWorkPtr(o);
    char *g = w + 0xA0;

    CopyGeometryPointer(g, w + 0xF0);
    *(int *)(w + 0x170) = 1;
    *(long *)(w + 0x178) = nico_GetGeometryPointerAttr(g);
    if (*(int *)(w + 0x70) == 9) {
        ExecEff(ScriptRequestEffectDef_COM_TORCHHIT, 0, o, 0, g);
    } else if (*(int *)(w + 0x70) == 3) {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_ICOSWORDHIT, 0, o, 0, g);
        } else {
            ExecEff(ScriptRequestEffectDef_ICOSWORDHIT, 0, o, 0, g);
        }
    } else {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_SWORDHIT, 0, o, 0, g);
        } else {
            ExecEff(ScriptRequestEffectDef_SWORDHIT, 0, o, 0, g);
        }
    }
}

/* Motion shift callback: sword hit effect. */
static void T_00079ED8(void *o)
{
    char *w = GetSCRCharaAIWorkPtr(o);
    char *g = w + 0xA0;

    *(int *)(w + 0x170) = 1;
    *(long *)(w + 0x178) = nico_GetGeometryPointerAttr(g);
    if (*(int *)(w + 0x70) == 9) {
        ExecEff(ScriptRequestEffectDef_COM_TORCHHIT, 0, o, 0, g);
    } else if (*(int *)(w + 0x70) == 3) {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_ICOSWORDHIT, 0, o, 0, g);
        } else {
            ExecEff(ScriptRequestEffectDef_ICOSWORDHIT, 0, o, 0, g);
        }
    } else {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_SWORDHIT, 0, o, 0, g);
        } else {
            ExecEff(ScriptRequestEffectDef_SWORDHIT, 0, o, 0, g);
        }
    }
}

/* Motion shift callback: middle sword hit effect. */
static void T_0007A038(void *o)
{
    char *w = GetSCRCharaAIWorkPtr(o);
    char *g = w + 0xA0;

    *(int *)(w + 0x170) = 1;
    *(long *)(w + 0x178) = nico_GetGeometryPointerAttr(g);
    if (*(int *)(w + 0x70) == 9) {
        ExecEff(ScriptRequestEffectDef_COM_TORCHHIT, 0, o, 0, g);
    } else if (*(int *)(w + 0x70) == 3) {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_ICOSWORDHIT_M, 0, o, 0, g);
        } else {
            ExecEff(ScriptRequestEffectDef_ICOSWORDHIT_M, 0, o, 0, g);
        }
    } else {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_SWORDHIT_M, 0, o, 0, g);
        } else {
            ExecEff(ScriptRequestEffectDef_SWORDHIT_M, 0, o, 0, g);
        }
    }
}

/* Motion shift callback: large sword hit effect. */
static void T_0007A198(void *o)
{
    char *w = GetSCRCharaAIWorkPtr(o);
    char *g = w + 0xA0;

    *(int *)(w + 0x170) = 1;
    *(long *)(w + 0x178) = nico_GetGeometryPointerAttr(g);
    if (*(int *)(w + 0x70) == 9) {
        ExecEff(ScriptRequestEffectDef_COM_TORCHHIT, 0, o, 0, g);
    } else if (*(int *)(w + 0x70) == 3) {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_ICOSWORDHIT_L, 0, o, 0, g);
        } else {
            ExecEff(ScriptRequestEffectDef_ICOSWORDHIT_L, 0, o, 0, g);
        }
    } else {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_SWORDHIT_L, 0, o, 0, g);
        } else {
            ExecEff(ScriptRequestEffectDef_SWORDHIT_L, 0, o, 0, g);
        }
    }
}

/* Motion shift callback: dive sword hit effect. */
static void T_0007A2F8(void *o)
{
    char *w = GetSCRCharaAIWorkPtr(o);

    if (*(int *)(w + 0x70) == 3) {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_ICOSWORDHIT_DIVE, 0, o, 0, w + 0xA0);
        } else {
            ExecEff(ScriptRequestEffectDef_ICOSWORDHIT_DIVE, 0, o, 0, w + 0xA0);
        }
    } else {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_SWORDHIT_DIVE, 0, o, 0, w + 0xA0);
        } else {
            ExecEff(ScriptRequestEffectDef_SWORDHIT_DIVE, 0, o, 0, w + 0xA0);
        }
    }
}

/* Creates the player's memory partition and work area and sets the initial state. */
void nico_playerstart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x1CC3);
    char *c;
    char *w;
    char *wp;
    char *cc;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x1C90, 0x10);
    *(char **)(c + 0x1200) = w;
    wp = WeaponList_SWORD;
    *(char **)(GetCharacterClass(th) + 0x111C) = dldResolveIf((unsigned int *)(wp + 0x14));
    *(char **)(GetCharacterClass(th) + 0x1120) = dldResolveIf((unsigned int *)(wp + 0x18));
    SetLayoutObjDebugResetFunc(th, func_0007C0D0);
    SetLayoutObjSubDispFunc(th, func_0007C700, 0);
    *(int *)(w + 0xD98) = 0;
    MVHIST_Init(w + 0xE00);
    *(char **)w = dldResolveIf(*(unsigned int **)(GetCharacterClass(th) + 0x3F4));
    player_initHangPointWork(w + 0x1AC0);
    player_initAvoidDangerCliffWork(th, w + 0x1BB0);
    player_initSlipEffect(th, w + 0x1C68);
    cc = GetCharacterClass(th);
    SetCollisionEdgeLinkDBFinderCollectStatus(*(int *)(cc + 0xE40), 0, 1, ((char *)YUnitVector), func_0007C828, 1.0f);
    cc[0xB10] = 1;
    cc[0xB11] = 1;
    *(int *)(w + 0x1C60) = 0;
    isysJumpSubThread(nico_player1, w);
}

/* Deletes the previous torch-fall object, then spawns the TORCH_FALL_ANIM layout object at the player's sword node (or
   the layout position when the collision clip finds the path blocked). */
static void func_0007A670(int obj)
{
    int req[16];
    float p[4] __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));
    float scale[4] __attribute__((aligned(16)));
    float quat[4] __attribute__((aligned(16)));
    V4Align8 pos2;
    V4Align8 pos;
    char buf[0x50] __attribute__((aligned(16)));
    char *w = GetSCRCharaAIWorkPtr(obj);
    char *s;
    char *ch;
    PosLayout *lay;

    if (*(int *)(w + 0x150)) {
        isysRequestDeleteObj(*(int *)(w + 0x150));
        *(int *)(w + 0x150) = 0;
    }
    if (DldSysUndefSymbol == SH_GameObjectLEO)
        return;
    pos.v[0] = *(float *)(StageLayout_TORCH_FALL_ANIM + 0x30);
    pos.v[1] = *(float *)(StageLayout_TORCH_FALL_ANIM + 0x34);
    pos.v[2] = *(float *)(StageLayout_TORCH_FALL_ANIM + 0x38);
    pos.v[3] = 1.0f;
    pos2 = pos;
    scale[0] = -*(float *)(StageLayout_TORCH_FALL_ANIM + 0x18);
    scale[1] = *(float *)(StageLayout_TORCH_FALL_ANIM + 0x1C);
    scale[2] = -*(float *)(StageLayout_TORCH_FALL_ANIM + 0x20);
    scale[3] = 1.0f;
    GetQuaternionByDegEulerYXZ(quat, *(float *)(StageLayout_TORCH_FALL_ANIM + 0x24),
                               -*(float *)(StageLayout_TORCH_FALL_ANIM + 0x28),
                               *(float *)(StageLayout_TORCH_FALL_ANIM + 0x2C));
    req[1] = (int)scale;
    req[2] = (int)quat;
    req[3] = (int)&pos2;
    req[0] = 0;
    req[8] = 0;
    req[4] = *(int *)(StageLayout_TORCH_FALL_ANIM + 8);
    req[5] = (int)resourceData((unsigned int *)(StageLayout_TORCH_FALL_ANIM + 0x3C));
    ((union { int i; float f; } *)&req[6])->f = *(float *)(StageLayout_TORCH_FALL_ANIM + 0x40);
    req[7] = *(int *)(StageLayout_TORCH_FALL_ANIM + 0x44);
    req[9] = 0;
    req[10] = 0;
    req[11] = 1;
    req[12] = *(int *)(StageLayout_TORCH_FALL_ANIM + 0x14);
    req[13] = 0;
    req[14] = 0;
    GetMotionNodeQuaternionPos(q, p, obj, *(int *)(SkelFocusDef_PLAYER_SWORD + 8), 1);
    lay = GetLayoutClass(obj);
    ch = GetCharacterClass(obj);
    if (ClipCollisionFinder(buf, lay->pos, p, ch + 0xE20))
        *(s128 *)p = *((PosLayout *)GetLayoutClass(obj))->pos;
    req[0] = (int)((char *)ZeroPoint);
    req[1] = (int)p;
    req[2] = (int)q;
    req[4] = 1;
    *(float *)&req[6] = 5.0f;
    *(int *)(w + 0x150) = loadObj(StageLayout_TORCH_FALL_ANIM + 4, req, rootPtn, gcGlobalVar + 0x280, 0, 4);
}

/* Weapon change for the player: deletes the two held objects at w+0x60 (unless kept and not owned), recreates the
   weapon object, handles dropping weapon 9 and checks the sword change. The empty asm keeps the weapon test after
   the delete branch, as in the Original. */
static void func_0007A8F0(void *obj, int old)
{
    char *w = GetSCRCharaAIWorkPtr(obj);
    WeaponSlots *s = (WeaponSlots *)(w + 0x60);
    void *weapon;

    if (s->obj1 != 0) {
        if (s->own1 == 0) {
            if (s->kept1 == 0)
                isysRequestDeleteObj(s->obj1);
        } else {
            isysRequestDeleteObj(s->obj1);
        }
        s->obj1 = 0;
        s->kept1 = 1;
        s->own1 = 0;
    }
    if (s->obj0 != 0) {
        if (s->own0 == 0) {
            if (s->kept0 == 0)
                isysRequestDeleteObj(s->obj0);
        } else {
            isysRequestDeleteObj(s->obj0);
        }
        s->obj0 = 0;
        s->kept0 = 1;
        s->own0 = 0;
    }
    weapon = s->weapon;
    if (weapon != 0) {
        isysRequestDeleteObj(weapon);
        s->weapon = 0;
        weapon = 0;
    }
    __asm__("" : "+r"(weapon));
    if (weapon == 0)
        s->weapon = SCRSetupWeaponPlayer(obj, s->type);
    if (old == 9) {
        SCRPlayerLostWeapon(9);
        _omakeGetFlagCls(16);
        _omakeSelectFlagCls(16);
        if (*(int *)(w + 0x150) == 0)
            func_0007A670(obj);
    }
    checkChangeWeaponTypeSwordToOther(old, *(int *)(w + 0x70));
}

/* Motion shift callback: drops the torch and takes up the empty hand. */
static void T_0007AA48(void *obj)
{
    char *ai = GetSCRCharaAIWorkPtr(obj);
    char *w;
    char *wl;

    if (*(int *)(ai + 0x70) != 9)
        return;
    func_0007A670(obj);
    if (*(int *)(ai + 0x78) == 0)
        return;
    w = ai + 0x60;
    if (*(void **)(w + 0x18) != 0) {
        isysRequestDeleteObj(*(void **)(w + 0x18));
        *(void **)(w + 0x18) = 0;
    }
    wl = WeaponList_HAND;
    *(char **)(GetCharacterClass(obj) + 0x111C) = dldResolveChar((unsigned int *)(wl + 0x14));
    *(char **)(GetCharacterClass(obj) + 0x1120) = dldResolveChar((unsigned int *)(wl + 0x18));
}

/* Picks the position the player looks at: the boss, or the game camera's interest target. */
static int func_0007ABA0(s128 *out, char *w, void *obj)
{
    void *cam = get_game_camera(get_main_cameraman());
    void *horse;

    if (get_boss_interest_position_game_camera(out, cam) == 1) {
        CharaCtrlSetOutsideScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerWhistle[1]);
        return 1;
    }
    if (*(int *)(w + 0x4B0) == 1 || (motionAttr(obj) == 2 && get_object_interest_mode_target_game_camera(cam) == 1)) {
        if (GAMEUTIL_get_boss_interest_position(out, 1) == 1)
            return 1;
    }
    if (get_game_camera_cur_mode(cam) == 5 ||
        (motionAttr(obj) == 2 && get_object_interest_mode_target_game_camera(cam) == 0)) {
        horse = GAMEUTIL_get_horse_obj();
        if (horse != 0) {
            *out = **(s128 **)(GetLayoutClass(horse) + 0x134);
            return 1;
        }
    }
    return 0;
}
