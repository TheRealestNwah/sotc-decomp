/* The GAMECORE knight boss script Source group (SCRKnightBossPartsDelete .. SCRConditionKnightGetStandKeyFlag). */

#include "game_object.h"
#include "gamecore/boss_ai_work.h"
#include "gamecore/knight_boss_script.h"

extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern void *GetSCRCharaAIWorkPtr(void *);
extern GameObject *GameObject_KNIGHT_ARM_BREAK;
extern GameObject *GameObject_KNIGHT_ARM_PARTS;
extern GameObject *GameObject_KNIGHT_NECK_PARTS;
extern GameObject *GameObject_KNIGHT_NECK_BREAK;
extern int chkGameFlagForGameObj(int);
extern int setGameFlagForGameObj(int);
extern void _SCRStartLWS(int, int, int, int);

static void knightPartsRemoveShiftCallBack(void *character);

void SCRKnightBossPartsDelete(void *character)
{
    RequestCharacterMotionShiftFunc(character, &knightPartsRemoveShiftCallBack);
}

void SCRFuncKnightSetStand(void *actor)
{
    KnightWork *temp_v0;

    temp_v0 = (KnightWork *)GetSCRCharaAIWorkPtr(actor);
    temp_v0->flags = temp_v0->flags | 1;
}

void SCRFuncKnightSetWalk(void *actor)
{
    int temp_v0_2;
    KnightWork *temp_v0;

    temp_v0 = (KnightWork *)GetSCRCharaAIWorkPtr(actor);
    temp_v0_2 = temp_v0->flags;
    if (!(temp_v0_2 & 4)) {
        temp_v0->flags = (int) (temp_v0_2 | 2);
    }
}

void SCRFuncKnightSetShakeStop(void *actor)
{
    int temp_v0_2;
    KnightWork *temp_v0;

    temp_v0 = (KnightWork *)GetSCRCharaAIWorkPtr(actor);
    temp_v0_2 = temp_v0->flags;
    if (!(temp_v0_2 & 4)) {
        temp_v0->flags = (int) (temp_v0_2 | 4);
    }
}

int SCRConditionKnightGetStandKeyFlag(void *actor)
{
    return ((KnightWork *)GetSCRCharaAIWorkPtr(actor))->flags & 1;
}

static void knightPartsRemoveShiftCallBack(void *character)
{
    if (chkGameFlagForGameObj((int)GameObject_KNIGHT_ARM_BREAK->obj) == 0) {
        _SCRStartLWS((int)GameObject_KNIGHT_ARM_PARTS->obj, -1, 1, 0);
        _SCRStartLWS((int)GameObject_KNIGHT_NECK_PARTS->obj, -1, 1, 0);
        setGameFlagForGameObj((int)GameObject_KNIGHT_ARM_BREAK->obj);
        setGameFlagForGameObj((int)GameObject_KNIGHT_NECK_BREAK->obj);
    }
}
