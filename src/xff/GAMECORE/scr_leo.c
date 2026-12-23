/* The GAMECORE Leo script Source group (SCRLeoTorch0_Disp .. setNowLoadingEffectDisplayFlagHokoraBack). */

#include "port.h"
#include "script_ctrl_def.h"
#include "gc_global.h"
#include "gamecore/boss_ai_work.h"
#include "stage_layout.h"
#include "gamecore/scr_leo.h"

extern char rootPtn[];
extern char ZeroPoint[];
extern char IdentityQuaternion[];
extern int B_0018AF80;
extern int B_0018AF88[3];
extern int D_0017ABCC;
extern int D_0017ABD0;
extern int D_0017ABD4;
extern int D_0017ABD8;
extern int D_0017ABDC;
extern StageLayout *StageLayout_LEO_TORCH0;
extern StageLayout *StageLayout_LEO_TORCH1;
extern StageLayout *StageLayout_LEO_TORCH2;
extern StageLayout *StageLayout_LEO_TORCH3;
extern StageLayout *StageLayout_LEO_TORCH0_ANIM;
extern StageLayout *StageLayout_LEO_TORCH1_ANIM;
extern StageLayout *StageLayout_LEO_TORCH2_ANIM;
extern StageLayout *StageLayout_LEO_TORCH3_ANIM;
extern ScriptCtrlDef *ScriptCtrlDef_SCRLeoTorchFinish;
extern int ScriptAnimationObjDef_LOAD_EFF_START;
extern int ScriptAnimationObjDef_LOAD_EFF_LOOP;
extern int ScriptAnimationObjDef_LOAD_EFF_END;

extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern char *GetSCRCharaAIWorkPtr();
extern void SetLayoutObjAccessSwitch(void *, int);
extern void *SCRGetFirstObj(void *);
extern void torchObjRelease(void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void isysRequestDeleteObj(void *);
extern void *isysGetThisSubThread(void);
extern void isysSleepSubThread(void);
extern void *get_main_cameraman_camera_obj(void);
extern int ExecObjectAnimation(void *, void *, float, float);
extern void fadeOut(int, int, float);
extern void *texSearchMopByName(char *);
extern float texAnimationOne(void *, float, float);
extern int _SCRSetupLWSSetScriptSetStackSize(int, int, void *, void *, void *, void *, int);
extern void _SCRStartLWSIgnorePause(int, int, int, int);
extern void scrRun(void);
extern int set_nowloadingflag();
#ifdef TARGET_PC
#define set_nowloadingflag(...) (((void (*)())set_nowloadingflag)(__VA_ARGS__), 0)
#endif
extern SpriteMenu *GetSpriteMenuClass(void *);
extern void SpriteMenuSetLayer(void *, int);
extern void SpriteMenuSetDispFlagAll(void *, int);
extern int SpriteMenuIsFadeCheckAllLayer(void *);
extern void *gcCreateScriptObj(void *, int, void *, int, int, int, char *);

static const char RO_0017D6E0[] = "loading";

static void leoTorch0DispShiftCallBack(void *character);
static void leoTorch1DispShiftCallBack(void);
static void leoTorch2DispShiftCallBack(void);
static void leoTorch3DispShiftCallBack(void);
static void leoArmorBreakShiftCallBack(PS2_VOID(void *self));
static void leoFallShiftCallBack(void);
static void leoDamageShiftCallBack(void);
static void leoDashAttackEndShiftCallBack(void);
static void leoDashAttackShiftCallBack(void);

void SCRLeoTorch0_Disp(void *character)
{
    RequestCharacterMotionShiftFunc(character, &leoTorch0DispShiftCallBack);
}

void SCRLeoTorch1_Disp(void *character)
{
    RequestCharacterMotionShiftFunc(character, (void (*)(void *))leoTorch1DispShiftCallBack);
}

void SCRLeoTorch2_Disp(void *character)
{
    RequestCharacterMotionShiftFunc(character, (void (*)(void *))leoTorch2DispShiftCallBack);
}

void SCRLeoTorch3_Disp(void *character)
{
    RequestCharacterMotionShiftFunc(character, (void (*)(void *))leoTorch3DispShiftCallBack);
}

int SCRConditionLeoCheckArmorBroken(void *actor)
{
    return ((LeoWork *)GetSCRCharaAIWorkPtr(actor))->armorStage != 0;
}

void SCRLeoArmorBroken(void *character)
{
    RequestCharacterMotionShiftFunc(character, (void (*)(void *))leoArmorBreakShiftCallBack);
}

void SCRLeoFall(void *character)
{
    RequestCharacterMotionShiftFunc(character, (void (*)(void *))leoFallShiftCallBack);
}

void SCRLeoDamage(void *character)
{
    RequestCharacterMotionShiftFunc(character, (void (*)(void *))leoDamageShiftCallBack);
}

void SCRLeoDashAttackEnd(void *character)
{
    RequestCharacterMotionShiftFunc(character, (void (*)(void *))leoDashAttackEndShiftCallBack);
}

void SCRLeoDashAttack(void *character)
{
    RequestCharacterMotionShiftFunc(character, (void (*)(void *))leoDashAttackShiftCallBack);
}

static void leoTorch0DispShiftCallBack(void *character)
{
    SetLayoutObjAccessSwitch((void *)StageLayout_LEO_TORCH0->obj, 1);
    B_0018AF80 = 1;
    torchObjRelease(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]));
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH1_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH2_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH3_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
}

