#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "script_ctrl_def.h"
#include "gamecore/endingflow.h"

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;

extern int D_0017A004;
extern BgmRequest *D_0017A008;
extern float D_0017A00C;
extern AdpcmReq *D_0017A010;
extern int endingFlag;
extern int endingFlowShamanStat;
extern int endingReady;
extern AdpcmEntry B_00183E10[3];
extern int B_00183E64;
extern const char RO_0017CAB0[];
extern const char RO_0017CAB8[];
extern const char RO_0017CAE0[];
extern const Vec4 RO_0017CAF0;
extern int AdpcmSeq_ED_PLAY1_SKIP, AdpcmSeq_ED_PLAY1_WIND, AdpcmSeq_ED_PLAY2_IZUMI, AdpcmSeq_ED_PLAY2_SKIP;
extern char rootPtn[];
extern struct {
    char pad0[0x178];
    float time;
    char pad17C[4];
    float dt;
    char pad184[0x2B0 - 0x184];
    char player[1];
} gcGlobalVar;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerNoWeaponchange;

extern void *isysGetThisSubThread(void);
extern void scrInit(void *);
extern void scrRun(void);
extern void *_gcCreateChildScriptObj(void *, void *, void *, int, int, int, const char *, void *);
extern void gcCreateScriptObj(void *, void *, void *, int, int, int, const char *);
extern void PauseStageBoundaryManager(int);
extern void SetStageManagerAreaPreload(int);
extern void setDemoBar(float, float);
extern void gameModeSet(int);
extern void gameModeCls(int);
extern void PauseSeamlessStageManager(int);
extern void PauseCamFinalizer(int);
extern void gameflowSheetMgrAllReqWait(void);
extern int gStatGetHorseDemoStageIndex(void);
extern void stagemanager_loadstagecore(void *, int, int, int);
extern void stagemanager_unloadstagecore(int);
extern void ReleaseGame(int);
extern void PauseGame(int);
extern void setNowLoadingMessageDisplayFlag(int);
#ifdef TARGET_PC
#define setNowLoadingMessageDisplayFlag(a, ...) ((int (*)())setNowLoadingMessageDisplayFlag)(a, 0, 0, 0)
#endif
extern void fadeIn(float, int, int);
#ifdef TARGET_PC
#define fadeIn(a0, a1, a2) ((void (*)(int, int, float))fadeIn)(a1, a2, a0)
#endif
extern void fadeOut(int, int, float);
extern void setPlayerStatusDisableFadeCompareSwitch(int);
extern void PlayerSprStatusBegin(void);
extern void PlayerSprStatusEnd(void);
extern void setSelectWeapon(int);
extern void SCRPlayerGetWeapon(int);
extern int SeamlessStageLoadComplete(void);
extern int _gameFlagChk(int);
extern void testGetCamPos(Vec4 *, Vec4 *);
extern void iosInverseMatrix(Vec4 *, Vec4 *);
extern void iosApplyRotMatrix(Vec4 *, Vec4 *, Vec4 *);
extern void iosGetStabXZVector(Vec4 *, Vec4 *);
extern void adpcmSetPan(int, float);
extern void isysRequestDeleteObj(void *);

extern void setDefaultFsEffect(void);
extern void *memset(void *, int, unsigned int);
extern void addPlayerHp(float);
extern float getPlayerMaxHp(void);
extern float getPlayerHp(void);
extern void setPlayerHp(float);
extern void *SCRGetFirstObj(void *);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);

static void endingAdpcmFinish(int, int, int, int, AdpcmEntry *);
static void endingAdpcmStopThread(AdpcmEntry *);
static void endingNoWeaponChangeThread(void);

static inline AdpcmEntry *startEntry(AdpcmReq *req)
{
    AdpcmEntry *e;
    int i;

    for (i = 0; i < 3; i++) {
        if (B_00183E10[i].bgm == 0)
            goto found;
    }
    return 0;
found:
    e = &B_00183E10[i];
    e->req = *req;
    /* bgmStandby takes the callback and its context as EE words. */
    if ((e->bgm = bgmStandby(e->req.id, 0, (int)endingAdpcmFinish, (int)e)) != 0)
        e->pending = 1;
    return e;
}

