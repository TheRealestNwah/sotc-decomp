#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The callbacks that the player's script calls request at the motion shift, and two small body helpers.
 *
 * player_control.c, player_script.c and player_motion_shift.c reference each other's statics section-relative, like
 * one Original source file, but some of the calls between them are by name, which one C file cannot reproduce. */

#include "port.h"
#include "dld.h"
#include "gc_global.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/player_operation.h"

extern void func_00076698(PlayerWork *w);
extern void func_00079220(void *ctx, PlayerWork *c);
extern void func_0007A8F0(void *obj, int old);
static void func_0007D588(void *obj);
static void T_0007D5B0(void *p);
static void T_0007D5E8(void *p);
static void T_0007D630(void);
static void T_0007D648(void *obj);
static void T_0007D6A8(void *obj);
static void T_0007D708(void *obj);
static void T_0007D848(PS2_VOID(void *self));
static void T_0007D870(PS2_VOID(void *self));
static void T_0007D890(void *p);
static void T_0007D900(void *p);
static void T_0007D998(void);
static void T_0007D9B0(void);
static void T_0007D9D8(void *p);
static void T_0007DA20(void *obj);
static void T_0007DB60(void);
static void T_0007DB80(void);
static void T_0007DBA0(void *obj);
static void T_0007DBF0(void *obj);
static void T_0007DC40(void *actor);
static unsigned int func_0007DC80(void *obj);
static void func_0007DCB0(void);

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

static inline int checkClothSurface(ObjCharacter *characterClass, float limit)
{
    int result = 1;

    if (characterClass->underwater) {
        if (characterClass->waterDepth > limit) {
            return 0;
        }
        return result;
    }
    return 1;
}

static inline void quatRotate(float *out, float *q, float *v)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(q);
        EeReg o1 = EE_REG(v);
        vu0_load(8, EE_ADDR(o1, 0x0));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(q), "r"(v));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

static inline void rotByAxis(float *out, float *base, short ang, float *axis)
{
    Quad rot;

    SetQuaternionByAxisRotateVWithNoRegularize(rot, ang, axis);
    vu0_quatMul(out, base, rot);
}

/* Whether the player is on a surface that the cloth goes over. */
int nico_playerClothOverSurfDetectFunc(void *character)
{
    return checkClothSurface(GetCharacterClass(character), 0.8f);
}

/* Flips the player's root position and rotation about Z. */
void nico_playerRootReverseByZRot(void *obj)
{
    char *c = GetCharacterClass(obj);
    Quad q;
    float *pos;

    rotByAxis(q, (*(Quad *)IdentityQuaternion), -0x8000, (*(Quad *)&ZUnitVector));
    {
        Quad inv;

        vu0_quatConj(inv, q);
        pos = ((ObjCharacter *)c)->parentOffset;
        quatRotate(pos, inv, pos);
    }
    vu0_quatMul(q, ((ObjLayout *)GetLayoutClass(obj))->worldQuat, q);
    SetCharacterClassRootQuaternion(c, q);
}

/* Motion shift callback: hands the held food item on to be eaten. */
static void func_0007D588(void *obj)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(obj);
    int v = *(int *)&w->foundItem;

    w->foundItem = 0;
    *(int *)&w->heldItem = v;
}

/* Motion shift callback: takes the pending omake item and grants it. */
static void T_0007D5B0(void *p)
{
    PlayerWork *w = ((PlayerWork *(*)())GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(p));
    int v = *(int *)&w->foundItem;

    *(int *)&w->foundItem = 0;
    *(int *)&w->heldItem = v;
    nico_setOmakeItemFlag(v, p);
}

/* Motion shift callback: uses the held omake item. */
static void T_0007D5E8(void *p)
{
    PlayerWork *w = ((PlayerWork *(*)())GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(p));

    nico_getOmakeItem(*(int *)&w->heldItem, p);
    *(int *)&w->foundItem = 0;
    *(int *)&w->heldItem = 0;
}

/* Motion shift callback: deletes the omake item. */
static void T_0007D630(void)
{
    nico_delOmakeItem();
}

/* Motion shift callback: starts aiming the bow. */
static void T_0007D648(void *obj)
{
    PlayerWork *ai = GetSCRCharaAIWorkPtr(obj);

    func_00079220(obj, ai);
    begin_nico_sight_on(ai->sightOn, obj, &gcGlobalVar.collisionGroups[14], GetWeaponRange());
    func_000794E0(obj);
}

