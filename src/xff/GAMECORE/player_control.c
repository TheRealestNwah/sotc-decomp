#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The player's operation: the per-frame control callbacks, torch, aiming, weapon change and motion shift
 * callbacks.
 *
 * player_control.c, player_script.c and player_motion_shift.c reference each other's statics section-relative, like
 * one Original source file, but some of the calls between them are by name, which one C file cannot reproduce. */

#include "port.h"
#include "script_class.h"
#include "dld.h"
#include "gc_global.h"
#include "boss_status.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/player_operation.h"
#ifdef TARGET_PC
#define is_hit_leave_plane_game_camera(a, ...) ((int (*)())is_hit_leave_plane_game_camera)(a, 0, 0, 0)
#endif
#ifdef TARGET_PC
#define set_parameter_nico_sight_on(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51) \
    ((void (*)(int, int, int, int, int, int, int, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, int, float, float, float, float, float, float, float, float, float, float, float, float, float, float, int, float, float, float, float, float, float))set_parameter_nico_sight_on)(a0, a1, a2, a3, a11, a12, a13, a4, a5, a6, a7, a8, a9, a10, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a44, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a45, a46, a47, a48, a49, a50, a51)
#endif
#ifdef TARGET_PC
#define reset_double_spring_interp_cntrl(a0, a1) ((float (*)(int, float))reset_double_spring_interp_cntrl)(a0, a1)
#endif
#ifdef TARGET_PC
#define doit_double_spring_interp_cntrl(a0, a1, a2, a3) \
    ((float (*)(int, int, float, float))doit_double_spring_interp_cntrl)(a0, a1, a2, a3)
#endif
#ifdef TARGET_PC
#define SCRGetBossPartsDamageFromColAttr(a0, a1) ((int (*)(int, int))SCRGetBossPartsDamageFromColAttr)(a0, a1)
#endif
#ifdef TARGET_PC
#define SCRGetBackStageBossPartsDamageFromColAttr(a0, a1) \
    ((int (*)(int, int))SCRGetBackStageBossPartsDamageFromColAttr)(a0, a1)
#endif

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(void **)((char *)(p) + (o)))
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define ALIGNED __attribute__((aligned(16)))
#define CP(p, o) (*(char **)((char *)(p) + (o)))
#define L(p, o) (*(EE_LONG *)((char *)(p) + (o)))
#define FABS(x) __builtin_fabsf(x)
/* A rate of the motion now playing, or 0 without one. */
#define MOTION_RATE(o, field)                                                                                          \
    (GetAnimationClass(o)->motion != 0 ? GetAnimationClass(o)->motion->field : 0.0f)
/* The same block as vu0_apply, as a macro, so a pinned pointer keeps its register. */
#ifdef TARGET_PC
#define XFORM(dst_, vec_, mat_) \
    { EeReg o0 = EE_REG(dst_); \
        EeReg o1 = EE_REG(vec_); \
        EeReg o2 = EE_REG(mat_); \
        vu0_load(8, EE_ADDR(o1, 0x0)); \
        vu0_load(14, EE_ADDR(o2, 0x0)); \
        vu0_load(15, EE_ADDR(o2, 0x10)); \
        vu0_load(16, EE_ADDR(o2, 0x20)); \
        vu0_load(17, EE_ADDR(o2, 0x30)); \
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0)); \
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1)); \
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2)); \
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3)); \
        vu0_store(EE_ADDR(o0, 0x0), 10); }
#else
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
#endif

static int isPlayerInBossBattleArea(void *obj);
static void updateFaintShakes(PlayerWork *w);
static void findNearestPickUp(PlayerWork *o);
static void updateWeaponChange(PlayerWork *w);
static void checkJumpLandingCollision(PlayerWork *obj);
static void updateHorseNearStatus(PlayerWork *self);
static void func_00076698(PlayerWork *w);
static void updateTorch(PlayerWork *w);
static void checkSwordHit(void *p, PlayerWork *work);
static int pushBackByDamage(void *obj, int *p);
static void playerControlCallBack(void *obj);
static void initPlayerState(PlayerWork *w);
static void func_00078C58(void *o);
static void T_00078DA0(void *obj);
static void updateSightOn(void *ctx, PlayerWork *c);
static void getAimPosition(Vec4 *out, PlayerWork *w, void *th);
extern void *ScriptAnimationObjDef_ARROW_START;
extern void *ScriptAnimationObjDef_ARROW_SOUND_START;
extern void *ScriptAnimationObjDef_ARROW_EXP_START;
extern void *ScriptAnimationObjDef_BOW_START;
static void func_00079220(void *ctx, PlayerWork *c);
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
static void dropTorch(int obj);
static void func_0007A8F0(void *obj, int old);
static void T_0007AA48(void *obj);
static int func_0007ABA0(s128 *out, PlayerWork *w, void *obj);
extern int func_0007BC80(void *surface);
extern int func_0007BE98(void *self, void *g);
extern void func_0007BFD8(void *obj);
extern void func_0007C0D0(void *obj);
extern void func_0007C1C0(void *c, char *o);
extern void func_0007C700(void);
extern int func_0007C828(char *obj, int *db);

static inline void quatToMatrix(void *m, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(q);
        EeReg o1 = EE_REG(m);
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
        vu0_store(EE_ADDR(o1, 0x0), 14);
        vu0_store(EE_ADDR(o1, 0x10), 15);
        vu0_store(EE_ADDR(o1, 0x20), 16);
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         :
                         : "r"(q), "r"(m));
#endif
}

static inline void quatPosMatrix(void *m, void *q, void *position)
{
    quatToMatrix(m, q);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(position);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(position)
                         : "memory");
#endif
}

static inline void turnQuat(void *out, void *q, float angle)
{
    Vec4 turn;

    SetQuaternionByAxisRotateVWithNoRegularize(
        &turn, (int)-((unsigned int)(int)(angle * 32768.0f / 180.0f) << 16) >> 16, &(*(Vec4 *)YUnitVector));
    vu0_quatMul(out, q, &turn);
}

static inline float distSq1(float *a, float *b)
{
    register float *pa_ REGPIN("$4") = a;
    register float *pb_ REGPIN("$3") = b;
    int bits;
    float f;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = {{0}};
        EeReg o2 = EE_REG(pa_);
        EeReg o3 = EE_REG(pb_);
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_load(6, EE_ADDR(o3, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        o0 = vu0_qmfc2(7);
        o1 = o0;
        EE_OUT(bits, o0);
        EE_OUT(f, o1);
    }
#else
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
#endif
    return f;
}

static inline float distSq2(float *a, float *b)
{
    register float *pa_ REGPIN("$3") = a;
    register float *pb_ REGPIN("$4") = b;
    int bits;
    float f;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = {{0}};
        EeReg o2 = EE_REG(pa_);
        EeReg o3 = EE_REG(pb_);
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_load(6, EE_ADDR(o3, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        o0 = vu0_qmfc2(7);
        o1 = o0;
        EE_OUT(bits, o0);
        EE_OUT(f, o1);
    }
#else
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
#endif
    return f;
}

/* No horse, or one whose stage area isn't loaded */
static inline void updateHorseExist(void *th)
{
    char *chr = GetCharacterClass(th);
    int none = 0;
    void *horse = nico_GetPlayerCharacterRidingHorseObject(th);

    if (horse == 0 || ((ObjCharacter *)GetCharacterClass(horse))->areaCheck == 0 ||
        StageManagerCheckAreaExist(((ObjLayout *)GetLayoutClass(horse))->worldPos) != 0)
        none = 1;
    chr[0x534] = none;
}

static inline void updateCollision(void *self, PlayerWork *w, char *hist)
{
    int jump = 1;
    void *th;
    int mode;

    MVHIST_Update(hist, self);
    th = isysGetThisSubThread();
    mode = ((ObjCharacter *)GetCharacterClass(th))->controlMode;
    if (mode != ControlMode_PLAYER_JUMP_ATTACK && mode != ControlMode_PLAYER_JUMP &&
        mode != ControlMode_PLAYER_RUN_FALL && mode != ControlMode_PLAYER_HANG_AFTER_FALL)
        jump = mode == ControlMode_PLAYER_JUMP_WATER;
    ColCont_Update(w->colCont, th, jump);
    ColCont2_Update(w->colCont2, th);
    D_0017AE80 = *(EE_LONG *)w->colCont2;
    D_0017AE88 = *(int *)((char *)w + 0xDE0);
}

static inline void updateFlyWeaponLock(void *th, PlayerWork *w)
{
    if (w->lockFlyWeapon == 1) {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerLockBeginFlyWeapon->status);
        if (GAMEUTIL_is_push_or_down_1p_button(0, *(int *)(GetPlayerControlButtonContext() + 0xC)) == 0)
            w->lockFlyWeapon = 0;
    } else {
        CharaCtrlResetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerLockBeginFlyWeapon->status);
    }
}

static inline void updateNodePos(void *th, PlayerWork *w)
{
    char *kind = GAMEUTIL_get_motion_kind(th);

    if (kind != 0 && ((MotionKind *)kind)->fixed == 1)
        GetMotionNodeQuaternionPos((char *)&w->nodeQuat, (char *)&w->nodePos, th, 0x10000, 1);
}

static inline void updatePickUp(PlayerWork *w)
{
    void *th = isysGetThisSubThread();
    int index = 0;
    float dist;

    if (chkPossessWeapon(9) == 0) {
        void *obj = SearchNearestObjByGroup(&gcGlobalVar.grp288[2], ((ObjLayout *)GetLayoutClass(th))->worldPos, &index, &dist);

        if (obj != 0) {
            float range = w->param->pickUpRange;

            register void *self REGPIN("$4") = th;

            if (dist < range * range) {
                w->pickUp = obj;
                CharaCtrlSetScriptCtrlStatus(self, ScriptCtrlDef_SCRPlayerPickUp->status);
            }
        }
    }
}

