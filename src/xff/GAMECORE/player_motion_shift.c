/* The callbacks that the player's script calls request at the motion shift, and two small body helpers.
 *
 * player_control.c, player_script.c and player_motion_shift.c reference each other's statics section-relative, like
 * one Original source file, but some of the calls between them are by name, which one C file cannot reproduce. */

#include "gamecore/player_operation.h"

extern void func_00076698(AccessWork *w);
extern void func_00079220(void *ctx, char *c);
extern void func_0007A8F0(void *obj, int old);
static void func_0007D588(void *obj);
static void T_0007D5B0(void *p);
static void T_0007D5E8(void *p);
static void T_0007D630(void);
static void T_0007D648(void *obj);
static void T_0007D6A8(void *obj);
static void T_0007D708(void *obj);
static void T_0007D848(void);
static void T_0007D870(void);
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

static inline char *dldResolveChar(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol)
               ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
               : 0;
}

static inline int checkClothSurface(char *characterClass, float limit)
{
    int result = 1;

    if (*(signed char *)(characterClass + 0x362)) {
        if (*(float *)(characterClass + 0x10C4) > limit) {
            return 0;
        }
        return result;
    }
    return 1;
}

static inline void quatMulFloat(float *out, float *a, float *b)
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
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatConj(float *out, float *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void quatRotate(float *out, float *q, float *v)
{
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
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline void rotByAxis(float *out, float *base, short ang, float *axis)
{
    Quad rot;

    SetQuaternionByAxisRotateVWithNoRegularize(rot, ang, axis);
    quatMulFloat(out, base, rot);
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

        quatConj(inv, q);
        pos = (float *)(c + 0x6D0);
        quatRotate(pos, inv, pos);
    }
    quatMulFloat(q, *(float **)(GetLayoutClass(obj) + 0x13C), q);
    SetCharacterClassRootQuaternion(c, q);
}

/* Motion shift callback: hands the held food item on to be eaten. */
static void func_0007D588(void *obj)
{
    char *w = GetSCRCharaAIWorkPtr(obj);
    int v = *(int *)(w + 0x148);

    *(int *)(w + 0x148) = 0;
    *(int *)(w + 0x14C) = v;
}

/* Motion shift callback: takes the pending omake item and grants it. */
static void T_0007D5B0(void *p)
{
    char *w = ((char *(*)())GetSCRCharaAIWorkPtr)();
    int v = *(int *)(w + 0x148);

    *(int *)(w + 0x148) = 0;
    *(int *)(w + 0x14C) = v;
    nico_setOmakeItemFlag(v, p);
}

/* Motion shift callback: uses the held omake item. */
static void T_0007D5E8(void *p)
{
    char *w = ((char *(*)())GetSCRCharaAIWorkPtr)();

    nico_getOmakeItem(*(int *)(w + 0x14C), p);
    *(int *)(w + 0x148) = 0;
    *(int *)(w + 0x14C) = 0;
}

/* Motion shift callback: deletes the omake item. */
static void T_0007D630(void)
{
    nico_delOmakeItem();
}

/* Motion shift callback: starts aiming the bow. */
static void T_0007D648(void *obj)
{
    char *ai = GetSCRCharaAIWorkPtr(obj);

    func_00079220(obj, ai);
    begin_nico_sight_on(ai + 0x190, obj, gcGlobalVar + 0x260, GetWeaponRange());
    func_000794E0(obj);
}

/* Motion shift callback: starts aiming the harpoon. */
static void T_0007D6A8(void *obj)
{
    char *ai = GetSCRCharaAIWorkPtr(obj);

    func_00079220(obj, ai);
    begin_nico_sight_on(ai + 0x190, obj, gcGlobalVar + 0x260, GetWeaponRange());
    func_00079978(obj);
}

/* Motion shift callback: releases the harpoon toward the aim target. */
static void T_0007D708(void *obj)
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
  func_00076698(w);
  SCRSetupArrow1ByPlayer2(obj, *((int *) (w + 0x70)), v, tgt);
}

/* Motion shift callback: starts sending damage. */
static void T_0007D848(void)
{
    *(int *)(((char *(*)())GetSCRCharaAIWorkPtr)() + 0xE0) = 1;
}

/* Motion shift callback: stops sending damage. */
static void T_0007D870(void)
{
    *(int *)(((char *(*)())GetSCRCharaAIWorkPtr)() + 0xE0) = 0;
}

/* Motion shift callback: sends one attack message. */
static void T_0007D890(void *p)
{
    char *w = ((char *(*)())GetSCRCharaAIWorkPtr)() + 0xA0;
    void *g;

    *(int *)(w + 0x40) = 1;
    g = GetGeometryPointerObject(w);
    SendCharaAttackMsg(p, g, w, 0, (float)getSelectWeapon());
    *(int *)(w + 0x40) = 0;
}

/* Motion shift callback: sends the attack that kills the boss. */
static void T_0007D900(void *p)
{
    char *w = ((char *(*)())GetSCRCharaAIWorkPtr)();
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
    char *w = ((char *(*)())GetSCRCharaAIWorkPtr)() + 0x60;

    if (*(int *)(w + 0x18) == 0)
        *(int *)(w + 0x18) = SCRSetupWeaponPlayer(p, *(int *)(w + 0x10));
}

/* Motion shift callback: puts the weapon away for the empty hand. */
static void T_0007DA20(void *obj)
{
    char *ai = GetSCRCharaAIWorkPtr(obj);
    char *w;
    char *wl;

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
    char *w = GetSCRCharaAIWorkPtr(obj);
    int old = *(int *)(w + 0x70);
    *(int *)(w + 0x7C) = 1;
    *(int *)(w + 0x70) = 1;
    setSelectWeapon(1);
    func_0007A8F0(obj, old);
}

/* Motion shift callback: switches to weapon 8, the empty hand. */
static void T_0007DBF0(void *obj)
{
    char *w = GetSCRCharaAIWorkPtr(obj);
    int old = *(int *)(w + 0x70);
    *(int *)(w + 0x7C) = 8;
    *(int *)(w + 0x70) = 8;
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
    return (*(unsigned int *)(m + 0x6C) >> 15) & 7;
}

/* Does nothing. */
static void func_0007DCB0(void)
{
}
