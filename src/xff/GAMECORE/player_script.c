/* The player's script calls and accessors: weapons, horse riding, motion shift requests and hang points.
 *
 * player_control.c, player_script.c and player_motion_shift.c reference each other's statics section-relative, like
 * one Original source file, but some of the calls between them are by name, which one C file cannot reproduce. */

#include "gamecore/player_operation.h"

extern void func_00078C58(void *o);
extern void T_00078DA0(void *obj);
extern void func_00079220(void *ctx, char *c);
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
extern int func_0007ABA0(s128 *out, char *w, void *obj);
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

static inline char *dldResolveExpr(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline int checkThroughObject(void *a, char *o)
{
    char buf[0x50];
    if (o != 0) {
        void *t = *(void **)(o + 8);
        char *lc;
        if (t == 0) return 0;
        lc = GetLayoutClass(a);
        if (ClipCollisionDirectCallBackOneObj(buf, *(void **)(lc + 0x138), *(void **)(lc + 0x134), t, 0, 0, 0, 0) != 0)
            return 1;
    }
    return 0;
}

static inline float distanceXYZ(float *a, float *b)
{
    float distance;
    __asm__ __volatile__(
        "lqc2 vf5, 0(%1)\n" "lqc2 vf6, 0(%2)\n"
        "vsub.xyzw vf7, vf5, vf6\n" "vmul.xyz vf7, vf7, vf7\n"
        "vmulax.w ACC, vf0, vf7x\n" "vmadday.w ACC, vf0, vf7y\n"
        "vmaddz.w vf7, vf0, vf7z\n" "vsqrt Q, vf7w\n"
        "vwaitq\n" "cfc2 $2, $vi22\n" "mtc1 $2, %0\n"
        : "=f"(distance) : "r"(a), "r"(b) : "$2");
    return distance;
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

static inline int isTrue(long v)
{
    return v != 0;
}

static inline void *getHorse(void *a)
{
    void *h = *(void **)(GetCharacterClass(a) + 0x950);
    if (h != a && *(short *)(GetCharacterClass(h) + 0x370) == 3)
        return h;
    return 0;
}

static inline void *get_horse(void *obj)
{
    void *horse = *(void **)(GetCharacterClass(obj) + 0x950);
    if (horse != obj && *(short *)(GetCharacterClass(horse) + 0x370) == 3)
        return horse;
    return 0;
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

/* Gives the player a weapon and switches to it. */
void SCRPlayerGetWeapon(int weapon)
{
    void *obj = SCRGetFirstObj(gcGlobalVar + 0x2B0);
    char *w;
    int old;
    int r;

    if (obj == 0)
        return;
    while (*(int *)(GetScriptCharacterClass(obj) + 0x1200) == 0)
        scrRun();
    w = GetSCRCharaAIWorkPtr(obj);
    old = *(int *)(w + 0x70);
    r = setIsWeapon(weapon, 1);
    *(int *)(w + 0x70) = r;
    *(int *)(w + 0x7C) = r;
    func_0007A8F0(obj, old);
}

/* Takes a weapon away, switching if it was in hand. */
void SCRPlayerLostWeapon(int weapon)
{
    void *obj = SCRGetFirstObj(gcGlobalVar + 0x2B0);
    char *w;
    int old;
    int r;

    if (obj == 0)
        return;
    w = GetSCRCharaAIWorkPtr(obj);
    old = *(int *)(w + 0x70);
    r = setIsWeapon(weapon, 0);
    *(int *)(w + 0x70) = r;
    if (r == weapon || r == -1)
        return;
    func_0007A8F0(obj, old);
}

/* The player's sight-on work, or 0 for another object. */
int nico_playerGetSightOn(int arg0)
{
    if (GAMEUTIL_is_player_obj((void *)arg0) == 1) {
        return GetSCRCharaAIWorkPtr(arg0) + 0x190;
    }
    return 0;
}

/* Whether the player is aiming. */
int nico_playerIsActingSightOn(int arg0)
{
    if (GAMEUTIL_is_player_obj((void *)arg0) == 1) {
        return is_doing_nico_sight_on(GetSCRCharaAIWorkPtr(arg0) + 0x190);
    }
    return 0;
}

/* The camera direction wanted while aiming, otherwise the object's local Z direction. */
void nico_playerSightOnDirection(void *out, void *obj)
{
    int p = GAMEUTIL_is_player_obj(obj);
    char *w;

    if (p == 1) {
        w = GetSCRCharaAIWorkPtr(obj) + 0x190;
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
        (*(int *)((char *)(GetSCRCharaAIWorkPtr(arg0)) + 0x4B0)) = arg1;
    }
}

/* Whether the player is in one of the swimming control modes. */
int nico_playerIsSwimmingNow(void *o)
{
    int m;
    if (GAMEUTIL_is_player_obj(o) == 1) {
        m = *(int *)(GetCharacterClass(o) + 0x750);
        if (m == ControlMode_PLAYER_SWIM || m == ControlMode_PLAYER_SWIM_MOVE || m == ControlMode_PLAYER_SWIM_DASH)
            return 1;
    }
    return 0;
}

/* The player's expression work. */
void *nico_playerGetExpression(void *actor)
{
    return (char *)GetSCRCharaAIWorkPtr(actor) + 0x5E0;
}

/* The player's expression change work. */
void *nico_playerGetExpressionChange(void *actor)
{
    return (char *)GetSCRCharaAIWorkPtr(actor) + 0xD10;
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
    char *w = GetSCRCharaAIWorkPtr(a);
    func_00079220(a, w);
    begin_nico_sight_on(w + 0x190, a, gcGlobalVar + 0x230, GetWeaponRange());
}

/* Stops aiming with the raised sword. */
void nico_playerEndHoistSword(void *actor)
{
    char *s = GetSCRCharaAIWorkPtr(actor) + 0x190;
    if (is_doing_nico_sight_on(s) == 1)
        end_nico_sight_on(s);
}

/* Puts the torch out. */
int torchExtinguished(void *a)
{
    char *w = GetSCRCharaAIWorkPtr(a);
    if (*(int *)(w + 0x8C) != 0) {
        _SCRStartLWS(*(int *)(w + 0x8C), -1, 3, w + 0x90);
        w[0x95] = 1;
        *(int *)(w + 0x88) = 0;
    }
}

/* Whether the torch is in hand and lit. */
int getTorchInfo(void *actor)
{
    int var_a1;
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    var_a1 = 0;
    if ((*(int *)((char *)(temp_v0) + 0x70)) == 9) {
        var_a1 = (*(unsigned char *)((char *)(temp_v0) + 0x94)) != 0;
    }
    return var_a1;
}

/* The current weapon. */
int getCurWeapon(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x70));
}

/* The player's movement history work. */
void *getPlayerMVHIST(void *actor)
{
    return (char *)GetSCRCharaAIWorkPtr(actor) + 0xE00;
}

/* Gets the player off the horse and restores both objects' control targets. */
void nico_ResetPlayerHorseRidingControl(void *arg0)
{
    void *temp_s0;
    void *temp_s2;

    temp_s0 = (*(void **)((char *)(GetCharacterClass(arg0)) + 0x960));
    temp_s2 = GetCharacterClass(temp_s0);
    ChangeCharacterObjControlTarget((int) temp_s0, (int) temp_s0);
    ChangeCharacterObjControlledTarget((int) arg0, (int) arg0, (int) InitialGeometryPointer, 0);
    ResetCharacterClassSyncMode(temp_s2);
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(temp_s0)) + 0xD98)) = 0;
    nico_resetHorseRidingStatusForHorse((int) arg0);
}