/* Play queued entries until tick -2, then release any remaining tracks. */
static void endingAdpcmThread(void)
{
    AdpcmEntry *e;
    int i;
    int t;
    int n;

    scrInit(isysGetThisSubThread());
    memset(B_00183E10, 0, sizeof(B_00183E10));
    D_0017A010 = 0;
    B_00183E64 = 0;
    D_0017A00C = 0.0f;
    while (B_00183E64 != -2) {
        t = B_00183E64;
        n = 0;
        for (i = 0; i < 3; i++) {
            e = &B_00183E10[i];
            if (e->bgm == 0)
                continue;
            if (e->pending != 0) {
                n++;
                if (t >= e->req.startTick) {
                    bgmPlay(e->bgm, 100.0f);
                    e->pending = 0;
                    if (D_0017A010 != 0)
                        D_0017A010++;
                }
            } else if ((e->req.endTick < t || e->release != 0) && e->releaseStarted == 0) {
                e->releaseStarted = 1;
                gcCreateScriptObj(endingAdpcmStopThread, e, rootPtn, 0x1000, 0, 4, RO_0017CAB0);
            }
        }
        if (D_0017A010 != 0 && n == 0 && D_0017A010->id != 0)
            startEntry(D_0017A010);
        if (D_0017A00C != 0.0f) {
            addPlayerHp(gcGlobalVar.dt * D_0017A00C);
            if (getPlayerMaxHp() == getPlayerHp())
                D_0017A00C = 0.0f;
        }
        scrRun();
    }
    for (i = 0; i < 3; i++) {
        e = &B_00183E10[i];
        if (e->bgm != 0 && e->releaseStarted == 0) {
            e->releaseStarted = 1;
            gcCreateScriptObj(endingAdpcmStopThread, e, rootPtn, 0x1000, 0, 4, RO_0017CAB0);
        }
    }
}

static inline void releaseLongEntries(void)
{
    AdpcmEntry *e;
    int i;

    for (i = 0; i < 3; i++) {
        e = &B_00183E10[i];
        if (e->bgm != 0 && e->req.endTick > 99998 && e->releaseStarted == 0) {
            e->releaseStarted = 1;
            gcCreateScriptObj(endingAdpcmStopThread, e, rootPtn, 0x1000, 0, 4, RO_0017CAB0);
        }
    }
}

