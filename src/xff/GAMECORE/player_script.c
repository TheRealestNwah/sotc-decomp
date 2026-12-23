#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The player's script calls and accessors: weapons, horse riding, motion shift requests and hang points.
 *
 * player_control.c, player_script.c and player_motion_shift.c reference each other's statics section-relative, like
 * one Original source file, but some of the calls between them are by name, which one C file cannot reproduce. */

#include "port.h"
#include "script_class.h"
#include "game_object.h"
#include "dld.h"
#include "gc_global.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/player_operation.h"

extern void func_00078C58(void *o);
extern void T_00078DA0(void *obj);
extern void func_00079220(void *ctx, PlayerWork *c);
extern void T_00079668(void *obj);
extern void T_00079800(void *obj);
extern void T_00079AA8(void *obj);
extern void T_00079BD8(void *p);
extern void T_00079CA0(void *p);
extern void T_00079D68(void *o);
extern void T_00079ED8(void *o);
extern void T_0007A038(void *o);
extern void T_0007A198(void *o);
extern void T_0007A2F8(void *o);
extern void func_0007A8F0(void *obj, int old);
extern void T_0007AA48(void *obj);
extern int func_0007ABA0(s128 *out, PlayerWork *w, void *obj);
static int func_0007BC80(void *surface);
static int func_0007BE98(void *self, void *g);
static void func_0007BFD8(void *obj);
static void func_0007C0D0(void *obj);
static int T_0007C180(void *geometry);
static void func_0007C1C0(void *c, char *o);
static void func_0007C700(void);
static int func_0007C828(char *obj, int *db);
extern void func_0007D588(void *obj);
extern unsigned int func_0007DC80(void *obj);
extern void func_0007DCB0(void);

static inline int checkThroughObject(void *a, char *o)
{
    char buf[0x50];
    if (o != 0) {
        void *t = ((GameObject *)o)->obj;
        ObjLayout *lc;
        if (t == 0) return 0;
        lc = GetLayoutClass(a);
        if (ClipCollisionDirectCallBackOneObj(buf, lc->lastWorldPos, lc->worldPos, t, 0, 0, 0, 0) != 0)
            return 1;
    }
    return 0;
}

static inline int isAttr(void *g, int mask)
{
    return (nico_GetGeometryPointerAttr(g) & mask) != 0;
}

static inline int attrA(void *g)
{
    return isAttr(g, 4);
}

static inline int attrB(void *g)
{
    return nico_GetGeometryPointerAttr(g) & 1;
}

static inline int attrC(void *g)
{
    return !isAttr(g, 2);
}

static inline int isTrue(EE_LONG v)
{
    return v != 0;
}

static inline void *getHorse(void *a)
{
    void *h = ((ObjCharacter *)GetCharacterClass(a))->controlTarget;
    if (h != a && ((ObjCharacter *)GetCharacterClass(h))->type == 3)
        return h;
    return 0;
}

static inline void *get_horse(void *obj)
{
    void *horse = ((ObjCharacter *)GetCharacterClass(obj))->controlTarget;
    if (horse != obj && ((ObjCharacter *)GetCharacterClass(horse))->type == 3)
        return horse;
    return 0;
}

/* Gives the player a weapon and switches to it. */
void SCRPlayerGetWeapon(int weapon)
{
    void *obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    PlayerWork *w;
    int old;
    int r;

    if (obj == 0)
        return;
    while (*(int *)&GetScriptCharacterClass(obj)->work == 0)
        scrRun();
    w = GetSCRCharaAIWorkPtr(obj);
    old = w->held.weapon;
    r = setIsWeapon(weapon, 1);
    w->held.weapon = r;
    w->nextWeapon = r;
    func_0007A8F0(obj, old);
}

/* Takes a weapon away, switching if it was in hand. */
void SCRPlayerLostWeapon(int weapon)
{
    void *obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    PlayerWork *w;
    int old;
    int r;

    if (obj == 0)
        return;
    w = GetSCRCharaAIWorkPtr(obj);
    old = w->held.weapon;
    r = setIsWeapon(weapon, 0);
    w->held.weapon = r;
    if (r == weapon || r == -1)
        return;
    func_0007A8F0(obj, old);
}

/* The player's sight-on work, or 0 for another object. */
int nico_playerGetSightOn(int arg0)
{
    if (GAMEUTIL_is_player_obj((void *)arg0) == 1) {
        return GetSCRCharaAIWorkPtr(arg0)->sightOn;
    }
    return 0;
}

/* Whether the player is aiming. */
int nico_playerIsActingSightOn(int arg0)
{
    if (GAMEUTIL_is_player_obj((void *)arg0) == 1) {
        return is_doing_nico_sight_on(GetSCRCharaAIWorkPtr(arg0)->sightOn);
    }
    return 0;
}

/* The camera direction wanted while aiming, otherwise the object's local Z direction. */
void nico_playerSightOnDirection(void *out, void *obj)
{
    int p = GAMEUTIL_is_player_obj(obj);
    char *w;

    if (p == 1) {
        w = GetSCRCharaAIWorkPtr(obj)->sightOn;
        if (is_doing_nico_sight_on(w) == 1) {
            get_hope_camera_direction_nico_sight_on(out, w);
            return;
        }
        SCRGetLocalDirZ(out, obj);
        return;
    }
    SCRGetLocalDirZ(out, obj);
}

