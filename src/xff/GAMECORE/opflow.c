#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Opening flow (GAMECORE, st_opflow .. opflowCompareOptionData).
 *
 * st_opflow is the opening flow thread: it boots the title and the advertise
 * demo, then either jumps back to a restart checkpoint or runs the opening
 * (stage preload around the home point, the OP flag waits, the start camera
 * LWS or the skip path). The small opflow* functions after it are the hooks
 * the demo scripts and the title menu use to drive it through opFlag and the
 * menu state B_001885F0.
 *
 * Built with -fno-strict-aliasing: st_opflow's frame reuses slots across
 * types. The do { } while (0) around endingflow_create_adpcm_tick_proc()
 * leaves loop notes that bound sched1, which keeps rootPtn's lo_sum after
 * gStatGetHorseDemoStageIndex() and lets the hoisted %hi(opFlag) land in
 * setDefaultFsEffect()'s delay slot. */

#include "port.h"
#include "script_ctrl_def.h"
#include "game_object.h"
#include "gc_global.h"
#include "gamecore/opflow.h"

extern char rootPtn[];
extern unsigned int opFlag;
extern float B_001885F8;
extern int B_001885F0, B_001885F4;
extern void *B_001885FC;
extern void *buttonBgm;
extern int opflowOpDeleteReq, opflowOpCancel, opflowAdvertiseDemoStat, opflowCancelFadeStart;
extern int opflowMcBootLoadedOptionData;
extern int vschedGameTime, padManagerData;
extern int AdpcmSeq_PRESS_START, AdpcmSeq_opening, AdpcmSeq_Mount_lake_amb13, AdpcmSeq_sub_thema;
extern GameObject *GameObject_KITE_ADVERTISE;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerSleepStart;
extern int ScriptAnimationObjDef_E3_HOME_START_CAM_TRIGER;
extern char ZeroPoint[], IdentityQuaternion[];
extern char RO_0017CBE0[], RO_0017CBF0[], RO_0017CC00[], RO_0017CC08[];
static void buttonBgmFinish(void);
static void gameStartScriptThread(void);
static void openingBgmFinish(int a0, int a1, int a2, int a3, int *done);

