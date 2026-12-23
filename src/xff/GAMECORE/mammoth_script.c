/* The mammoth boss's start-up and the fades of the textures on its limbs. */
#include "script_class.h"

extern char rootPtn[];
extern char D_0017ABE0[]; /* right arm texture animation */
extern char D_0017ABF8[]; /* left arm */
extern char D_0017AC10[]; /* right leg */
extern char D_0017AC28[]; /* left leg */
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
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void updateScriptDataSystem(void *);
extern void scrRunM(int);
extern void bootTexAlphaAnim(void *, void *, float, float);
static void func_00064D18(int *boss);

/* Sets up the boss work and hands over to the per-frame loop. */
void nico_mammosBossStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x41E3);
    ScriptCharacter *c;
    int *w;
    int r;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (int *)_SCRMallocAlign(part, 0x41B0, 0x10);
    c->work = w;
    r = SCRCharaInitBossWork(part, th);
    *w = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, GetScriptClass(th)->scriptData);
    isysJumpSubThread(func_00064D18, w);
}

static void func_00064D18(int *boss)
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

void nico_mammothArmRightTexEnd(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017ABE0, 0.0f, -0.05f);
}

void nico_mammothArmRightTexStart(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017ABE0, 1.0f, 0.05f);
}

void nico_mammothArmLeftTexEnd(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017ABF8, 0.0f, -0.05f);
}

void nico_mammothArmLeftTexStart(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017ABF8, 1.0f, 0.05f);
}

void nico_mammothLegRightTexEnd(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017AC10, 0.0f, -0.05f);
}

void nico_mammothLegRightTexStart(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017AC10, 1.0f, 0.05f);
}

void nico_mammothLegLeftTexEnd(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017AC28, 0.0f, -0.05f);
}

void nico_mammothLegLeftTexStart(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017AC28, 1.0f, 0.05f);
}

void nico_mammothAllTexEnd(void)
{
    void *th = isysGetThisSubThread();

    bootTexAlphaAnim(th, D_0017ABE0, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017ABF8, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017AC10, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017AC28, 0.0f, -0.05f);
}