/* Sets the player's head attention flag. */
void nico_playerSetAttentionHeadActFlag(int arg0, int arg1)
{
    if (GAMEUTIL_is_player_obj((void *)arg0) == 1) {
        GetSCRCharaAIWorkPtr(arg0)->attentionHead = arg1;
    }
}

/* Whether the player is in one of the swimming control modes. */
int nico_playerIsSwimmingNow(void *o)
{
    int m;
    if (GAMEUTIL_is_player_obj(o) == 1) {
        m = ((ObjCharacter *)GetCharacterClass(o))->controlMode;
        if (m == ControlMode_PLAYER_SWIM || m == ControlMode_PLAYER_SWIM_MOVE || m == ControlMode_PLAYER_SWIM_DASH)
            return 1;
    }
    return 0;
}

/* The player's expression work. */
void *nico_playerGetExpression(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->expression;
}

/* The player's expression change work. */
void *nico_playerGetExpressionChange(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->expressionChange;
}

/* Forces the player back to standing and cancels the sword effect. */
int nico_playerActForseStandReset(int arg0)
{
    if (GAMEUTIL_is_player_obj((void *)arg0) == 1) {
        SCRRequestMotionDirect(arg0, ScriptCtrlDef_SCRPlayerForceStand);
        CancelSwordEffect();
        return 1;
    }
    return 0;
}

/* Starts aiming with the raised sword. */
void nico_playerBeginHoistSword(void *a)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(a);
    func_00079220(a, w);
    begin_nico_sight_on(w->sightOn, a, &gcGlobalVar.collisionGroups[OBJ_PLAYER], GetWeaponRange());
}

/* Stops aiming with the raised sword. */
void nico_playerEndHoistSword(void *actor)
{
    char *s = GetSCRCharaAIWorkPtr(actor)->sightOn;
    if (is_doing_nico_sight_on(s) == 1)
        end_nico_sight_on(s);
}

/* Puts the torch out. */
int torchExtinguished(void *a)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(a);
    if (w->torch.anim != 0) {
        _SCRStartLWS(*(int *)&w->torch.anim, -1, 3, &w->torch.animDone);
        w->torch.out = 1;
        w->torch.time = 0.0f;
    }
}

/* Whether the torch is in hand and lit. */
int getTorchInfo(void *actor)
{
    int var_a1;
    PlayerWork *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    var_a1 = 0;
    if (temp_v0->held.weapon == 9) {
        var_a1 = temp_v0->torch.lit != 0;
    }
    return var_a1;
}

/* The current weapon. */
int getCurWeapon(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->held.weapon;
}

/* The player's movement history work. */
void *getPlayerMVHIST(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->moveHistory;
}

/* Gets the player off the horse and restores both objects' control targets. */
void nico_ResetPlayerHorseRidingControl(void *arg0)
{
    void *temp_s0;
    void *temp_s2;

    temp_s0 = (((ObjCharacter *)GetCharacterClass(arg0))->controlSource);
    temp_s2 = GetCharacterClass(temp_s0);
    ChangeCharacterObjControlTarget((int) temp_s0, (int) temp_s0);
    ChangeCharacterObjControlledTarget((int) arg0, (int) arg0, (int) InitialGeometryPointer, 0);
    ResetCharacterClassSyncMode(temp_s2);
    GetSCRCharaAIWorkPtr(temp_s0)->riding = 0;
    nico_resetHorseRidingStatusForHorse((int) arg0);
}

/* The player's riding flag. */
int nico_returnPlayerRidingFlag(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->riding;
}

/* Whether the horse was called; clears the flag. */
int IsHorseCalled_withFlgOff(void *actor)
{
    unsigned char temp_v1;
    PlayerWork *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    temp_v1 = temp_v0->horseCalled;
    if (temp_v1 == 1) {
        temp_v0->horseCalled = 0U;
    }
    return temp_v1;
}

/* Whether the horse is under automatic control. */
unsigned char IsHorseAutoControlled(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->horseAutoControlled;
}

/* Whether the player is hanging from the horse. */
int player_IsHorseHang(void *o)
{
    int m = ((ObjCharacter *)GetCharacterClass(o))->controlMode;
    if (m == ControlMode_PLAYER_RIDING_HANG || m == ControlMode_PLAYER_RIDING_HANG_DOWN_R ||
        m == ControlMode_PLAYER_RIDING_HANG_DOWN_L || m == ControlMode_PLAYER_DUMMY)
        return 1;
    return 0;
}

/* Whether the player is swimming. */
int player_IsSwiming(void *actor)
{
    return GAMEUTIL_is_swimming_now(actor);
}

/* Predicts the player's position a given time ahead. */
void getPlayerPosAfterXSeconds(void *obj, float *out, float t)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(obj);

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG((char *)w + 0x1940);
        EeReg o2 = EE_REG((float)(t));
        EeReg r8 = {{0}};
        vu0_load(4, EE_ADDR(o1, 0x0));
        r8 = o2;
        vu0_qmtc2(5, r8);
        vu0_mul(&VF(6), VU0_XYZW, VF(4), vu0_bc(VF(5), 0));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf5\n"
                         "vmulx.xyzw vf6, vf4, vf5x\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"((char *)w + 0x1940), "f"(t) : "$8", "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(out);
        EeReg o2 = EE_REG(((ObjLayout *)GetLayoutClass(obj))->worldPos);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_add(&VF(6), VU0_XYZ, VF(4), VF(5));
        vu0_move(&VF(6), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "vadd.xyz vf6, vf4, vf5\n"
                         "vmove.w vf6, vf0\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(out), "r"(((ObjLayout *)GetLayoutClass(obj))->worldPos) : "memory");
#endif
}

