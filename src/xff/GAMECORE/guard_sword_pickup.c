/* The GAMECORE guard sword pickup Source group (SCRGuardSwordPickup .. SCRGuardSwordPickupEnd). */

#include "skeleton.h"
#include "game_object.h"
#include "gamecore/guard_sword_pickup.h"

extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern void ParentLayoutObj(int, void *);
extern Vec4 IdentityQuaternion;
extern SkelFocusDef *SkelFocusDef_Guard_A_LeftHand;
extern GameObject *GameObject_END_SWORD;
extern int D_0017ABBC;
extern int D_0017ABC0;

static void func_00055AE0(void *character);
static void func_00055B48(void);

void SCRGuardSwordPickup(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_00055AE0);
}

void SCRGuardSwordPickupEnd(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_00055B48);
}

static void func_00055AE0(void *character)
{
    char gp[0x40];
    Vec4 pos = {{0.01f, 0.0f, -0.05f, 1.0f}};

    SetGeometryPointerNodePosState(gp, character, SkelFocusDef_Guard_A_LeftHand->node,
                                   &IdentityQuaternion, &pos);
    ParentLayoutObj((int)GameObject_END_SWORD->obj, gp);
}

static void func_00055B48(void)
{
    D_0017ABBC = 1;
    D_0017ABC0 = 0;
}
