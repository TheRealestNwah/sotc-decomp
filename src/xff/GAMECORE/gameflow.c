#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* GAMECORE game flow (st_gameflow.c): the pause/menu pause script, the checkpoint and boss reload
 * routines, the system script thread, the top-level flow script (boot, language select, memory
 * card check, the in-game loop and the game over / ending / time attack transitions) and the small
 * gameflow helpers and script entries that go with it.
 *
 * st_gameflow inlines the gameflowSheetMgr* helpers (gfSplFsStart/gfSplFsEnd/gfAllReqWait) and
 * restartFromCheckPoint inlines gameflowChangeHorse (gfChangeHorse); keep them as static inlines, since
 * calling the global functions changes the generated code. */

#include "object_class.h"
#include "script_ctrl_def.h"
#include "dld.h"
#include "gc_global.h"
#include "boss_status.h"
#include "gamecore/gameflow.h"
#ifdef TARGET_PC
extern void *gcCreateScriptObj();
#endif

extern void *isysGetThisSubThread(void);
extern void scrInit(void *);
extern int B_00184870;
extern int gstatTimeAttackMode;
extern int vschedGameTimeExec;
extern int gameflowStartMenuKaisou;
extern int D_0017A08C;
extern int SeList_pause;
extern void PauseGame(int);
extern void execPause(void);
extern void timeAttackPauseScriptBegin(void);
extern void fadeOut(float, int, int);
#ifdef TARGET_PC
#define fadeOut(a0, a1, a2) ((void (*)(int, int, float))fadeOut)(a1, a2, a0)
#endif
extern void setLayerFade(int);
extern void ReplayPauseScriptBegin(void);
extern void adpcmGamePause(int);
extern void sndSepPauseAll(int);
extern int sePlaySystemSound(int);
extern void scrRunM(int);
extern int checkPointChangeHorse;
extern int gameflowBootBossWait;
extern TAList SH_TimeAttackItemListDEFAULT;
extern void PauseSeamlessStageManager(int);
extern void PauseCamFinalizer(int);
extern void SetupStageManager(int);
extern void SetupStageManagerWithVariationId(int, int);
extern int gStatCheckPointLoad(void);
extern float GetTimeAttackTimeLimit(void);
extern BossStatus *bossStatGetDeadBoss(void);
extern BossStatus *bossStatGetActiveBoss(void);
extern void _gameFlagSet(int);
extern void _gameFlagCls(int);
extern int _gameFlagChk(int);
extern int time_attack_get_clear_num(void);
extern int getGameHardMode(void);
extern int _omakeGetFlagChk(int);
extern int _omakeSelectFlagChk(int);
extern void omakeGetAndSelectSet(int);
extern void omakeGetAndSelectCls(int);
extern void gStatOmakeSave(void);
extern void gStatRestartPlayerChara(void);
extern void gStatReloadHorseChara(void);
extern void gStatLoadPlayerAccessories(void);
extern void scrRun(void);
extern int bgmStandby(void *, int, int, int *);
extern int bgmChkStandbyComplete(int);
extern void bgmPlay(int, float);
extern void setScrDemoMangerFinishCallback(void (*)(void *), int);
extern void sheetMgrAllReqWait(int *);
extern int gstatKaisouMode;
extern BossStatus *BossStatus_EVIS;
extern void *SCRGetFirstObj(void *);
extern void setNowLoadingMessageDisplayFlag(int);
#ifdef TARGET_PC
#define setNowLoadingMessageDisplayFlag(a, ...) ((int (*)())setNowLoadingMessageDisplayFlag)(a, 0, 0, 0)
#endif
extern void backStageInit(void);
extern void *getPlayerColCont2(void *);
extern void ColCont2_Release(void *);
extern void YattsukeGetSeamlessAreaCenter(Vec4 *, int);
extern void GetQuaternionByDegEulerYXZ(Vec4 *, float, float, float);
extern void DebugSetObjectGeometry(void *, Vec4 *, Vec4 *);
extern char *GetLayoutClass(void *);
extern void backStageGobjSave(int);
extern void gStatUnloadHorseChara(void);
extern void bossStatSekibanJumpSetHorsePos(BossStatus *);
extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern void reset_game_camera(void *);
extern void timeAttackTimeScriptBegin(float);
extern int ScrIntrDef_SYSTEM_PAUSE;
extern int ScrIntrDef_SYSTEM_CONTINUE;
extern int ScrIntrDef_DEMO_PAUSE;
extern int ScrIntrDef_DEMO_CONTINUE;
extern int ScrIntrDef_MENU_PAUSE;
extern int ScrIntrDef_MENU_CONTINUE;
extern int ScrIntrDef_GAME_ENDING;
extern int ScrIntrDef_JUMP_HOKORA;
extern int ScrIntrDef_JUMP_SEKIBAN;
extern int ScrIntrDef_START_ACTIVE_DEMO;
extern int ScrIntrDef_DEBUG_CHECKPOINT_LOAD;
extern int ScrIntrDef_GAME_CANCEL;
extern int ScrIntrDef_TIMEATTACK_MENU_START;
extern int ScrIntrDef_TIMEATTACK_RETRY;
extern char D_0017A098[];
extern char D_0017A0B0[];
extern char D_0017A0C8[];
extern char D_0017A0E0[];
extern char D_0017A0F8[];
extern char D_0017A110[];
extern char D_0017A128[];
extern char D_0017A140[];
extern char D_0017A158[];
extern char D_0017A170[];
extern char D_0017A188[];
extern char D_0017A1A0[];
extern char D_0017A1B8[];
extern char D_0017A1D0[];
extern int D_0017A05C;
extern int D_0017A060;
extern int D_0017A064;
extern int D_0017A068;
extern int D_0017A06C;
extern int D_0017A07C;
extern void scriptIntrEntryChildThread(int, void *, void *, void *);
extern void fadeTickProc(void);
extern void setPlayerStatusSwitch(int);
extern void seStop(int);
extern void bootmccheckscript(int, int);
static void playHpAlert(void);
static void playGripAlert(void);
static void updateUnderWaterSound(void);
extern int D_0017A074;
extern int padManagerData[];
extern void sheetMgrSpecialFsStart(char *, int, int *);
extern void sheetMgrSpecialFsEnd(char *, int *);
extern int B_00184874;
extern int D_0017A084;
extern int D_0017A088;
extern void SetCaptionPauseFlag(int);
extern int D_0017A080;
extern void ReleaseGame(int);
extern void gameModeSet(int);
extern void timeAttackInScriptBegin(void);
extern void ReplayInScriptBegin(void);
extern int begin_check_and_boot_boss_subjective_camera_lws_animation(void);
extern void end_check_and_boot_boss_subjective_camera_lws_animation(void);
extern void fadeIn(float, int, int);
#ifdef TARGET_PC
#define fadeIn(a0, a1, a2) ((void (*)(int, int, float))fadeIn)(a1, a2, a0)
#endif
extern int D_0017A078;
extern void _SCRStartSpriteMenuAnim(int, int, int, int, int, int);
extern int ScriptSpriteMenuObjDef_SPRITE_GAME_OVER_LAYOUT;
extern int D_0017A090;
extern void bgmStop(void *, int *, float);
extern void *getFogUnderWater(void);
extern char *sePlay(char *);
extern void soundSetRevMode(int, int);
extern char *D_0017A1E4;
extern char *SeList_in_water_muddy1;
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern int sePlay3D(int, void *, int, int);
extern int SeList_hp_alert;
extern int SeList_grip_alert;
extern int SeList_grip_alert_vo;
extern char B_001847F0[];
extern char IdentityQuaternion[];
extern char ZeroPoint[];
extern void set_nowloadingflag(int);
extern void bootmccheckscript(int, int);
extern int _optionWorkChk(int);
extern void bootprogressivecheck(int);
extern void bootscelogoscript(int, int);
extern int gcCheckStageLoadFinish(void);
extern void stagemanager_unloadstagecore(int);
extern BootWork B_00184878;
extern char rootPtn[];
extern char SH_StageDataDEFAULT[];
extern int __gameMode;
extern int playerEnableDeath;
extern int gameflowAlertDisable;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerSleepStart;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerSleepEnd;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerPrayEnd;
extern int SeList_grip_release;
extern int AdpcmSeq_game_over;
extern int SavePoint_SAVE_F4;
extern int ScriptAnimationObjDef_FILM_NOISE_TIMEATTACK;
extern int D_0017A050;
extern int D_0017A054;
extern int D_0017A1E8;
extern char B_00184830[];
extern char RO_0017CB20[];
extern char RO_0017CB30[];
extern char RO_0017CB40[];
extern char RO_0017CB48[];
extern char RO_0017CB58[];
extern char RO_0017CB60[];
extern char RO_0017CB70[];
extern char RO_0017CB80[];
extern void st_boss_status(void *);
extern void st_mcBootChk(void *);
extern void arrowManagerInit(void *);
static void bootCheckThread(int *state);
extern void rootscripttest(void *);
static void openingWaitStageLoad(void);
extern void controllerAlertDisable(int);
extern void *_gcCreateChildScriptObj(void *, void *, void *, int, int, int, char *, void *);
extern void sheetMgrLoadSegmentIndex(char *, int, int *);
extern void sheetMgrUnloadSegmentIndex(char *, int, int);
extern void gStatInit(void);
extern void gStatInitNotOmakeInit(void);
extern void languageMenuLoad(void);
extern void languageMenuUnload(void);
#ifdef TARGET_PC
#define languageMenuUnload(...) ((int (*)())languageMenuUnload)(0, 0, 0, 0)
#endif
extern void bootChooseLangScript(void);
extern int menuSelected(void);
extern int commonDataLoad(int *);
extern void createPauseMenuMap(void);
extern void initPauseMenuMap(void);
extern void SCRDeleteAllActiveScriptAnimationObj(void);
extern void free_all_emitter_and_particle_particle_manager(void);
extern void setHorseAIStopFlag(int);
extern void FlushStageManager(int);
extern void setSmallManagerSystemLock(int);
extern int *getDemoEnableFlag(void);
extern void stagemanager_loadstagecore(void *, int, int, int);
extern void bootmccheckscriptNoBoot(void);
extern void gStatLoadPlayerChara(int);
extern void gStatLoadHorseChara(int);
extern void gStatUnloadPlayerChara(void);
extern void gStatCheckPointSave(void);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void SetCamFinalizerReady(int);
extern void bossStatInitCloudLayout(void);
extern void st_opflow(void *, int *);
extern BossStatus *bossStatSrhSheetAliveBoss(void);
extern void bossStatSetActiveBoss(char *);
extern void bossStatSetDeadBoss(BossStatus *);
extern int bossStatBootChk(void);
extern void checkReadyPlayerCollision(void);
extern void setEventScriptEnable(int);
extern void gameModeCls(int);
extern void check_and_boot_boss_subjective_camera_lws_animation(float, float);
extern void allArrowRelease(void);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void PlayerSprStatusBegin(void);
extern void PlayerSprStatusEnd(void);
extern void LoadWaitCancel(int);
extern int isInLoadWait(void);
extern float getDemoBarFade(void);
extern void scriptIntrSignal(int);
extern int GetTimeAttackNextPhase(void);
extern int GetReplayNextPhase(void);
extern void time_attack_start(void);
extern void time_attack_end(void);
extern void time_attack_retry(void);
extern float time_attack_get_best_time(void);
extern void time_attack_set_best_time(float);
extern int nico_CheckPlayerThroughObject(char *);
extern float getPlayerGrip(void);
extern float getPlayerMaxGrip(void);
extern float _getPlayerHpRatio(void);
extern float getPlayerMaxHp(void);
extern void setPlayerMaxHp(float);
extern void setPlayerMaxGrip(float);
extern void activeDemoAbort(void);
extern int _gameWorkChk(int);
extern void _gameWorkSet(int, int);
extern void bgmScriptSetStatus(int);
extern void CancelCaptionSubThreadAll(void);
extern void QuitCaptionSubThreadAll(void);
extern void eventBgmAllClose(void);
extern void timeAttackGameOverScriptBegin(void);
extern void ReplayGameOverScriptBegin(void);
extern float timeAttackTimeScriptEnd(void);
extern void isysRequestDeleteObj(int);
extern void SetStageManagerAreaPreload(int);
extern int mcGetGameClearFlag(void);
extern void mcSetGameClearFlag(void);
extern void st_endingflow(int);
extern void StartEndTelop(float);
extern int getGameClearCnt(void);
extern void setGmaeClearCnt(int);
extern void setClearGameHotStartFlag(int);
extern void bootMemoryCardSaveScript(int);
extern int DisplayCaptionTableBlockWithDlLayer(char *, int, int, int, int *);
extern int spriteMenuCheckSelectPushPad(void);
extern void st_jumphokoraflow(int);
extern void st_activedemoflow(int);
extern int _SCRSetupLWS(int, int, void *, void *, void *);
extern void _SCRStartLWS(int, int, int, int);

