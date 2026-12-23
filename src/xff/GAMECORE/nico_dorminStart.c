#include "damage_class.h"
#include "script_class.h"

extern char rootPtn[];
extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern ScriptCharacter *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern char SH_SCRArrowThrustMotListDORMIN_P[];
extern float getPlayerMaxHp(void);
extern void setPlayerHp(float);
extern float getPlayerMaxGrip(void);
extern void setPlayerGrip(float);
extern void createArrowThrustWork(void *, void *, void *);
extern void scrRunM(int);
extern DamageClass *GetDamageClass(void *);
extern void addPlayerHp(float);
extern float getPlayerHp(void);
extern void updateArrowThrustWork(void *, void *);
static void func_0004B8E0();

void nico_dorminStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x53);
    ScriptCharacter *c;
    char *w;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x20, 0x10);
    c->work = w;
    CharaCtrlResetCtrlStatus(th);
    setPlayerHp(getPlayerMaxHp());
    setPlayerGrip(getPlayerMaxGrip());
    createArrowThrustWork(th, w + 0x10, SH_SCRArrowThrustMotListDORMIN_P);
    scrRunM(1);
    isysJumpSubThread(func_0004B8E0, w);
}

static void func_0004B8E0(char *arg)
{
    void *th = isysGetThisSubThread();

    for (;;) {
        CharaCtrlResetAllScriptCtrlStatus(th);
        if (GetDamageClass(th)->state == 3) {
            addPlayerHp(-1.0f);
            if (getPlayerHp() < 0.0f)
                setPlayerHp(1.0f);
        }
        updateArrowThrustWork(th, arg + 0x10);
        scrRunM(1);
    }
}