/* Records the arrow's position. */
void getArrowPos(void *arg0, s128 *arg1)
{
    if ((arg0 != NULL) && (((ScriptCharacter *)GetScriptCharacterClass(arg0))->work != 0)) {
        GetSCRCharaAIWorkPtr(arg0)->arrowPos = (s128) *arg1;
    }
}

/* Records the arrow's state. */
void getArrowInfo(void *arg0, int arg1)
{
    if ((arg0 != 0) && (((ScriptCharacter *)GetScriptCharacterClass(arg0))->work != 0)) {
        GetSCRCharaAIWorkPtr(arg0)->arrowInfo = arg1;
    }
}

/* The current weapon. */
int player_getWeaponType(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->held.weapon;
}

/* Sets the flag that turns off automatic horse control. */
void player_AutoHorseCtrlOff(int arg0)
{
    D_0017AE8C = arg0;
}

/* The player's collision continuation work. */
void *getPlayerColCont(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->colCont;
}

/* The player's second collision continuation work. */
void *getPlayerColCont2(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->colCont2;
}

/* The last attribute status. */
EE_LONG getPlayerLastAttrStatus(void)
{
    return D_0017AE80;
}

/* The last parent object. */
int getPlayerLastParentObj(void)
{
    return D_0017AE88;
}

/* Collision filter: whether the player collides with a surface of these attributes. */
int playerPlaneJudgeFunc(void *surface)
{
    unsigned EE_LONG attribute;
    unsigned EE_LONG kind, mode, flags;

    attribute = *GetCollisionDBAttributeAdr(surface);
    kind = attribute & 0x7C000000;
    flags = attribute & (0xF800ULL << 20);
    mode = attribute & (0xF000ULL << 30);
    if (kind == 0x34000000 || kind == 0x64000000 || kind == 0x68000000 || kind == 0x6C000000 ||
        kind == 0x24000000 || kind == 0x48000000 || kind == 0x30000000 || kind == 0x04000000 ||
        flags == (0x8000ULL << 18) || flags == (0xB800ULL << 20) || flags == (0x8000ULL << 16) ||
        flags == (0xC000ULL << 18) || flags == (0xA000ULL << 19) || flags == (0xA000ULL << 18) ||
        mode == (0x8000ULL << 28))
        return 0;
    return 1;
}

/* The same filter for the camera, which also accepts one more surface kind. */
int playerPlaneJudgeFuncCameraFilter(void *surface)
{
    unsigned EE_LONG attribute;
    unsigned EE_LONG kind, mode, flags;
    int r;

    if ((*GetCollisionDBAttributeAdr(surface) & 0x7C000000) == 0x24000000)
        return 1;
    attribute = *GetCollisionDBAttributeAdr(surface);
    kind = attribute & 0x7C000000;
    flags = attribute & (0xF800ULL << 20);
    mode = attribute & (0xF000ULL << 30);
    if (kind == 0x34000000 || kind == 0x64000000 || kind == 0x68000000 || kind == 0x6C000000 ||
        kind == 0x24000000 || kind == 0x48000000 || kind == 0x30000000 || kind == 0x04000000 ||
        flags == (0x8000ULL << 18) || flags == (0xB800ULL << 20) || flags == (0x8000ULL << 16) ||
        flags == (0xC000ULL << 18) || flags == (0xA000ULL << 19) || flags == (0xA000ULL << 18) ||
        mode == (0x8000ULL << 28))
        r = 0;
    else
        r = 1;
    return r;
}

/* Deletes the torch object. */
void torchObjRelease(void *actor)
{
    int temp_v0_2;
    PlayerWork *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    temp_v0_2 = (temp_v0->torchObj);
    if (temp_v0_2 != 0) {
        isysRequestDeleteObj(temp_v0_2);
    }
    (temp_v0->torchObj) = 0;
}

/* The torch object. */
int getTorchObj(void *actor)
{
    return (int)GetSCRCharaAIWorkPtr(actor)->torchObj;
}

/* The collision attribute last hit by the weapon. */
EE_LONG getPlayerWeaponHitAttr(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->hitAttr;
}

/* Sets the pending grip damage. */
void player_SetGripDamage(void *actor, float damage)
{
    GetSCRCharaAIWorkPtr(actor)->gripDamage = damage;
}

/* Hides the listed player objects for the mantle of camouflage. */
void nico_hydePlayerByMagireManteau(void *a, int b)
{
    HydeList *h = &SH_PlayerHydeObjListPlayerHydeList;
    if (h->n != 0)
        parseHydeObject(a, h->list, h->n, b, 3);
}

/* Hides the listed player objects when the camera is too close. */
int nico_hydePlayerByNearClip(void *a, int b)
{
    HydeList *h = &SH_PlayerHydeObjListPlayerHydeList;
    if (h->n != 0)
        parseHydeObject(a, h->list, h->n, b, 7);
    return 0;
}

/* Sets the weapon change icon flag. */
void playerWeaponChangeIconMax(void)
{
    void *temp_v0;

    temp_v0 = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    if (temp_v0 != 0) {
        GetSCRCharaAIWorkPtr(temp_v0)->weaponIconMax = 1;
    }
}