static void restartFromCheckPoint(int timeAttack, int fade);
static void restartAtActiveBoss(int unused);
static void gameflowIntrThread(void *arg);
static void gameOverThread(int *done);
static void stopBgmAtDemoFinish(void *bgm);

static inline void gfSplFsStart(char *a)
{
    int st;
    scrRun();
    sheetMgrSpecialFsStart(a, 1, &st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        scrRun();
}

static inline void gfSplFsEnd(char *a)
{
    int st;
    scrRun();
    sheetMgrSpecialFsEnd(a, &st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        scrRun();
}

static inline void gfAllReqWait(void)
{
    int st;
    scrRun();
    sheetMgrAllReqWait(&st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        scrRun();
}

#define WAIT(st)                                                                                             \
    while ((unsigned int)((st) - 0xDEAF) >= 2)                                                                \
    scrRun()

#define WAIT_TIME(t)                                                                                         \
    {                                                                                                        \
        float start_ = gcGlobalVar.gameTime;                                                                     \
        while (gcGlobalVar.gameTime - start_ < (t))                                                              \
            scrRun();                                                                                        \
    }

static inline void set_demo_geometry(void *o, float x, float y, float z, float rx, float ry, float rz)
{
    Vec4 pos, q;
    pos.f[0] = -x;
    pos.f[1] = y;
    pos.f[2] = -z;
    pos.f[3] = 1.0f;
    GetQuaternionByDegEulerYXZ(&q, rx, -ry, rz);
    DebugSetObjectGeometry(o, &q, &pos);
}

static inline void setGeom(void *obj, Vec4 *pos, float ry)
{
    Vec4 p;
    Vec4 q;
    float x = pos->f[0];
    float z = pos->f[2];
    float y = pos->f[1];

    p.f[0] = x;
    p.f[1] = y;
    p.f[2] = z;
    p.f[3] = 1.0f;
    GetQuaternionByDegEulerYXZ(&q, 0.0f, ry, 0.0f);
    DebugSetObjectGeometry(obj, &q, &p);
}

static inline void gfChangeHorse(void)
{
    if (checkPointChangeHorse == 1) {
        if (!_omakeSelectFlagChk(8))
            omakeGetAndSelectSet(8);
        else
            omakeGetAndSelectCls(8);
        gStatOmakeSave();
    } else if (checkPointChangeHorse == 2) {
        if (!_omakeSelectFlagChk(9))
            omakeGetAndSelectSet(9);
        else
            omakeGetAndSelectCls(9);
        gStatOmakeSave();
    }
    checkPointChangeHorse = 0;
}

void st_menupause(void)
{
    scrInit(isysGetThisSubThread());
    if (B_00184870 != 0)
        return;
    if (gstatTimeAttackMode == 0) {
        PauseGame(1);
        vschedGameTimeExec = 0;
        execPause();
    } else {
        PauseGame(1);
        vschedGameTimeExec = 0;
        D_0017A08C = 2;
        if (gameflowStartMenuKaisou == 0) {
            timeAttackPauseScriptBegin();
        } else {
            fadeOut(0.4f, 1, 0);
            setLayerFade(0x19);
            ReplayPauseScriptBegin();
        }
    }
    adpcmGamePause(1);
    sndSepPauseAll(1);
    sePlaySystemSound(SeList_pause);
    scrRunM(0x32);
}

static void restartFromCheckPoint(int timeAttack, int fade)
{
    int handle;
    int st;
    int stage;
    int bgm;
    BossStatus *boss;

    bgm = 0;
    PauseGame(1);
    PauseSeamlessStageManager(1);
    PauseCamFinalizer(1);
    SetupStageManager(-1);
    if (fade)
        fadeOut(0.4f, 1, 0);
    stage = gStatCheckPointLoad();
    if (timeAttack && GetTimeAttackTimeLimit() >= 0.0f) {
        TAItem *item;
        _gameFlagSet(bossStatGetDeadBoss()->timeAttackFlag);
        {
            int n = time_attack_get_clear_num();
            item = SH_TimeAttackItemListDEFAULT.items;
            item += n;
        }
        {
            int v = getGameHardMode() ? item->hard : item->normal;
            if (v != 0) {
                if (_omakeGetFlagChk(getGameHardMode() ? item->hard : item->normal) == 0)
                    _gameFlagSet(item->flag[2]);
            }
        }
    }
    gfChangeHorse();
    gStatRestartPlayerChara();
    if (!_gameFlagChk(0x1C))
        gStatReloadHorseChara();
    gStatLoadPlayerAccessories();
    PauseCamFinalizer(0);
    scrRun();
    SetupStageManagerWithVariationId(1, stage);
    PauseSeamlessStageManager(0);
    if (_gameFlagChk(0x1D)) {
        boss = bossStatGetActiveBoss();
        _gameFlagCls(0x1D);
        if (boss) {
            handle = 0;
            bgm = 0;
            if (*(int *)&boss->bgmFlag) {
                unsigned int *h;
                _gameFlagSet(boss->bgmFlag);
                if (handle == 0) {
                    h = &boss->bgm;
                    do {
                        char *res = dldResolve(h);
                        if (res)
                            handle = bgmStandby(res, 0, 0, &handle);
                        scrRun();
                    } while (handle == 0);
                }
                while (!bgmChkStandbyComplete(handle))
                    scrRun();
                setScrDemoMangerFinishCallback(stopBgmAtDemoFinish, handle);
                bgm = handle;
            }
            gameflowBootBossWait = 1;
        }
    }
    scrRun();
    sheetMgrAllReqWait(&st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        scrRun();
    if (bgm)
        bgmPlay(bgm, 100.0f);
}

static void restartAtActiveBoss(int unused)
{
    BossStatus *boss = bossStatGetActiveBoss();
    void *obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    Vec4 center;
    Vec4 pos;
    Vec4 tmp;
    int handle;
    int st;
    int bgm;

    scrInit(isysGetThisSubThread());
    PauseGame(1);
    fadeOut(0.4f, 1, 0);
    setNowLoadingMessageDisplayFlag(1);
    SetupStageManager(-1);
    backStageInit();
    ColCont2_Release(getPlayerColCont2(obj));
    tmp.f[0] = -boss->playerPos[0];
    tmp.f[1] = boss->playerPos[1];
    tmp.f[2] = -boss->playerPos[2];
    tmp.f[3] = 1.0f;
    pos = tmp;
    YattsukeGetSeamlessAreaCenter(&center, boss->area);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&pos);
        EeReg o1 = EE_REG(&center);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o0, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%0)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&pos), "r"(&center) : "memory");
#endif
    setGeom(obj, &pos, -boss->playerYaw);
    backStageGobjSave((int)((ObjLayout *)GetLayoutClass(obj))->releaseArg);
    gStatRestartPlayerChara();
    if (boss != BossStatus_EVIS) {
        gStatReloadHorseChara();
    } else {
        if (SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]))
            gStatUnloadHorseChara();
        _gameFlagSet(0x23A);
    }
    bgm = 0;
    gStatLoadPlayerAccessories();
    bossStatSekibanJumpSetHorsePos(boss);
    reset_game_camera(get_game_camera(get_main_cameraman()));
    scrRun();
    SetupStageManagerWithVariationId(1, boss->variation);
    handle = 0;
    if (*(int *)&boss->bgmFlag) {
        unsigned int *h;
        _gameFlagSet(boss->bgmFlag);
        if (handle == 0) {
            h = &boss->bgm;
            do {
                char *res = dldResolve(h);
                if (res)
                    handle = bgmStandby(res, 0, 0, &handle);
                scrRun();
            } while (handle == 0);
        }
        while (!bgmChkStandbyComplete(handle))
            scrRun();
        setScrDemoMangerFinishCallback(stopBgmAtDemoFinish, handle);
        bgm = handle;
    }
    scrRun();
    sheetMgrAllReqWait(&st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        scrRun();
    bgmPlay(bgm, 100.0f);
    if (gstatTimeAttackMode && !gstatKaisouMode)
        timeAttackTimeScriptBegin(getGameHardMode() ? boss->hardTimeLimit : boss->timeLimit);
    gameflowBootBossWait = 1;
}

