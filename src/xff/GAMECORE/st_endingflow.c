#include "gamecore/bgm.h"

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;
typedef struct {
    int pending;
    int release;
    int releaseStarted;
    BgmRequest *bgm;
    struct {
        int startTick;
        int endTick;
        int id;
    } req;
} AdpcmEntry;

extern int D_0017A004;
extern BgmRequest *D_0017A008;
extern int endingFlag;
extern int endingFlowShamanStat;
extern int endingReady;
extern AdpcmEntry B_00183E10[];
extern int B_00183E64;
extern const char RO_0017CAB0[];
extern const char RO_0017CAB8[];
extern const char RO_0017CAE0[];
extern const Vec4 RO_0017CAF0;
extern int AdpcmSeq_ED_PLAY1_SKIP, AdpcmSeq_ED_PLAY1_WIND, AdpcmSeq_ED_PLAY2_IZUMI, AdpcmSeq_ED_PLAY2_SKIP;
extern char rootPtn[];
extern struct { char pad[0x178]; float time; } gcGlobalVar;
extern void func_00012A40(void);
extern void func_00013B20(AdpcmEntry *);
extern void func_00013BA8(void);

extern int isysGetThisSubThread(void);
extern void scrInit(int);
extern void scrRun(void);
extern int _gcCreateChildScriptObj(void *, void *, void *, int, int, int, const char *, int);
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
extern void fadeIn(float, int, int);
extern void fadeOut(int, int, float);
extern void setPlayerStatusDisableFadeCompareSwitch(int);
extern void setDefaultFsEffect(void);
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
extern void isysRequestDeleteObj(int);

static inline void releaseLongEntries(void)
{
    AdpcmEntry *e;
    int i;

    for (i = 0; i < 3; i++) {
        e = &B_00183E10[i];
        if (e->bgm != 0 && e->req.endTick > 99998 && e->releaseStarted == 0) {
            e->releaseStarted = 1;
            gcCreateScriptObj(func_00013B20, e, rootPtn, 0x1000, 0, 4, RO_0017CAB0);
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
    int child;
    int th;
    int stage;
    BgmRequest *bgm;
    int mode;
    float t;

    th = isysGetThisSubThread();
    scrInit(th);
    D_0017A004 = 0;
    D_0017A008 = 0;
    endingFlowShamanStat = 0;
    _gcCreateChildScriptObj(func_00012A40, 0, rootPtn, 0x4000, 0, 4, RO_0017CAB8, th);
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
    child = _gcCreateChildScriptObj(func_00013BA8, 0, rootPtn, 0x4000, 0, 4, RO_0017CAE0, th);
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
            asm volatile(
                "lqc2 $vf5, 0(%1)\n"
                "lqc2 $vf6, 0(%2)\n"
                "vsub.xyz $vf5, $vf5, $vf6\n"
                "sqc2 $vf5, 0(%0)"
                : : "r"(&d), "r"(&tgt), "r"(&cam) : "memory");
            asm volatile(
                "lqc2 $vf7, 0(%1)\n"
                "vmul.xyz $vf7, $vf7, $vf7\n"
                "vaddy.x $vf7, $vf7, $vf7y\n"
                "vaddz.x $vf7, $vf7, $vf7z\n"
                "qmfc2.ni $2, $vf7\n"
                "mtc1 $2, %0"
                : "=f"(distSq) : "r"(&d) : "$2", "memory");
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
