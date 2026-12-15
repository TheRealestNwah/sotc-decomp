/* Parked: 2 of 1516 words differ, same length. The game's top-level flow script (boot,
 * language select, memory card check, the in-game loop and the game over / ending / time
 * attack transitions). The file's gameflowSheetMgr* helpers are inlined here (static inline
 * gfSplFsStart/gfSplFsEnd/gfAllReqWait), which keeps each address in a saved register across
 * scrRun; rootStarted = 1 after the gcCreateScriptObj call sets the reload-register rotation
 * for the rest of the function; case 1 repeats the reload tail so cross-jumping leaves the
 * Original's lui in both predecessors. Remaining (0x730-0x73C): `if (loaded && !saved)` is
 * predicted taken (REG_BR_PROB 6001), so reorg emits bnel with the a0 move in the jal slot;
 * the Original has bnez with the move in the branch slot and a nop after the jal. */
#ifdef NONMATCHING
typedef struct {
    char pad0[0x178];
    float time;
    char pad17C[0x1AC - 0x17C];
    int menuOpen;
    char pad1B0[0x280 - 0x1B0];
    char group[0x2B0 - 0x280];
    char objList[4];
    char horseList[4];
} GcGlobal;

typedef struct {
    int pad0;
    int status;
} ScriptCtrlDef;

typedef struct {
    int done;
    int a;
    int b;
    int run;
    int end;
} BootWork;

extern GcGlobal gcGlobalVar;
extern char rootPtn[];
extern char ZeroPoint[];
extern char IdentityQuaternion[];
extern char SH_StageDataDEFAULT[];
extern int padManagerData[];
extern int __gameMode;
extern int playerEnableDeath;
extern int gameflowBootBossWait;
extern int gameflowStartMenuKaisou;
extern int gameflowAlertDisable;
extern int gstatTimeAttackMode;
extern int gstatKaisouMode;
extern int vschedGameTimeExec;
extern void *DldSysUndefSymbol;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerSleepStart;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerSleepEnd;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerPrayEnd;
extern int ScrIntrDef_MENU_PAUSE;
extern int SeList_grip_release;
extern int AdpcmSeq_game_over;
extern int SavePoint_SAVE_F4;
extern int ScriptAnimationObjDef_FILM_NOISE_TIMEATTACK;

extern int D_0017A050;
extern int D_0017A054;
extern int D_0017A060;
extern int D_0017A06C;
extern int D_0017A074;
extern int D_0017A078;
extern int D_0017A07C;
extern int D_0017A084;
extern int D_0017A08C;
extern int D_0017A1E8;
extern char B_00184830[];
extern int B_00184870;
extern int B_00184874;
extern BootWork B_00184878;
extern char RO_0017CB20[];
extern char RO_0017CB30[];
extern char RO_0017CB40[];
extern char RO_0017CB48[];
extern char RO_0017CB58[];
extern char RO_0017CB60[];
extern char RO_0017CB70[];
extern char RO_0017CB80[];

extern void func_000167B8(void *);
extern void st_boss_status(void *);
extern void st_mcBootChk(void *);
extern void arrowManagerInit(void *);
extern void func_00018BC0(void *);
extern void rootscripttest(void *);
extern void func_000188B0(void *);
extern void func_00018C98(void *);

extern void *isysGetThisSubThread(void);
extern void scrInit(void *);
extern void scrRun(void);
extern void scrRunM(int);
extern void controllerAlertDisable(int);
extern void *_gcCreateChildScriptObj(void *, void *, void *, int, int, int, char *, void *);
extern void *gcCreateScriptObj(void *, void *, void *, int, int, int, char *);
extern void sheetMgrSpecialFsStart(char *, int, int *);
extern void sheetMgrSpecialFsEnd(char *, int *);
extern void sheetMgrAllReqWait(int *);
extern void sheetMgrLoadSegmentIndex(char *, int, int *);
extern void sheetMgrUnloadSegmentIndex(char *, int, int);
extern void gStatInit(void);
extern void gStatInitNotOmakeInit(void);
extern void languageMenuLoad(void);
extern void languageMenuUnload(void);
extern void set_nowloadingflag(int);
extern void bootChooseLangScript(void);
extern int menuSelected(void);
extern int commonDataLoad(int *);
extern int gcCheckStageLoadFinish(void);
extern void createPauseMenuMap(void);
extern void initPauseMenuMap(void);
extern void SCRDeleteAllActiveScriptAnimationObj(void);
extern void free_all_emitter_and_particle_particle_manager(void);
extern void setHorseAIStopFlag(int);
extern void FlushStageManager(int);
extern void setSmallManagerSystemLock(int);
extern void PauseGame(int);
extern void ReleaseGame(int);
extern int *getDemoEnableFlag(void);
extern void stagemanager_loadstagecore(void *, int, int, int);
extern void stagemanager_unloadstagecore(int);
extern void bootmccheckscriptNoBoot(void);
extern void gStatLoadPlayerChara(int);
extern void gStatLoadHorseChara(int);
extern void gStatUnloadPlayerChara(void);
extern void gStatUnloadHorseChara(void);
extern void gStatLoadPlayerAccessories(void);
extern void gStatCheckPointSave(int);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void adpcmGamePause(int);
extern void sndSepPauseAll(int);
extern void SetCamFinalizerReady(int);
extern void bossStatInitCloudLayout(void);
extern void st_opflow(void *, int *);
extern void func_000160E0(int, int);
extern void func_00016450(int);
extern char *bossStatGetActiveBoss(void);
extern char *bossStatSrhSheetAliveBoss(void);
extern void bossStatSetActiveBoss(char *);
extern void bossStatSetDeadBoss(int);
extern int bossStatBootChk(void);
extern void checkReadyPlayerCollision(void);
extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern void reset_game_camera(void *);
extern void setEventScriptEnable(int);
extern void gameModeSet(int);
extern void gameModeCls(int);
extern int _omakeSelectFlagChk(int);
extern int begin_check_and_boot_boss_subjective_camera_lws_animation(void);
extern void end_check_and_boot_boss_subjective_camera_lws_animation(void);
extern void check_and_boot_boss_subjective_camera_lws_animation(float, float);
extern void allArrowRelease(void);
extern void setNowLoadingMessageDisplayFlag(int);
extern int _gameFlagChk(int);
extern void _gameFlagCls(int);
extern void _gameFlagSet(int);
extern void *SCRGetFirstObj(void *);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void fadeIn(float, int, int);
extern void fadeOut(float, int, int);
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
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern void sePlay3D(int, void *, int, int);
extern void activeDemoAbort(void);
extern int _gameWorkChk(int);
extern void _gameWorkSet(int, int);
extern void bgmScriptSetStatus(int);
extern int bgmStandby(int, int, int, int);
extern void bgmPlay(int, float);
extern void bgmStop(int, int, float);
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

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        return *(char **)(module + 0x10) + index * *(int *)(*(char **)(module + 8) + 0xC);
    }
    return 0;
}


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
        float start_ = gcGlobalVar.time;                                                                     \
        while (gcGlobalVar.time - start_ < (t))                                                              \
            scrRun();                                                                                        \
    }