/* The horse pressing the player against a wall, or 0. */
int nico_playerCheckNippingWithHorseAndWall(int actor)
{
    char *player = GetCharacterClass((void *)actor);
    if (*(signed char *)(player + 0x535) && ((ObjCharacter *)player)->touching) {
        int horse = *(int *)(player + 0xFF8);
        ObjCharacter *character = GetCharacterClass((void *)horse);
        if (character && character->type == 3)
            return horse;
    }
    return 0;
}

/* Sets the two weapon scripts of the player from a definition. */
void player_setWeaponScriptSwitch(void *actor, WeaponScriptDefinition *weapon)
{
    CharacterClass *character = GetCharacterClass(actor);
    character->first = dldResolve(&weapon->first);
    character = GetCharacterClass(actor);
    character->second = dldResolve(&weapon->second);
}

/* Whether the given object's geometry passes through the player. */
int nico_CheckPlayerThroughObject(char *o)
{
    void *p = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    if (p == 0) return 0;
    return checkThroughObject(p, o);
}

/* Clip test of one object's layout against the given geometry. */
int nico_CheckThroughObject(void *a, char *o)
{
    char buf[0x50];
    if (o != 0) {
        void *t = ((GameObject *)o)->obj;
        ObjLayout *lc;
        if (t == 0) return 0;
        lc = GetLayoutClass(a);
        if (ClipCollisionDirectCallBackOneObj(buf, lc->lastWorldPos, lc->worldPos, t, 0, 0, 0, 0) != 0)
            return 1;
    }
    return 0;
}

/* Creates the object shown when the player gets an item. req.e is assigned twice: gcc keeps one store, but the
   duplicate gives the original store order. */
PS2_VOID(int) nico_CreatePlayerGetItemObject(void *node, void *parent)
{
    char geom[0x40];
    LoadReq req;

    SetGeometryPointerNodePosState(geom, node, 0x10000, IdentityQuaternion, ZeroPoint);
    req.e = 1;
    req.a[0] = 0;
    req.a[1] = 0;
    req.a[2] = 0;
    req.a[3] = 0;
    req.geom = geom;
    req.b[0] = 0;
    req.b[1] = 0;
    req.b[2] = 0;
    req.c = 1;
    req.d[0] = 0;
    req.d[1] = 0;
    req.e = 1;
    req.f[0] = 0;
    req.f[1] = 0;
    req.f[2] = 0;
    PS2_IMPLICIT(return (int)) loadObj(parent, &req, rootPtn, &gcGlobalVar.grp280, 0, 4);
}

/* The flag that turns off automatic horse control. */
int player_IsHorseCtrlOff(void)
{
    return D_0017AE8C;
}

/* The bound damage level from the player's parameters. */
float player_GetBoundDamageLevel(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->param->boundDamageLevel;
}

/* Collision filter for the sword ray. */
static int func_0007BC80(void *surface)
{
    unsigned EE_LONG attribute;
    unsigned EE_LONG kind, mode, flags;
    int r;

    if ((*GetCollisionDBAttributeAdr(surface) & (0xFE00ULL << 38)) == (0x9400ULL << 38))
        return 0;
    attribute = *GetCollisionDBAttributeAdr(surface);
    kind = attribute & 0x7C000000;
    flags = attribute & (0xF800ULL << 20);
    mode = attribute & (0xF000ULL << 30);
    if (kind == 0x34000000 || kind == 0x64000000 || kind == 0x68000000 || kind == 0x6C000000 ||
        kind == 0x24000000 || kind == 0x48000000 || kind == 0x30000000 || kind == 0x04000000 ||
        flags == (0x8000ULL << 18) || flags == (0xB800ULL << 20) || flags == (0x8000ULL << 16) ||
        flags == (0xC000ULL << 18) || flags == (0xA000ULL << 19) || flags == (0xA000ULL << 18) ||
        mode == (0x8000ULL << 28))
        r = 0;
    else
        r = 1;
    return r;
}

/* Whether the weapon marker is shown. */
unsigned char isWeaponTargetMarker(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->aiming;
}

/* Whether the weapon target is within reach of the object. */
int isWeaponTargetReady(void *object)
{
    void *target = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_BOSS]);
    ObjLayout *targetLayout;
    ObjLayout *layout;
    float distance;
    if (target == 0) goto fail;
    targetLayout = GetLayoutClass(target);
    layout = GetLayoutClass(object);
    distance = vu0_dist3(targetLayout->worldPos, layout->worldPos);
    if (distance < GetWeaponRange()) goto success;
    if (!((unsigned EE_LONG)((ObjCharacter *)GetCharacterClass(object))->parentAttr & 1ULL)) goto fail;
success:
    return 1;
fail:
    return 0;
}

/* Whether the player is gripping or hanging in a mode that the geometry attribute allows. */
static int func_0007BE98(void *self, void *g)
{
    int mode = ((CharaClass *(*)(PS2_VOID()))GetCharacterClass)(PS2_IMPLICIT(self))->controlMode;

    if (mode == ControlMode_PLAYER_GRIP1 || mode == ControlMode_PLAYER_GRIP1_ATTACK ||
        mode == ControlMode_PLAYER_GRIP1_ATTACK2 || mode == ControlMode_PLAYER_GRIP2 ||
        mode == ControlMode_PLAYER_GRIP2_ATTACK || mode == ControlMode_PLAYER_GRIP2_ATTACK2 ||
        mode == ControlMode_PLAYER_GRIP2_Y_REVISE_START || mode == ControlMode_PLAYER_GRIP2_Y_REVISE) {
        if (isTrue(attrA(g)) || (isTrue(attrB(g)) && isTrue(attrC(g))))
            return 1;
        return 0;
    }
    return 1;
}