static void gameflowIntrThread(void *arg)
{
    void *th = isysGetThisSubThread();

    scrInit(th);
    scriptIntrEntryChildThread(ScrIntrDef_SYSTEM_PAUSE, th, D_0017A098, arg);
    scriptIntrEntryChildThread(ScrIntrDef_SYSTEM_CONTINUE, th, D_0017A0B0, arg);
    scriptIntrEntryChildThread(ScrIntrDef_DEMO_PAUSE, th, D_0017A0C8, arg);
    scriptIntrEntryChildThread(ScrIntrDef_DEMO_CONTINUE, th, D_0017A0E0, arg);
    scriptIntrEntryChildThread(ScrIntrDef_MENU_PAUSE, th, D_0017A0F8, arg);
    scriptIntrEntryChildThread(ScrIntrDef_MENU_CONTINUE, th, D_0017A110, arg);
    scriptIntrEntryChildThread(ScrIntrDef_GAME_ENDING, th, D_0017A128, arg);
    scriptIntrEntryChildThread(ScrIntrDef_JUMP_HOKORA, th, D_0017A140, arg);
    scriptIntrEntryChildThread(ScrIntrDef_JUMP_SEKIBAN, th, D_0017A158, arg);
    scriptIntrEntryChildThread(ScrIntrDef_START_ACTIVE_DEMO, th, D_0017A170, arg);
    scriptIntrEntryChildThread(ScrIntrDef_DEBUG_CHECKPOINT_LOAD, th, D_0017A188, arg);
    scriptIntrEntryChildThread(ScrIntrDef_GAME_CANCEL, th, D_0017A1A0, arg);
    scriptIntrEntryChildThread(ScrIntrDef_TIMEATTACK_MENU_START, th, D_0017A1B8, arg);
    scriptIntrEntryChildThread(ScrIntrDef_TIMEATTACK_RETRY, th, D_0017A1D0, arg);
    for (;;) {
        fadeTickProc();
        setPlayerStatusSwitch(D_0017A07C == 0);
        if (D_0017A05C == 0) {
            if (D_0017A060 != 0)
                playHpAlert();
        } else if (D_0017A060 == 0) {
            seStop(D_0017A05C);
            D_0017A05C = 0;
        }
        if (D_0017A064 == 0) {
            if (D_0017A06C != 0)
                playGripAlert();
        } else if (D_0017A06C == 0) {
            seStop(D_0017A064);
            if (D_0017A068 != 0)
                seStop(D_0017A068);
            D_0017A064 = 0;
            D_0017A068 = 0;
        }
        updateUnderWaterSound();
        scrRun();
    }
}