/* The game's top-level flow script: boot, language select, memory card check, then the in-game loop and the
   game over / ending / time attack transitions that follow it. */
typedef struct {
    int v[3];
} Segs;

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
    _gcCreateChildScriptObj(func_000167B8, 0, rootPtn, 0x2000, 0, 4, RO_0017CB30, thread);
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
                gcCreateScriptObj(func_00018BC0, bw, rootPtn, 0x1000, 0, 4, RO_0017CB20);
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
                                      gcGlobalVar.group, 0, 0);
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
            st_opflow(func_00018C98, &opResult);
            if (opResult) {
                func_000160E0(0, 0);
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
        gStatCheckPointSave(0);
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
            CharaCtrlSetOutsideScriptCtrlStatus(SCRGetFirstObj(gcGlobalVar.objList),
                                                ScriptCtrlDef_SCRPlayerSleepStart->status);
            scrRun();
            reset_game_camera(get_game_camera(get_main_cameraman()));
            fadeIn(3.0f, 0, 0);
            WAIT_TIME(0.5f)
            CharaCtrlSetOutsideScriptCtrlStatus(SCRGetFirstObj(gcGlobalVar.objList),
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
        bossStatSetDeadBoss((int)bossStatGetActiveBoss() - 0xEC);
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
            char *boss = bossStatGetActiveBoss();
            if (boss && !D_0017A074 && _gameFlagChk(*(int *)(boss + 0x1C)))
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
                if (!gcGlobalVar.menuOpen) {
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
                CharaCtrlSetOutsideScriptCtrlStatus(SCRGetFirstObj(gcGlobalVar.objList),
                                                    ScriptCtrlDef_SCRPlayerPrayEnd->status);
                time_attack_start();
                break;
            case 4:
                CharaCtrlSetOutsideScriptCtrlStatus(SCRGetFirstObj(gcGlobalVar.objList),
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
            r = resourceData((unsigned int *)(bossStatGetActiveBoss() + 0xD0));
            if (r && nico_CheckPlayerThroughObject(r))
                B_00184870 = 2;
        }
        if (!gcGlobalVar.menuOpen && !(phase = gameflowAlertDisable)) {
            menu = 1;
            grip = getPlayerGrip();
            D_0017A060 = _getPlayerHpRatio() < 0.2 ? menu : phase;
            D_0017A06C = grip / getPlayerMaxGrip() < 0.2 ? menu : phase;
            if (grip > 0.0f) {
                D_0017A1E8 = 0;
            } else if (!D_0017A1E8) {
                D_0017A1E8 = menu;
                SetGeometryPointerNodePosState(B_00184830, SCRGetFirstObj(gcGlobalVar.objList), 0,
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
            float start = gcGlobalVar.time;
            while (!(bgm = bgmStandby(AdpcmSeq_game_over, 0, 0, 0)))
                scrRun();
            while (gcGlobalVar.time - start < limit)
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
            gcCreateScriptObj(func_000188B0, &gameOver, rootPtn, 0x1000, 0, 4, RO_0017CB80);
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
        bgmStop(bgm, 0, 5.0f);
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
            func_000160E0(taSaved, 1);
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
                if (!SCRGetFirstObj(gcGlobalVar.horseList))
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
            if (!SCRGetFirstObj(gcGlobalVar.horseList))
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
                DisplayCaptionTableBlockWithDlLayer(*(char **)(sh + 0x10) + seg * 5 * 4 + 4, 0, 0, 0x1C, &captionDone);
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
        func_00016450(0);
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
        func_000160E0(0, 1);
        goto resume;
    }
fail:
    __asm__ __volatile__("break 0");
    for (;;)
        scrRun();
}
#endif