static inline void updateSwordExtract(PlayerWork *w)
{
    void *th = isysGetThisSubThread();
    MotionState *anim = GetAnimationClass(th);
    int n = SH_SwordExtractMotListDEFAULT.count;
    MotListItem *item = SH_SwordExtractMotListDEFAULT.items;
    int i;

    for (i = 0; i < n; i++, item++) {
        if (anim->motion == dldResolve(&item->ref)) {
            float rate = anim->inverseStretch;
            float start = anim->prevFrame * rate;
            float end = anim->frame * rate;

            if (start < item->time && item->time <= end) {
            ExecEff(ScriptRequestEffectDef_SWORDEXTRACT, 0, th, 0, w->hit);
            return;
            }
        }
    }
}

static inline int isButtonPushed(char *g, PadManager *pad)
{
    int bit = 1 << ((GcGlobalVar *)g)->button[2];

    return pad->push & bit;
}

static inline void updateAvoid(PlayerWork *w)
{
    void *th = isysGetThisSubThread();
    PadManager *pad = &(*(PadManager *)&padManagerData);
    GcGlobalVar *g = &gcGlobalVar;
    int bit = 1 << g->button[6];

    if (pad->push & bit) {
        w->avoidTime = 0.2f;
    } else if (pad->down & bit) {
        w->avoidTime -= g->gameDelta;
        w->avoidTime = w->avoidTime <= 0.0f ? 0.0f : w->avoidTime;
    } else {
        w->avoidTime = 0.0f;
    }
    if (!(__gameMode & 1) && w->avoidTime > 0.0f && isButtonPushed(((char *)&gcGlobalVar), &(*(PadManager *)&padManagerData)))
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerAvoid->status);
}

static inline void updateJump(PlayerWork *w)
{
    void *th = isysGetThisSubThread();
    PlayerParam *prm = w->param;

    if (updatePowerWork(th, prm->heapPower, prm->heapPower2, prm->jumpPower)) {
        if (getAttackPowerRatio() < 0.33f)
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerJumpLow->status);
        else if (getAttackPowerRatio() < 0.66f)
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerJumpMiddle->status);
        else
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerJumpHigh->status);
    }
}

static inline void updateBoss(void)
{
    void *th = isysGetThisSubThread();
    void *obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_BOSS]);

    if (obj != 0 && bossStatBootChk() > 0) {
        BossStatus *boss = bossStatGetActiveBoss();

        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerBossExist->status);
        if (boss != 0) {
            ObjLayout *me = GetLayoutClass(th);
            ObjLayout *it = GetLayoutClass(obj);

            if (vu0_distXZ(me->worldPos, it->worldPos) <= boss->nearDist)
                CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerBossNear->status);
        }
    }
}

static inline void updateParachute(void)
{
    void *th = isysGetThisSubThread();

    if (_omakeSelectFlagChk(0x18))
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerParachute->status);
}

static inline void updateWhistle(void *th)
{
    void *obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_BOSS]);
    void *cam = get_game_camera(get_main_cameraman());
    int mode = get_object_interest_mode_target_game_camera(cam);

    if (obj == 0 || isPlayerInBossBattleArea(th) == 0) {
        if (mode == 1)
            set_object_interest_mode_target_game_camera(cam, 0);
    } else {
        if (mode == 0)
            set_object_interest_mode_target_game_camera(cam, 1);
        CharaCtrlSetOutsideScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerWhistle->status);
    }
}

static inline void setAccess(PlayerWork *w, int on)
{
    if (w->held.arrow != 0) {
        if (!w->held.arrowOwned) {
            if (w->held.arrowDone == 0)
                SetScriptAnimationObjAccessSwitch(w->held.arrow, on);
        } else
            SetScriptAnimationObjAccessSwitch(w->held.arrow, on);
    }
    if (w->held.bow != 0) {
        if (!w->held.bowOwned) {
            if (w->held.bowDone == 0)
                SetScriptAnimationObjAccessSwitch(w->held.bow, on);
        } else
            SetScriptAnimationObjAccessSwitch(w->held.bow, on);
    }
}

static inline void torchReset(Torch *t)
{
    t->lit = 0;
    t->time = 0.0f;
    t->limit = 0.0f;
    t->out = 0;
    if (t->anim != 0) {
        isysRequestDeleteObj(t->anim);
        t->anim = 0;
    }
    t->animDone = 0;
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    vu0_quatToRotation(out, quat);
    vu0_setTrans(out, pos);
}

static inline void placementMatrix(void *m, void *q, void *position)
{
    register void *place REGPIN("$5") = position;

    quatToMatrix(m, q);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(place);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(place)
                         : "memory");
#endif
}

static inline float len2xz(void *v)
{
    float d;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(v);
        EeReg r2 = {{0}};
        vu0_load(7, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(7), VU0_X | VU0_Z, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        r2 = vu0_qmfc2(7);
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
#endif
    return d;
}

/* Turns the layout's root to face against a world direction. */
static inline void turnAgainst(char *layout, void *dir)
{
    FMatrix m ALIGNED;
    FVec4 local ALIGNED;
    FVec4 turn ALIGNED;

    quatToMatrix(&m, CP(layout, 0x13C));
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&m.row[3]);
        vu0_store(EE_ADDR(o0, 0x0), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&m.row[3]) : "memory");
#endif
    vu0_invert(&m, &m);
    vu0_apply(&local, &m, dir);
    local.f[1] = 0.0f;
    vu0_normalize3(&local, &local);
    vu0_scale3(&local, &local, -1.0f);
    GetYRotQuaternionFromDir(&turn, &local);
    vu0_quatMul(&turn, CP(layout, 0x13C), &turn);
    SetLayoutClassRootQuaternion(layout, &turn);
}

static inline void geometryPlacement(FVec4 *at, void *geometry) { GetGeometryPointerQuatPos(at, geometry); }

static inline int checkUnder(FVec4 *top, FVec4 *bottom) {
    return CheckUnderVariableXZSurface(0, top, bottom, &gcGlobalVar.collisionGroups[OBJ_PLAYER]);
}

static inline void updateGeoDynamics(void *obj)
{
    PlayerWork *work = GetSCRCharaAIWorkPtr(obj);
    ObjCharacter *cc = GetCharacterClass(obj);

    if (work->lastHasParent != 0 && cc->hasParent != 0 && (work->lastParentAttr & 1) == 1 && (L(cc, 0x690) & 1) != 1)
        ResetCharacterObjGeoDynamics(obj);
    work->lastHasParent = cc->hasParent;
    work->lastParentAttr = L(cc, 0x690);
}

static inline void rotQuatZ(float *d, void *a, short ang)
{
    float r[4] __attribute__((aligned(16)));

    SetQuaternionByAxisRotateVWithNoRegularize(r, ang, ((char *)&ZUnitVector));
    vu0_quatMul(d, a, r);
}

static inline void scale3Vec(Vec4 *out, Vec4 *a, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG((float)(s));
        EeReg r2 = {{0}};
        r2 = o2;
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, r2);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("mfc1 $2, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "f"(s) : "$2", "memory");
#endif
}

static inline void lerp3(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    register int ti REGPIN("$8");
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG((float)(t));
        o0 = o1;
        EE_OUT(ti, o0);
    }
#else
    __asm__("mfc1 %0, %1" : "=r"(ti) : "f"(t));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg o3 = EE_REG(ti);
        vu0_qmtc2(7, o3);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZ, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(5), VU0_XYZ, VF(6), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("qmtc2.ni %3, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "r"(ti) : "memory");
#endif
}

static inline float distSq3(Vec4 *a, Vec4 *b)
{
    int bits;
    float f;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = {{0}};
        EeReg o2 = EE_REG(a);
        EeReg o3 = EE_REG(b);
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_load(6, EE_ADDR(o3, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        o0 = vu0_qmfc2(7);
        o1 = o0;
        EE_OUT(bits, o0);
        EE_OUT(f, o1);
    }
#else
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
#endif
    return f;
}

inline static void vecSubNormalize(float *out, float *a, float *b)
{
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(out);
    EeReg o1 = EE_REG(a);
    EeReg o2 = EE_REG(b);
    vu0_load(5, EE_ADDR(o1, 0x0));
    vu0_load(6, EE_ADDR(o2, 0x0));
    vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
    vu0_store(EE_ADDR(o0, 0x0), 7);
    vu0_load(5, EE_ADDR(o0, 0x0));
    vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
    vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
    vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
    vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
    vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
    vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
    vu0_store(EE_ADDR(o0, 0x0), 5);
}
#else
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
#endif
}

static inline unsigned int motionAttr(void *obj)
{
    MotionDef *m = GAMEUTIL_get_motion_kind(obj);

    return m != 0 ? (m->flags6C >> 15) & 7 : 0;
}