/* The player's riding flag. */
int nico_returnPlayerRidingFlag(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0xD98));
}

/* Whether the horse was called; clears the flag. */
int IsHorseCalled_withFlgOff(void *actor)
{
    unsigned char temp_v1;
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    temp_v1 = (*(unsigned char *)((char *)(temp_v0) + 0xD9C));
    if (temp_v1 == 1) {
        (*(unsigned char *)((char *)(temp_v0) + 0xD9C)) = 0U;
    }
    return temp_v1;
}

/* Whether the horse is under automatic control. */
unsigned char IsHorseAutoControlled(void *actor)
{
    return (*(unsigned char *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0xD9D));
}

/* Whether the player is hanging from the horse. */
int player_IsHorseHang(void *o)
{
    int m = *(int *)(GetCharacterClass(o) + 0x750);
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
    char *w = GetSCRCharaAIWorkPtr(obj);

    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf5\n"
                         "vmulx.xyzw vf6, vf4, vf5x\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(w + 0x1940), "f"(t) : "$8", "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "vadd.xyz vf6, vf4, vf5\n"
                         "vmove.w vf6, vf0\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(out), "r"(*(float **)(GetLayoutClass(obj) + 0x134)) : "memory");
}

/* Records the arrow's position. */
void getArrowPos(void *arg0, s128 *arg1)
{
    if ((arg0 != NULL) && ((*(int *)((char *)(GetScriptCharacterClass(arg0)) + 0x1200)) != 0)) {
        (*(s128 *)((char *)(GetSCRCharaAIWorkPtr(arg0)) + 0x10)) = (s128) *arg1;
    }
}