/* Motion shift callback: starts aiming the harpoon. */
static void T_0007D6A8(void *obj)
{
    PlayerWork *ai = GetSCRCharaAIWorkPtr(obj);

    func_00079220(obj, ai);
    begin_nico_sight_on(ai->sightOn, obj, &gcGlobalVar.collisionGroups[14], GetWeaponRange());
    func_00079978(obj);
}

/* Motion shift callback: releases the harpoon toward the aim target. */
static void T_0007D708(void *obj)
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
  func_00076698(w);
  SCRSetupArrow1ByPlayer2(obj, w->held.weapon, v, tgt);
}

/* Motion shift callback: starts sending damage. */
static void T_0007D848(PS2_VOID(void *self))
{
    ((PlayerWork *(*)())GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(self))->sendDamage = 1;
}

/* Motion shift callback: stops sending damage. */
static void T_0007D870(PS2_VOID(void *self))
{
    ((PlayerWork *(*)())GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(self))->sendDamage = 0;
}

/* Motion shift callback: sends one attack message. */
static void T_0007D890(void *p)
{
    char *w = ((char *(*)())GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(p)) + 0xA0;
    void *g;

    *(int *)(w + 0x40) = 1;
    g = GetGeometryPointerObject(w);
    SendCharaAttackMsg(p, g, w, 0, (float)getSelectWeapon());
    *(int *)(w + 0x40) = 0;
}

/* Motion shift callback: sends the attack that kills the boss. */
static void T_0007D900(void *p)
{
    char *w = ((char *(*)())GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(p));
    char *b = w + 0xF0;
    void *g;

    w += 0xA0;
    CopyGeometryPointer(w, b);
    setBossAbsoluteDeath(GetGeometryPointerObject(b));
    *(int *)(w + 0x40) = 1;
    g = GetGeometryPointerObject(w);
    SendCharaAttackMsg(p, g, w, 0, (float)getSelectWeapon());
    *(int *)(w + 0x40) = 0;
}

/* Motion shift callback: full power. */
static void T_0007D998(void)
{
    setFullPower();
}

/* Motion shift callback: full power and health. */
static void T_0007D9B0(void)
{
    setFullPower();
    setPlayerHp(getPlayerMaxHp());
}

/* Motion shift callback: sets up the weapon object. */
static void T_0007D9D8(void *p)
{
    HeldWeapons *w = &((PlayerWork *(*)())GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(p))->held;

    if (w->weaponObj == 0)
        *(int *)&w->weaponObj = SCRSetupWeaponPlayer(p, w->weapon);
}

/* Motion shift callback: puts the weapon away for the empty hand. */
static void T_0007DA20(void *obj)
{
    PlayerWork *ai = GetSCRCharaAIWorkPtr(obj);
    HeldWeapons *w;
    char *wl;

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

/* Motion shift callback: disables pausing. */
static void T_0007DB60(void)
{
    gameflowSetPauseEnable(0);
    gameflowSetCaptionPause(1);
}

/* Motion shift callback: enables pausing. */
static void T_0007DB80(void)
{
    gameflowSetPauseEnable(1);
    gameflowSetCaptionPause(0);
}

/* Motion shift callback: switches to weapon 1, the sword. */
static void T_0007DBA0(void *obj)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(obj);
    int old = w->held.weapon;
    w->nextWeapon = 1;
    w->held.weapon = 1;
    setSelectWeapon(1);
    func_0007A8F0(obj, old);
}

/* Motion shift callback: switches to weapon 8, the empty hand. */
static void T_0007DBF0(void *obj)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(obj);
    int old = w->held.weapon;
    w->nextWeapon = 8;
    w->held.weapon = 8;
    setSelectWeapon(8);
    func_0007A8F0(obj, old);
}

/* Motion shift callback: makes the horse react to being kicked. */
static void T_0007DC40(void *actor)
{
    void *horse = nico_GetPlayerCharacterRidingHorseObject(actor);
    if (horse)
        setHorseForceScriptKey(horse, ScriptCtrlDef_SCRHorseKicked);
}

/* The motion's interest mode bits. */
static unsigned int func_0007DC80(void *obj)
{
    char *m = (char *)GAMEUTIL_get_motion_kind(obj);
    if (m == 0) {
        return 0;
    }
    return (((MotionDef *)m)->flags6C >> 15) & 7;
}

/* Does nothing. */
static void func_0007DCB0(void)
{
}