/* A test ball that rolls after the player's arrow, or after the player when no arrow is flying. */
void physicalOp(void)
{
    int me = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x33);
    char *target = 0;
    float speed = 0.0f;
    float accel = 3.0f;
    ScriptLayout *script;
    ObjLayout *layout;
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

    GetScriptLayoutClass(me)->partition = part;
    SetScriptLayoutObjLetterProcMode(me, 1);
    script = GetScriptLayoutClass(me);
    ((ScriptLayout *)script)->work = _SCRMallocAlign(part, 0, 0x10);
    scrRunM(1);
    player = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    SCRPlayerGetWeapon(5);
    SCRPlayerGetWeapon(4);
    SCRPlayerGetWeapon(1);
    ball = _SCRSetupLWS(ScriptAnimationObjDef_BALL_STOP, 0, (char *)((ObjLayout *)GetLayoutClass(me))->worldPos,
                        (char *)((ObjLayout *)GetLayoutClass(me))->worldQuat,
                        me);
    layout = GetLayoutClass(ball);
    pos.q = *(s128 *)layout->worldPos;
    quat.q = *(s128 *)layout->worldQuat;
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
                goal.q = *(s128 *)((ObjLayout *)target)->worldPos;
                dist = vu0_length3b(target + 0x30);
            }
            vu0_sub4(&diff, &goal, &pos);
            if (speed < dist * ScrParam_maxSpeed->value && dist > 0.5f)
                speed += accel * gcGlobalVar.gameDelta;
            else {
                speed += -accel * gcGlobalVar.gameDelta;
                if (speed < 0.0f)
                    speed = 0.0f;
            }
            quatPosMatrix(&m, layout->worldQuat, &pos);
            ASM_BARRIER("");
            vu0_scale4(&step, &ZUnitVector, speed * gcGlobalVar.gameDelta);
            step.f[3] = 0.0f;
            vu0_apply(&step, &m, &step);
            vu0_add4(&pos, &step, &pos);
            iosInverseMatrix(&inv, &m);
            vu0_apply(&local, &inv, &diff);
            limit = ScrParam_rotateAngleMax->value;
            angle = SCRGetXZAngle(&local) * 180.0f / 3.1415927f;
            if (ABS(angle) > limit * gcGlobalVar.gameDelta) {
                turn = limit * gcGlobalVar.gameDelta;
                if (angle < 0.0f)
                    turn = -turn;
            } else
                turn = angle * gcGlobalVar.gameDelta;
            turnQuat(&quat, layout->worldQuat, turn);
        }
        pos.f[1] = 0.5f + ABS(iosGetSinf(gcGlobalVar.gameTime *
                                         8.0f) *
                              0.25f * speed);
        SCRSetLWSGeometry(ball, 0, &pos, &quat);
        scrRunM(1);
    }
}

/* Whether the player's position is inside the active boss's judge volume. */
static int isPlayerInBossBattleArea(void *obj)
{
    char work[0x60];
    BossStatus *boss = bossStatGetActiveBoss();

    if (boss != 0 && dldData(&boss->battleArea) != 0) {
        int *vol = dldData(&boss->battleArea);

        if (vol[2] != 0 && dldResolve(&boss->battleAreaPart) != 0)
            return CheckPositionInsideOfJudgeVolumeObject(work, (void *)vol[2], &boss->battleAreaPart,
                                                          ((ObjLayout *)GetLayoutClass(obj))->worldPos);
    }
    return 0;
}

/* Fainted player: counts left stick reversals. */
static void updateFaintShakes(PlayerWork *w)
{
    float x, y;
    int *faint = &ControlMode_PLAYER_FAINT;
    void *thread = isysGetThisSubThread();
    PadData *pad;

    GAMEUTIL_get_1p_left_analog_input(&x, &y);
    if (*faint == ((CharaClass *)GetCharacterClass(thread))->controlMode) {
        if (w->faintLastX * x <= 0.0f && __builtin_fabsf(x) > 0.7f) {
            w->faintLastX = x;
            w->faintShakes++;
            w->faintLastY = y;
        }
        if (w->faintLastY * y <= 0.0f && __builtin_fabsf(y) > 0.7f) {
            w->faintLastX = x;
            w->faintLastY = y;
            w->faintShakes++;
        }
        pad = &padManagerData;
        if (pad->trig & 0x40)
            w->faintShakes++;
        if (pad->trig & 0x10)
            w->faintShakes++;
        if (pad->trig & 0x80)
            w->faintShakes++;
        if (pad->trig & 0x20)
            w->faintShakes++;
        w->faintElapsed += gcGlobalVar.gameDelta;
        if (!(w->param->faintTime < w->faintElapsed + (float)w->faintShakes * w->param->faintShakeRate))
            CharaCtrlSetScriptCtrlStatus(thread, ScriptCtrlDef_SCRPlayerFaintLoop->status);
    } else {
        w->faintLastX = x;
        w->faintLastY = y;
        w->faintElapsed = 0.0f;
        w->faintShakes = 0;
    }
}

/* Picks the nearest pickup within squared range 1.0 of the player: first over the item group, then, when none was
   found, over fruit-group members whose control mode is FRUIT_LAND or GEX_TAIL_DEATH. The loops must be
   `for (; g; g = next(g)) { cur = *g; ... }` (the exit loads the last cur for isysGroupForExit); the pointers are
   pinned to s0/s1. The distance is one VU0 asm (early-clobber output, mtc1 inside it so c.lt.s follows right
   after), in two copies with operands pinned to a0/v1 and v1/a0. */
static void findNearestPickUp(PlayerWork *o)
{
    int cur = 0;
    int best = 0;
    int self;
    float bd;
    register int *g REGPIN("$17");
    register Layout *l REGPIN("$16");
    float d;
    float *pa;
    float *pb;
    register int *g2 REGPIN("$16");
    register Layout *l2 REGPIN("$17");

    self = isysGetThisSubThread();
    bd = RO_0017E224;
    g = isysGroupForFirst(&gcGlobalVar.grp288[7], 0);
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
        *(int *)&o->foundItem = best;
        CharaCtrlSetScriptCtrlStatus(self, ScriptCtrlDef_SCRPlayerItemPickUp->status);
        return;
    }
    cur = 0;
    g2 = isysGroupForFirst(&gcGlobalVar.grp288[6], 0);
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
        *(int *)&o->foundItem = best;
        CharaCtrlSetScriptCtrlStatus(self, ScriptCtrlDef_SCRPlayerFruitPickUp->status);
    }
}

/* Weapon change: while a weapon-change motion plays, the next and previous buttons step the chosen weapon (nextWeapon)
   and play the cursor sound; afterwards the choice becomes the current weapon. The explicit returns after
   the final calls give the sibling-call `j`. nico_player1's delay slots depend on this function being defined first. */
static void updateWeaponChange(PlayerWork *w)
{
    void *t = isysGetThisSubThread();
    MotionState *anim = GetAnimationClass(t);
    int played;

    if (chkMotionList((int)anim->motion, SH_WeaponChangeMotList2DEFAULT) != 0) {
        int pad;
        int one;
        GcGlobalVar *g;

        if (w->weaponIconMax != 0)
            return;
        g = &gcGlobalVar;
        pad = (*(PadManager *)&padManagerData).push;
        one = 1;
        played = 0;
        if (pad & (one << g->button[1])) {
            char *s = w->sightOn;

            if (is_doing_nico_sight_on(s) == one)
                end_nico_sight_on(s);
            w->nextWeapon = selectWeaponNext(w->nextWeapon);
            played = 1;
        } else if (pad & (one << g->button[0])) {
            char *s = w->sightOn;

            if (is_doing_nico_sight_on(s) == one)
                end_nico_sight_on(s);
            w->nextWeapon = selectWeaponBefore(w->nextWeapon);
            played = 1;
        }
        CharaCtrlSetScriptCtrlStatus(t, ScriptCtrlDef_SCRPlayerWeaponChangeExec->status);
        if (played) {
            sePlaySystemSound(SeList_cursor);
            return;
        }
    } else {
        int old;

        w->weaponIconMax = 0;
        if (GetCharacterClass(t)[0x360] == 0)
            return;
        if (chkMotionList((int)anim->prevMotion, SH_WeaponChangeMotList2DEFAULT) == 0)
            return;
        if (chkMotionList((int)anim->motion, SH_WeaponChangeMotList2DEFAULT) != 0)
            return;
        old = w->held.weapon;
        w->held.weapon = w->nextWeapon;
        func_0007A8F0(t, old);
        return;
    }
}

/* While the player jumps or falls, probes the collision around the current position. */
static void checkJumpLandingCollision(PlayerWork *obj)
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
    mode = ((ObjCharacter *)GetCharacterClass(th))->controlMode;
    if (mode == ControlMode_PLAYER_JUMP || mode == ControlMode_PLAYER_RUN_FALL) {
        vu0_scale3(v, YUnitVector, -obj->param->diveProbeDepth);
        vu0_add4(v, v, ((ObjLayout *)GetLayoutClass(th))->worldPos);
        v[3] = 1.0f;
        if (CheckUnderVariableXZSurface(&hit, ((ObjLayout *)GetLayoutClass(th))->worldPos, v, &gcGlobalVar.collisionGroups[OBJ_PLAYER])) {
            pos = hit.pos;
            vu0_sub4(d, pos, ((ObjLayout *)GetLayoutClass(th))->worldPos);
            len = vu0_length3b(d);
            r = obj->param->diveHeight;
            if (r * r < len) {
                if (SCRGetCollision(col, ((ObjLayout *)GetLayoutClass(th))->worldPos, hit.pos, &gcGlobalVar.collisionGroups[OBJ_PLAYER]) == 0)
                    CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerDive->status);
            }
        }
    }
}

/* Sets the player's horse-near control status from the distance to the horse. */
static void updateHorseNearStatus(PlayerWork *self)
{
    int th = isysGetThisSubThread();
    int horse = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]);
    ObjLayout *l1;
    ObjLayout *l2;
    float dist;
    PlayerParam *cfg;

    if (horse != 0) {
    l1 = GetLayoutClass(th);
    l2 = GetLayoutClass(horse);
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(l2->worldPos);
        EeReg o2 = EE_REG(l1->worldPos);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_X | VU0_Z, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[0]);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(dist, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dist) : "r"(l2->worldPos), "r"(l1->worldPos) : "$2", "memory");