/* Records the arrow's state. */
void getArrowInfo(void *arg0, int arg1)
{
    if ((arg0 != 0) && ((*(void **)((char *)(GetScriptCharacterClass(arg0)) + 0x1200)) != 0)) {
        (*(int *)((char *)(GetSCRCharaAIWorkPtr(arg0)) + 0x20)) = arg1;
    }
}

/* The current weapon. */
int player_getWeaponType(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x70));
}

/* Sets the flag that turns off automatic horse control. */
void player_AutoHorseCtrlOff(int arg0)
{
    D_0017AE8C = arg0;
}

/* The player's collision continuation work. */
void *getPlayerColCont(void *actor)
{
    return (char *)GetSCRCharaAIWorkPtr(actor) + 0xDC0;
}

/* The player's second collision continuation work. */
void *getPlayerColCont2(void *actor)
{
    return (char *)GetSCRCharaAIWorkPtr(actor) + 0xDD0;
}

/* The last attribute status. */
long getPlayerLastAttrStatus(void)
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
    unsigned long attribute;
    unsigned long kind, mode, flags;

    attribute = *GetCollisionDBAttributeAdr(surface);
    kind = attribute & 0x7C000000;
    flags = attribute & (0xF800UL << 20);
    mode = attribute & (0xF000UL << 30);
    if (kind == 0x34000000 || kind == 0x64000000 || kind == 0x68000000 || kind == 0x6C000000 ||
        kind == 0x24000000 || kind == 0x48000000 || kind == 0x30000000 || kind == 0x04000000 ||
        flags == (0x8000UL << 18) || flags == (0xB800UL << 20) || flags == (0x8000UL << 16) ||
        flags == (0xC000UL << 18) || flags == (0xA000UL << 19) || flags == (0xA000UL << 18) ||
        mode == (0x8000UL << 28))
        return 0;
    return 1;
}

