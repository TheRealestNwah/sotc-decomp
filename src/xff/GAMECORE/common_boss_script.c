/* Script functions shared by the bosses: start-up and the home and walk AI. */

extern char gcGlobalVar[];
extern char rootPtn[];

extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern char *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern int SCRGetSizeOfBossWork(void *);
extern int SCRCharaInitBossWork(int, void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern void SCRCharaTurn(void *, float);
extern void SCRCharaAccel(void *, float, int);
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
    char *g = gcGlobalVar;
    for (;;) {
        SCRCharaTurn(t, 1.0f);
        SCRCharaAccel(t, *(float *)(g + 0x180), 10);
        SCRExecBossPostProcess(o);
        isysGetThisSubThread();
        scrRunM(1);
    }
}

void nico_CommonBossStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x37);
    char *c;
    int *w;
    int r;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (int *)_SCRMallocAlign(part, 4, 0x10);
    *(int **)(c + 0x1200) = w;
    r = SCRCharaInitBossWork(part, th);
    *w = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
}
