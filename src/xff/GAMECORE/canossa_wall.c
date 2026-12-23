/* The GAMECORE Canossa wall script Source group (SCRCanossaWallBreakEnd .. SCRCanossaWallDelete). */

#include "gc_global.h"
#include "gamecore/boss_ai_work.h"
#include "gamecore/canossa_wall.h"

extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern void *SCRGetFirstObj(void *);
extern char *GetSCRCharaAIWorkPtr(void *);
extern GameObject *GameObject_CANOSSA_WALL11;
extern GameObject *GameObject_CANOSSA_WALL16;
extern GameObject *GameObject_CANOSSA_WALL17;
extern int setGameFlagForGameObj(int);

static void func_0006AA40(void);
static int func_0006AA88(void);

void SCRCanossaWallBreakEnd(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0006AA40);
}

void SCRCanossaWallDelete(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0006AA88);
}

static void func_0006AA40(void)
{
    void *obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_BOSS]);
    MinotaurBWork *work;

    if (obj != 0) {
        work = (MinotaurBWork *)GetSCRCharaAIWorkPtr(obj);
        if (work->breakingWalls > 0) {
            work->breakingWalls -= 1;
        }
    }
}

static int func_0006AA88(void)
{
    setGameFlagForGameObj(GameObject_CANOSSA_WALL11->id);
    setGameFlagForGameObj(GameObject_CANOSSA_WALL16->id);
    return setGameFlagForGameObj(GameObject_CANOSSA_WALL17->id);
}