#endif
    cfg = self->param;
    if (dist <= cfg->horseNearDist) {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorseNear->status);
    } else if (dist <= cfg->horseMiddleDist) {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorseMiddleDistance->status);
    } else {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorseFar->status);
    }
    if (dist < 3.0f && ControlMode_HORSE_DEFAULT == ((ObjCharacter *)GetCharacterClass(horse))->controlMode) {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorsePat->status);
    }
    if (ControlMode_HORSE_DEATH == ((ObjCharacter *)GetCharacterClass(horse))->controlMode ||
        ControlMode_HORSE_DEATH_DOWN == ((ObjCharacter *)GetCharacterClass(horse))->controlMode) {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorseDead->status);
    }
    } else {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerHorseFar->status);
    }
}

/* Turns script-animation access off (when omake select flag 7 is set) or on for both linked objects. */
static void func_00076698(PlayerWork *w)
{
    isysGetThisSubThread();
    if (_omakeSelectFlagChk(7))
        setAccess(w, 0);
    else
        setAccess(w, 1);
}

/* Per-frame torch update: burn time, lighting and going out. */
static void updateTorch(PlayerWork *w)
{
#ifdef TARGET_PC
    /* One block, as the PS2's frame lays these out: the hit written into buf
     * and the pointer written into geo2 both run on into what follows. */
    struct { s128 buf[4]; s128 geo2[1]; s128 pos[1]; QV top; s128 quat[1]; } frame __attribute__((aligned(16)));
#define buf frame.buf
#define geo2 frame.geo2
#define pos frame.pos
#define top frame.top
#define quat frame.quat
#else
    s128 buf[4];
    s128 geo2[1];
    s128 pos[1];
    QV top;
    s128 quat[1];
#endif
    void *th = isysGetThisSubThread();

    if (w->torch.out != 0 && w->torch.animDone != 0) {
        w->torch.lit = 0;
        w->torch.time = 0.0f;
        w->torch.out = 0;
        w->torch.anim = 0;
    }
    if (0.0f < w->torch.time) {
        w->torch.time += gcGlobalVar.gameDelta;
    }
    if (w->torch.lit == 0) {
        if (0.0f < w->torch.time && w->held.weapon == 9) {
            w->torch.anim = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_TORCH_LOOP, th,
                                                            (int)((int *)SkelFocusDef_PLAYER_SWORD));
            _SCRStartLWS(w->torch.anim, -1, 5, 0);
            w->torch.lit = 1;
        }
    }
    if (w->torch.lit == 0) {
        return;
    }
    if (w->torch.out == 0) {
        if (w->torch.limit - w->param->torchFadeTime <= w->torch.time || GAMEUTIL_is_swimming_now(th)) {
            torchExtinguished(th);
        } else {
            if (w->torchObj == 0) {
                GetMotionNodeQuaternionPos(quat, pos, th, ((int *)SkelFocusDef_PLAYER_SWORDTOP)[2], 1);
            } else {
                pos[0] = *(s128 *)((ObjLayout *)GetLayoutClass(w->torchObj))->worldPos;
            }
            top.q = pos[0];
            top.f[1] += 20.0f;
            if (CheckUnderVariableXZSurface(buf, &top, pos, &gcGlobalVar.collisionGroups[OBJ_PLAYER])) {
                torchExtinguished(th);
            }
        }
    }
    if (w->torch.anim != 0) {
        if (w->torchObj != 0) {
            SetGeometryPointerNodePosState(buf, w->torchObj, 0, ((char *)IdentityQuaternion), ((char *)ZeroPoint));
            SCRSetLWSGeometry(w->torch.anim, buf, ((char *)ZeroPoint), ((char *)IdentityQuaternion));
        } else if (w->held.weapon != 9) {
            torchReset(&w->torch);
        } else {
            s128 *g = geo2;
            SetGeometryPointerNodePosState(g, th, ((int *)SkelFocusDef_PLAYER_SWORD)[2], ((char *)IdentityQuaternion),
                                           ((char *)ZeroPoint));
            SCRSetLWSGeometry(w->torch.anim, g, ((char *)ZeroPoint), ((char *)IdentityQuaternion));
        }
    }
}
#ifdef TARGET_PC
#undef buf
#undef geo2
#undef pos
#undef top
#undef quat
#endif

/* Ray test along the sword bones and handling of what it hits. */
static void checkSwordHit(void *p, PlayerWork *work)
{
    char *w = work->hit;
    unsigned EE_LONG attr;
    void *obj;
    int dmg;
    int dmg2;

    if (work->keepHitAttr)
        work->keepHitAttr = 0;
    else
        work->hitAttr = 0;
    if (!_SCRGetCollisionTwoBoneRay(w, SkelFocusDef_PLAYER_SWORD->node,
                                    SkelFocusDef_PLAYER_SWORDTOP->node, &gcGlobalVar.collisionGroups[OBJ_PLAYER], p,
                                    func_0007BC80,
                                    0))
        return;
    attr = GetGeometryPointerCharColAttr(w);
    if ((attr & 8) || (attr & 0x7C00) == 0x2000 || (attr & 0x7C00) == 0x3800 ||
        (attr & (0xFE00ULL << 38)) == (0x9000ULL << 38)) {
        if (*(int *)(w + 0x40) == 1) {
            obj = GetGeometryPointerObject(w);
            SendCharaAttackMsg(p, obj, w, 0, (float)getSelectWeapon());
            *(int *)(w + 0x40) = 0;
        }
        CharaCtrlSetScriptCtrlStatus(p, ScriptCtrlDef_SCRPlayerAttackSuccess->status);
        obj = GetGeometryPointerObject(w);
        if (obj != SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_BOSS]))
            return;
        dmg = SCRGetBossPartsDamageFromColAttr(attr, obj);
        dmg2 = SCRGetBackStageBossPartsDamageFromColAttr(attr, obj);
        if (dmg != 0 && IsBossDeathNextAttack(obj, SCRGetBossWork(obj), dmg, dmg2, 0)) {
            CopyGeometryPointer(work->deathBlow, w);
            CharaCtrlSetScriptCtrlStatus(p, ScriptCtrlDef_SCRPlayerFinishAttack->status);
        }
        return;
    }
    if ((attr & 0xF80000008ULL) == (0xE000ULL << 19))
        CharaCtrlSetScriptCtrlStatus(p, ScriptCtrlDef_SCRPlayerAttackFail2->status);
    CharaCtrlSetScriptCtrlStatus(p, ScriptCtrlDef_SCRPlayerAttackFail->status);
}

/* Moves the node of the dld element at p[0x14] with the object's geometry pointer. */
static int pushBackByDamage(void *obj, int *p)
{
    Quad res;
    Quad m[4];
    Quad inv[4];
    Quad qp[2];
    V4 v;
    V4 w;
    char *e;
    ObjLayout *lc;

    if (p[0] != 1 || p[0x14] == 0)
        return -1;
    e = dldResolve((unsigned int *)(p[0x14] + 0x24));
    if (e == 0)
        return 0;
    lc = GetLayoutClass(obj);
    GetGeometryPointerQuatPos(qp[0], p + 4);
    {
        float *mp = m[0];
        ASM_COPY(mp, mp);
        quatPosToMatrix(mp, qp[0], qp[1]);
    }
    vu0_invert(inv[0], m[0]);
    switch (*(int *)e) {
    case 2:
        w.x = *(float *)(e + 4);
        w.y = *(float *)(e + 8);
        w.z = *(float *)(e + 0xC);
        w.w = 0.0f;
        v = w;
        ExchangeLWVector(&v, &v);
        vu0_apply(res, m[0], &v.x);
        return 0;
    case 3:
        vu0_sub3(res, lc->worldPos, m[3]);
        vu0_normalize3(res, res);
        vu0_scale3(res, res, *(float *)(e + 0xC));
        return 0;
    case 4:
        vu0_sub3(res, lc->worldPos, m[3]);
        res[3] = 0.0f;
        vu0_apply(&w.x, inv[0], res);
        w.y = 0.0f;
        vu0_normalize3(&w.x, &w.x);
        vu0_scale3(&w.x, &w.x, *(float *)(e + 0xC));
        w.y = *(float *)(e + 8);
        vu0_apply(res, m[0], &w.x);
        return 0;
    }
    return -1;
}