/* Unloads the parachute object. */
void nico_deletePlayerParachute(void *actor)
{
    void **p = (void **)&GetSCRCharaAIWorkPtr(actor)->parachute;
    if (*p != 0) {
        unloadObj(*p);
        *p = 0;
    }
    nico_ResetCharacterObjFallDownInfo(actor);
}

/* Releases the player's collision, hang point, cliff and parachute work. */
static void func_0007BFD8(void *obj)
{
    PlayerWork *work = GetSCRCharaAIWorkPtr(obj);
    void **child;
    ColCont2_Release(work->colCont2);
    player_resetHangPointWork(work->hangPoint);
    player_resetAvoidDangerCliffWork(obj, work->dangerCliff);
    child = (void **)&GetSCRCharaAIWorkPtr(obj)->parachute;
    if (*child) {
        unloadObj(*child);
        *child = 0;
    }
    nico_ResetCharacterObjFallDownInfo(obj);
    player_resetSlipEffect(obj, work->slipEffect);
}

/* Resets the horse's riding status. */
void nico_resetPlayerHorseBridle(void *a)
{
    void *h = getHorse(a);
    if (h != 0)
        nico_resetHorseRidingStatusForHorse(h);
}

/* Releases the player's horse, collision and cliff work at the end of control. */
static void func_0007C0D0(void *obj)
{
    PlayerWork *work = GetSCRCharaAIWorkPtr(obj);
    void *horse = get_horse(obj);
    if (horse)
        nico_resetHorseRidingStatusForHorse(horse);
    GetSCRCharaAIWorkPtr(obj)->riding = 0;
    ColCont2_Release(getPlayerColCont2(obj));
    player_resetHangPointWork(work->hangPoint);
    player_resetAvoidDangerCliffWork(obj, work->dangerCliff);
    player_resetSlipEffect(obj, work->slipEffect);
}

/* Whether the geometry's collision attribute has one of the bridge bits. */
static int T_0007C180(void *geometry)
{
    EE_LONG attr = charrootdyn_getCollisionAttribute(geometry);
    int r = 0;
    if ((attr & 3) == 1 || (attr & 4))
        r = 1;
    return r;
}

/* Clears the accumulate attack flag once its motion has ended. */
static void func_0007C1C0(void *c, char *o)
{
    char *m;

    if (((PlayerWork *)o)->accumulateAttack == 1) {
        m = GAMEUTIL_get_motion_kind(c);
        if (!m || *(int *)(m + 0x90) != 0x31)
            ((PlayerWork *)o)->accumulateAttack = 0;
    }
}

/* Halves the player's turning speed. */
void SCRPlayerRotateStop(void *actor)
{
    void *temp_v1;

    temp_v1 = ((void *)((ObjLayout *)GetLayoutClass(actor))->dynamics);
    (*(float *)((char *)(temp_v1) + 0x50)) = (float) ((*(float *)((char *)(temp_v1) + 0x50)) * 0.5f);
}

/* Picks up the item the player stands by and sets the omake flags. */
void SCRPlayerPickUp(void *a)
{
    PlayerWork *w = GetSCRCharaAIWorkPtr(a);
    if (w->pickUp == 0)
        return;
    _omakeGetFlagSet(0x10);
    _omakeSelectFlagSet(0x10);
    SCRPlayerGetWeapon(9);
    SetLayoutObjAccessSwitch(w->pickUp, 0);
    w->pickUp = 0;
    if (w->torchObj != 0) {
        isysRequestDeleteObj(w->torchObj);
        w->torchObj = 0;
    }
}

/* Calls the horse and points the camera's interest at it. */
void SCRPlayerCallHorse(void *actor)
{
    int temp_s0;
    int temp_v0;

    GetSCRCharaAIWorkPtr(actor)->horseCalled = 1;
    temp_s0 = get_game_camera(get_main_cameraman());
    temp_v0 = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]);
    if (temp_v0 != 0) {
        begin_object_interest_game_camera(temp_s0, temp_v0);
    }
}

/* Ends the camera's interest in the horse. */
void SCRPlayerCallHorseEnd(void *actor)
{
    PlayerWork *temp_s0;

    temp_s0 = GetSCRCharaAIWorkPtr(actor);
    end_object_interest_game_camera(get_game_camera(get_main_cameraman()));
    temp_s0->horseCalled = 0;
}

/* Does nothing. */
void SCRPlayerReset(void)
{

}

/* Requests func_00078C58 at the motion shift. */
void SCRWeaponReload(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_00078C58);
}

/* Requests func_0007D588 at the motion shift. */
void SCRFoodTakeBegin(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0007D588);
}

/* Requests T_00078DA0 at the motion shift. */
void SCRFoodTakeEnd(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_00078DA0);
}

/* Requests D_0007D5B0 at the motion shift. */
void SCRItemTakeBegin(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D5B0);
}

/* Requests D_0007D5E8 at the motion shift. */
void SCRItemTakeEnd(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D5E8);
}

/* Requests D_0007D630 at the motion shift. */
void SCRItemTakeDelete(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D630);
}