void st_gameflow(void)
{
    union {
        unsigned char flags[16];
        Segs segs;
    } u;
    int bootDone;
    int playerChara;
    int opResult;
    int gameOver;
    int stEnd;
    int stSeg;
    int captionDone;
    int loaded;
    int loadChara;
    int rootStarted;
    int noFade;
    void *mcBoot;
    void *thread;
    int skipBoot;
    int saved;
    int taSaved;
    int pause;
    float taTime;
    int bgm;
    int phase;
    float grip;

    bootDone = 0;
    thread = isysGetThisSubThread();
    scrInit(thread);
    controllerAlertDisable(1);
    _gcCreateChildScriptObj(gameflowIntrThread, 0, rootPtn, 0x2000, 0, 4, RO_0017CB30, thread);
    _gcCreateChildScriptObj(st_boss_status, 0, rootPtn, 0x2000, 0, 4, RO_0017CB30, thread);
    rootStarted = 0;
    loadChara = 1;
    taTime = 0.0f;
    noFade = 0;
    gfSplFsStart(RO_0017CB40);
    gStatInit();
    languageMenuLoad();
    set_nowloadingflag(0);
    bootChooseLangScript();
    while (!menuSelected())
        scrRun();
    languageMenuUnload();
    set_nowloadingflag(1);
    mcBoot = gcCreateScriptObj(st_mcBootChk, &bootDone, rootPtn, 0x1000, 0, 4, RO_0017CB20);
    loaded = commonDataLoad(&playerChara);
    while (!gcCheckStageLoadFinish())
        scrRun();
    gfSplFsEnd(RO_0017CB40);
    gcCreateScriptObj(arrowManagerInit, 0, rootPtn, 0x3000, 0, 5, RO_0017CB48);
    createPauseMenuMap();
    controllerAlertDisable(0);

outer:
    controllerAlertDisable(1);
    saved = 0;
    SCRDeleteAllActiveScriptAnimationObj();
    free_all_emitter_and_particle_particle_manager();
    setHorseAIStopFlag(1);
    FlushStageManager(0);
    setSmallManagerSystemLock(1);
    D_0017A054++;
    if (mcBoot == 0)
        bootDone = 1;
    mcBoot = 0;
    {
        int v = D_0017A07C + 1;
        if (v < 0)
            v = 0;
        D_0017A07C = v;
    }
    PauseGame(1);
    if (loaded) {
        skipBoot = 0;
        if (*getDemoEnableFlag() == 0)
            skipBoot = D_0017A054 < 2;
        if (D_0017A054 == 1) {
            gfSplFsStart(RO_0017CB58);
            {
                BootWork *bw = &B_00184878;
                stagemanager_loadstagecore(rootPtn, 0x8F, -1, 0);
                bw->done = 0;
                bw->a = -1;
                bw->run = 1;
                bw->b = 0;
                bw->end = 0;
                gcCreateScriptObj(bootCheckThread, bw, rootPtn, 0x1000, 0, 4, RO_0017CB20);
            }
            gfSplFsEnd(RO_0017CB58);
            while (!B_00184878.done)
                scrRun();
        } else {
            scrRun();
            bootmccheckscriptNoBoot();
        }
        while (!bootDone)
            scrRun();
        if (!skipBoot)
            gStatInit();
        if (loadChara) {
            int chara = playerChara;
            if (chara < 0)
                chara = 0x2D;
            gfSplFsStart(RO_0017CB60);
            gStatLoadPlayerChara(chara);
            gStatLoadHorseChara(chara);
            gfSplFsEnd(RO_0017CB60);
            loadChara = 0;
        }
        if (!rootStarted) {
            isysAddGroupWithLinkParam(gcCreateScriptObj(rootscripttest, 0, rootPtn, 0x2000, 0, 2, RO_0017CB70),
                                      &gcGlobalVar.grp280, 0, 0);
            rootStarted = 1;
        }
        adpcmGamePause(0);
        sndSepPauseAll(0);
        if (skipBoot) {
            SetCamFinalizerReady(1);
            while (!gcCheckStageLoadFinish())
                scrRun();
            B_00184878.run = 0;
            while (!B_00184878.end)
                scrRun();
            stagemanager_unloadstagecore(0x8F);
        } else {
            bossStatInitCloudLayout();
            st_opflow((void (*)(void *))openingWaitStageLoad, &opResult);
            if (opResult) {
                restartFromCheckPoint(0, 0);
                saved = 1;
            } else {
                noFade = 1;
            }
        }
        if (!bossStatGetActiveBoss())
            bossStatSetActiveBoss(bossStatSrhSheetAliveBoss());
    } else {
        skipBoot = 1;
        scrRun();
        bootmccheckscriptNoBoot();
    }
    if (skipBoot) {
        gfAllReqWait();
        checkReadyPlayerCollision();
        reset_game_camera(get_game_camera(get_main_cameraman()));
    }
    initPauseMenuMap();
    if (loaded && !saved)
        gStatCheckPointSave();
    {
        int v = D_0017A07C - 1;
        if (v < 0)
            v = 0;
        D_0017A07C = v;
    }
    controllerAlertDisable(0);

resume:
    free_all_emitter_and_particle_particle_manager();
    setEventScriptEnable(1);
    setHorseAIStopFlag(0);
    setSmallManagerSystemLock(0);
    gameModeSet(1);
    ReleaseGame(1);
    if (_omakeSelectFlagChk(0x19)) {
        D_0017A078 = 1;
        begin_check_and_boot_boss_subjective_camera_lws_animation();
    } else {
        end_check_and_boot_boss_subjective_camera_lws_animation();
        D_0017A078 = 0;
    }
    allArrowRelease();
    setNowLoadingMessageDisplayFlag(0);
    if (!_gameFlagChk(0x1B)) {
        if (_gameFlagChk(0x1A)) {
            _gameFlagCls(0x1A);
            CharaCtrlSetOutsideScriptCtrlStatus(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]),
                                                ScriptCtrlDef_SCRPlayerSleepStart->status);
            scrRun();
            reset_game_camera(get_game_camera(get_main_cameraman()));
            fadeIn(3.0f, 0, 0);
            WAIT_TIME(0.5f)
            CharaCtrlSetOutsideScriptCtrlStatus(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]),
                                                ScriptCtrlDef_SCRPlayerSleepEnd->status);
        } else {
            if (!noFade) {
                WAIT_TIME(0.1f)
                reset_game_camera(get_game_camera(get_main_cameraman()));
                WAIT_TIME(0.1f)
            }
            while (gameflowBootBossWait)
                scrRun();
            gfAllReqWait();
            fadeIn(1.0f, 1, 0);
        }
    }
    PlayerSprStatusBegin();
    pause = 0;
    vschedGameTimeExec = 1;
    noFade = 0;
    if (!_gameFlagChk(0x1B)) {
        B_00184870 = 0;
    } else {
        bossStatSetDeadBoss(bossStatGetActiveBoss() - 1);
        B_00184870 = 5;
    }
    bossStatInitCloudLayout();
    LoadWaitCancel(2);
    while (isInLoadWait())
        scrRun();
    scrRunM(3);
    gameModeCls(1);
    while (B_00184870 == 0) {
        int menu;
        if (D_0017A078) {
            BossStatus *boss = bossStatGetActiveBoss();
            if (boss && !D_0017A074 && _gameFlagChk(boss->bootFlag))
                check_and_boot_boss_subjective_camera_lws_animation(50.0f, 60.0f);
            else
                end_check_and_boot_boss_subjective_camera_lws_animation();
        }
        if (D_0017A08C != 1) {
            menu = 0;
            if ((padManagerData[0] & 0x800) && getDemoBarFade() == 1.0f && !D_0017A084 && !(__gameMode & 1) &&
                playerEnableDeath) {
                if (!pause) {
                    if (padManagerData[2] & 0x800)
                        pause = 1;
                } else
                    menu = 1;
            } else {
                pause = 0;
            }
            if (menu) {
                pause = 0;
                if (!gcGlobalVar.pause) {
                    PauseGame(1);
                    scriptIntrSignal(ScrIntrDef_MENU_PAUSE);
                }
            }
        } else {
            if (!gameflowStartMenuKaisou)
                phase = GetTimeAttackNextPhase();
            else
                phase = GetReplayNextPhase();
            switch (phase) {
            case 1:
                CharaCtrlSetOutsideScriptCtrlStatus(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]),
                                                    ScriptCtrlDef_SCRPlayerPrayEnd->status);
                time_attack_start();
                break;
            case 4:
                CharaCtrlSetOutsideScriptCtrlStatus(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]),
                                                    ScriptCtrlDef_SCRPlayerPrayEnd->status);
                break;
            }
            if (phase) {
                gameModeCls(1);
                D_0017A08C = 0;
                adpcmGamePause(0);
                sndSepPauseAll(0);
            }
        }
        if (gstatTimeAttackMode == 2) {
            char *r;
            if (bossStatBootChk() < 0)
                B_00184870 = 2;
            r = dldResolve(&bossStatGetActiveBoss()->leaveArea);
            if (r && nico_CheckPlayerThroughObject(r))
                B_00184870 = 2;
        }
        if (!gcGlobalVar.pause && !(phase = gameflowAlertDisable)) {
            menu = 1;
            grip = getPlayerGrip();
            D_0017A060 = _getPlayerHpRatio() < 0.2 ? menu : phase;
            D_0017A06C = grip / getPlayerMaxGrip() < 0.2 ? menu : phase;
            if (grip > 0.0f) {
                D_0017A1E8 = 0;
            } else if (!D_0017A1E8) {
                D_0017A1E8 = menu;
                SetGeometryPointerNodePosState(B_00184830, SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]), 0,
                                               IdentityQuaternion, ZeroPoint);
                sePlay3D(SeList_grip_release, B_00184830, 0, 0);
            }
        } else {
            D_0017A06C = 0;
            D_0017A060 = 0;
        }
        scrRun();
    }
    PlayerSprStatusEnd();
    if (B_00184870 != 7)
        activeDemoAbort();
    setEventScriptEnable(0);
    taSaved = 0;
    setSmallManagerSystemLock(1);
    D_0017A06C = 0;
    D_0017A060 = 0;