/* The player's control callback: takes the damage received, then updates health and grip. */
static void playerControlCallBack(void *obj)
{
    FVec4 pos ALIGNED;
    FVec4 a ALIGNED;
    FVec4 b ALIGNED;
    PlayerWork *work = GetSCRCharaAIWorkPtr(obj);
    DamageClass *damage;
    float hp;
    int resting;

    checkSwordHit(obj, work);
    hp = getPlayerHp();
    work->damageTurned = 0;
    damage = GetDamageClass(obj);
    switch (damage->state) {
    case 2:
        if (damage->directPower == -3) {
            float height = damage->directDamage;
            PlayerParam *param = work->param;

            if (param->deadlyFall <= height)
                setPlayerHp(0.0f);
            else if (param->hurtFall < height)
                addPlayerHp(-(height - param->hurtFall) * 100.0f / (param->deadlyFall - param->hurtFall));
        } else if (damage->directPower == -4)
            addPlayerHp(-damage->directDamage);
        break;
    case 1: {
        char *layout = GetLayoutClass(obj);

        GetGeometryPointerPosition(&pos, damage->hit);
        vu0_sub4(&a, ((ObjLayout *)layout)->worldPos, &pos);
        vu0_normalize3(&b, &a);
        vu0_scale3(&a, &b, damage->damage * work->param->knockBack + 1.0f);
        if (GetDamagerClassDamageSheetType(damage) == 2)
            setPlayerHp(0.0f);
        else if (damage->def != 0 && 0.0f < damage->damage) {
            char *cc = GetCharacterClass(obj);
            int type;

            addPlayerHp(-damage->damage);
            if (dldResolve(&damage->def->effect) != 0)
                ExecEff(&damage->def->effect, obj, obj, 0, 0);
            if (work->riding == 0 && ((ObjCharacter *)cc)->controlMode != ControlMode_PLAYER_PRAY) {
                FVec4 *axis;

                switch (damage->def->turn) {
                case 0x21:
                    if (0.01f * 0.01f < len2xz(&a)) {
                        turnAgainst(layout, &b);
                        work->damageTurned = 1;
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
                    register FVec4 *world REGPIN("$4");

                    do {
                        geometryPlacement(at, damage->hit);
                    } while (0);
                    placementMatrix(&m, &at[0], &at[1]);
                    world = &dir;
                    XFORM(world, axis, &m);
                    turnAgainst(layout, &dir);
                    work->damageTurned = 1;
                    break;
                }
                }
            }
            type = GetDamagerClassDamageSheetType(damage);
            if (type >= 10)
                switch (type) {
                case 13:
                    addPlayerHp(-damage->damage * gcGlobalVar.gameDelta);
                    break;
                }
        }
        ((void (*)(void *, DamageClass *, float))pushBackByDamage)(obj, damage, work->param->pushBack);
        break;
    }
    }
    if (work->gameOver == 0 && getPlayerHp() <= 0.0f) {
        if (playerEnableDeath != 0) {
            work->gameOver = 1;
            gameflowGameOver();
        } else
            setPlayerHp(0.01f);
    }
    if (getPlayerHp() <= 0.0f && playerEnableDeath != 0)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerLifeEmpty->status);
    if (0.0f < getPlayerHp()) {
        if (MOTION_RATE(obj, hpRate) < 0.0f || getPlayerHp() < hp)
            work->hpWait = 0.0f;
        else
            work->hpWait += gcGlobalVar.gameDelta;
        if (0.0f < MOTION_RATE(obj, hpRate)) {
            if (work->param->hpWaitTime < work->hpWait)
                addPlayerHp(MOTION_RATE(obj, hpRate) * work->param->hpGainRate * gcGlobalVar.gameDelta);
        } else if (MOTION_RATE(obj, hpRate) < 0.0f)
            addPlayerHp(MOTION_RATE(obj, hpRate) * work->param->hpUseRate * gcGlobalVar.gameDelta);
    }
    if (getPlayerHpRatio() <= work->param->breathlessHpRatio && nico_GetPlayerCharacterRidingHorseObject(obj) == 0) {
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerBreathless->status);
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerBreathlessEndStop->status);
    }
    resting = 0;
    if (work->gripDamage < 0.0f) {
        addPlayerGrip(work->gripDamage * work->param->gripUseRate);
        if (getPlayerGrip() == 0.0f)
            work->gripWait = work->param->gripWaitTime;
    }
    if (((ObjCharacter *)GetCharacterClass(obj))->underwater != 0) {
        float height;

        SCRGetCharNodePos(&pos, obj, SkelFocusDef_PLAYER_HEAD);
        vu0_scale4(&a, &(*(FVec4 *)YUnitVector), work->param->headAbove);
        vu0_add3(&a, &a, &pos);
        a.f[3] = 1.0f;
        height = 3.0f;
        if (MOTION_RATE(obj, diveRate) < 0.0f) {
            if (ClipCollisionVariableXZSurface(0, &a, &pos, &gcGlobalVar.collisionGroups[OBJ_PLAYER]) != 0 ||
                height <= ((ObjCharacter *)GetCharacterClass(obj))->waterAboveHead) {
                resting = 1;
                work->underwater = resting;
                addPlayerGrip(MOTION_RATE(obj, diveRate) * gcGlobalVar.gameDelta);
            }
        } else {
            vu0_scale4(&b, &(*(FVec4 *)YUnitVector), work->param->headBelow);
            vu0_add3(&b, &b, &pos);
            b.f[3] = 1.0f;
            if (checkUnder(&a, &b) != 0 ||
                height <= ((ObjCharacter *)GetCharacterClass(obj))->waterAboveHead) {
                resting = 1;
                work->underwater = resting;
                addPlayerGrip(-FABS(work->param->underwaterGripUse) * gcGlobalVar.gameDelta);
            }
        }
    }
    if (0.0f < work->gripWait) {
        work->gripWait -= gcGlobalVar.gameDelta;
        if (work->gripWait < 0.0f)
            work->gripWait = 0.0f;
    }
    if (resting == 0) {
        if (MOTION_RATE(obj, gripRate) < 0.0f) {
            addPlayerGrip(gcGlobalVar.gameDelta * MOTION_RATE(obj, gripRate) * work->param->gripUseRate);
            if (getPlayerGrip() == 0.0f)
                work->gripWait = work->param->gripWaitTime;
        } else if (getPlayerGrip() <= getPlayerMaxGrip()) {
            if (work->underwater != 0) {
                addPlayerGrip(FABS(work->param->surfaceGripGain) * gcGlobalVar.gameDelta);
                work->gripWait = 0.0f;
                if (getPlayerGrip() == getPlayerMaxGrip())
                    work->underwater = 0;
            } else if (0.0f < MOTION_RATE(obj, gripRate) && 0.0f <= work->gripDamage)
                addPlayerGrip(MOTION_RATE(obj, gripRate) * work->param->gripGainRate * gcGlobalVar.gameDelta);
        }
    }
    work->gripDamage = 0.0f;
    if (getPlayerGrip() <= 0.0f)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerJump->status);
    setrollup(getNowPowerRatio());
    player_updateSlipEffect(obj, work->slipEffect);
    if (is_hit_leave_plane_game_camera(get_game_camera(get_main_cameraman())) != 0) {
        char *cc = GetCharacterClass(obj);

        F(cc, 0x51C) = 1000.0f;
        F(cc, 0x520) = 1000.0f;
        *(s128 *)((ObjCharacter *)cc)->fallDownPos = *(s128 *)CP(cc, 0x134);
        ((ObjCharacter *)cc)->fallDownPos[1] += 1000.0f;
    }
    updateGeoDynamics(obj);
    player_AvoidDangerCliff(obj, work->dangerCliff);
    player_updateAttrStatusAndFindHangPosWithFallDown(obj, work->hangPoint, work->riding);
}

/* Builds the player's parachute: unloads the previous one, reads its stage layout entry (position, Euler rotation,
   geometry), fills the load descriptor and loads the object. The 0x30 load is pinned to $f1, and dldsym's t is set
   in an if/else so its zero follows res's like the Original. */
void nico_createPlayerParachute(int chara)
{
    struct { LoadDesc d; char pad[4]; char geo[0x40]; Quad v80; Quad q90; VU a0; VU vb0; } L;
    PlayerWork *work = GetSCRCharaAIWorkPtr(chara);
    StageLayout *lay;
    char *h;
    int res;
    int *slot;
    unsigned int v;
    int off;
    int *t;

    slot = (int *)&GetSCRCharaAIWorkPtr(chara)->parachute;
    if (*slot != 0) {
        unloadObj(*slot);
        *slot = 0;
    }
    nico_ResetCharacterObjFallDownInfo(chara);
    lay = StageLayout_PLAYER_PARACHUTE;
    getStageLayoutGeometryPointer(L.geo, chara, &lay->node);
    { register float x REGPIN("$f1") = lay->scale[0]; L.vb0.f[0] = x; }
    L.vb0.f[1] = lay->scale[1];
    L.vb0.f[2] = lay->scale[2];
    L.vb0.f[3] = 1.0f;
    L.a0 = L.vb0;
    L.v80[0] = -lay->position[0];
    L.v80[1] = lay->position[1];
    L.v80[2] = -lay->position[2];
    L.v80[3] = 1.0f;
    GetQuaternionByDegEulerYXZ(L.q90, lay->euler[0], -lay->euler[1], lay->euler[2]);
    h = (char *)&lay->object;
    L.d.p4 = L.v80;
    L.d.pC = &L.a0;
    L.d.p8 = L.q90;
    L.d.p20 = L.geo;
    L.d.w0 = 0;
    L.d.w10 = lay->unk8;
    L.d.w14 = 0;
    L.d.f18 = lay->unk40;
    L.d.w1C = lay->unk44;
    L.d.w24 = dldResolve(h);
    L.d.w2C = 1;
    L.d.w28 = 0;
    L.d.w30 = lay->unk14;
    L.d.w34 = 0;
    L.d.w38 = 0;
    *(int *)&work->parachute = loadObj(h, &L.d, rootPtn, 0, 0, 4);
    nico_ResetCharacterObjFallDownInfo(chara);
}

/* Player state initialiser: health and grip, weapon setup, parent-judge callbacks, spring interpolation, IK interest,
   collision work and control callbacks. The attentionHead clear goes through an int/TImode union so it stays after the
   ZeroPoint copy; playerEnableDeath is set first and the two alerts in one chained assignment, for the global store
   order. In the torch clear the 0xC store is last: the scheduler emits the store that ends v's life first. */
