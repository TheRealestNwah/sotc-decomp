/* The GAMECORE knight boss Source group (nico_KnightBossStart .. SCRKnightBossPartsBroken). */

#include "port.h"
#include "skeleton.h"
#include "script_ctrl_def.h"
#include "game_object.h"
#include "script_class.h"
#include "gc_global.h"
#include "gamecore/boss_ai_work.h"
#include "vu0.h"
#include "gamecore/knight_boss.h"

extern char rootPtn[];
extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern ScriptCharacter *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern int SCRGetSizeOfBossWork(void *);
extern int SCRCharaInitBossWork(int, void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern ScriptClass *GetScriptClass(void *);
extern void initScriptDataSystem(void *, int);
extern GameObject *GameObject_KNIGHT_ARM_PARTS;
extern GameObject *GameObject_KNIGHT_ARM_BREAK;
extern GameObject *GameObject_KNIGHT_NECK_PARTS;
extern GameObject *GameObject_KNIGHT_NECK_BREAK;
extern int _gameFlagChk(int);
extern void _SCRStartLWS(int, int, int, int *);
extern SkelFocusDef *SkelFocusDef_KNIGHT_UDE_R;
extern SkelFocusDef *SkelFocusDef_KNIGHT_NECK;
extern char YUnitVector[];
extern int chkGameFlagForGameObj(int);
extern int setGameFlagForGameObj(int);
extern void GetMotionNodeQuaternionPos(void *, void *, void *, int, int);
extern void StabilizeToYRotQuaternion(void *);
extern int SCRSetLWSGeometryWithZY(int, int, void *, void *, void *);
extern char *GetSCRCharaAIWorkPtr(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void *getPlayerColCont2(int);
extern int ColCont2_IsColStatus(void *, EE_LONG, EE_LONG);
extern ScriptCtrlDef *ScriptCtrlDef_SCRKnightMoveStop;
extern ScriptCtrlDef *ScriptCtrlDef_SCRKnightShackHead;
extern ScriptCtrlDef *ScriptCtrlDef_SCRKnightShackBody;
extern ScriptCtrlDef *ScriptCtrlDef_SCRKnightShackArmRight;
extern ScriptCtrlDef *ScriptCtrlDef_SCRKnightShackArmLeft;
#define DT (gcGlobalVar.gameDelta)
#define COL(a) ColCont2_IsColStatus(getPlayerColCont2((int)scr->player), 0x3F0, (a))
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void updateScriptDataSystem(void *);
extern void scrRunM(int);
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));

static void knightMain(int *boss);

void nico_KnightBossStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x41F3);
    ScriptCharacter *c;
    KnightWork *w;
    int r;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (KnightWork *)_SCRMallocAlign(part, sizeof(KnightWork), 0x10);
    c->work = w;
    r = SCRCharaInitBossWork(part, th);
    w->boss = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, GetScriptClass(th)->scriptData);
    w->flags = 0;
    w->walkTimer = 0.0f;
    w->shakeTimer = 0.0f;
    if (_gameFlagChk(0x10A)) {
        _SCRStartLWS((int)GameObject_KNIGHT_ARM_PARTS->obj, -1, 1, 0);
        _SCRStartLWS((int)GameObject_KNIGHT_ARM_BREAK->obj, -1, 1, 0);
    }
    if (_gameFlagChk(0x10B)) {
        _SCRStartLWS((int)GameObject_KNIGHT_NECK_PARTS->obj, -1, 1, 0);
        _SCRStartLWS((int)GameObject_KNIGHT_NECK_BREAK->obj, -1, 1, 0);
    }
    isysJumpSubThread(knightMain, w);
}