sw:
    switch (B_00184870) {
    case 1:
    case 2:
        gameOver = 0;
        {
        float limit = 5.0f;
        _gameWorkSet(0xD, _gameWorkChk(0xD) + 1);
        bgmScriptSetStatus(1);
        {
            float start = gcGlobalVar.gameTime;
            while (!(bgm = bgmStandby((void *)AdpcmSeq_game_over, 0, 0, 0)))
                scrRun();
            while (gcGlobalVar.gameTime - start < limit)
                scrRun();
        }
        }
        while (getDemoBarFade() != 1.0f)
            scrRun();
        bgmPlay(bgm, 100.0f);
        PauseGame(1);
        CancelCaptionSubThreadAll();
        eventBgmAllClose();
        adpcmGamePause(1);
        sndSepPauseAll(1);
        if (!gstatTimeAttackMode) {
            gcCreateScriptObj((void *)gameOverThread, &gameOver, rootPtn, 0x1000, 0, 4, RO_0017CB80);
            while (!gameOver)
                scrRun();
        } else {
            if (!gameflowStartMenuKaisou)
                timeAttackGameOverScriptBegin();
            else
                ReplayGameOverScriptBegin();
            scrRun();
            {
                int r;
                if (!gameflowStartMenuKaisou) {
                    while (!(r = GetTimeAttackNextPhase()))
                        scrRun();
                } else {
                    while (!(r = GetReplayNextPhase()))
                        scrRun();
                }
                if (r == 1) B_00184874 = 0; else B_00184874 = 1;
            }
        }
        bgmStop((void *)bgm, 0, 5.0f);
        if (gstatTimeAttackMode) {
            if (B_00184874 == 1) {
            ta_end:
                time_attack_end();
                B_00184874 = 0;
                if (D_0017A050) {
                    isysRequestDeleteObj(D_0017A050);
                    D_0017A050 = 0;
                }
            } else if (B_00184874 == 0) {
            case 9:
                B_00184874 = 10;
            }
            taTime = timeAttackTimeScriptEnd();
        }
        switch (B_00184874) {
        case 0:
            fadeOut(1.0f, 1, 0);
            setNowLoadingMessageDisplayFlag(1);
            restartFromCheckPoint(taSaved, 1);
            if (taSaved) {
                float best = time_attack_get_best_time();
                if (taTime > 0.0f && (best == 0.0f || taTime < best))
                    time_attack_set_best_time(taTime);
            }
            bgmScriptSetStatus(0);
            CancelCaptionSubThreadAll();
            adpcmGamePause(0);
            sndSepPauseAll(0);
            goto resume;
        case 1:
            setNowLoadingMessageDisplayFlag(1);
            SetStageManagerAreaPreload(0);
            gfAllReqWait();
            CancelCaptionSubThreadAll();
            bgmScriptSetStatus(0);
            {
                if (!SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]))
                    gStatLoadHorseChara(-1);
            }
            gStatInit();
            gStatLoadPlayerAccessories();
            goto outer;
        case 10:
            fadeOut(1.0f, 1, 0);
            setNowLoadingMessageDisplayFlag(1);
            bgmScriptSetStatus(0);
            adpcmGamePause(0);
            sndSepPauseAll(0);
            time_attack_retry();
            goto retry;
        }
        goto fail;
    case 3:
        if (gstatTimeAttackMode)
            goto ta_end;
        fadeOut(1.0f, 1, 0);
        setNowLoadingMessageDisplayFlag(1);
        SetStageManagerAreaPreload(0);
        gfAllReqWait();
        CancelCaptionSubThreadAll();
    reload:
        {
            if (!SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]))
                gStatLoadHorseChara(-1);
        }
        gStatInit();
        gStatLoadPlayerAccessories();
        goto outer;
    case 4: {
        int cleared;
        int cnt;
        float maxHp, maxGrip;
        int i, j;
        cleared = mcGetGameClearFlag();
        PauseGame(1);
        fadeOut(2.0f, 1, 0);
        setNowLoadingMessageDisplayFlag(1);
        gStatUnloadPlayerChara();
        gStatUnloadHorseChara();
        setEventScriptEnable(1);
        st_endingflow(0);
        setEventScriptEnable(0);
        {
            char *sh = SH_StageDataDEFAULT;
            sheetMgrLoadSegmentIndex(sh, 0xA, &stEnd);
            WAIT(stEnd);
            loadChara = 0;
            StartEndTelop(0.0f);
            sheetMgrUnloadSegmentIndex(sh, 0xA, 0);
        }
        gStatLoadPlayerChara(0x2D);
        gStatLoadHorseChara(0x2D);
        cnt = getGameClearCnt();
        maxHp = getPlayerMaxHp();
        maxGrip = getPlayerMaxGrip();
        {
            for (j = 0, i = 0xD9; i < 0xE9; j++)
                u.flags[j] = _gameFlagChk(i++);
            gStatInitNotOmakeInit();
            setPlayerMaxHp(maxHp);
            setPlayerMaxGrip(maxGrip);
            for (j = 0, i = 0xD9; i < 0xE9; i++, j++)
                if (u.flags[j])
                    _gameFlagSet(i);
        }
        setGmaeClearCnt(cnt + 1);
        setClearGameHotStartFlag(1);
        bootMemoryCardSaveScript(SavePoint_SAVE_F4);
        mcSetGameClearFlag();
        if (!cleared) {
            int k;
            char *sh;
            u.segs = (Segs){{0xA1, 0xA2, 0}};
            sh = SH_StageDataDEFAULT;
            for (k = 0; u.segs.v[k]; k++) {
                int seg = u.segs.v[k];
                fadeOut(3.0f, 1, 0);
                sheetMgrLoadSegmentIndex(sh, seg, &stSeg);
                WAIT(stSeg);
                DisplayCaptionTableBlockWithDlLayer(((DldModule *)sh)->data + seg * 5 * 4 + 4, 0, 0, 0x1C,
                                                    &captionDone);
                while (!captionDone) {
                    if (spriteMenuCheckSelectPushPad() == 1)
                        QuitCaptionSubThreadAll();
                    scrRun();
                }
                sheetMgrUnloadSegmentIndex(sh, seg, 0);
            }
        }
        gStatInit();
        goto outer;
    }
    case 5:
        _gameWorkSet(0xD, 0);
        if (gstatTimeAttackMode) {
            if (!gstatKaisouMode)
                taSaved = 1;
            goto ta_end;
        }
        noFade = 1;
        st_jumphokoraflow(0);
        goto resume;
    case 6:
    retry:
        restartAtActiveBoss(0);
        CancelCaptionSubThreadAll();
        if (gstatKaisouMode && !D_0017A050) {
            D_0017A050 = _SCRSetupLWS(ScriptAnimationObjDef_FILM_NOISE_TIMEATTACK, 0, ZeroPoint, IdentityQuaternion,
                                      thread);
            _SCRStartLWS(D_0017A050, -1, 5, 0);
        }
        goto resume;
    case 7:
        st_activedemoflow(0);
        if (B_00184870 == 1)
            goto sw;
        noFade = 1;
        goto resume;
    case 8:
        restartFromCheckPoint(0, 1);
        goto resume;
    }