extern int isysGetThisSubThread(void);
extern void scrInit(int);
extern void scrRun(void);
extern void *getOptionDataAdrsAndSize(int *);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void *memcpy(void *, const void *, unsigned int);
extern int memcmp(const void *, const void *, unsigned int);
extern int _gcCreateChildScriptObj(void *, void *, void *, int, int, int, char *, int);
extern void gameflowSheetMgrSplFsStart(char *);
extern void gameflowSheetMgrSplFsEnd(char *);
extern void gameflowSheetMgrAllReqWait(void);
extern void PauseStageBoundaryManager(int);
extern void SetStageManagerAreaPreload(int);
extern void SetCamFinalizerReady(int);
extern void setDemoBar(float, float);
extern void gameModeSet(int);
extern void gameModeCls(int);
extern void *bgmStandby(int, int, void *, void *);
extern void *bgmAutoStart(int, int, void *, int *);
extern void bgmPlay(void *, float);
extern void bgmStop(void *, int, float);
extern void PauseCamFinalizer(int);
extern void PauseGame(int);
extern void ReleaseGame(int);
extern void stagemanager_loadstagecore(void *, int, int, int);
extern void stagemanager_unloadstagecore(int);
extern void gStatRestartPlayerChara(void);
extern void gStatRestartHorseChara(void);
extern int getSavedPlaceId(void);
extern int getGameClearCnt(void);
extern SavePoint *gStatPlaceIdToSavePoint(int);
extern void _gameFlagSet(int);
extern void _gameFlagCls(int);
extern void setNowLoadingMessageDisplayFlag(int);
#ifdef TARGET_PC
#define setNowLoadingMessageDisplayFlag(a, ...) ((int (*)())setNowLoadingMessageDisplayFlag)(a, 0, 0, 0)
#endif
extern void pauseEventDemoManger(int);
extern void setDefaultFsEffect(void);
extern void SetupStageManager(int);
extern void gStatLoadAdvertiseHorseChara(void);
extern void gStatUnloadAdvertiseHorseChara(void);
extern void gStatReloadHorseChara(void);
extern int SCRGetFirstObj(void *);
extern void YattsukeGetSeamlessAreaCenter(Vec *, int);
extern void gameflowSetPos(int, float, float, float, float, float, float);
extern void checkReadyPlayerCollision(void);
extern int get_main_cameraman(void);
extern int get_game_camera(int);
extern void change_camera_target(int, int);
extern void reset_game_camera(int);
extern void forceLoadSeamlessStage(void);
extern void CharaCtrlSetOutsideScriptCtrlStatus(int, int);
extern void setHorseAIStopFlag(int);
extern void fadeIn(float, int, int);
#ifdef TARGET_PC
#define fadeIn(a0, a1, a2) ((void (*)(int, int, float))fadeIn)(a1, a2, a0)
#endif
extern void fadeOut(float, int, int);
#ifdef TARGET_PC
#define fadeOut(a0, a1, a2) ((void (*)(int, int, float))fadeOut)(a1, a2, a0)
#endif
extern void setSmallManagerSystemLock(int);
extern int SeamlessStageLoadComplete(void);
extern EE_LONG *gStatGetOmakeStatAdrs(void);
extern int gStatCheckPointLoad(void);
extern void gameflowChangeHorse(void);
extern float getPlayerMaxHp(void);
extern float getPlayerMaxGrip(void);
extern void setPlayerHp(float);
extern void setPlayerGrip(float);
extern int *getSeamlessStageHighModelDispDistDefault(void);
extern int *getSeamlessStageMiddleModelDispDistDefault(void);
extern int gstatBootMcChkExistIcoData(void);
extern int getGameHardMode(void);
extern void omakeStatInit(int, int, int);
extern void gStatLoadPlayerAccessories(void);
extern void omakeGetAndSelectSet(int);
extern void bgmEnvTickProckMask(int);
extern void FlushStageManager(int);
extern void SetStageManagerAreaPreloadWithAreaOffset(int, Vec *);
extern void gStatUnloadHorseChara(void);
extern void endingflow_create_adpcm_tick_proc(int);
extern int gStatGetHorseDemoStageIndex(void);
extern int _SCRSetupLWS(int, int, void *, void *, int);
extern void _SCRStartLWS(int, int, int, int *);
extern void PauseSeamlessStageManager(int);
extern void gameflowJumpOp2DemoSkip(void);
extern void gameflowJumpOp2DemoNoSkip(void);
extern void gStatLoadHorseChara(int);
extern void endingflowTickAdpcmSeq(int);
extern void end_stream_lws_movie_playing_game_camera(int);

extern int spriteMenuObjPadChangeHorse(void);
extern void *buttonBgmPlay;
extern void scriptIntrEntryJump(int, int, void *);
extern int ScrIntrDef_GAME_NEWSTART, ScrIntrDef_GAME_LOADSTART;
extern char D_0017A2E8[], D_0017A2F0[];

static inline void opAdd(Vec *c, Vec *v)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(c);
        EeReg o1 = EE_REG(v);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o1, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         :
                         : "r"(c), "r"(v)
                         : "memory");
#endif
}