/* Starts a charged attack and its camera vibration. */
void SCRPlayerBeginAccumulateAttack(void *actor)
{
    GetSCRCharaAIWorkPtr(actor)->accumulateAttack = 1;
    boot_camera_lws_animation_by_script(SCameraLwsAnimationParam_PLAYER_ACCUMULATE_ATTACK_CAM_VIB);
}

/* Requests D_0007D648 at the motion shift. */
void SCRArrowStart(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D648);
}

/* Requests T_000794E0 at the motion shift. */
void SCRArrowContinue(void *character)
{
    RequestCharacterMotionShiftFunc(character, T_000794E0);
}

/* Requests T_00079668 at the motion shift. */
void SCRArrowLoopStart(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_00079668);
}

/* Requests T_00079800 at the motion shift. */
void SCRArrowLoopEnd(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_00079800);
}

/* Requests D_0007D6A8 at the motion shift. */
void SCRHarpoonStart(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D6A8);
}

/* Requests T_00079978 at the motion shift. */
void SCRHarpoonContinue(void *character)
{
    RequestCharacterMotionShiftFunc(character, T_00079978);
}

/* Requests T_00079AA8 at the motion shift. */
void SCRHarpoonLoopStart(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_00079AA8);
}

/* Requests D_0007D708 at the motion shift. */
void SCRHarpoonLoopEnd(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D708);
}

/* Requests D_0007D848 at the motion shift. */
void SCRPlayerSendDamageStart(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D848);
}

/* Requests D_0007D870 at the motion shift. */
void SCRPlayerSendDamageEnd(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D870);
}

/* Requests D_0007D890 at the motion shift. */
void SCRPlayerSendDamage(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D890);
}

/* Requests T_00079BD8 at the motion shift. */
void SCRPlayerSendDamageLater(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_00079BD8);
}

/* Requests D_0007D900 at the motion shift. */
void SCRPlayerSendDeathDamageLater(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D900);
}

/* Requests T_00079CA0 at the motion shift. */
void SCRPlayerSendDiveDamageLater(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_00079CA0);
}

/* Requests T_00079D68 at the motion shift. */
void SCRPlayerSowrdDeathHitSound(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_00079D68);
}

/* Requests T_00079ED8 at the motion shift. */
void SCRPlayerSowrdHitSound(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_00079ED8);
}

/* Requests T_0007A038 at the motion shift. */
void SCRPlayerSowrdHitSoundMiddle(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_0007A038);
}

/* Requests T_0007A198 at the motion shift. */
void SCRPlayerSowrdHitSoundLarge(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_0007A198);
}

/* Requests T_0007A2F8 at the motion shift. */
void SCRPlayerSowrdDiveHitSound(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_0007A2F8);
}

/* Requests D_0007D998 at the motion shift. */
void SCRPlayerFullPower(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D998);
}

/* Requests D_0007D9B0 at the motion shift. */
void SCRPlayerFullPowerAndHp(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D9B0);
}

/* Does nothing. */
static void func_0007C700(void)
{
}

/* Lights the held torch for a given time. */
void torchAttached(void *actor, float fparg0)
{
    PlayerWork *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    if (temp_v0->held.weapon == 9) {
        temp_v0->torch.limit = fparg0;
        temp_v0->torch.out = 0;
        temp_v0->torch.time = (float) gcGlobalVar.gameDelta;
    }
}

/* The recorded arrow position. */
void sendArrowPos(s128 *out, void *a)
{
    *out = GetSCRCharaAIWorkPtr(a)->arrowPos;
}

/* The recorded arrow state. */
int sendArrowInfo(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->arrowInfo;
}

/* As nico_ResetPlayerHorseRidingControl, keeping the current motion speed. */
void nico_ResetPlayerHorseRidingControlAndContinueMotionCurrentSpeed(void *arg0)
{
    void *temp_s0;
    void *temp_s2;

    temp_s0 = (((ObjCharacter *)GetCharacterClass(arg0))->controlSource);
    temp_s2 = GetCharacterClass(temp_s0);
    ChangeCharacterObjControlTarget((int) temp_s0, (int) temp_s0);
    ChangeCharacterObjControlledTarget((int) arg0, (int) arg0, (int) InitialGeometryPointer, 0);
    ResetCharacterClassSyncMode(temp_s2);
    GetSCRCharaAIWorkPtr(temp_s0)->riding = 0;
    nico_resetHorseRidingStatusForHorse((int) arg0);
    ContinueMotionCurrentSpeed(arg0);
}

/* Collects the climbable edges of the collision surfaces in db into obj's edge list (0x14 bytes each, at most
   obj+0x10): for every surface with attribute type 1 or flag 4, each neighbour without either gives an edge.
   Returns the number of edges. */
static int func_0007C828(char *obj, int *db)
{
    int count = 0;
    int max = *(short *)(obj + 0x10);
    int n = db[0];
    char *out = *(char **)(obj + 0x24);
    Surface *surface = (Surface *)db[3];
    int capacity = db[1];
    Surface next[3];

    if (capacity < n)
        n = capacity;
    n--;
    for (; n != -1; n--, surface++) {
        unsigned EE_LONG attr;
        Surface *p;
        int i;
        int left;

        if (surface->id == 0)
            continue;
        attr = *GetCollisionDBAttributeAdr(surface);
        if ((attr & 3) != 1 && (attr & 4) == 0)
            continue;
        GetCollisionDBNext3Direct(next, surface);
        p = next;
        for (i = 0, left = 2; left != -1; left--, p++, i++) {
            unsigned EE_LONG flag;

            if (p->id == 0)
                continue;
            attr = *GetCollisionDBAttributeAdr(p);
            flag = attr & 4;
            ASM_BARRIER("" : "+r"(flag)); /* both masks are worked out before the first test */
            attr &= 3;
            if (attr == 1)
                continue;
            if (flag)
                continue;
            MakeCollisionEdgePointer(out, surface, i);
            out += 0x14;
            count++;
            if (max <= count)
                goto end;
        }
    }
end:
    return count;
}