static void initPlayerState(PlayerWork *w)
{
  void *th = isysGetThisSubThread();
  char *c;
  setPlayerHp(getPlayerMaxHp());
  setPlayerGrip(getPlayerMaxGrip());
  w->arrowInfo = 0;
  {
    HeldWeapons *p = &w->held;
    p->bowDone = 1;
    p->arrowDone = 1;
    p->bowOwned = 0;
    *(int *)&p->arrow = 0;
    *(int *)&p->bow = 0;
    p->arrowOwned = 0;
  }
  w->held.weapon = 1;
  w->nextWeapon = 1;
  w->weaponIconMax = 0;
  *(int *)&w->held.weaponObj = SCRSetupWeaponPlayer(th, 1);
  SetCharacterObjParentPointXZFitGpChangeJudgeFunc(th, func_0007BE98, 2);
  SetCharacterObjParentPlaneDiscontinuousJudgeFunc(th, D_0007C180);
  c = GetCharacterClass(th);
  *((void **) (c + 0xCC0)) = nico_hydePlayerByNearClip;
  w->keepHitAttr = 0;
  w->hitAttr = 0;
  w->avoidTime = 0.0f;
  w->hpWait = 0.0f;
  *((int *) ((char *)w + 0x144)) = 0;
  w->foundItem = 0;
  w->heldItem = 0;
  w->torchObj = 0;
  w->gripWait = 0.0f;
  w->underwater = 0;
  w->damageTurned = 0;
  w->gripDamage = 0.0f;
  w->gameOver = 0;
  playerEnableDeath = 1;
  dispCompleteAlertHard = dispCompleteAlertNormal = 0;
  w->held.arrowDone = 0;
  w->held.bowDone = 0;
  initWeapon();
  SCRPlayerGetWeapon(1);
  *(int *)&w->param = getEditWorkInitData(GetScriptClass(th)->editData);
  w->lockFlyWeapon = 0;
  constructor_nico_sight_on(w->sightOn);
  constructor_double_spring_interp_cntrl(w->aimSpring, 0.0001f);
  set_param_double_spring_interp_common(w->aimSpring, 4.0f, -1.0f, 2.0f, -1.0f);
  reset_double_spring_interp_cntrl(w->aimSpring, 1.0f);
  *(QWord *)&w->nodeQuat = *((QWord *) IdentityQuaternion);
  *(QWord *)&w->nodePos = *((QWord *) ZeroPoint);
  ((QI *)&w->attentionHead)->i[0] = 0;
  constructor_motion_ik_interest(w->headInterest);
  constructor_motion_ik_interest(w->chestInterest);
  init_player_expression(th);
  w->accumulateAttack = 0;
  DirectTurn_Reset(w->directTurn);
  ColCont_Reset(w->colCont);
  ColCont2_Init(w->colCont2);
  SetScriptCharacterObjReleaseCallBackFunc(th, func_0007BFD8, th);
  w->pickUp = 0;
  w->horseCalled = 0;
  w->horseAutoControlled = 0;
  *((int *) ((char *)w + 0xD94)) = 0;
  {
    Torch *v = &w->torch;
    char *v1 = (char *)&w->aimPos;
    v1[0x20] = 0;
    v1[0x21] = 0;
    w->sendDamage = 0;
    v->lit = 0;
    *(int *)&v->time = 0;
    *(int *)&v->limit = 0;
    v->out = 0;
    *(int *)&v->anim = 0;
    v->animDone = 0;
  }
  D_0017AE8C = 0;
  initPowerWork();
  SetCharacterObjControlCallBackFunc(th, playerControlCallBack);
  w->lastHasParent = 0;
  w->lastParentAttr = 0;
}

/* The player's main loop: refreshes the control status flags every frame. */
void nico_player1(PlayerWork *w)
{
    void *th = isysGetThisSubThread();

    initPlayerState(w);
    for (;;) {
        char *hist = w->moveHistory;

        updateHorseExist(th);
        updateCollision(th, w, hist);
        updateTorch(w);
        updateFlyWeaponLock(th, w);
        updateNodePos(th, w);
        func_0007C1C0(th, w);
        updatePickUp(w);
        findNearestPickUp(w);
        updateFaintShakes(w);
        updateSwordExtract(w);
        updateAvoid(w);
        updateWeaponChange(w);
        updateSightOn(th, w);
        checkJumpLandingCollision(w);
        isysGetThisSubThread();
        updateJump(w);
        updateBoss();
        updateHorseNearStatus(w);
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
    ObjLayout *lc = GetLayoutClass(obj);
    short ang;

    ang = ((float)(rand() & 0xFFFF) / 32767.0f - 1.0f) * 8192.0f;
    rotQuatZ(tmp, ((char *)IdentityQuaternion), -ang);
    vu0_quatMul(lc->worldQuat, tmp, lc->worldQuat);
    vu0_cross((float *)(lc->dynamics + 0x40), (float *)(lc->vel), ((char *)YUnitVector));
    vu0_unit3((float *)(lc->dynamics + 0x40));
    *(float *)(lc->dynamics + 0x50) =
        vu0_sqrt(lc->vel[0] * lc->vel[0] + lc->vel[2] * lc->vel[2]);
    lc->vel[1] *= -0.3f;
    lc->vel[0] *= 0.8f;
    lc->vel[2] *= 0.8f;
}

/* Motion shift callback: deletes the held weapon object and marks the slot empty. */
static void func_00078C58(void *o)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(o);
    HeldWeapons *e = &w->held;
    char *sight;

    if (e->bow != 0) {
        if (e->bowOwned == 0) {
            if (e->bowDone == 0)
                isysRequestDeleteObj(e->bow);
        } else {
            isysRequestDeleteObj(e->bow);
        }
        e->bow = 0;
        e->bowDone = 1;
        e->bowOwned = 0;
    }
    if (e->arrow != 0) {
        if (e->arrowOwned == 0) {
            if (e->arrowDone == 0)
                isysRequestDeleteObj(e->arrow);
        } else {
            isysRequestDeleteObj(e->arrow);
        }
        e->arrow = 0;
        e->arrowDone = 1;
        e->arrowOwned = 0;
    }
    if ((int)((ObjCharacter *)GetCharacterClass(o))->weaponParams[0] != ScrParam_player_weapon_none &&
        *(int *)&e->weaponObj == 0)
        *(int *)&e->weaponObj = SCRSetupWeaponPlayer(o, e->weapon);
    sight = w->sightOn;
    if (is_doing_nico_sight_on(sight) == 1)
        end_nico_sight_on(sight);
}

/* Motion shift callback: applies the eaten item's maximum health and grip bonuses. */
static void T_00078DA0(void *obj)
{
    PlayerWork *ai = GetSCRCharaAIWorkPtr(obj);
    float *p = (float *)dldData((unsigned int *)GetScriptClass(ai->heldItem)->scriptData);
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
    if (*mode != ((ObjCharacter *)GetCharacterClass(ai->heldItem))->controlMode) {
        nico_setFruitsFlag(ai->heldItem);
        isysRequestDeleteObj(ai->heldItem);
        ai->heldItem = 0;
    } else {
        node = getSObjNodeBySubObj(ai->heldItem);
        SetLayoutObjAccessSwitch(ai->heldItem, 0);
        CharaCtrlSetOutsideScriptCtrlStatus(ai->heldItem, ScriptCtrlDef_SCREnd->status);
        do {
            if (node != 0) {
                tailsFlagSet(*(short *)(node + 0x50), *(int *)(node + 0xC));
                setTailCutTime();
            }
        } while (0);
        ai->heldItem = 0;
    }
    ai->foundItem = 0;
}

/* Updates the sight-on (aiming) state and the weapon marker. */
static void updateSightOn(void *ctx, PlayerWork *c)
{
    float in[2];
    int on;

    c->lastAimPos = c->aimPos;
    c->lastAiming = c->aiming;
    on = is_doing_nico_sight_on(c->sightOn);
    if (on == 1) {
        GAMEUTIL_get_1p_left_analog_input_extend(in, in + 1, 0, 0.3f);
        if (c->damageTurned == 0) {
            func_00079220(ctx, c);
            doit_nico_sight_on(c->sightOn, GetWeaponRange(), in[0], in[1]);
        }
        getAimPosition((float *)&c->aimPos, c, ctx);
        c->aiming = on;
        sprWeaponSetMarker((char *)&c->aimPos, ((ObjLayout *)GetLayoutClass(ctx))->worldPos, 1);
        c->lockFlyWeapon = on;
    } else {
        reset_double_spring_interp_cntrl(c->aimSpring, 1.0f);
        {
            s128 z = (*(s128 *)ZeroPoint);
            c->aiming = 0;
            c->aimPos = z;
        }
        sprWeaponSetMarker(0, 0, 0);
    }
}

/* Works out the aim point from the sight-on direction and collision. */
static void getAimPosition(Vec4 *out, PlayerWork *w, void *th)
{
    Vec4 res;
    Vec4 tmp;
    Vec4 hit;
    Vec4 dir;
    float yaw;
    float r;
    char *sight = w->sightOn;
    register Vec4 *pos REGPIN("$4");

    yaw = 0.0f;
    r = 1.0f;
    if (!is_enable_reach_src_yaw_nico_sight_on(&yaw, sight, get_merge_yaw_nico_yaw_pitch_cntrl((char *)w + 0x19C))) {
        float a = yaw;
        if (a < 0.0f)
            a = -a;
        r = r - GAMEUTIL_get_dist_ratio(a, 0.17453292012214661f, 0.61086518f);
    }
    doit_double_spring_interp_cntrl(w->aimSpring, 0, r, gcGlobalVar.gameDelta);
    get_predict_hit_position_nico_sight_on(&hit, sight);
    get_radiate_direction_nico_sight_on(&dir, sight);
    pos = (Vec4 *)&w->nodePos;
    scale3Vec(&dir, &dir, vu0_dist3b(pos, &hit));
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&tmp);
        EeReg o1 = EE_REG(pos);
        EeReg o2 = EE_REG(&dir);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&tmp), "r"(pos), "r"(&dir) : "memory");
#endif
    lerp3(&res, &hit, &tmp, w->aimRatio);
    if (distSq3(pos, &res) < 0.01f)
        res.q = hit.q;
    out->q = res.q;
    out->f[3] = 1.0f;
}