fail:
#ifdef TARGET_PC
    {
        __builtin_trap();
    }
#else
    __asm__ __volatile__("break 0");
#endif
    for (;;)
        scrRun();
}

void gameflowBossEyeCameraDisable(int on)
{
    volatile int *p = (volatile int *)&D_0017A074;
    if (on == 1)
        *p += 1;
    else
        *p -= 1;
    if (D_0017A074 < 0)
        D_0017A074 = 0;
}

int gameflowMpegCancelChk(void)
{
    return (padManagerData[2] >> 11) & 1;
}

void gameflowSheetMgrAllReqWait(void)
{
    int st;
    scrRun();
    sheetMgrAllReqWait(&st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        scrRun();
}

void gameflowSheetMgrSplFsStart(char *a)
{
    int st;
    scrRun();
    sheetMgrSpecialFsStart(a, 1, &st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        scrRun();
}

void gameflowSheetMgrSplFsEnd(char *a)
{
    int st;
    scrRun();
    sheetMgrSpecialFsEnd(a, &st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        scrRun();
}

void gameflowSelectGameoverMenu(int arg0)
{
    B_00184874 = arg0;
}

void gameflowChangeHorse(void)
{
    if (checkPointChangeHorse == 1) {
        if (!_omakeSelectFlagChk(8))
            omakeGetAndSelectSet(8);
        else
            omakeGetAndSelectCls(8);
        gStatOmakeSave();
    } else if (checkPointChangeHorse == 2) {
        if (!_omakeSelectFlagChk(9))
            omakeGetAndSelectSet(9);
        else
            omakeGetAndSelectCls(9);
        gStatOmakeSave();
    }
    checkPointChangeHorse = 0;
}

void gameflowSetPos(void *o, float x, float y, float z, float rx, float ry, float rz)
{
    Vec4 pos, q;
    pos.f[0] = -x;
    pos.f[1] = y;
    pos.f[2] = -z;
    pos.f[3] = 1.0f;
    GetQuaternionByDegEulerYXZ(&q, rx, -ry, rz);
    DebugSetObjectGeometry(o, &q, &pos);
}

void gameflowJumpOp2DemoSkip(void)
{
    void *player = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    void *horse = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]);
    set_demo_geometry(player, 300.0f, 11.0f, 278.0f, 0.0f, 0.0f, 0.0f);
    if (horse != 0)
        set_demo_geometry(horse, 292.0f, 10.0f, 290.0f, 0.0f, 0.0f, 0.0f);
}

void gameflowSetPauseEnable(int enable)
{
    int *count = &D_0017A084;
    int v;

    if (enable == 0) {
        v = *count + 1;
    } else {
        v = *count - 1;
    }
    *count = v;
}

void gameflowSetCaptionPause(int on)
{
    int *p = &D_0017A088;
    int n = *p;
    int m = on == 1 ? n + 1 : n - 1;
    *p = m;
    if (n > 0 && m == 0)
        SetCaptionPauseFlag(0);
    else if (n == 0 && D_0017A088 > 0)
        SetCaptionPauseFlag(1);
}

void gameflowGameOver(void)
{
    B_00184870 = 1;
}

int gameflowGetJumpSekiban(void)
{
    return D_0017A080;
}

void gameflowSetJumpSekiban(int arg0)
{
    D_0017A080 = arg0;
}

static void func_000186A8(void)
{
    scrInit(isysGetThisSubThread());
    PauseGame(1);
}

static void T_000186D0(void)
{
    scrInit(isysGetThisSubThread());
    ReleaseGame(1);
}

static void T_000186F8(void)
{
    scrInit(isysGetThisSubThread());
    PauseGame(1);
}

static void T_00018720(void)
{
    scrInit(isysGetThisSubThread());
    ReleaseGame(1);
}

static void T_00018748(void)
{
    scrInit(isysGetThisSubThread());
    gameModeSet(1);
    D_0017A08C = 1;
    adpcmGamePause(1);
    sndSepPauseAll(1);
    sePlaySystemSound(SeList_pause);
    if (gameflowStartMenuKaisou == 0)
        timeAttackInScriptBegin();
    else
        ReplayInScriptBegin();
}

static void T_000187B0(void)
{
    scrInit(isysGetThisSubThread());
    adpcmGamePause(0);
    sndSepPauseAll(0);
    D_0017A08C = 0;
    B_00184870 = 9;
}

static void func_000187F8(void)
{
    scrInit(isysGetThisSubThread());
    ReleaseGame(1);
    vschedGameTimeExec = 1;
    adpcmGamePause(0);
    sndSepPauseAll(0);
    D_0017A08C = 0;
    if (_omakeSelectFlagChk(25)) {
        D_0017A078 = 1;
        begin_check_and_boot_boss_subjective_camera_lws_animation();
    } else {
        end_check_and_boot_boss_subjective_camera_lws_animation();
        D_0017A078 = 0;
    }
    if (gameflowStartMenuKaisou != 0)
        fadeIn(0.4f, 0, 0);
}

static void gameOverThread(int *done)
{
    int thread = (int)isysGetThisSubThread();
    scrInit((void *)thread);
    _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_GAME_OVER_LAYOUT,
        thread, 0, (int)done, 0, (int)&D_0017A090);
    while (*done == 0)
        scrRun();
}
static void func_00018930(void)
{
    B_00184870 = 4;
}
static void func_00018940(void)
{
    B_00184870 = 5;
}
static void func_00018950(void)
{
    B_00184870 = 6;
}
static void func_00018960(void)
{
    B_00184870 = 7;
}