/* Requests D_0007D9D8 at the motion shift. */
void SCRPlayerCombatMode(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007D9D8);
}

/* Requests D_0007DA20 at the motion shift. */
void SCRPlayerNonCombatMode(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007DA20);
}

/* Requests D_0007DB60 at the motion shift. */
void SCRPlayerPauseDisable(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007DB60);
}

/* Requests D_0007DB80 at the motion shift. */
void SCRPlayerPauseEnable(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007DB80);
}

/* Requests T_0007AA48 at the motion shift. */
void SCRPlayerTorchThrow(void *character)
{
    RequestCharacterMotionShiftFunc(character, &T_0007AA48);
}

/* Requests D_0007DBA0 at the motion shift. */
void SCRWeaponSword(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007DBA0);
}

/* Requests D_0007DBF0 at the motion shift. */
void SCRWeaponHand(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007DBF0);
}

/* Requests D_0007DC40 at the motion shift. */
void SCRHorseKick(void *character)
{
    RequestCharacterMotionShiftFunc(character, D_0007DC40);
}

/* Turns the head toward the point of interest. */
void nico_playerIK_attention_head(void **arg)
{
    void *obj = *arg;
    int mode = func_0007DC80(obj);
    PlayerWork *w = GetSCRCharaAIWorkPtr(obj);
    s128 v;
    if (mode == 1 && func_0007ABA0(&v, w, obj) == 1) {
        begin_motion_ik_interest(w->headInterest);
    } else {
        request_end_motion_ik_interest(w->headInterest);
        v = (*(s128 *)ZeroPoint);
    }
    doit_motion_ik_interest(w->headInterest, arg, &v, gcGlobalVar.gameDelta);
}

/* Turns the chest toward the point of interest. */
void nico_playerIK_attention_chest(void **arg)
{
    void *obj = *arg;
    int mode = func_0007DC80(obj);
    PlayerWork *w = GetSCRCharaAIWorkPtr(obj);
    s128 v;
    if (mode == 2 && func_0007ABA0(&v, w, obj) == 1) {
        begin_motion_ik_interest(w->chestInterest);
    } else {
        request_end_motion_ik_interest(w->chestInterest);
        v = (*(s128 *)ZeroPoint);
    }
    doit_motion_ik_interest(w->chestInterest, arg, &v, gcGlobalVar.gameDelta);
}

/* Requests func_0007DCB0 at the motion shift. */
void nico_playeGripDamage(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0007DCB0);
}

/* Sets the grip hold flag. */
void nico_playeGripholdOn(void *actor)
{
    GetSCRCharaAIWorkPtr(actor)->gripHold = 1;
}

/* Clears the grip hold flag. */
void nico_playeGripholdOff(void *actor)
{
    GetSCRCharaAIWorkPtr(actor)->gripHold = 0;
}

/* Starts holding the horse's bridle. */
void nico_setPlayerHorseBridle(void *actor)
{
    void *horse = getHorse(actor);
    if (horse)
        nico_setHorseRidingStatusForHorse(horse, actor, SkelFocusDef_PLAYER_HAND_A_L->node, RO_0017E250, 0.035f);
}

/* Short bridle in both hands. */
void nico_setPlayerHorseBridleDoubleShort(void *a)
{
    void *h = getHorse(a);
    if (h != 0)
        nico_setHorseBridleDoubleShort(h);
}

/* Long bridle on the left. */
void nico_setPlayerHorseBridleLeftLong(void *a)
{
    void *h = getHorse(a);
    if (h != 0)
        nico_setHorseBridleLeftLong(h);
}

/* Long bridle on the right. */
void nico_setPlayerHorseBridleRightLong(void *a)
{
    void *h = getHorse(a);
    if (h != 0)
        nico_setHorseBridleRightLong(h);
}

/* Long bridle in both hands. */
void nico_setPlayerHorseBridleDoubleLong(void *a)
{
    void *h = getHorse(a);
    if (h != 0)
        nico_setHorseBridleDoubleLong(h);
}

/* Mounts the horse that is the player's parent object. */
void nico_ChangePlayerHorseRidingControlWithParentObj(unsigned char *actor)
{
    ObjLayout *layout = GetLayoutClass(actor);

    if (layout->hasParent != 0) {
        char *geometry = (char *)layout + 0xC0;
        PlayerWork *work = GetSCRCharaAIWorkPtr(actor);
        void *parent = GetGeometryPointerObject(geometry);
        SendCharaControlChangeMsg(actor, (int)parent);
        SendCharaControlledChangeMsg(parent, actor, geometry);
        SendCharaAddMotionSyncStartMsg(actor, (int)parent);
        SendCharaNodeParentSetMsg(actor, GetGeometryPointerObject(geometry), 0x10000);
        nico_setHorseRidingStatusForHorse(parent, actor, SkelFocusDef_PLAYER_HAND_A_L->node, RO_0017E250, 0.035f);
        work->riding = 1;
    }
}