/* Fills the sight-on parameters from the player's expression settings. */
static void func_00079220(void *ctx, PlayerWork *c)
{
    PlayerParam *P = c->param;
    float f12 = 0.0f;
    float h = P->sightYawRange * 0.5f;
    float v = P->sightPitchRange * 0.5f;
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
    set_parameter_nico_sight_on(c->sightOn,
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
        c->param->sightBossSpring[0],
        c->param->sightBossSpring[1],
        f12,
        h,
        -h,
        c->param->sightOffsetYaw[0],
        c->param->sightOffsetYaw[1],
        c->param->sightOffsetYaw[2],
        c->param->sightOffsetYaw[3],
        c->param->sightOffsetYaw[4],
        c->param->sightOffsetYaw[5],
        c->param->sightBaseYaw[0],
        c->param->sightBaseYaw[1],
        c->param->sightBaseYaw[2],
        c->param->sightBaseYaw[3],
        c->param->sightBaseYaw[4],
        c->param->sightBaseYaw[5],
        v,
        -v,
        c->param->sightOffsetPitch[0],
        c->param->sightOffsetPitch[1],
        c->param->sightOffsetPitch[2],
        c->param->sightOffsetPitch[3],
        c->param->sightOffsetPitch[4],
        c->param->sightOffsetPitch[5],
        1,
        1,
        c->param->sightBasePitch[0],
        c->param->sightBasePitch[1],
        c->param->sightBasePitch[2],
        c->param->sightBasePitch[3],
        c->param->sightBasePitch[4],
        c->param->sightBasePitch[5]);
    lr = GAMEUTIL_get_sight_on_reverse_cntrlLR_bool();
    ud = GAMEUTIL_get_sight_on_reverse_cntrlUD_bool();
    set_option_parameter_nico_sight_on(c->sightOn, lr, ud, GAMEUTIL_get_sight_on_angle_vel_ratio_float());
}

/* Deletes the harpoon objects and starts the arrow and bow animations. */
static void func_000794E0(void *obj)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(obj);
    HeldWeapons *h = &w->held;

    if (h->weaponObj != 0) {
        isysRequestDeleteObj(h->weaponObj);
        h->weaponObj = 0;
    }
    if (h->bow != 0) {
        if (h->bowOwned == 0) {
            if (h->bowDone == 0)
                isysRequestDeleteObj(h->bow);
        } else {
            isysRequestDeleteObj(h->bow);
        }
        h->bow = 0;
        h->bowDone = 1;
        h->bowOwned = 0;
    }
    if (h->arrow != 0) {
        if (h->arrowOwned == 0) {
            if (h->arrowDone == 0)
                isysRequestDeleteObj(h->arrow);
        } else {
            isysRequestDeleteObj(h->arrow);
        }
        h->arrow = 0;
        h->arrowDone = 1;
        h->arrowOwned = 0;
    }
    if (w->held.weapon == 4)
        w->held.arrow =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_START, obj, SkelFocusDef_PLAYER_HAND_A_R);
    else if (w->held.weapon == 6)
        w->held.arrow =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_SOUND_START, obj,
                                             SkelFocusDef_PLAYER_HAND_A_R);
    else
        w->held.arrow =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_EXP_START, obj, SkelFocusDef_PLAYER_HAND_A_R);
    w->held.bow =
        _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_BOW_START, obj, SkelFocusDef_PLAYER_HAND_A_L);
    _SCRStartLWS(w->held.arrow, -1, 3, &w->held.arrowDone);
    _SCRStartLWS(w->held.bow, -1, 3, &w->held.bowDone);
    func_00076698(w);
}

/* Motion shift callback: deletes the harpoon objects and their LWS handles. */
static void T_00079668(void *obj)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(obj);
    HeldWeapons *h = &w->held;

    if (h->weaponObj != 0) {
        isysRequestDeleteObj(h->weaponObj);
        h->weaponObj = 0;
    }
    if (h->bow != 0) {
        if (h->bowOwned == 0) {
            if (h->bowDone == 0)
                isysRequestDeleteObj(h->bow);
        } else {
            isysRequestDeleteObj(h->bow);
        }
        h->bow = 0;
        h->bowDone = 1;
        h->bowOwned = 0;
    }
    if (h->arrow != 0) {
        if (h->arrowOwned == 0) {
            if (h->arrowDone == 0)
                isysRequestDeleteObj(h->arrow);
        } else {
            isysRequestDeleteObj(h->arrow);
        }
        h->arrow = 0;
        h->arrowDone = 1;
        h->arrowOwned = 0;
    }
    if (w->held.weapon == 4)
        w->held.arrow =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_LOOP, obj, SkelFocusDef_PLAYER_HAND_A_R);
    else if (w->held.weapon == 6)
        w->held.arrow =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_SOUND_LOOP, obj, SkelFocusDef_PLAYER_HAND_A_R);
    else
        w->held.arrow =
            _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_ARROW_EXP_LOOP, obj, SkelFocusDef_PLAYER_HAND_A_R);
    w->held.bow =
        _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_BOW_LOOP, obj, SkelFocusDef_PLAYER_HAND_A_L);
    _SCRStartLWS(w->held.arrow, -1, 5, &w->held.arrowDone);
    _SCRStartLWS(w->held.bow, -1, 5, &w->held.bowDone);
    w->held.arrowOwned = 1;
    w->held.bowOwned = 1;
    func_00076698(w);
}

/* Motion shift callback: releases the harpoon objects toward the aim target. */
static void T_00079800(void *obj)
{
  PlayerWork *w = GetSCRCharaAIWorkPtr(obj);
  HeldWeapons *h;
  float v[4];
  float *pos;
  void *new_var;
  float *tgt = (float *)&w->nodePos;
  { register float *p REGPIN("$3") = (float *)&w->aimPos; /* pinned to the original's $v1 */
    ASM_BARRIER("" : "+r"(p));
    vecSubNormalize(v, p, tgt); }
  h = &w->held;
  pos = h->bow;
  if (pos != 0)
  {
    if (h->bowOwned == 0)
    {
      if (h->bowDone == 0)
      {
        isysRequestDeleteObj(h->bow);
      }
    }
    else
    {
      isysRequestDeleteObj(h->bow);
    }
    h->bow = 0;
    h->bowDone = 1;
    h->bowOwned = 0;
  }
  new_var = h->arrow;
  if (h->arrow != 0)
  {
    if (h->arrowOwned == 0)
    {
      if (h->arrowDone == 0)
      {
        isysRequestDeleteObj(h->arrow);
      }
    }
    else
    {
      isysRequestDeleteObj(new_var);
    }
    h->arrow = 0;
    h->arrowDone = 1;
    h->arrowOwned = 0;
  }
  w->held.bow =
      _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_BOW_END, obj, SkelFocusDef_PLAYER_HAND_A_L);
  _SCRStartLWS(w->held.bow, -1, 4, &w->held.bowDone);
  w->held.bowOwned = 1;
  func_00076698(w);
  SCRSetupArrow1ByPlayer2(obj, w->held.weapon, v, tgt);
}

/* Motion shift callback: as T_00079668, for the harpoon loop. */
static void T_00079AA8(void *obj)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(obj);
    HeldWeapons *h = &w->held;

    if (h->weaponObj != 0) {
        isysRequestDeleteObj(h->weaponObj);
        h->weaponObj = 0;
    }
    if (h->bow != 0) {
        if (h->bowOwned == 0) {
            if (h->bowDone == 0)
                isysRequestDeleteObj(h->bow);
        } else {
            isysRequestDeleteObj(h->bow);
        }
        h->bow = 0;
        h->bowDone = 1;
        h->bowOwned = 0;
    }
    if (h->arrow != 0) {
        if (h->arrowOwned == 0) {
            if (h->arrowDone == 0)
                isysRequestDeleteObj(h->arrow);
        } else {
            isysRequestDeleteObj(h->arrow);
        }
        h->arrow = 0;
        h->arrowDone = 1;
        h->arrowOwned = 0;
    }
    w->held.arrow =
        _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_HARPOON_LOOP, obj, SkelFocusDef_PLAYER_HAND_A_R);
    _SCRStartLWS(w->held.arrow, -1, 5, &w->held.arrowDone);
    w->held.arrowOwned = 1;
    func_00076698(w);
}