/* Run the three ending stages, with interludes in stages 0xDD and 0xDE. */
void st_endingflow(void)
{
    Vec4 tgt;
    Vec4 d;
    Vec4 cam;
    Vec4 mtx[4];
    Vec4 out;
    void *child;
    void *th;
    int stage;
    BgmRequest *bgm;
    int mode;
    float t;

    th = isysGetThisSubThread();
    scrInit(th);
    D_0017A004 = 0;
    D_0017A008 = 0;
    endingFlowShamanStat = 0;
    _gcCreateChildScriptObj(endingAdpcmThread, 0, rootPtn, 0x4000, 0, 4, RO_0017CAB8, th);
    PauseStageBoundaryManager(1);
    SetStageManagerAreaPreload(0);
    setDemoBar(1.0f, 2.0f);
    gameModeSet(1);
    PauseSeamlessStageManager(1);
    PauseCamFinalizer(1);
    endingFlag = 0;
    gameflowSheetMgrAllReqWait();
    D_0017A004 = AdpcmSeq_ED_PLAY1_SKIP;
    stage = gStatGetHorseDemoStageIndex();
    stagemanager_loadstagecore(rootPtn, stage, 0x2D, 0);
    stagemanager_loadstagecore(rootPtn, 7, 0, 0);
    gameflowSheetMgrAllReqWait();
    PauseSeamlessStageManager(0);
    ReleaseGame(1);
    setNowLoadingMessageDisplayFlag(0);
    fadeIn(3.0f, 0, 0);
    setPlayerStatusDisableFadeCompareSwitch(1);
    while (!(endingFlag & 1))
        scrRun();
    setPlayerStatusDisableFadeCompareSwitch(0);
    stagemanager_unloadstagecore(stage);
    stagemanager_unloadstagecore(7);
    setDefaultFsEffect();
    setDemoBar(0.0f, 2.0f);
    gameModeCls(1);

    PlayerSprStatusBegin();
    while ((bgm = bgmStandby(AdpcmSeq_ED_PLAY1_WIND, 0, 0, 0)) == 0)
        scrRun();
    if (D_0017A008 != 0) {
        bgmPlay(D_0017A008, 0.0f);
        bgmChangeVol(D_0017A008, 100.0f, 0.2f);
    }
    stagemanager_loadstagecore(rootPtn, 0xDD, 0, 0);
    bgmPlay(bgm, 100.0f);
    setNowLoadingMessageDisplayFlag(0);
    setSelectWeapon(8);
    fadeIn(1.0f, 0, 0);
    while (endingFlowShamanStat == 0)
        scrRun();
    while (endingFlowShamanStat != 2)
        scrRun();
    if (D_0017A008 != 0)
        bgmStop(D_0017A008, 0, 0.7f);
    t = gcGlobalVar.time;
    while (gcGlobalVar.time - t < 6.0f)
        scrRun();
    bgmStop(bgm, 0, 0.7f);
    releaseLongEntries();
    fadeOut(1, 0, 1.0f);
    setNowLoadingMessageDisplayFlag(1);
    PauseGame(1);
    stagemanager_unloadstagecore(0xDD);
    ReleaseGame(1);
    PlayerSprStatusEnd();

    endingReady = 0;
    setDemoBar(1.0f, 2.0f);
    gameModeSet(1);
    endingFlag = 0;
    D_0017A004 = AdpcmSeq_ED_PLAY2_SKIP;
    stage = gStatGetHorseDemoStageIndex();
    stagemanager_loadstagecore(rootPtn, stage, 0x2D, 0);
    stagemanager_loadstagecore(rootPtn, 8, 0, 0);
    while (SeamlessStageLoadComplete() == 0)
        scrRun();
    endingReady |= 1;
    while (endingReady != 3)
        scrRun();
    setNowLoadingMessageDisplayFlag(0);
    fadeIn(1.0f, 0, 0);
    while (!(endingFlag & 1))
        scrRun();
    mode = 0;
    stagemanager_unloadstagecore(stage);
    stagemanager_unloadstagecore(8);
    setDefaultFsEffect();
    setDemoBar(0.0f, 2.0f);
    child = _gcCreateChildScriptObj(endingNoWeaponChangeThread, 0, rootPtn, 0x4000, 0, 4, RO_0017CAE0, th);
    gameModeCls(1);

    PlayerSprStatusBegin();
    while ((bgm = bgmStandby(AdpcmSeq_ED_PLAY2_IZUMI, 0, 0, 0)) == 0)
        scrRun();
    stagemanager_loadstagecore(rootPtn, 0xDE, 0, 0);
    SCRPlayerGetWeapon(8);
    fadeIn(1.0f, 0, 0);
    bgmPlay(bgm, 0.0f);
    if (D_0017A008 != 0)
        bgmPlay(D_0017A008, 100.0f);
    for (;;) {
        if (mode == 0 && _gameFlagChk(0x210)) {
            bgmStop(bgm, 0, 3.0f);
            if (D_0017A008 != 0)
                bgmStop(D_0017A008, 0, 3.0f);
            releaseLongEntries();
            bgm = 0;
            D_0017A008 = 0;
            mode = 1;
        } else if (mode == 1) {
            t = gcGlobalVar.time;
            while (gcGlobalVar.time - t < 14.5f)
                scrRun();
            break;
        }
        if (bgm != 0) {
            float distSq, vol;

            tgt = RO_0017CAF0;
            testGetCamPos(&cam, mtx);
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(&d);
                EeReg o1 = EE_REG(&tgt);
                EeReg o2 = EE_REG(&cam);
                vu0_load(5, EE_ADDR(o1, 0));
                vu0_load(6, EE_ADDR(o2, 0));
                vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
                vu0_store(EE_ADDR(o0, 0), 5);
            }
#else
            asm volatile(
                "lqc2 $vf5, 0(%1)\n"
                "lqc2 $vf6, 0(%2)\n"
                "vsub.xyz $vf5, $vf5, $vf6\n"
                "sqc2 $vf5, 0(%0)"
                : : "r"(&d), "r"(&tgt), "r"(&cam) : "memory");
#endif
#ifdef TARGET_PC
            {
                EeReg o0 = {{0}};
                EeReg o1 = EE_REG(&d);
                EeReg r2 = {{0}};
                vu0_load(7, EE_ADDR(o1, 0));
                vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
                vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
                vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
                r2 = vu0_qmfc2(7);
                o0 = r2;
                EE_OUT(distSq, o0);
            }
#else
            asm volatile(
                "lqc2 $vf7, 0(%1)\n"
                "vmul.xyz $vf7, $vf7, $vf7\n"
                "vaddy.x $vf7, $vf7, $vf7y\n"
                "vaddz.x $vf7, $vf7, $vf7z\n"
                "qmfc2.ni $2, $vf7\n"
                "mtc1 $2, %0"
                : "=f"(distSq) : "r"(&d) : "$2", "memory");
#endif
            if (distSq > 9000.0f)
                vol = 0.0f;
            else if (distSq < 50.0f)
                vol = 1.0f;
            else
                vol = 1.0f / ((distSq - 50.0f) / 1950.0f + 1.0f);
            bgmChangeVol(bgm, vol * 100.0f, 3.0f);
            iosInverseMatrix(mtx, mtx);
            iosApplyRotMatrix(&out, mtx, &d);
            iosGetStabXZVector(&out, &out);
            adpcmSetPan(bgm->handle, out.x);
        }
        scrRun();
    }
    PlayerSprStatusEnd();
    if (bgm != 0)
        bgmStop(bgm, 0, 100.0f);
    if (D_0017A008 != 0)
        bgmStop(D_0017A008, 0, 1.0f);
    releaseLongEntries();
    fadeOut(1, 0, 1.0f);
    PauseGame(1);
    stagemanager_unloadstagecore(0xDE);
    ReleaseGame(1);
    isysRequestDeleteObj(child);

    endingReady = 0;
    setDemoBar(1.0f, 2.0f);
    gameModeSet(1);
    endingFlag = 0;
    stage = gStatGetHorseDemoStageIndex();
    stagemanager_loadstagecore(rootPtn, stage, 0x2D, 0);
    stagemanager_loadstagecore(rootPtn, 9, 0, 0);
    endingReady |= 1;
    while (endingReady != 3)
        scrRun();
    fadeIn(1.0f, 0, 0);
    while (!(endingFlag & 1))
        scrRun();
    stagemanager_unloadstagecore(stage);
    stagemanager_unloadstagecore(9);
    setDemoBar(0.0f, 2.0f);
    setDefaultFsEffect();
    PauseStageBoundaryManager(0);
    gameModeCls(1);
    B_00183E64 = -2;
}

