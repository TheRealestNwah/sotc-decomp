/* Script functions shared by the bosses: start-up and the home and walk AI. */

#include "script_class.h"
#include "gc_global.h"

extern char rootPtn[];

extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern ScriptCharacter *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern int SCRGetSizeOfBossWork(void *);
extern int SCRCharaInitBossWork(int, void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern void SCRCharaTurn(void *, float);
extern void SCRCharaAccel(void *, float, int);
#ifdef TARGET_PC
#define SCRCharaAccel(a0, a1, a2) ((void (*)(int, int, float))SCRCharaAccel)(a0, a2, a1)
#endif
extern void SCRExecBossPostProcess(void *);
extern void scrRunM(int);

void nico_commonBossAI_home(void)
{
    isysGetThisSubThread();
    scrRunM(1);
}

void nico_bossAIWalk(void **a)
{
    void *t = isysGetThisSubThread();
    void *o = *a;
    GcGlobalVar *g = &gcGlobalVar;
    for (;;) {
        SCRCharaTurn(t, 1.0f);
        SCRCharaAccel(t, g->gameDelta, 10);
        SCRExecBossPostProcess(o);
        isysGetThisSubThread();
        scrRunM(1);
    }
}

void nico_CommonBossStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x37);
    ScriptCharacter *c;
    int *w;
    int r;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (int *)_SCRMallocAlign(part, 4, 0x10);
    c->work = w;
    r = SCRCharaInitBossWork(part, th);
    *w = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
}