/* The same filter for the camera, which also accepts one more surface kind. */
int playerPlaneJudgeFuncCameraFilter(void *surface)
{
    unsigned long attribute;
    unsigned long kind, mode, flags;
    int r;

    if ((*GetCollisionDBAttributeAdr(surface) & 0x7C000000) == 0x24000000)
        return 1;
    attribute = *GetCollisionDBAttributeAdr(surface);
    kind = attribute & 0x7C000000;
    flags = attribute & (0xF800UL << 20);
    mode = attribute & (0xF000UL << 30);
    if (kind == 0x34000000 || kind == 0x64000000 || kind == 0x68000000 || kind == 0x6C000000 ||
        kind == 0x24000000 || kind == 0x48000000 || kind == 0x30000000 || kind == 0x04000000 ||
        flags == (0x8000UL << 18) || flags == (0xB800UL << 20) || flags == (0x8000UL << 16) ||
        flags == (0xC000UL << 18) || flags == (0xA000UL << 19) || flags == (0xA000UL << 18) ||
        mode == (0x8000UL << 28))
        r = 0;
    else
        r = 1;
    return r;
}

/* Deletes the torch object. */
void torchObjRelease(void *actor)
{
    int temp_v0_2;
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    temp_v0_2 = (*(int *)((char *)(temp_v0) + 0x150));
    if (temp_v0_2 != 0) {
        isysRequestDeleteObj(temp_v0_2);
    }
    (*(int *)((char *)(temp_v0) + 0x150)) = 0;
}

/* The torch object. */
int getTorchObj(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x150));
}

/* The collision attribute last hit by the weapon. */
long getPlayerWeaponHitAttr(void *actor)
{
    return (*(long *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x178));
}

/* Sets the pending grip damage. */
void player_SetGripDamage(void *actor, float damage)
{
    *(float *)((char *)GetSCRCharaAIWorkPtr(actor) + 0x138) = damage;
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

    temp_v0 = SCRGetFirstObj(((unsigned char *)gcGlobalVar) + 0x2B0);
    if (temp_v0 != 0) {
        (*(int *)((char *)(GetSCRCharaAIWorkPtr(temp_v0)) + 0x80)) = 1;
    }
}

/* The horse pressing the player against a wall, or 0. */
int nico_playerCheckNippingWithHorseAndWall(int actor)
{
    char *player = GetCharacterClass((void *)actor);
    if (*(signed char *)(player + 0x535) && *(int *)(player + 0xFF0)) {
        int horse = *(int *)(player + 0xFF8);
        char *character = GetCharacterClass((void *)horse);
        if (character && *(short *)(character + 0x370) == 3)
            return horse;
    }
    return 0;
}

/* Sets the two weapon scripts of the player from a definition. */
void player_setWeaponScriptSwitch(void *actor, WeaponScriptDefinition *weapon)
{
    CharacterClass *character = GetCharacterClass(actor);
    character->first = dldResolveExpr(&weapon->first);
    character = GetCharacterClass(actor);
    character->second = dldResolveExpr(&weapon->second);
}

/* Whether the given object's geometry passes through the player. */
int nico_CheckPlayerThroughObject(char *o)
{
    void *p = SCRGetFirstObj(gcGlobalVar + 0x2B0);
    if (p == 0) return 0;
    return checkThroughObject(p, o);
}

/* Clip test of one object's layout against the given geometry. */
int nico_CheckThroughObject(void *a, char *o)
{
    char buf[0x50];
    if (o != 0) {
        void *t = *(void **)(o + 8);
        char *lc;
        if (t == 0) return 0;
        lc = GetLayoutClass(a);
        if (ClipCollisionDirectCallBackOneObj(buf, *(void **)(lc + 0x138), *(void **)(lc + 0x134), t, 0, 0, 0, 0) != 0)
            return 1;
    }
    return 0;
}

/* Creates the object shown when the player gets an item. req.e is assigned twice: gcc keeps one store, but the
   duplicate gives the original store order. */
void nico_CreatePlayerGetItemObject(void *node, void *parent)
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
    loadObj(parent, &req, rootPtn, gcGlobalVar + 0x280, 0, 4);
}

/* The flag that turns off automatic horse control. */
int player_IsHorseCtrlOff(void)
{
    return D_0017AE8C;
}

/* The bound damage level from the player's parameters. */
float player_GetBoundDamageLevel(void *actor)
{
    return (*(float *)((char *)((*(void **)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x184))) + 0x54));
}

