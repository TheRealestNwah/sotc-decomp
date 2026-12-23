/* The GAMECORE guard damage Source group (guardDamageMain .. nico_guardEStart). */

#include "script_ctrl_def.h"
#include "damage_class.h"
#include "game_object.h"
#include "object_class.h"
#include "script_class.h"
#include "vu0.h"
#include "gamecore/guard_damage.h"
#include "gamecore/guard_work.h"

extern DamageClass *GetDamageClass(void *);
extern int GetDamagerClassDamageSheetType(DamageClass *);
extern ObjLayout *GetLayoutClass(void *);
extern void GetGeometryPointerPosition(float *, void *);
extern void iosInverseMatrix(float *, float *);
extern float iosGetATan2fExact(float, float);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out), "r"(quat));
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}
extern int isysGetThisSubThread(void);
extern GameObject *GameObject_DORMIN_P;
extern void CharaCtrlResetAllScriptCtrlStatus(int);
extern void updateUserPathWork(int, void *);
extern void updateHumanCtrlWork(int, void *, void *);
extern ObjCharacter *GetCharacterClass(int);
extern void updateGazeIKWork(void *, int);
extern int D_0017ABBC;
extern int D_0017ABC0;
extern void *memset(void *, int, unsigned int);
extern void setAttainRangeData(void *, float *, float, float, float, float);
extern void getPointPosFromEvent(void *, int, float *);
extern void setAttainmentPos(void *, float *);
extern void _setExecBaseMoveWork(void *, int);
extern int getWayFinish(void *);
extern ScriptCtrlDef *ScriptCtrlDef_SCRGuardSwordPickup;
extern void scrRunM(int);
extern void createUserPathWork(int, void *, float, float, int);
extern void setCreateTempAttain(void *, int);
extern ScriptClass *GetScriptClass(int);
extern void createHumanCtrlWork(int, void *, int, void *);
extern void setAttainModePathWork(void *, int);
extern void setDashHumanCtrlWork(void *, int);
extern void setUserPathMode(void *, int);
extern void setExecGazeIKWork(void *, int);
extern void setGoingAngleGazeIKWork(void *, float);
extern void SetScriptObjDeleteCallBackFunc(int, void (*)(void), void *);
extern GameObject *GameObject_END_SWORD;
extern char *GetSCRCharaAIWorkPtr(void *);
extern void deleteUserPathWork(char *);
extern char rootPtn[];
extern int iosCreatePartition(void *, int);
extern ScriptCharacter *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern int ScriptCtrlDef_SCRGuardCDamageFront;
extern int ScriptCtrlDef_SCRGuardCDamageBack;
extern int ScriptCtrlDef_SCRGuardEDamageFront;
extern int ScriptCtrlDef_SCRGuardEDamageBack;

static void guardSwordDelete(void *obj);

void guardDamageMain(void *obj, int *front, int *back)
{
    DamageClass *damage = GetDamageClass(obj);
    ObjLayout *layout;
    Vec4 pos;
    Vec4 dir;
    Vec4 m[4];
    float angle;

    if (damage->state != 1)
        return;
    if (GetDamagerClassDamageSheetType(damage) != 9)
        return;
    layout = GetLayoutClass(obj);
    GetGeometryPointerPosition(pos, damage->hit);
    quatPosToMatrix(m[0], layout->worldQuat, layout->worldPos);
    iosInverseMatrix(m[0], m[0]);
    vu0_apply(pos, m[0], pos);
    vu0_normalize3(dir, pos);
    dir[1] = 0;
    vu0_normalize3(dir, dir);
    angle = iosGetATan2fExact(dir[0], dir[2]);
    if (-3.1415926f <= angle && angle <= 3.1415926f)
        CharaCtrlSetScriptCtrlStatus(obj, front[1]);
    else
        CharaCtrlSetScriptCtrlStatus(obj, back[1]);
}