void st_opflow(void (*arg0)(void), int *result)
{
    void (*cb)(void) = arg0;
    int size;
    int done;
    int lws;
    int restart;
    int thread;
    void *opening;
    void *amb;
    void *src;

    thread = isysGetThisSubThread();
    scrInit(thread);
    src = getOptionDataAdrsAndSize(&size);
    {
        void **p = &B_001885FC;

        *p = iosMallocAlign(rootPtn, size, 4);
        memcpy(*p, src, size);
    }
    B_001885F0 = 0;
    _gcCreateChildScriptObj(gameStartScriptThread, 0, rootPtn, 0x4000, 0, 4, RO_0017CBE0, thread);
    gameflowSheetMgrSplFsStart(RO_0017CBF0);
    PauseStageBoundaryManager(1);
    SetStageManagerAreaPreload(0);
    SetCamFinalizerReady(1);
    restart = 0;
    setDemoBar(1.0f, 2.0f);
    gameModeSet(1);
    if (buttonBgm == 0) {
        while ((buttonBgm = bgmStandby(AdpcmSeq_PRESS_START, 0, buttonBgmFinish, 0)) == 0)
            scrRun();
    }
    PauseCamFinalizer(1);
    gameflowSheetMgrSplFsEnd(RO_0017CBF0);
    while (B_001885F0 == 0) {
        opFlag = 0;
        B_001885F8 = 0.0f;
        PauseGame(1);
        opflowOpDeleteReq = 0;
        opflowOpCancel = 0;
        while ((opening = bgmStandby(AdpcmSeq_opening, 0, 0, 0)) == 0)
            scrRun();
        gameflowSheetMgrSplFsStart(RO_0017CC00);
        stagemanager_loadstagecore(rootPtn, 4, 0, 0);
        stagemanager_loadstagecore(rootPtn, 2, 0, 0);
        if (cb != 0) {
            cb();
            cb = 0;
        }
        gStatRestartPlayerChara();
        gStatRestartHorseChara();
        gameflowSheetMgrSplFsEnd(RO_0017CC00);
        while ((amb = bgmStandby(AdpcmSeq_Mount_lake_amb13, 0, 0, 0)) == 0)
            scrRun();
        ReleaseGame(1);
        while (B_001885F8 == 0.0f && !(opFlag & 1))
            scrRun();
        bgmPlay(opening, 100.0f);
        while (!(opFlag & 1)) {
            if (opflowOpCancel != 0 && opening != 0) {
                void *t = opening;

                opening = 0;
                bgmStop(t, 0, 5.0f);
            }
            scrRun();
        }
        if (opening != 0)
            bgmStop(opening, 0, 5.0f);
        bgmPlay(amb, 100.0f);
        opflowOpDeleteReq = 1;
        stagemanager_unloadstagecore(2);
        while (!((opFlag >> 5) & 1))
            scrRun();
        bgmStop(amb, 0, 1.3f);
        stagemanager_unloadstagecore(4);
        if (B_001885F0 == 0) {
            int kite = 0;
            int place = getSavedPlaceId();
            int first = getGameClearCnt() == 0;
            SavePoint *sp = gStatPlaceIdToSavePoint(place);

            _gameFlagSet(0x23B);
            if (sp != 0 && (sp->ppos[0] != 0.0f || sp->ppos[1] != 0.0f || sp->ppos[2] != 0.0f)) {
                void *bgm;

                done = 0;
                setNowLoadingMessageDisplayFlag(1);
                pauseEventDemoManger(1);
                setDefaultFsEffect();
                PauseGame(1);
                SetupStageManager(-1);
                PauseCamFinalizer(1);
                gStatRestartPlayerChara();
                if (first) {
                    opflowAdvertiseDemoStat = 1;
                    gStatLoadAdvertiseHorseChara();
                } else {
                    opflowAdvertiseDemoStat = 2;
                    stagemanager_loadstagecore(rootPtn, 0xD4, -1, 0);
                    kite = (int)GameObject_KITE_ADVERTISE->obj;
                }
                gStatReloadHorseChara();
                {
                    int player = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
                    int horse = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]);
                    Vec center;
                    Vec ppos = (Vec){{-sp->ppos[0], sp->ppos[1], -sp->ppos[2]}};
                    Vec3 prot = (Vec3){0.0f, sp->prot, 0.0f};
                    Vec hpos = (Vec){{-sp->hpos[0], sp->hpos[1], -sp->hpos[2]}};
                    Vec3 hrot = (Vec3){0.0f, sp->hrot, 0.0f};

                    YattsukeGetSeamlessAreaCenter(&center, sp->area);
                    opAdd(&center, &ppos);
                    opAdd(&center, &hpos);
                    gameflowSetPos(player, -ppos.x, ppos.y, -ppos.z, prot.x, prot.y, prot.z);
                    gameflowSetPos(horse, -hpos.x, hpos.y, -hpos.z, hrot.x, hrot.y, hrot.z);
                    if (kite != 0) {
                        Vec kpos = (Vec){{-sp->kpos[0], sp->kpos[1], -sp->kpos[2]}};
                        Vec3 krot = (Vec3){0.0f, sp->krot, 0.0f};

                        opAdd(&center, &kpos);
                        gameflowSetPos(kite, -kpos.x, kpos.y, -kpos.z, krot.x, krot.y, krot.z);
                    }
                    checkReadyPlayerCollision();
                    change_camera_target(get_main_cameraman(), kite != 0 ? kite : horse);
                }
                reset_game_camera(get_game_camera(get_main_cameraman()));
                PauseCamFinalizer(0);
                scrRun();
                SetupStageManager(1);
                forceLoadSeamlessStage();
                gameflowSheetMgrAllReqWait();
                while ((bgm = bgmAutoStart(AdpcmSeq_sub_thema, 0, openingBgmFinish, &done)) == 0)
                    scrRun();
                ReleaseGame(1);
                reset_game_camera(get_game_camera(get_main_cameraman()));
                CharaCtrlSetOutsideScriptCtrlStatus(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]),
                                                    ScriptCtrlDef_SCRPlayerSleepStart->status);
                setHorseAIStopFlag(0);
                setNowLoadingMessageDisplayFlag(0);
                fadeIn(0.39999998f, 0, 0);
                setSmallManagerSystemLock(0);
                while (!(padManagerData & 0x800) && done == 0)
                    scrRun();
                bgmStop(bgm, 0, 1.5f);
                fadeOut(1.0f, 1, 0);
                setNowLoadingMessageDisplayFlag(1);
                PauseGame(1);
                setSmallManagerSystemLock(1);
                setHorseAIStopFlag(1);
                PauseCamFinalizer(1);
                gStatRestartPlayerChara();
                if (first)
                    gStatUnloadAdvertiseHorseChara();
                else
                    stagemanager_unloadstagecore(0xD4);
                gStatReloadHorseChara();
                PauseCamFinalizer(0);
                SetStageManagerAreaPreload(0);
                do {
                    scrRun();
                } while (SeamlessStageLoadComplete() == 0);
                pauseEventDemoManger(0);
            }
            _gameFlagCls(0x23B);
        }
        opflowAdvertiseDemoStat = 0;
    }
    if (B_001885F0 == 2 && ((int)(*gStatGetOmakeStatAdrs() >> 8) & 1)) {
        *gStatGetOmakeStatAdrs() &= ~0x100;
        gStatCheckPointLoad();
        gameflowChangeHorse();
        setPlayerHp(getPlayerMaxHp());
        setPlayerGrip(getPlayerMaxGrip());
        B_001885F0 = 1;
        restart = 1;
    }
    switch (B_001885F0) {
    case 1: {
        int high = *getSeamlessStageHighModelDispDistDefault();
        int mid = *getSeamlessStageMiddleModelDispDistDefault();
        int stage;

        *getSeamlessStageHighModelDispDistDefault() = 1;
        *getSeamlessStageMiddleModelDispDistDefault() = 1;
        opflowCancelFadeStart = 0;
        gameflowSheetMgrSplFsStart(RO_0017CC08);
        vschedGameTime = 0;
        if (restart == 0)
            omakeStatInit(gstatBootMcChkExistIcoData(), 0, getGameHardMode());
        gStatLoadPlayerAccessories();
        if (B_001885F4 == 1)
            omakeGetAndSelectSet(8);
        else if (B_001885F4 == 2)
            omakeGetAndSelectSet(9);
        bgmEnvTickProckMask(1);
        FlushStageManager(1);
        setDefaultFsEffect();
        PauseStageBoundaryManager(0);
        {
            Vec off = {{50.0f, 0.0f, -150.0f, 0.0f}};

            SetStageManagerAreaPreloadWithAreaOffset(0x2D, &off);
        }
        gStatUnloadHorseChara();
        do {
            endingflow_create_adpcm_tick_proc(thread);
        } while (0);
        stage = gStatGetHorseDemoStageIndex();
        stagemanager_loadstagecore(rootPtn, stage, 0x2D, 0);
        stagemanager_loadstagecore(rootPtn, 3, 0x2D, 0);
        while (!((opFlag >> 1) & 1))
            scrRun();
        opFlag &= ~2;
        ReleaseGame(1);
        setNowLoadingMessageDisplayFlag(0);
        while (!((opFlag >> 1) & 1))
            scrRun();
        gameflowSheetMgrSplFsEnd(RO_0017CC08);
        PauseCamFinalizer(0);
        while (!((opFlag >> 2) & 1)) {
            scrRun();
            if (opflowCancelFadeStart != 0)
                opflowCancelFadeStart = 0;
        }
        if (!((opFlag >> 3) & 1)) {
            _SCRStartLWS(_SCRSetupLWS(ScriptAnimationObjDef_E3_HOME_START_CAM_TRIGER, 0, ZeroPoint, IdentityQuaternion, thread), -1, 3, &lws);
        } else {
            PauseGame(1);
            lws = 1;
            PauseSeamlessStageManager(1);
            gameflowJumpOp2DemoSkip();
            reset_game_camera(get_game_camera(get_main_cameraman()));
        }
        gStatLoadHorseChara(0x2D);
        stagemanager_unloadstagecore(stage);
        stagemanager_unloadstagecore(3);
        *getSeamlessStageHighModelDispDistDefault() = high;
        *getSeamlessStageMiddleModelDispDistDefault() = mid;
        if ((opFlag >> 3) & 1) {
            gameflowJumpOp2DemoSkip();
            reset_game_camera(get_game_camera(get_main_cameraman()));
            scrRun();
            PauseSeamlessStageManager(0);
            gameflowSheetMgrAllReqWait();
            ReleaseGame(1);
        } else {
            gameflowJumpOp2DemoNoSkip();
        }
        *result = 0;
        while (lws == 0)
            scrRun();
        bgmEnvTickProckMask(0);
        endingflowTickAdpcmSeq(-2);
        break;
    }
    case 2:
        *result = 1;
        break;
    }
    _gameFlagSet(0x93);
    end_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    setDefaultFsEffect();
    PauseCamFinalizer(0);
    forceLoadSeamlessStage();
    gameflowSheetMgrAllReqWait();
    setDemoBar(0.0f, 2.0f);
    if (buttonBgm != 0) {
        bgmStop(buttonBgm, 0, 100.0f);
        buttonBgm = 0;
    }
    gameModeCls(1);
    iosFree(B_001885FC);
    opflowMcBootLoadedOptionData = 1;
}