/* Collision filter for the sword ray. */
static int func_0007BC80(void *surface)
{
    unsigned long attribute;
    unsigned long kind, mode, flags;
    int r;

    if ((*GetCollisionDBAttributeAdr(surface) & (0xFE00UL << 38)) == (0x9400UL << 38))
        return 0;
    attribute = *GetCollisionDBAttributeAdr(surface);
    kind = attribute & 0x7C000000;
    flags = attribute & (0xF800UL << 20);
    mode = attribute & (0xF000UL << 30);
    if (kind == 0x34000000 || kind == 0x64000000 || kind == 0x68000000 || kind == 0x6C000000 ||
        kind == 0x24000000 || kind == 0x48000000 || kind == 0x30000000 || kind == 0x04000000 ||
        flags == (0x8000UL << 18) || flags == (0xB800UL << 20) || flags == (0x8000UL << 16) ||
        flags == (0xC000UL << 18) || flags == (0xA000UL << 19) || flags == (0xA000UL << 18) ||
        mode == (0x8000UL << 28))
        r = 0;
    else
        r = 1;
    return r;
}

/* Whether the weapon marker is shown. */
unsigned char isWeaponTargetMarker(void *actor)
{
    return (*(unsigned char *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x50));
}

/* Whether the weapon target is within reach of the object. */
int isWeaponTargetReady(void *object)
{
    void *target = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    char *targetLayout;
    char *layout;
    float distance;
    if (target == 0) goto fail;
    targetLayout = GetLayoutClass(target);
    layout = GetLayoutClass(object);
    distance = distanceXYZ(*(float **)(targetLayout + 0x134), *(float **)(layout + 0x134));
    if (distance < GetWeaponRange()) goto success;
    if (!(*(unsigned long *)(GetCharacterClass(object) + 0x690) & 1UL)) goto fail;
success:
    return 1;
fail:
    return 0;
}

/* Whether the player is gripping or hanging in a mode that the geometry attribute allows. */
static int func_0007BE98(void *self, void *g)
{
    int mode = ((CharaClass *(*)(void))GetCharacterClass)()->controlMode;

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
    void **p = (void **)(GetSCRCharaAIWorkPtr(actor) + 0x1C60);
    if (*p != 0) {
        unloadObj(*p);
        *p = 0;
    }
    nico_ResetCharacterObjFallDownInfo(actor);
}

/* Releases the player's collision, hang point, cliff and parachute work. */
static void func_0007BFD8(void *obj)
{
    char *work = GetSCRCharaAIWorkPtr(obj);
    void **child;
    ColCont2_Release(work + 0xDD0);
    player_resetHangPointWork(work + 0x1AC0);
    player_resetAvoidDangerCliffWork(obj, work + 0x1BB0);
    child = (void **)(GetSCRCharaAIWorkPtr(obj) + 0x1C60);
    if (*child) {
        unloadObj(*child);
        *child = 0;
    }
    nico_ResetCharacterObjFallDownInfo(obj);
    player_resetSlipEffect(obj, work + 0x1C68);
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
    char *work = GetSCRCharaAIWorkPtr(obj);
    void *horse = get_horse(obj);
    if (horse)
        nico_resetHorseRidingStatusForHorse(horse);
    *(int *)(GetSCRCharaAIWorkPtr(obj) + 0xD98) = 0;
    ColCont2_Release(getPlayerColCont2(obj));
    player_resetHangPointWork(work + 0x1AC0);
    player_resetAvoidDangerCliffWork(obj, work + 0x1BB0);
    player_resetSlipEffect(obj, work + 0x1C68);
}

/* Whether the geometry's collision attribute has one of the bridge bits. */
static int T_0007C180(void *geometry)
{
    long attr = charrootdyn_getCollisionAttribute(geometry);
    int r = 0;
    if ((attr & 3) == 1 || (attr & 4))
        r = 1;
    return r;
}