static void knightPartsBreakShiftCallBack(void *character)
{
    struct {
        Vec pos;
        Vec rot;
        Vec q;
    } L __attribute__((aligned(16)));

    if (chkGameFlagForGameObj((*(GameObj * *)&GameObject_KNIGHT_ARM_BREAK)->id) == 0) {
        _SCRStartLWS((*(GameObj * *)&GameObject_KNIGHT_ARM_PARTS)->id, -1, 6, 0);
        _SCRStartLWS((*(GameObj * *)&GameObject_KNIGHT_NECK_PARTS)->id, -1, 6, 0);
        GetMotionNodeQuaternionPos(&L.q, &L.pos, character, SkelFocusDef_KNIGHT_UDE_R->node, 1);
        StabilizeToYRotQuaternion(&L.q);
        vu0_axisZ(&L.rot, &L.q);
        SCRSetLWSGeometryWithZY((*(GameObj * *)&GameObject_KNIGHT_ARM_BREAK)->id, 0, &L.pos, &L.rot, YUnitVector);
        GetMotionNodeQuaternionPos(&L.q, &L.pos, character, SkelFocusDef_KNIGHT_NECK->node, 0);
        StabilizeToYRotQuaternion(&L.q);
        vu0_axisZ(&L.rot, &L.q);
        SCRSetLWSGeometryWithZY((*(GameObj * *)&GameObject_KNIGHT_NECK_BREAK)->id, 0, &L.pos, &L.rot, YUnitVector);
        _SCRStartLWS((*(GameObj * *)&GameObject_KNIGHT_ARM_BREAK)->id, -1, 6, 0);
        _SCRStartLWS((*(GameObj * *)&GameObject_KNIGHT_NECK_BREAK)->id, -1, 6, 0);
        setGameFlagForGameObj((*(GameObj * *)&GameObject_KNIGHT_ARM_BREAK)->id);
        setGameFlagForGameObj((*(GameObj * *)&GameObject_KNIGHT_NECK_BREAK)->id);
    }
}

int SCRFuncKnightParentMoveControlScriptKey(void *chara, float waitTime, float moveTime, float stopTime)
{
    KnightWork *ai;
    SCRDataCtrlWork *scr;
    int flag;
    float t;
    float u;
    int n;

    ai = (KnightWork *)GetSCRCharaAIWorkPtr(chara);
    scr = getSCRDataCtrlWork(chara);
    flag = ai->flags;
    if (flag & 2) {
        t = ai->walkTimer;
        if (t < stopTime) {
            u = t + DT;
            ai->walkTimer = u;
            t = u;
        }
        if (stopTime <= t) {
            register int *p REGPIN("$3") = ScriptCtrlDef_SCRKnightMoveStop; /* pins the pointer to $v1 like the Original */

            CharaCtrlSetScriptCtrlStatus(chara, p[1]);
            flag = ai->flags;
        }
        if (flag & 1) {
            ai->walkTimer += DT;
            if (moveTime + stopTime <= ai->walkTimer) {
                n = flag ^ 3;
                ai->walkTimer = 0.0f;
                ai->flags = n;
                flag = n;
            }
        }
    }
    if (flag & 4) {
        ai->shakeTimer += DT;
        ASM_BARRIER_VOLATILE("" ::: "memory");
        if (COL(0x10) || COL(0x20)) {
            ai->shakeTimer += DT;
        }
        if (waitTime <= ai->shakeTimer) {
            ai->shakeTimer = 0.0f;
            ai->flags ^= 4;
        }
    } else {
        if (COL(0x10) || COL(0x20)) {
            CharaCtrlSetScriptCtrlStatus(chara, ScriptCtrlDef_SCRKnightShackHead->status);
        }
        if (COL(0x160) || COL(0x170) || COL(0x180) || COL(0x190) || COL(0x1A0) || COL(0x1C0) || COL(0x1E0) ||
            COL(0x1F0) || COL(0x50)) {
            CharaCtrlSetScriptCtrlStatus(chara, ScriptCtrlDef_SCRKnightShackBody->status);
        }
        if (COL(0x60) || COL(0xE0) || COL(0xF0) || COL(0xA0) || COL(0xB0) || COL(0x40)) {
            CharaCtrlSetScriptCtrlStatus(chara, ScriptCtrlDef_SCRKnightShackArmRight->status);
        }
        if (COL(0x80) || COL(0x100) || COL(0x110) || COL(0xC0) || COL(0xD0)) {
            CharaCtrlSetScriptCtrlStatus(chara, ScriptCtrlDef_SCRKnightShackArmLeft->status);
        }
    }
}

static void knightMain(int *boss)
{
    isysGetThisSubThread();
    for (;;) {
        void *th = isysGetThisSubThread();

        SCRExecBossPreProcess(*boss);
        CharaCtrlResetAllScriptCtrlStatus(th);
        updateScriptDataSystem(th);
        isysGetThisSubThread();
        SCRExecBossPostProcess(*boss);
        scrRunM(1);
    }
}

/* Knight arm/neck break: starts the PARTS LWS, rebuilds each break part's geometry from the node quaternion (VU0 basis from the quaternion, run twice) and starts the BREAK LWS, then sets the game flags. One local struct {pos, rot, q} pins the frame (pos +0, rot +0x10, q +0x20). */
void SCRKnightBossPartsBroken(void *character)
{
    RequestCharacterMotionShiftFunc(character, &knightPartsBreakShiftCallBack);
}