/* Mounts the horse found by the vertical collision. */
void nico_ChangePlayerHorseRidingControlWithVCol(unsigned char *actor)
{
    char *character = (char *)GetCharacterClass(actor);

    if (((ClimbInfo *)((ObjCharacter *)character)->edgeInfo)->wall != 0) {
        char *geometry = ((ClimbInfo *)((ObjCharacter *)character)->edgeInfo)->wallPoint;
        PlayerWork *work = GetSCRCharaAIWorkPtr(actor);
        void *parent = GetGeometryPointerObject(geometry);
        SendCharaControlChangeMsg(actor, (int)parent);
        SendCharaControlledChangeMsg(parent, actor, geometry);
        SendCharaAddMotionSyncStartMsg(actor, (int)parent);
        SendCharaNodeParentSetMsg(actor, GetGeometryPointerObject(geometry), 0x10000);
        nico_setHorseRidingStatusForHorse(parent, actor, SkelFocusDef_PLAYER_HAND_A_L->node, RO_0017E250, 0.035f);
        work->riding = 1;
    }
}

/* Mounts the horse found by the horizontal collision. */
void nico_ChangePlayerHorseRidingControlWithHCol(unsigned char *actor)
{
    char *character = (char *)GetCharacterClass(actor);

    if (((FloorInfo *)((ObjCharacter *)character)->parentInfo)->found != 0) {
        char *geometry = ((FloorInfo *)((ObjCharacter *)character)->parentInfo)->point;
        PlayerWork *work = GetSCRCharaAIWorkPtr(actor);
        void *parent = GetGeometryPointerObject(geometry);
        SendCharaControlChangeMsg(actor, (int)parent);
        SendCharaControlledChangeMsg(parent, actor, geometry);
        SendCharaAddMotionSyncStartMsg(actor, (int)parent);
        SendCharaNodeParentSetMsg(actor, GetGeometryPointerObject(geometry), 0x10000);
        nico_setHorseRidingStatusForHorse(parent, actor, SkelFocusDef_PLAYER_HAND_A_L->node, RO_0017E250, 0.035f);
        work->riding = 1;
    }
}

/* Puts the player on the horse wherever it is. */
void nico_ForceChangePlayerHorseRidingControl(unsigned char *actor)
{
    char geometry[0x40];
    void *horse;

    horse = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]);
    if (horse != 0) {
        PlayerWork *work;
        void *parent;

        SetGeometryPointerNodePosState(geometry, horse, 0, IdentityQuaternion, ZeroPoint);
        work = GetSCRCharaAIWorkPtr(actor);
        parent = GetGeometryPointerObject(geometry);
        SendCharaControlChangeMsg(actor, (int)parent);
        SendCharaControlledChangeMsg(parent, actor, geometry);
        SendCharaAddMotionSyncStartMsg(actor, (int)parent);
        SendCharaNodeParentSetMsg(actor, GetGeometryPointerObject(geometry), 0x10000);
        nico_setHorseRidingStatusForHorse(parent, actor, SkelFocusDef_PLAYER_HAND_A_L->node, RO_0017E250, 0.035f);
        work->riding = 1;
    }
}

/* Makes the vertical collision's object the player's parent node. */
void nico_ChangePlayerHorseRidingParentWithVCol(void *o)
{
    char *c = GetCharacterClass(o);
    if (((ClimbInfo *)((ObjCharacter *)c)->edgeInfo)->wall != 0) {
        SendCharaNodeParentSetMsg(
            o, GetGeometryPointerObject(((ClimbInfo *)((ObjCharacter *)c)->edgeInfo)->wallPoint), 0x10000);
        c = 0;
    }
}

/* Sets the edge hang point. */
void nico_setPlayerEdgePoint(void *actor)
{
    player_setEdgeHangPointGeometry(actor, GetSCRCharaAIWorkPtr(actor)->hangPoint);
}

/* Sets the grip hang point. */
void nico_setPlayerGripPoint(int actor)
{
    player_setGripHangPointGeometry((void *)actor,
        GetSCRCharaAIWorkPtr((void *)actor)->hangPoint);
}

/* Sets the hang point on the dangerous edge found. */
void SetPlayerDangerEdgePoint(void *actor)
{
    player_setDangerEdgePoint(actor, GetSCRCharaAIWorkPtr(actor)->dangerCliff);
}

/* Sets the hang point on the other side of the edge. */
void SetPlayerDangerEdgeOtherSidePlanePoint(void *actor)
{
    player_setDangerEdgeOtherSidePlanePoint(actor, GetSCRCharaAIWorkPtr(actor)->dangerCliff);
}

/* The same, keeping the rotation by inertia. */
void SetPlayerDangerEdgeOtherSidePlanePointWithInertiaRot(void *obj)
{
    player_setDangerEdgeOtherSidePlanePoint(obj, GetSCRCharaAIWorkPtr(obj)->dangerCliff);
    SetInertiaRotInterpMode(obj);
}

/* Parents the player to the point found by the hell danger check. */
int SetPlayerHellDangerPoint(int a)
{
    return ((int (*)())player_setHellDangerPoint)(a, ((char *(*)())GetSCRCharaAIWorkPtr)(a) + 7088 PS2_IMPLICIT(, 0, 0));
}
