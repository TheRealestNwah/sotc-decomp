/* The GAMECORE Canossa wall script Source group (SCRCanossaWallBreakEnd .. SCRCanossaWallDelete). */

#include "game_object.h"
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

static void canossaWallBreakEndShiftCallBack(void);
static int canossaWallFlagShiftCallBack(void);

void SCRCanossaWallBreakEnd(void *character)
{
    RequestCharacterMotionShiftFunc(character, &canossaWallBreakEndShiftCallBack);
}

void SCRCanossaWallDelete(void *character)
{
    RequestCharacterMotionShiftFunc(character, &canossaWallFlagShiftCallBack);
}

static void canossaWallBreakEndShiftCallBack(void)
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

static int canossaWallFlagShiftCallBack(void)
{
    setGameFlagForGameObj((int)GameObject_CANOSSA_WALL11->obj);
    setGameFlagForGameObj((int)GameObject_CANOSSA_WALL16->obj);
    return setGameFlagForGameObj((int)GameObject_CANOSSA_WALL17->obj);
}
