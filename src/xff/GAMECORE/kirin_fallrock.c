/* The GAMECORE Kirin falling rock Source group (SCRKirinFallRockEnd .. SCRConditionKirinIntervalOfMovement). */

#include "gamecore/boss_ai_work.h"
#include "gamecore/kirin_fallrock.h"

extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern void *GetSCRCharaAIWorkPtr(int);
extern int SCRGetFirstObj(void *);
extern unsigned char gcGlobalVar[];
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);

static void kirinRockEndShiftCallBack(void);

void SCRKirinFallRockEnd(void *character)
{
    RequestCharacterMotionShiftFunc(character, &kirinRockEndShiftCallBack);
}

void SCRFuncSetFallRockTimerAndSetGroundDestFlag(void)
{
    float temp_f0;
    int temp_v0;
    KirinWork *temp_v0_2;

    temp_v0 = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    if (temp_v0 != 0) {
        temp_v0_2 = (KirinWork *)GetSCRCharaAIWorkPtr(temp_v0);
        if (temp_v0_2->rockTimerOn != 0) {
            temp_f0 = temp_v0_2->rockTimer + 0.5f;
            temp_v0_2->rockTimer = temp_f0;
            if (temp_f0 > 5.0f) {
                temp_v0_2->rockTimer = 5.0f;
            }
            temp_v0_2->rockDrop = 1;
        }
    }
}

void SCRFuncSetFallRockTimer(void)
{
    float temp_f0;
    int temp_v0;
    KirinWork *temp_v0_2;

    temp_v0 = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    if (temp_v0 != 0) {
        temp_v0_2 = (KirinWork *)GetSCRCharaAIWorkPtr(temp_v0);
        if (temp_v0_2->rockTimerOn != 0) {
            temp_f0 = temp_v0_2->rockTimer + 0.5f;
            temp_v0_2->rockTimer = temp_f0;
            if (temp_f0 > 5.0f) {
                temp_v0_2->rockTimer = 5.0f;
            }
        }
    }
}

void SCRFuncKirinFallRockMain(void *actor)
{
    float temp_f0;
    float temp_f1;
    KirinWork *temp_v0;

    temp_v0 = (KirinWork *)GetSCRCharaAIWorkPtr(actor);
    temp_f1 = temp_v0->rockTimer;
    if (temp_f1 > 0.0f) {
        temp_f0 = temp_f1 - (*(float *)((char *)(gcGlobalVar) + 0x180));
        temp_v0->rockTimer = temp_f0;
        if (temp_f0 < 0.0f) {
            temp_v0->rockTimer = 0.0f;
        }
    }
}

int SCRConditionFallRockChack(void *actor)
{
    KirinWork *w = (KirinWork *)GetSCRCharaAIWorkPtr(actor);
    int r = 1;
    if (!(0.0f < w->rockTimer))
        r = 0;
    return r;
}

void SCRFuncKirinFallRockTimerSetFlagOn(void *actor)
{
    ((KirinWork *)GetSCRCharaAIWorkPtr(actor))->rockTimerOn = 1;
}

void SCRFuncKirinFallRockTimerSetFlagOff(void *actor)
{
    ((KirinWork *)GetSCRCharaAIWorkPtr(actor))->rockTimerOn = 0;
}

int SCRConditionKirinIntervalOfMovement(void *actor, int n, int lim)
{
    return (int)getSCRDataCtrlWork(actor)->modeTime % n < lim;
}

static void kirinRockEndShiftCallBack(void)
{
    void *obj;
    KirinWork *w;

    obj = SCRGetFirstObj(((char *)&gcGlobalVar) + 0x2B8);
    if (obj != 0) {
        w = (KirinWork *)GetSCRCharaAIWorkPtr(obj);
        if (w->rockCount > 0) {
            w->rockCount -= 1;
        }
    }
}