void endingflowStartAdpcmSeq(AdpcmReq *req)
{
    D_0017A010 = req;
    B_00183E64 = -1;
    while (startEntry(D_0017A010) == 0)
        scrRun();
}

void endingflowTickAdpcmSeq(int tick)
{
    B_00183E64 = tick;
}

void endingflowEndAdpcmSeq(int flag)
{
    AdpcmEntry *e;
    int i;

    D_0017A010 = 0;
    D_0017A008 = 0;
    if (flag != 0) {
        e = B_00183E10;
        for (i = 0; i < 3; i++, e++) {
            if (e->bgm != 0 && e->releaseStarted == 0) {
                e->releaseStarted = 1;
                gcCreateScriptObj(endingAdpcmStopThread, e, rootPtn, 0x1000, 0, 4, RO_0017CAB0);
            }
        }
        if (D_0017A004 != 0) {
            while ((D_0017A008 = bgmStandby(D_0017A004, 0, 0, 0)) == 0)
                scrRun();
        }
    }
    D_0017A004 = 0;
}

void endingflowDemoEnd(void)
{
    endingFlag |= 1;
}

void *endingflow_create_adpcm_tick_proc(void *parent)
{
    return _gcCreateChildScriptObj(endingAdpcmThread, 0, rootPtn, 0x4000, 0, 4, RO_0017CAB8, parent);
}

void endingflowDecPlayerHpPersent(float ratio)
{
    setPlayerHp(getPlayerHp() * ratio);
}

void endingflowSetTimePlayerHpMax(float time)
{
    float max = getPlayerMaxHp();
    float diff = max - getPlayerHp();

    D_0017A00C = diff / time;
}

static void endingAdpcmFinish(int a0, int a1, int a2, int a3, AdpcmEntry *e)
{
    if (e->req.endTick < 99999)
        e->release++;
}

static void endingAdpcmStopThread(AdpcmEntry *e)
{
    int handle;
    float fade = 2.0f;

    if (e->req.endTick > 99998)
        fade = 0.8f;
    bgmStop(e->bgm, &handle, fade);
    while (!bgmStopChk(handle))
        scrRun();
    memset(e, 0, sizeof(*e));
}

static void endingNoWeaponChangeThread(void)
{
    scrInit(isysGetThisSubThread());
    for (;;) {
        void *o = SCRGetFirstObj(gcGlobalVar.player);

        if (o != 0)
            CharaCtrlSetOutsideScriptCtrlStatus(o, ScriptCtrlDef_SCRPlayerNoWeaponchange->status);
        scrRun();
    }
}
