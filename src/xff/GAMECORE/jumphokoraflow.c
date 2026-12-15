/* Hokora jump flow Source group: parseHydeObject, the stage-core load/unload helper
 * func_0001A418 and st_jumphokoraflow. */
extern char gcGlobalVar[];
extern int jumphokoraFlag[2];
/* parseHydeObject sets the hide flags of layout object id (and, recursively, its linked
 * children) when it is in the handle table tbl. -fno-strict-aliasing: the Original reloads
 * the layout's 0x144 word after the hide-flag bit-field store. findHyde reuses one variable
 * for the loaded id and the result so if-conversion can't hoist the = 1 above the compare;
 * the empty asm in the mask 7 cloth block keeps the two calls from cross-jumping early. */
extern int *DldSysUndefSymbol;
extern char *GetLayoutClass(int);
extern void *GetTwoWayLinkNext(void *);
extern int GetTwoWayLinkData(void *);
extern void SetClothAccessSwitch_SystemSetting(int, int);

typedef struct {
    unsigned long pad : 4;
    unsigned long b4 : 1;
    unsigned long b5 : 1;
    unsigned long b6 : 1;
    unsigned long b7 : 1;
} HydeFlags;

typedef struct { char pad[0x260]; union { HydeFlags f; unsigned long w; } u; } Model;
typedef struct {
    char pad[0x10C];
    char link[0x38];
    Model *model;
    char pad148[0x30];
    int cloth;
    char pad17C[4];
    int hasCloth;
} Layout;

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

static inline int findHyde(int id, unsigned int *tbl, int n)
{
    char *p;
    int r;
    while (n-- != 0) {
        p = dldResolve(tbl);
        tbl += 2;
        if (p != 0 && (r = *(int *)(p + 8)) == id) {
            r = 1;
            goto out;
        }
    }
    r = 0;
out:
    return r;
}

void parseHydeObject(int id, unsigned int *tbl, int n, int on, unsigned int mask)
{
    Layout *lay = (Layout *)GetLayoutClass(id);
    int i;

    if (lay == 0)
        return;
    if (findHyde(id, tbl, n) && lay->model != 0) {
        if (mask == 7) {
            lay->model->u.f.b4 = on;
            if (lay->hasCloth != 0) {
                if (lay->model->u.w & 0x10) {
                    asm("");
                    SetClothAccessSwitch_SystemSetting(lay->cloth, on == 0);
                } else if (!(lay->model->u.w & 0x80))
                    SetClothAccessSwitch_SystemSetting(lay->cloth, on == 0);
            }
        } else {
            for (i = 0; i < 3; i++) {
                if ((mask >> i) & 1) {
                    switch (i) {
                    case 0:
                        lay->model->u.f.b5 = on;
                        break;
                    case 1:
                        lay->model->u.f.b7 = on;
                        if (lay->hasCloth != 0) {
                            if (lay->model->u.w & 0x80)
                                SetClothAccessSwitch_SystemSetting(lay->cloth, on == 0);
                            else if (!(lay->model->u.w & 0x10))
                                SetClothAccessSwitch_SystemSetting(lay->cloth, on == 0);
                        }
                        break;
                    case 2:
                        lay->model->u.f.b6 = on;
                        break;
                    }
                }
            }
        }
    }
    for (lay = GetTwoWayLinkNext(lay->link); lay != 0; lay = GetTwoWayLinkNext(lay))
        parseHydeObject(GetTwoWayLinkData(lay), tbl, n, on, mask);
}

typedef struct { char pad[0x168]; float time; char pad2[0x40]; int flag; } GcGlobal;
#define GCG (*(GcGlobal *)gcGlobalVar)
#define JFLAG ((unsigned int *)jumphokoraFlag)
extern int B_001885C0;
extern int B_001885C4;
extern char rootPtn[];
extern int SavePoint_SAVE_F4;
extern void gameflowSheetMgrAllReqWait(void);
extern void *memset(void *, int, unsigned int);
extern void stagemanager_loadstagecore(void *, int, int, int);
extern void bgmChangeVol(int, float, float);
extern int bgmStandby(int, int, int, int);
extern void scrRun(void);
extern void initPauseMenuMap(void);
extern void bgmStop(int, float, int *);
extern int bgmStopChk(int);
extern void bootMemoryCardSaveScript(int);
extern void bgmPlay(int, float);
extern void fadeIn(int, int, float);
extern void bgmEnvTickProckMask(int);
extern void stagemanager_unloadstagecore(int);

static void func_0001A418(int stage, int bgm, int standby, int a3, int cont, int save)
{
    int handle = 0;
    int h;
    float t0;

    GCG.flag = 1;
    gameflowSheetMgrAllReqWait();
    memset(JFLAG, 0, 8);
    B_001885C0 = stage;
    B_001885C4 = cont;
    stagemanager_loadstagecore(rootPtn, stage, a3, 0);
    if (bgm != 0)
        bgmChangeVol(bgm, 50.0f, 2.0f);
    gameflowSheetMgrAllReqWait();
    if (standby != 0) {
        while ((handle = bgmStandby(standby, 0, 0, 0)) == 0)
            scrRun();
    }
    initPauseMenuMap();
    if (bgm != 0) {
        bgmStop(bgm, 0.5f, &h);
        while (bgmStopChk(h) == 0)
            scrRun();
    }
    if (save != 0) {
        bootMemoryCardSaveScript(SavePoint_SAVE_F4);
        t0 = GCG.time;
        while (GCG.time - t0 < 2.0f)
            scrRun();
    }
    gameflowSheetMgrAllReqWait();
    if (handle != 0)
        bgmPlay(handle, 100.0f);
    GCG.flag = 0;
    JFLAG[0] |= 1;
    fadeIn(0, 0, 3.0f);
    while (((JFLAG[0] >> 1) & 1) == 0)
        scrRun();
    if (handle != 0)
        bgmStop(handle, 10.0f, 0);
    if (cont == 0)
        bgmEnvTickProckMask(0);
    stagemanager_unloadstagecore(stage);
}