/* Clears the accumulate attack flag once its motion has ended. */
static void func_0007C1C0(void *c, char *o)
{
    char *m;

    if (*(int *)(o + 0xD8C) == 1) {
        m = GAMEUTIL_get_motion_kind(c);
        if (!m || *(int *)(m + 0x90) != 0x31)
            *(int *)(o + 0xD8C) = 0;
    }
}

/* Halves the player's turning speed. */
void SCRPlayerRotateStop(void *actor)
{
    void *temp_v1;

    temp_v1 = (*(void **)((char *)(GetLayoutClass(actor)) + 0x19C));
    (*(float *)((char *)(temp_v1) + 0x50)) = (float) ((*(float *)((char *)(temp_v1) + 0x50)) * 0.5f);
}

/* Picks up the item the player stands by and sets the omake flags. */
void SCRPlayerPickUp(void *a)
{
    char *w = GetSCRCharaAIWorkPtr(a);
    if (*(void **)(w + 0xD90) == 0)
        return;
    _omakeGetFlagSet(0x10);
    _omakeSelectFlagSet(0x10);
    SCRPlayerGetWeapon(9);
    SetLayoutObjAccessSwitch(*(void **)(w + 0xD90), 0);
    *(void **)(w + 0xD90) = 0;
    if (*(void **)(w + 0x150) != 0) {
        isysRequestDeleteObj(*(void **)(w + 0x150));
        *(void **)(w + 0x150) = 0;
    }
}

/* Calls the horse and points the camera's interest at it. */
void SCRPlayerCallHorse(void *actor)
{
    int temp_s0;
    int temp_v0;

    (*(signed char *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0xD9C)) = 1;
    temp_s0 = get_game_camera(get_main_cameraman());
    temp_v0 = SCRGetFirstObj(((unsigned char *)gcGlobalVar) + 0x2B4);
    if (temp_v0 != 0) {
        begin_object_interest_game_camera(temp_s0, temp_v0);
    }
}

/* Ends the camera's interest in the horse. */
void SCRPlayerCallHorseEnd(void *actor)
{
    void *temp_s0;

    temp_s0 = GetSCRCharaAIWorkPtr(actor);
    end_object_interest_game_camera(get_game_camera(get_main_cameraman()));
    (*(signed char *)((char *)(temp_s0) + 0xD9C)) = 0;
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
    *(int *)((char *)GetSCRCharaAIWorkPtr(actor) + 0xD8C) = 1;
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
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    if ((*(int *)((char *)(temp_v0) + 0x70)) == 9) {
        (*(float *)((char *)(temp_v0) + 0x84)) = fparg0;
        (*(signed char *)((char *)(temp_v0) + 0x95)) = 0;
        (*(float *)((char *)(temp_v0) + 0x88)) = (float) (*(float *)((char *)(((unsigned char *)gcGlobalVar)) + 0x180));
    }
}

/* The recorded arrow position. */
void sendArrowPos(s128 *out, void *a)
{
    *out = *(s128 *)(GetSCRCharaAIWorkPtr(a) + 0x10);
}

/* The recorded arrow state. */
int sendArrowInfo(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x20));
}

/* As nico_ResetPlayerHorseRidingControl, keeping the current motion speed. */
void nico_ResetPlayerHorseRidingControlAndContinueMotionCurrentSpeed(void *arg0)
{
    void *temp_s0;
    void *temp_s2;

    temp_s0 = (*(void **)((char *)(GetCharacterClass(arg0)) + 0x960));
    temp_s2 = GetCharacterClass(temp_s0);
    ChangeCharacterObjControlTarget((int) temp_s0, (int) temp_s0);
    ChangeCharacterObjControlledTarget((int) arg0, (int) arg0, (int) InitialGeometryPointer, 0);
    ResetCharacterClassSyncMode(temp_s2);
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(temp_s0)) + 0xD98)) = 0;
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
        unsigned long attr;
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
            unsigned long flag;

            if (p->id == 0)
                continue;
            attr = *GetCollisionDBAttributeAdr(p);
            flag = attr & 4;
            __asm__("" : "+r"(flag)); /* both masks are worked out before the first test */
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
    char *w = GetSCRCharaAIWorkPtr(obj);
    s128 v;
    if (mode == 1 && func_0007ABA0(&v, w, obj) == 1) {
        begin_motion_ik_interest(w + 0x4C0);
    } else {
        request_end_motion_ik_interest(w + 0x4C0);
        v = (*(s128 *)ZeroPoint);
    }
    doit_motion_ik_interest(w + 0x4C0, arg, &v, *(float *)(gcGlobalVar + 0x180));
}

