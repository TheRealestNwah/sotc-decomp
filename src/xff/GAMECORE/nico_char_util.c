#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Script helpers on the game character objects: mail sending, surface attribute checks, time slow and root
 * rotation. */
#include "port.h"
#include "damage_class.h"
#include "motion_class.h"
#include "object_class.h"
#include "vu0.h"

#ifdef TARGET_PC
#define PORT_SendCharaAttackMsg_1(a0, a1, a2, a3, a4) \
    ((int (*)(int, int, int, int, float))SendCharaAttackMsg)(a0, a1, a2, a4, a3)
#else
#define PORT_SendCharaAttackMsg_1 ((void (*)(void *, void *, void *, float, int))SendCharaAttackMsg)
#endif

extern char InitialGeometryPointer[];
extern float XUnitVector[];

extern MotionState *GetAnimationClass(void *);
extern ObjCharacter *GetCharacterClass(void *);
extern DamageClass *GetDamageClass(void *);
extern ObjLayout *GetLayoutClass(void *);
extern int ResetCharacterClassFallDownInfo(void *);
#ifdef TARGET_PC
#define ResetCharacterClassFallDownInfo(...) (((void (*)())ResetCharacterClassFallDownInfo)(__VA_ARGS__), 0)
#endif
extern void ForceUnparentLayoutObj(void *);
extern int getCurWeapon(void *);
extern int getSelectWeapon(void);
extern void ConvertGeometryPointerZNormalMode(void *, char *);
extern void *GetGeometryPointerObject(void *);
extern EE_LONG GetGeometryPointerCharColAttr(void *);
extern void SendCharaAttackMsg(void *, void *, void *, int, float);
extern float player_GetBoundDamageLevel(void *);
extern float GetCurrentGameAnimeTimeScaleRatio(void);
extern float GetGameAnimeTimeScaleRatio(void);
extern void ChangeGameAnimeTimeScaleRatio(float, float);
extern void StabilizeToYRotQuaternion(float *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, float *);
extern void SetLayoutClassRootQuaternion(char *, float *);

int nico_ResetCharacterObjFallDownInfo(void *actor)
{
    return ResetCharacterClassFallDownInfo(GetCharacterClass(actor));
}

void nico_UnparentObject(void *actor)
{
    ForceUnparentLayoutObj(actor);
}

/* Sends the attack mail for the point the character's V collision hit. */
void nico_SendAttackMailToVCol(void *actor)
{
    char g[0x40] __attribute__((aligned(16)));
    void *t;
    char *c = GetCharacterClass(actor);

    if (getCurWeapon(actor) == 9)
        return;
    if (((ClimbInfo *)((ObjCharacter *)c)->edgeInfo)->wall != 0) {
        ConvertGeometryPointerZNormalMode(g, c + 0xEF0);
        t = GetGeometryPointerObject(g);
        SendCharaAttackMsg(actor, t, g, 0, getSelectWeapon());
    }
}

void nico_SendSuicideMail(void *actor)
{
    SendCharaAttackMsg(actor, actor, InitialGeometryPointer, -3, 65535.0f);
}

void nico_SendPlayerFallDownDamageMail(void *actor)
{
    void *g = InitialGeometryPointer;
    char *c = GetCharacterClass(actor);

    SendCharaAttackMsg(actor, actor, g, -3, *(float *)(c + 0x51C));
}

void nico_SendPlayerBoundDamageMail(void *actor)
{
    void *g = InitialGeometryPointer;
    float d = player_GetBoundDamageLevel(actor);

    PORT_SendCharaAttackMsg_1(actor, actor, g, d, -4);
}

int nico_GetCharacterAttackedFlag(void *actor)
{
    return GetDamageClass(actor)->state == 3;
}

EE_LONG nico_GetCharacterAttackedGPAttr(void *actor, EE_LONG mask)
{
    DamageClass *damage = GetDamageClass(actor);

    if (damage->state == 3)
        return GetGeometryPointerCharColAttr(damage->hit) & mask;
    return 0;
}

EE_LONG nico_GetCharacterParentGPAttr(void *actor, EE_LONG mask)
{
    ObjCharacter *c = GetCharacterClass(actor);

    if (c->hasParent == 0)
        return 0;
    return c->parentAttr & mask;
}

void *nico_GetPlayerCharacterRidingHorseObject(void *actor)
{
    ObjCharacter *c = GetCharacterClass(actor);
    void *h;

    if (c == 0)
        return 0;
    h = c->controlTarget;
    return h == actor ? 0 : h;
}

void nico_InitScriptCharObjDefaultValue(void)
{
}

int nico_CheckCharacterVColPlaneAttribute(void *actor, EE_LONG mask, EE_LONG val)
{
    ObjCharacter *c = GetCharacterClass(actor);
    int ret = 0;

    if (((ClimbInfo *)c->edgeInfo)->wall != 0) {
        ret = 1;
        if ((((ClimbInfo *)c->edgeInfo)->wallAttr & mask) != val)
            ret = 0;
    }
    return ret;
}

int nico_CheckCharacterGPColPlaneAttribute(void *actor, EE_LONG mask, EE_LONG val)
{
    ObjCharacter *c = GetCharacterClass(actor);
    int ret = 0;

    if (c->hasParent != 0) {
        ret = 1;
        if ((c->parentAttr & mask) != val)
            ret = 0;
    }
    return ret;
}

EE_LONG nico_GetGeometryPointerAttr(void *geometry)
{
    return GetGeometryPointerCharColAttr(geometry);
}

void nico_timeSlow(void *actor)
{
    MotionState *anim = GetAnimationClass(actor);
    float rate = 0.75f;
    float cur = GetCurrentGameAnimeTimeScaleRatio();

    ChangeGameAnimeTimeScaleRatio(rate, (rate - cur) * 30.0f / (float)anim->motion->slowFrames);
}

void nico_timeResume(void *actor)
{
    MotionState *anim = GetAnimationClass(actor);
    float rate = GetGameAnimeTimeScaleRatio();

    ChangeGameAnimeTimeScaleRatio(rate, (rate - GetCurrentGameAnimeTimeScaleRatio()) * 30.0f /
                                  (float)anim->motion->resumeFrames);
}

/* Turns the root rotation into a pure Y rotation. */
void nico_StabCharacterRootRotationToXZ(void *obj)
{
    char *c = GetCharacterClass(obj);

    c[0x529] = 0;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(c + 0x4B0);
        vu0_store(EE_ADDR(o0, 0x0), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(c + 0x4B0) : "memory");
#endif
    StabilizeToYRotQuaternion(((ObjCharacter *)c)->worldQuat);
    vu0_normalize4(((ObjCharacter *)c)->worldQuat);
    SetLayoutClassRootQuaternion(c, ((ObjCharacter *)c)->worldQuat);
}

/* Turns the root rotation by -90 degrees about X. */
void nico_RotCharacterRootRotationX90(void *obj)
{
    ObjLayout *c = GetLayoutClass(obj);
    float q[4] __attribute__((aligned(16)));
    float *rq = c->worldQuat;

    SetQuaternionByAxisRotateVWithNoRegularize(q, -0x4000, XUnitVector);
    vu0_quatMul(rq, rq, q);
    vu0_normalize4(c->worldQuat);
    SetLayoutClassRootQuaternion(c, c->worldQuat);
}