static void guardSwordMain(GuardSwordWork *w)
{
    char *p = w->path;
    char *h = w->human;
    int th = isysGetThisSubThread();
    float a[4];
    float b[4];

    for (;;) {
        int t = isysGetThisSubThread();
        int obj = (int)GameObject_DORMIN_P->obj;
        void *cc;

        CharaCtrlResetAllScriptCtrlStatus(t);
        updateUserPathWork(t, w->path);
        updateHumanCtrlWork(t, h, w->path);
        cc = GetCharacterClass(t);
        updateGazeIKWork(cc, (int)GetLayoutClass(obj)->worldPos);
        guardDamageMain(th, w->damageFront, w->damageBack);
        if (D_0017ABBC == 0) {
                if (D_0017ABC0 == 0) {
                if (getWayFinish(p) != 0 && w->pickedUp == 0) {
                    CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGuardSwordPickup->status);
                    w->pickedUp = 1;
                    D_0017ABC0 = 1;
                }
            } else if (w->pickedUp != 0) {
                _setExecBaseMoveWork(h, 0);
            } else {
                memset(a, 0, 0x10);
                a[3] = 1.0f;
                setAttainRangeData(p, a, 0.0f, 2.0f, 3.1415926f, 10.0f);
            }
        } else {
            memset(b, 0, 0x10);
            b[3] = 1.0f;
            setAttainRangeData(p, b, 0.0f, 1.0f, 3.1415926f, 10.0f);
            getPointPosFromEvent(p, 0, a);
            setAttainmentPos(p, a);
            _setExecBaseMoveWork(h, 1);
        }
        isysGetThisSubThread();
        scrRunM(1);
    }
}

static void guardSwordInit(GuardSwordWork *w)
{
    char *p = w->path;
    int th = isysGetThisSubThread();
    char *h = w->human;
    float r[4];

    createUserPathWork(th, p, 5.0f, 10.0f, 0);

    memset(r, 0, 0x10);
    r[3] = 1.0f;
    setAttainRangeData(p, r, 0.0f, 1.0f, 3.1415926f, 10.0f);
    setCreateTempAttain(p, 0);
    setAttainmentPos(p, (int)GetLayoutClass((int)GameObject_END_SWORD->obj)->worldPos);
    createHumanCtrlWork(th, h, GetScriptClass(th)->controlData, p);
    setAttainModePathWork(p, 0);
    _setExecBaseMoveWork(h, 1);
    setDashHumanCtrlWork(h, 1);
    setUserPathMode(p, 0);
    setExecGazeIKWork(GetCharacterClass(th), 1);
    setGoingAngleGazeIKWork(GetCharacterClass(th), 80.0f);
    SetScriptObjDeleteCallBackFunc(th, guardSwordDelete, 0);
    D_0017ABBC = 0;
    D_0017ABC0 = 0;
    w->pickedUp = 0;
}

static void guardSwordDelete(void *obj)
{
    deleteUserPathWork(((GuardWork *)GetSCRCharaAIWorkPtr(obj))->path);
}

void nico_guardCStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x3CF3);
    ScriptCharacter *c;
    GuardSwordWork *w;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (GuardSwordWork *)_SCRMallocAlign(part, sizeof(GuardSwordWork), 0x10);
    c->work = w;
    CharaCtrlResetCtrlStatus(th);
    guardSwordInit(w);
    w->damageFront = ScriptCtrlDef_SCRGuardCDamageFront;
    w->damageBack = ScriptCtrlDef_SCRGuardCDamageBack;
    isysJumpSubThread(guardSwordMain, w);
}

void nico_guardEStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x3CF3);
    ScriptCharacter *c;
    GuardSwordWork *w;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (GuardSwordWork *)_SCRMallocAlign(part, sizeof(GuardSwordWork), 0x10);
    c->work = w;
    CharaCtrlResetCtrlStatus(th);
    guardSwordInit(w);
    w->damageFront = ScriptCtrlDef_SCRGuardEDamageFront;
    w->damageBack = ScriptCtrlDef_SCRGuardEDamageBack;
    isysJumpSubThread(guardSwordMain, w);
}