/* Turns the chest toward the point of interest. */
void nico_playerIK_attention_chest(void **arg)
{
    void *obj = *arg;
    int mode = func_0007DC80(obj);
    char *w = GetSCRCharaAIWorkPtr(obj);
    s128 v;
    if (mode == 2 && func_0007ABA0(&v, w, obj) == 1) {
        begin_motion_ik_interest(w + 0x550);
    } else {
        request_end_motion_ik_interest(w + 0x550);
        v = (*(s128 *)ZeroPoint);
    }
    doit_motion_ik_interest(w + 0x550, arg, &v, *(float *)(gcGlobalVar + 0x180));
}

/* Requests func_0007DCB0 at the motion shift. */
void nico_playeGripDamage(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0007DCB0);
}

/* Sets the grip hold flag. */
void nico_playeGripholdOn(void *actor)
{
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x130)) = 1;
}

/* Clears the grip hold flag. */
void nico_playeGripholdOff(void *actor)
{
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x130)) = 0;
}

/* Starts holding the horse's bridle. */
void nico_setPlayerHorseBridle(void *actor)
{
    void *horse = getHorse(actor);
    if (horse)
        nico_setHorseRidingStatusForHorse(horse, actor, SkelFocusDef_PLAYER_HAND_A_L[2], RO_0017E250, 0.035f);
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
    char *layout = GetLayoutClass(actor);

    if (*(int *)(layout + 0x124) != 0) {
        char *geometry = layout + 0xC0;
        char *work = (char *)GetSCRCharaAIWorkPtr(actor);
        void *parent = GetGeometryPointerObject(geometry);
        SendCharaControlChangeMsg(actor, (int)parent);
        SendCharaControlledChangeMsg(parent, actor, geometry);
        SendCharaAddMotionSyncStartMsg(actor, (int)parent);
        SendCharaNodeParentSetMsg(actor, GetGeometryPointerObject(geometry), 0x10000);
        nico_setHorseRidingStatusForHorse(parent, actor, SkelFocusDef_PLAYER_HAND_A_L[2], RO_0017E250, 0.035f);
        *(int *)(work + 0xD98) = 1;
    }
}

/* Mounts the horse found by the vertical collision. */
void nico_ChangePlayerHorseRidingControlWithVCol(unsigned char *actor)
{
    char *character = (char *)GetCharacterClass(actor);

    if (*(int *)(character + 0xF3C) != 0) {
        char *geometry = character + 0xEF0;
        char *work = (char *)GetSCRCharaAIWorkPtr(actor);
        void *parent = GetGeometryPointerObject(geometry);
        SendCharaControlChangeMsg(actor, (int)parent);
        SendCharaControlledChangeMsg(parent, actor, geometry);
        SendCharaAddMotionSyncStartMsg(actor, (int)parent);
        SendCharaNodeParentSetMsg(actor, GetGeometryPointerObject(geometry), 0x10000);
        nico_setHorseRidingStatusForHorse(parent, actor, SkelFocusDef_PLAYER_HAND_A_L[2], RO_0017E250, 0.035f);
        *(int *)(work + 0xD98) = 1;
    }
}