/* Motion shift callback: sword hit test, then sends the attack message to what was hit. */
static void T_00079BD8(void *p)
{
    char *w = ((char *(*)())GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(p)) + 0xA0;
    void *g;

    _SCRGetCollisionTwoBoneRay(w, SkelFocusDef_PLAYER_SWORD->node, SkelFocusDef_PLAYER_SWORDTOP->node,
                               &gcGlobalVar.collisionGroups[OBJ_PLAYER], p, func_0007BC80, 0);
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
    char *w = ((char *(*)())GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(p)) + 0xA0;
    void *g;

    _SCRGetCollisionTwoBoneRay(w, SkelFocusDef_PLAYER_SWORD->node, SkelFocusDef_PLAYER_SWORDTOP->node,
                               &gcGlobalVar.collisionGroups[OBJ_PLAYER], p, func_0007BC80, 0);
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
    PlayerWork *w = GetSCRCharaAIWorkPtr(o);
    char *g = w->hit;

    CopyGeometryPointer(g, w->deathBlow);
    w->keepHitAttr = 1;
    w->hitAttr = nico_GetGeometryPointerAttr(g);
    if (w->held.weapon == 9) {
        ExecEff(ScriptRequestEffectDef_COM_TORCHHIT, 0, o, 0, g);
    } else if (w->held.weapon == 3) {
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
    PlayerWork *w = GetSCRCharaAIWorkPtr(o);
    char *g = w->hit;

    w->keepHitAttr = 1;
    w->hitAttr = nico_GetGeometryPointerAttr(g);
    if (w->held.weapon == 9) {
        ExecEff(ScriptRequestEffectDef_COM_TORCHHIT, 0, o, 0, g);
    } else if (w->held.weapon == 3) {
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
    PlayerWork *w = GetSCRCharaAIWorkPtr(o);
    char *g = w->hit;

    w->keepHitAttr = 1;
    w->hitAttr = nico_GetGeometryPointerAttr(g);
    if (w->held.weapon == 9) {
        ExecEff(ScriptRequestEffectDef_COM_TORCHHIT, 0, o, 0, g);
    } else if (w->held.weapon == 3) {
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
    PlayerWork *w = GetSCRCharaAIWorkPtr(o);
    char *g = w->hit;

    w->keepHitAttr = 1;
    w->hitAttr = nico_GetGeometryPointerAttr(g);
    if (w->held.weapon == 9) {
        ExecEff(ScriptRequestEffectDef_COM_TORCHHIT, 0, o, 0, g);
    } else if (w->held.weapon == 3) {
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
    PlayerWork *w = GetSCRCharaAIWorkPtr(o);

    if (w->held.weapon == 3) {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_ICOSWORDHIT_DIVE, 0, o, 0, w->hit);
        } else {
            ExecEff(ScriptRequestEffectDef_ICOSWORDHIT_DIVE, 0, o, 0, w->hit);
        }
    } else {
        if (DldSysUndefSymbol != SH_ScriptRequestEffectDefPOSEIDON_HIT) {
            ExecEff(ScriptRequestEffectDef_POSE_SWORDHIT_DIVE, 0, o, 0, w->hit);
        } else {
            ExecEff(ScriptRequestEffectDef_SWORDHIT_DIVE, 0, o, 0, w->hit);
        }
    }
}

/* Creates the player's memory partition and work area and sets the initial state. */
void nico_playerstart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x1CC3);
    ScriptCharacter *c;
    PlayerWork *w;
    char *wp;
    char *cc;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, sizeof(PlayerWork), 0x10);
    c->work = w;
    wp = WeaponList_SWORD;
    ((ObjCharacter *)GetCharacterClass(th))->weaponParams[0] = dldResolve((unsigned int *)(wp + 0x14));
    ((ObjCharacter *)GetCharacterClass(th))->weaponParams[1] = dldResolve((unsigned int *)(wp + 0x18));
    SetLayoutObjDebugResetFunc(th, func_0007C0D0);
    SetLayoutObjSubDispFunc(th, func_0007C700, 0);
    w->riding = 0;
    MVHIST_Init(w->moveHistory);
    *(char **)w->pad0 = dldResolve(((ObjCharacter *)GetCharacterClass(th))->params);
    player_initHangPointWork(w->hangPoint);
    player_initAvoidDangerCliffWork(th, w->dangerCliff);
    player_initSlipEffect(th, w->slipEffect);
    cc = GetCharacterClass(th);
    SetCollisionEdgeLinkDBFinderCollectStatus(((ObjCharacter *)cc)->edgeLinkDB, 0, 1, ((char *)YUnitVector), func_0007C828, 1.0f);
    cc[0xB10] = 1;
    cc[0xB11] = 1;
    w->parachute = 0;
    isysJumpSubThread(nico_player1, w);
}

/* Deletes the previous torch-fall object, then spawns the TORCH_FALL_ANIM layout object at the player's sword node (or
   the layout position when the collision clip finds the path blocked). */
static void dropTorch(int obj)
{
    int req[16];
    float p[4] __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float quat[4] __attribute__((aligned(16)));
    V4Align8 scale2;
    V4Align8 scale;
    char buf[0x50] __attribute__((aligned(16)));
    PlayerWork *w = GetSCRCharaAIWorkPtr(obj);
    char *s;
    ObjCharacter *ch;
    PosLayout *lay;

    if (w->torchObj) {
        isysRequestDeleteObj(w->torchObj);
        w->torchObj = 0;
    }
    if (DldSysUndefSymbol == SH_GameObjectLEO)
        return;
    scale.v[0] = StageLayout_TORCH_FALL_ANIM->scale[0];
    scale.v[1] = StageLayout_TORCH_FALL_ANIM->scale[1];
    scale.v[2] = StageLayout_TORCH_FALL_ANIM->scale[2];
    scale.v[3] = 1.0f;
    scale2 = scale;
    position[0] = -StageLayout_TORCH_FALL_ANIM->position[0];
    position[1] = StageLayout_TORCH_FALL_ANIM->position[1];
    position[2] = -StageLayout_TORCH_FALL_ANIM->position[2];
    position[3] = 1.0f;
    GetQuaternionByDegEulerYXZ(quat, StageLayout_TORCH_FALL_ANIM->euler[0],
                               -StageLayout_TORCH_FALL_ANIM->euler[1],
                               StageLayout_TORCH_FALL_ANIM->euler[2]);
    req[1] = (int)position;
    req[2] = (int)quat;
    req[3] = (int)&scale2;
    req[0] = 0;
    req[8] = 0;
    req[4] = StageLayout_TORCH_FALL_ANIM->unk8;
    req[5] = (int)dldResolve(&StageLayout_TORCH_FALL_ANIM->resource);
    ((union { int i; float f; } *)&req[6])->f = StageLayout_TORCH_FALL_ANIM->unk40;
    req[7] = StageLayout_TORCH_FALL_ANIM->unk44;
    req[9] = 0;
    req[10] = 0;
    req[11] = 1;
    req[12] = StageLayout_TORCH_FALL_ANIM->unk14;
    req[13] = 0;
    req[14] = 0;
    GetMotionNodeQuaternionPos(q, p, obj, SkelFocusDef_PLAYER_SWORD->node, 1);
    lay = GetLayoutClass(obj);
    ch = GetCharacterClass(obj);
    if (ClipCollisionFinder(buf, lay->pos, p, ch->finder))
        *(s128 *)p = *((PosLayout *)GetLayoutClass(obj))->pos;
    req[0] = (int)((char *)ZeroPoint);
    req[1] = (int)p;
    req[2] = (int)q;
    req[4] = 1;
    *(float *)&req[6] = 5.0f;
    *(int *)&w->torchObj = loadObj(&StageLayout_TORCH_FALL_ANIM->object, req, rootPtn, &gcGlobalVar.grp280, 0, 4);
}

/* Weapon change for the player: deletes the two held objects (unless kept and not owned), recreates the
   weapon object, handles dropping weapon 9 and checks the sword change. The empty asm keeps the weapon test after
   the delete branch, as in the Original. */
static void func_0007A8F0(void *obj, int old)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(obj);
    HeldWeapons *s = &w->held;
    void *weapon;

    if (s->bow != 0) {
        if (s->bowOwned == 0) {
            if (s->bowDone == 0)
                isysRequestDeleteObj(s->bow);
        } else {
            isysRequestDeleteObj(s->bow);
        }
        s->bow = 0;
        s->bowDone = 1;
        s->bowOwned = 0;
    }
    if (s->arrow != 0) {
        if (s->arrowOwned == 0) {
            if (s->arrowDone == 0)
                isysRequestDeleteObj(s->arrow);
        } else {
            isysRequestDeleteObj(s->arrow);
        }
        s->arrow = 0;
        s->arrowDone = 1;
        s->arrowOwned = 0;
    }
    weapon = s->weaponObj;
    if (weapon != 0) {
        isysRequestDeleteObj(weapon);
        s->weaponObj = 0;
        weapon = 0;
    }
    ASM_BARRIER("" : "+r"(weapon));
    if (weapon == 0)
        s->weaponObj = SCRSetupWeaponPlayer(obj, s->weapon);
    if (old == 9) {
        SCRPlayerLostWeapon(9);
        _omakeGetFlagCls(16);
        _omakeSelectFlagCls(16);
        if (w->torchObj == 0)
            dropTorch(obj);
    }
    checkChangeWeaponTypeSwordToOther(old, w->held.weapon);
}

/* Motion shift callback: drops the torch and takes up the empty hand. */
static void T_0007AA48(void *obj)
{
    PlayerWork *ai = GetSCRCharaAIWorkPtr(obj);
    HeldWeapons *w;
    char *wl;

    if (ai->held.weapon != 9)
        return;
    dropTorch(obj);
    if (ai->held.weaponObj == 0)
        return;
    w = &ai->held;
    if (w->weaponObj != 0) {
        isysRequestDeleteObj(w->weaponObj);
        w->weaponObj = 0;
    }
    wl = WeaponList_HAND;
    ((ObjCharacter *)GetCharacterClass(obj))->weaponParams[0] = dldResolve((unsigned int *)(wl + 0x14));
    ((ObjCharacter *)GetCharacterClass(obj))->weaponParams[1] = dldResolve((unsigned int *)(wl + 0x18));
}

/* Picks the position the player looks at: the boss, or the game camera's interest target. */
static int func_0007ABA0(s128 *out, PlayerWork *w, void *obj)
{
    void *cam = get_game_camera(get_main_cameraman());
    void *horse;

    if (get_boss_interest_position_game_camera(out, cam) == 1) {
        CharaCtrlSetOutsideScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerWhistle->status);
        return 1;
    }
    if (w->attentionHead == 1 || (motionAttr(obj) == 2 && get_object_interest_mode_target_game_camera(cam) == 1)) {
        if (GAMEUTIL_get_boss_interest_position(out, 1) == 1)
            return 1;
    }
    if (get_game_camera_cur_mode(cam) == 5 ||
        (motionAttr(obj) == 2 && get_object_interest_mode_target_game_camera(cam) == 0)) {
        horse = GAMEUTIL_get_horse_obj();
        if (horse != 0) {
            *out = *(s128 *)((ObjLayout *)GetLayoutClass(horse))->worldPos;
            return 1;
        }
    }
    return 0;
}