typedef struct {
    char pad0[0x20];
    int flag;
    char pad24[0x74 - 0x24];
    float pos0[3];
    float rot0;
    float pos1[3];
    float rot1;
    int stage;
    unsigned int bgm;
    unsigned int seq;
    short count;
    short stage2;
    unsigned int seq2;
} DeadBoss;

extern int D_0017A2A8;
extern int BossStatus_POSEIDON;
extern int AdpcmSeq_HOME_BOSS_12_1;
extern DeadBoss *bossStatGetDeadBoss(void);
extern void *isysGetThisSubThread(void);
extern void scrInit(void *);
extern int _gameFlagChk(int);
extern void _gameFlagSet(int);
extern void _gameFlagCls(int);
extern void PauseGame(int);
extern void setNowLoadingEffectDisplayFlagHokoraBack(int, int *, int);
extern void fadeOut(int, int, float);
extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern void compel_end_lws_movie_mode_game_camera(void *);
extern void end_stream_lws_movie_playing_game_camera(void *);
extern void reset_game_camera(void *);
extern void setDefaultFsEffect(void);
extern void PauseStageBoundaryManager(int);
extern void SetStageManagerAreaPreload(int);
extern void SetupStageManagerWithVariationId(int, int);
extern void setDemoBar(float, float);
extern void gameModeSet(int);
extern void gameModeCls(int);
extern void PauseCamFinalizer(int);
extern int SCRGetFirstObj(void *);
extern void ResetObject(int);
extern void CharaCtrlResetPlayableCtrlStatus(int);
extern void mapLogReset(void);
extern void gStatLoadPlayerAccessories(void);
extern void setNowLoadingMessageDisplayFlag(int);
extern void gameflowSetPos(int, float, float, float, float, float, float);

static inline int dldResolveInt(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(int *)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

void st_jumphokoraflow(void)
{
    int bgm = 0;
    DeadBoss *boss = bossStatGetDeadBoss();
    int first;

    scrInit(isysGetThisSubThread());
    bgmEnvTickProckMask(1);
    if (!_gameFlagChk(0x1B)) {
        int seq = dldResolveInt(&boss->bgm);
        bgm = 0;
        if (seq != 0) {
            while ((bgm = bgmStandby(seq, 0, 0, 0)) == 0)
                scrRun();
            bgmPlay(bgm, 0.0f);
            bgmChangeVol(bgm, 100.0f, 0.5f);
        }
    }
    PauseGame(1);
    if (!_gameFlagChk(0x1B)) {
        D_0017A2A8 = 0;
        setNowLoadingEffectDisplayFlagHokoraBack(1, &D_0017A2A8, 1);
    } else {
        fadeOut(1, 0, 2.0f);
    }
    compel_end_lws_movie_mode_game_camera(get_main_cameraman());
    setDefaultFsEffect();
    PauseStageBoundaryManager(0);
    SetStageManagerAreaPreload((int)boss == BossStatus_POSEIDON ? 0 : 0x2D);
    SetupStageManagerWithVariationId(1, (int)boss != BossStatus_POSEIDON);
    setDemoBar(1.0f, 2.0f);
    gameModeSet(1);
    PauseCamFinalizer(1);
    {
        int pl = SCRGetFirstObj(gcGlobalVar + 0x2B0);
        ResetObject(pl);
        CharaCtrlResetPlayableCtrlStatus(pl);
    }
    mapLogReset();
    gameflowSheetMgrAllReqWait();
    D_0017A2A8 = 1;
    gStatLoadPlayerAccessories();
    setNowLoadingMessageDisplayFlag(0);
    first = !_gameFlagChk(0x1B);
    _gameFlagSet(0x1B);
    if ((int)boss == BossStatus_POSEIDON) {
        func_0001A418(0x18, bgm, AdpcmSeq_HOME_BOSS_12_1, 0, 1, first);
        first = 0;
        PauseStageBoundaryManager(0);
        bgm = 0;
        gameflowSheetMgrAllReqWait();
        SetStageManagerAreaPreload(0x2D);
        SetupStageManagerWithVariationId(1, 1);
        PauseCamFinalizer(1);
        gameflowSheetMgrAllReqWait();
    }
    func_0001A418(boss->stage, bgm, dldResolveInt(&boss->seq), 0x2D, 0, first);
    _gameFlagCls(0x1B);
    if (boss->stage2 != 0 && jumphokoraFlag[1] != 0 && jumphokoraFlag[1] < boss->count)
        func_0001A418(boss->stage2, 0, dldResolveInt(&boss->seq2), 0x2D, 0, 0);
    if (boss->flag != 0)
        _gameFlagSet(boss->flag);
    setDefaultFsEffect();
    end_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    if (jumphokoraFlag[1] != 0) {
        char *g = gcGlobalVar + 0x2B0;
        int pl = SCRGetFirstObj(g);
        int horse = SCRGetFirstObj(g + 4);
        gameflowSetPos(pl, boss->pos0[0], boss->pos0[1], boss->pos0[2], 0.0f, boss->rot0, 0.0f);
        gameflowSetPos(horse, boss->pos1[0], boss->pos1[1], boss->pos1[2], 0.0f, boss->rot1, 0.0f);
        scrRun();
        reset_game_camera(get_game_camera(get_main_cameraman()));
        scrRun();
    }
    PauseCamFinalizer(0);
    setDemoBar(0.0f, 2.0f);
    gameModeCls(1);
}