static void leoTorch1DispShiftCallBack(void)
{
    SetLayoutObjAccessSwitch((void *)StageLayout_LEO_TORCH1->obj, 1);
    B_0018AF80 = 1;
    torchObjRelease(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]));
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH0_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH2_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH3_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
}

static void leoTorch2DispShiftCallBack(void)
{
    SetLayoutObjAccessSwitch((void *)StageLayout_LEO_TORCH2->obj, 1);
    B_0018AF80 = 1;
    torchObjRelease(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]));
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH0_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH1_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH3_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
}

static void leoTorch3DispShiftCallBack(void)
{
    SetLayoutObjAccessSwitch((void *)StageLayout_LEO_TORCH3->obj, 1);
    B_0018AF80 = 1;
    torchObjRelease(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]));
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH0_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH1_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
    CharaCtrlSetScriptCtrlStatus((void *)StageLayout_LEO_TORCH2_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
}

static void leoArmorBreakShiftCallBack(PS2_VOID(void *self))
{
    LeoWork *w = (LeoWork *)GetSCRCharaAIWorkPtr(PS2_IMPLICIT(self));

    if (w->armorStage == 0) {
        isysRequestDeleteObj((void *)w->armor[2]);
        isysRequestDeleteObj((void *)w->armor[3]);
        isysRequestDeleteObj((void *)w->armor[0]);
        isysRequestDeleteObj((void *)w->armor[1]);
        w->armorStage += 1;
    } else if (w->armorStage == 1) {
        w->armorStage = 2;
    }
}

static void leoFallShiftCallBack(void)
{
}

static void leoDamageShiftCallBack(void)
{
}

static void leoDashAttackEndShiftCallBack(void)
{
}

static void leoDashAttackShiftCallBack(void)
{
}

static void loadEffectAnimThread(void)
{
    void *obj = isysGetThisSubThread();
    void *camera;
    float x;
    float y;

    for (;;) {
        camera = get_main_cameraman_camera_obj();
        x = gcGlobalVar.realDelta;
        y = gcGlobalVar.realRate;
        switch (D_0017ABDC) {
        case 0:
            break;
        case 1:
        case 2:
            if (ExecObjectAnimation(obj, camera, x, y)) {
                D_0017ABDC = 3;
                return;
            }
            break;
        case 3:
        case 4:
            ExecObjectAnimation(obj, camera, x, y);
            break;
        case 5:
        case 6:
            if (ExecObjectAnimation(obj, camera, x, y)) {
                if (D_0017ABD8)
                    fadeOut(0, 0, 2.0f);
                D_0017ABDC = 7;
                return;
            }
            break;
        case 7:
        case 8:
            if (ExecObjectAnimation(obj, camera, x, y)) {
                D_0017ABDC = 9;
                return;
            }
            break;
        case 9:
            break;
        }
        isysSleepSubThread();
    }
}

