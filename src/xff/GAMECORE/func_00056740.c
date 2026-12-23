#include "object_class.h"
#include "gamecore/guard_work.h"

extern void *isysGetThisSubThread(void);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void updateUserPathWork(void *, void *);
extern void updateHumanCtrlWork(void *, void *, void *);
extern ObjCharacter *GetCharacterClass(void *);
extern ObjLayout *GetLayoutClass(void *);
extern void updateGazeIKWork(void *, void *);
extern void guardDamageMain(void *obj, int front, int back);
extern void guardMainCommon(void *, int *, void *, void *, int, float, float);
extern void scrRunM(int);
extern char *GameObject_DORMIN_P;
extern char *GameObject_SHAMAN_P;
extern int ScriptCtrlDef_SCRGuardAttack;

static void func_00056740(GuardSideWork *w)
{
    void *th = isysGetThisSubThread();
    char *hc = w->human;
    char *pw = w->path;
    int state = 0;

    while (1) {
        void *t = isysGetThisSubThread();
        void *obj = *(void **)(GameObject_DORMIN_P + 8);
        CharaCtrlResetAllScriptCtrlStatus(t);
        updateUserPathWork(t, w->path);
        updateHumanCtrlWork(t, hc, w->path);
        updateGazeIKWork(GetCharacterClass(t), (void *)GetLayoutClass(obj)->worldPos);
        guardDamageMain(th, w->damageFront, w->damageBack);
        if (*(int *)(GameObject_SHAMAN_P + 8) != 0 && *(int *)(GameObject_DORMIN_P + 8) != 0)
            guardMainCommon(th, &state, pw, hc, ScriptCtrlDef_SCRGuardAttack, w->yaw, 1.5f);
        isysGetThisSubThread();
        scrRunM(1);
    }
}