void opflowOp1End(void)
{
    opFlag |= 0x11;
}

void opflowOp2Start(void)
{
    opFlag |= 2;
}

void opflowOp2End(int arg0)
{
    opFlag = ((opFlag | 4) & ~8) | ((arg0 & 1) * 8);
}

int opflowChkTitleDemoStart(void)
{
    return (opFlag >> 4) & 1;
}

void opflowTitleDmoeEnd(void)
{
    opFlag |= 0x20;
}

void opflowSetDemoFrame(float fparg0)
{
    B_001885F8 = fparg0 / 30.0f;
}

int opflowChkAbort(void)
{
    return B_001885F0 != 0;
}

int opflowChkLoadStart(void)
{
    return B_001885F0;
}

int opflowCompareOptionData(void)
{
    int size;
    void *adr = getOptionDataAdrsAndSize(&size);

    if (opflowMcBootLoadedOptionData != 0)
        return 1;
    return memcmp(B_001885FC, adr, size);
}

/* Button menu scripts: BGM stop and restart, menu kind, and the new game / load game entries. */
static void buttonBgmFinish(void)
{
    bgmStop(buttonBgmPlay, 0, 100.0f);
}
static void T_0001D950(void)
{
    scrInit((int)isysGetThisSubThread());
    if (buttonBgm != 0) {
        bgmPlay(buttonBgm, 100.0f);
        buttonBgmPlay = buttonBgm;
        buttonBgm = 0;
    }
    B_001885F0 = 1;
    B_001885F4 = spriteMenuObjPadChangeHorse();
}
static void func_0001D9C8(void)
{
    scrInit((int)isysGetThisSubThread());
    B_001885F0 = 2;
}
static void gameStartScriptThread(void)
{
    int thread = (int)isysGetThisSubThread();
    scrInit(thread);
    scriptIntrEntryJump(ScrIntrDef_GAME_NEWSTART, thread, D_0017A2E8);
    scriptIntrEntryJump(ScrIntrDef_GAME_LOADSTART, thread, D_0017A2F0);
    for (;;)
        scrRun();
}

static void openingBgmFinish(int a0, int a1, int a2, int a3, int *done)
{
    *done = 1;
}