/* Mounts the horse found by the horizontal collision. */
void nico_ChangePlayerHorseRidingControlWithHCol(unsigned char *actor)
{
    char *character = (char *)GetCharacterClass(actor);

    if (*(int *)(character + 0xFBC) != 0) {
        char *geometry = character + 0xF70;
        char *work = (char *)GetSCRCharaAIWorkPtr(actor);
        void *parent = GetGeometryPointerObject(geometry);
        SendCharaControlChangeMsg(actor, (int)parent);
        SendCharaControlledChangeMsg(parent, actor, geometry);
        SendCharaAddMotionSyncStartMsg(actor, (int)parent);
        SendCharaNodeParentSetMsg(actor, GetGeometryPointerObject(geometry), 0x10000);
        nico_setHorseRidingStatusForHorse(parent, actor, SkelFocusDef_PLAYER_HAND_A_L[2], RO_0017E250, 0.035f);
        *(int *)(work + 0xD98) = 1;
    }
}

/* Puts the player on the horse wherever it is. */
void nico_ForceChangePlayerHorseRidingControl(unsigned char *actor)
{
    char geometry[0x40];
    void *horse;

    horse = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    if (horse != 0) {
        char *work;
        void *parent;

        SetGeometryPointerNodePosState(geometry, horse, 0, IdentityQuaternion, ZeroPoint);
        work = (char *)GetSCRCharaAIWorkPtr(actor);
        parent = GetGeometryPointerObject(geometry);
        SendCharaControlChangeMsg(actor, (int)parent);
        SendCharaControlledChangeMsg(parent, actor, geometry);
        SendCharaAddMotionSyncStartMsg(actor, (int)parent);
        SendCharaNodeParentSetMsg(actor, GetGeometryPointerObject(geometry), 0x10000);
        nico_setHorseRidingStatusForHorse(parent, actor, SkelFocusDef_PLAYER_HAND_A_L[2], RO_0017E250, 0.035f);
        *(int *)(work + 0xD98) = 1;
    }
}

/* Makes the vertical collision's object the player's parent node. */
void nico_ChangePlayerHorseRidingParentWithVCol(void *o)
{
    char *c = GetCharacterClass(o);
    if (*(int *)(c + 0xF3C) != 0) {
        SendCharaNodeParentSetMsg(o, GetGeometryPointerObject(c + 0xEF0), 0x10000);
        c = 0;
    }
}

/* Sets the edge hang point. */
void nico_setPlayerEdgePoint(void *actor)
{
    player_setEdgeHangPointGeometry(actor, (char *)GetSCRCharaAIWorkPtr(actor) + 6848);
}

/* Sets the grip hang point. */
void nico_setPlayerGripPoint(int actor)
{
    player_setGripHangPointGeometry((void *)actor,
        (char *)GetSCRCharaAIWorkPtr((void *)actor) + 6848);
}

/* Sets the hang point on the dangerous edge found. */
void SetPlayerDangerEdgePoint(void *actor)
{
    player_setDangerEdgePoint(actor, (char *)GetSCRCharaAIWorkPtr(actor) + 7088);
}

/* Sets the hang point on the other side of the edge. */
void SetPlayerDangerEdgeOtherSidePlanePoint(void *actor)
{
    player_setDangerEdgeOtherSidePlanePoint(actor, (char *)GetSCRCharaAIWorkPtr(actor) + 7088);
}

/* The same, keeping the rotation by inertia. */
void SetPlayerDangerEdgeOtherSidePlanePointWithInertiaRot(void *obj)
{
    player_setDangerEdgeOtherSidePlanePoint(obj, (char *)GetSCRCharaAIWorkPtr(obj) + 0x1BB0);
    SetInertiaRotInterpMode(obj);
}

/* Parents the player to the point found by the hell danger check. */
int SetPlayerHellDangerPoint(int a)
{
    return ((int (*)())player_setHellDangerPoint)(a, ((char *(*)())GetSCRCharaAIWorkPtr)(a) + 7088);
}