static void nowLoadingEffectThread(int *done)
{
    void *th = isysGetThisSubThread();
    void *mop = texSearchMopByName("load_boss_worm");
    float t = gcGlobalVar.realTime;

    if (D_0017ABD4 == 0) {
        B_0018AF88[0] = _SCRSetupLWSSetScriptSetStackSize(ScriptAnimationObjDef_LOAD_EFF_START, 0, ZeroPoint,
                                                          IdentityQuaternion, th, loadEffectAnimThread, 0x1800);
        B_0018AF88[1] = _SCRSetupLWSSetScriptSetStackSize(ScriptAnimationObjDef_LOAD_EFF_LOOP, 0, ZeroPoint,
                                                          IdentityQuaternion, th, loadEffectAnimThread, 0x1800);
        B_0018AF88[2] = _SCRSetupLWSSetScriptSetStackSize(ScriptAnimationObjDef_LOAD_EFF_END, 0, ZeroPoint,
                                                          IdentityQuaternion, th, loadEffectAnimThread, 0x1800);
    }
    _SCRStartLWSIgnorePause(B_0018AF88[0], -1, 1, 0);
    _SCRStartLWSIgnorePause(B_0018AF88[1], -1, 1, 0);
    _SCRStartLWSIgnorePause(B_0018AF88[2], -1, 1, 0);
    D_0017ABDC = 0;
    while (D_0017ABD0 != 0) {
        if (gcGlobalVar.pause != 0)
            t = texAnimationOne(mop, t, gcGlobalVar.realDelta);
        switch (D_0017ABDC) {
        case 0:
            D_0017ABDC = 1;
            break;
        case 1:
            _SCRStartLWSIgnorePause(B_0018AF88[0], -1, 3, 0);
            D_0017ABDC = 2;
            break;
        case 3:
            _SCRStartLWSIgnorePause(B_0018AF88[1], -1, 5, 0);
            D_0017ABDC = 4;
        case 4:
            if (done != 0 && *done != 0)
                D_0017ABDC = 5;
            break;
        case 5:
            _SCRStartLWSIgnorePause(B_0018AF88[1], -1, 3, 0);
            D_0017ABDC = 6;
            break;
        case 7:
            _SCRStartLWSIgnorePause(B_0018AF88[2], -1, 3, 0);
            D_0017ABDC = 8;
            break;
        case 9:
            D_0017ABD0 = 0;
            break;
        }
        scrRun();
    }
}

int setNowLoadingMessageDisplayFlag(int a, int b, int c, int d)
{
    return set_nowloadingflag(a, b, c, d);
}

void nowLoadingScript(void)
{

    void *th = isysGetThisSubThread();
    SpriteMenu *sm = GetSpriteMenuClass(th);
    void *mop = texSearchMopByName((char *)RO_0017D6E0);
    float t;
    int prev;

    t = gcGlobalVar.realTime;
    D_0017ABCC = 0;
    prev = -1;
    SpriteMenuSetLayer(th, 0);
    for (;;) {
        if (prev != D_0017ABCC)
            SpriteMenuSetDispFlagAll(th, D_0017ABCC);
        if (D_0017ABCC != 0 || SpriteMenuIsFadeCheckAllLayer(th))
            t = texAnimationOne(mop, t, gcGlobalVar.realDelta);
        PS2_CALL(sm->draw, th, 0, 0, 0, gcGlobalVar.realDelta);
        sm->flush(th);
        prev = D_0017ABCC;
        scrRun();
    }
}

int inInNowLoadingEffect(void)
{
    return D_0017ABD0;
}

void setNowLoadingEffectDisplayFlagHokoraBack(int flag, int arg, int wait)
{
    D_0017ABD8 = 1;
    if (D_0017ABD0 != flag) {
        D_0017ABD0 = flag;
        if (flag != 0) {
            D_0017ABD4 = 0;
            D_0017ABDC = 0;
            gcCreateScriptObj(nowLoadingEffectThread, arg, rootPtn, 0x1200, 0, 8, "st_drawNowLoadingEffect");
            if (wait != 0 && D_0017ABDC < 4) {
                do {
                    scrRun();
                } while (D_0017ABDC < 4);
            }
        }
    }
}