static void func_00018970(void)
{
    scrInit(isysGetThisSubThread());
    D_0017A08C = 0;
    B_00184870 = 3;
}

static void stopBgmAtDemoFinish(void *bgm)
{
    bgmStop(bgm, 0, 1.5f);
}

void gameflowJumpOp2DemoNoSkip(void)
{
    void *object = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]);
    set_demo_geometry(object, 292.0f, 10.0f, 290.0f, 0.0f, 0.0f, 0.0f);
}

static void func_00018A48(void)
{
    B_00184870 = 8;
}

static void updateUnderWaterSound(void)
{
    int underwater = *(int *)getFogUnderWater();
    if (D_0017A1E4 == 0) {
        if (underwater && (void *)SeList_in_water_muddy1 != DldSysUndefSymbol)
            D_0017A1E4 = sePlay(SeList_in_water_muddy1);
    } else if (!underwater) {
        seStop((int)D_0017A1E4);
        D_0017A1E4 = 0;
    }
    if (underwater)
        soundSetRevMode(0, 2);
    else
        soundSetRevMode(1, 2);
}

static void playHpAlert(void)
{
    D_0017A05C = sePlaySystemSound(SeList_hp_alert);
}

static void playGripAlert(void)
{
    D_0017A064 = sePlaySystemSound(SeList_grip_alert);
    SetGeometryPointerNodePosState(B_001847F0, (int)SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]),
        0, IdentityQuaternion, ZeroPoint);
    D_0017A068 = sePlay3D(SeList_grip_alert_vo, B_001847F0, 0, 0);
}

static void bootCheckThread(int *state)
{
    set_nowloadingflag(0);
    bootmccheckscript((int)state, (int)(state + 1));
    while (state[0] == 0)
        scrRun();
    if (_optionWorkChk(6)) {
        bootprogressivecheck((int)(state + 2));
        while (state[2] == 0)
            scrRun();
    }
    scrRunM(30);
    bootscelogoscript((int)(state + 4), (int)(state + 3));
    while (state[3] == 0)
        scrRun();
}

static void openingWaitStageLoad(void)
{
    while (!gcCheckStageLoadFinish())
        scrRun();
    B_00184878.run = 0;
    while (!B_00184878.end)
        scrRun();
    stagemanager_unloadstagecore(0x8f);
}
