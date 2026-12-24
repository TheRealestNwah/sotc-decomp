/* Replay and title menus: the omake item menu, the REPLAY_* sprite menu layers, the time attack and replay menu
   openers (the *ScriptBegin functions) with the time attack menu callbacks, the title demo and the title menu.
   Second part of the GAMECORE Source group timeAttackTimeScriptEnd .. title_options; timeattack_menu.c holds the
   first part and explains the split. */

#include "port.h"
#include "object_class.h"

typedef struct {
    int pad0;
    int *active; /* 0x04 */
    int pad8[2];
} SpriteParam;

typedef struct {
    char pad0[0xC];
    float fade; /* 0x0C */
    char pad10[0x34];
} SpriteLayer;

typedef struct {
    char pad0[4];
    SpriteLayer *layers; /* 0x04 */
    char pad8[0x20];
    void (*exec)(unsigned char *menu, float speed, int flags, void *callback, void *work); /* 0x28 */
    void (*draw)(unsigned char *menu);                                                      /* 0x2C */
} SpriteMenu;

/* g_TimeAttack: the time attack menu state. */
typedef struct {
    unsigned char *thread; /* 0x00 */
    int state;             /* 0x04: menu result (2 pause, 3 retry, 4 end, 8 yes, 9 continue, 13 close, ...) */
    int busy;              /* 0x08 */
    unsigned int flags;    /* 0x0C: close requests, one bit per layer */
    int active;            /* 0x10: timer running */
    float limit;           /* 0x14 */
    float elapsed;         /* 0x18 */
} TimeAttack;

/* g_Replay: the replay menu state, laid out like g_TimeAttack up to flags. */
typedef struct {
    unsigned char *thread; /* 0x00 */
    int state;             /* 0x04 */
    int busy;              /* 0x08 */
    unsigned int flags;    /* 0x0C */
    int pad10[2];
    int unk18;    /* 0x18 */
    int layerIdx; /* 0x1C: g_strReplayPauseLayerDef index, 1 with omake items */
} Replay;

/* SH_ItemMenuDEFAULT entries. */
typedef struct {
    int a;
    int hash;     /* 0x04 */
    int hashHard; /* 0x08 */
    int value;    /* 0x0C */
    int valueHard;
    int pad14;
    int flag;           /* 0x18 */
    unsigned int weapon; /* 0x1C */
} OmakeItem;

typedef struct {
    char pad0[0xC];
    int count;        /* 0x0C */
    OmakeItem *items; /* 0x10 */
} OmakeMenu;

typedef struct {
    char pad0[0x170];
    float speed; /* 0x170 */
    char pad174[0xC];
    float dt; /* 0x180 */
} GcGlobal;

typedef struct {
    unsigned int on; /* 0x00 */
    int pad4;
    unsigned int trig; /* 0x08 */
} PadData;

extern void *isysGetThisSubThread(void);
extern SpriteMenu *GetSpriteMenuClass(unsigned char *menu);
extern void ScrSpriteParamSetup(SpriteParam *local, SpriteParam *parameters);
extern void ScrSpriteParamEnd(SpriteParam *local, int end);
extern int MakeStrHashValue(const char *string);
extern int SpriteMenuGetLayerNoByHash(unsigned char *menu, int name);
extern int SpriteMenuGetMenuIdByHash(unsigned char *menu, int layer, int name);
extern int SpriteMenuGetSelectLayer(unsigned char *menu);
extern void SpriteMenuSetDispFlag(unsigned char *menu, int layer, int disp);
extern void SpriteMenuSetDispFlagAll(unsigned char *menu, int disp);
extern void SpriteMenuSetLayer(unsigned char *menu, int layer);
extern void SpriteMenuSetSelectMenuId(unsigned char *menu, int id);
extern void SpriteMenuSetDefaultSelectMenu(unsigned char *menu, int layer, int id);
extern void SpriteMenuSetCheckBoxByHash(unsigned char *menu, int name, int item, int on);
extern void SpriteMenuSetMenuDispFlag(unsigned char *menu, int layer, int id, int on);
extern void SpriteMenuSetPartsDefValueByHash(unsigned char *menu, int name, int value, int index);
extern int SpriteMenuIsFadeCheckAllLayer(unsigned char *menu);
extern void _SCRStartSpriteMenuAnim(int def, int parent, int a2, int *flag, int *active, int a5);
extern void OptionMenuStart(int *done, int *result);
extern void scrRun(void);
extern int scriptIntrSignal(int intr);
#ifdef TARGET_PC
#define scriptIntrSignal(...) (((void (*)())scriptIntrSignal)(__VA_ARGS__), 0)
#endif
extern int getGameHardMode(void);
extern void setGameHardMode(int hard);
extern int getSelectWeapon(void);
extern int _omakeGetFlagChk(int flag);
extern int _omakeSelectFlagChk(int flag);
extern void _omakeSelectFlagSet(int flag);
extern void _omakeSelectFlagCls(int flag);
extern void st_pausemenu_load_omake_chara(int *done);
extern void *gcCreateScriptObj(void *func, int *work, void *ptn, int size, int a4, int a5, const char *name);
extern float getFadeValue(void);
extern void fadeIn(int a0, int a1, float time);
extern void fadeOut(int a0, float time, int a2);
#ifdef TARGET_PC
#define fadeOut(a0, a1, a2) ((void (*)(int, int, float))fadeOut)(a0, a2, a1)
#endif
extern int opflowChkLoadStart(void);
extern int opflowChkTitleDemoStart(void);
extern int opflowChkAbort(void);
extern void opflowTitleDmoeEnd(void);
extern int opflowCompareOptionData();
extern void setNowLoadingMessageDisplayFlag(int on);
#ifdef TARGET_PC
#define setNowLoadingMessageDisplayFlag(a, ...) ((int (*)())setNowLoadingMessageDisplayFlag)(a, 0, 0, 0)
#endif
extern char *SCRGetFirstObj(void *list);
extern char *GetScriptCharacterClass(void *obj);
extern void SetCharacterObjDemoMotionMode(void *obj, void *motion, float rate, void *layout);
#ifdef TARGET_PC
#define SetCharacterObjDemoMotionMode(a0, a1, a2, a3) \
    ((int (*)(int, int, int, float))SetCharacterObjDemoMotionMode)(a0, a1, a3, a2)
#endif
extern void isysRequestDeleteObj(void *obj);
extern void FinishDemoCameraOrient(void *orient);
extern void demoManEnd(void *starter);
extern int iosCreatePartition(void *ptn, int size);
extern char *GetScriptLayoutClass(int obj);
extern void SetScriptLayoutObjLetterProcMode(int obj, int mode);
extern char *_SCRMallocAlign(char *ptn, int size, int align);
extern void demoManBootRequest(int starter);
extern int demoManBootChk(int starter);
extern int get_main_cameraman_camera_obj(void);
extern ObjLayout *GetLayoutClass(int obj);
extern int PlayDemoCameraOrient(int cam, void *ori, void *layout, int parent, int starter, float time);
extern int get_main_cameraman(void);
extern int get_game_camera(int cameraman);
extern void begin_stream_lws_movie_playing_game_camera(int camera);
extern void isysAddGroupWithLinkParam(int obj, int group, int a2, int a3);
extern int _SCRStartLwsDemoOrient(int group, void *ori, void *layout, int parent);
extern void demoManStart(int starter, int group);
extern void SetScriptObjDeleteCallBackFunc(int obj, void *func, int work);
extern int CheckDemoCameraOrientFinished(int orient);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void iosDlPushLayer(int layer);
extern void iosDlPopLayer(void);
extern void gsRegBegin(void);
extern void gsReg(int reg, unsigned EE_LONG value);
#ifdef TARGET_PC
#define gsReg(a0, a1) ((void (*)(long long, long long))gsReg)(a0, a1)
#endif
extern void gsRegEnd(void);
extern void *iosMallocAlign(void *ptn, int size, int align);
extern void iosFree(void *p);
extern int mcGetInfo(int port, int slot);
extern int mcGetMainDataInfo(int port, int slot, void *buf);
extern int mcGetLastSaveGameDataIndex(void *buf);
extern int mcGetGameClearFlag(void);
extern void PauseGame(int bits);
extern void ReleaseGame(int bits);
extern int spriteMenuObjPadChangeHorse(void);
extern void bootMemoryCardLoadScriptNoBlock(void *done, void *compare);

extern int ScrIntrDef_MENU_CONTINUE;
extern int ScrIntrDef_TIMEATTACK_RETRY;
extern int ScrIntrDef_GAME_CANCEL;
extern int ScrIntrDef_GAME_NEWSTART;
extern int ScrIntrDef_GAME_LOADSTART;
extern int ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_IN;
extern int ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_PAUSE;
extern int ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_RETRY;
extern int ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_END;
extern int ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_TIME;
extern int ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_OVER_BG;
extern int ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_OVER_ALERT;
extern int ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_IN;
extern int ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_PAUSE;
extern int ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_RETRY;
extern int ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_END;
extern int ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_OVER_BG;
extern int ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_OVER_ALERT;
extern int ScriptSpriteMenuObjDef_SPRITE_TITLE;
extern char *SDemoStationedMotOriData_TITLEDEMO_CAMERA;
extern char *SDemoStationedMotOriData_TITLEDEMO_PLAYER;
extern char *SDemoStationedMotOriData_TITLEDEMO_HORSE;
extern char *SDemoStationedMotOriData_TITLEDEMO_LWS;
extern char *GameObject_DEMO_TITLE_STARTER;
extern void *DldSysUndefSymbol;
extern int SH_ItemMenuDEFAULT[];
extern char rootPtn[];
extern GcGlobal gcGlobalVar;
extern PadData padManagerData;
extern int checkPointChangeHorse;

/* This file's data, referenced by Placeholder names. */
extern TimeAttack g_TimeAttack;
extern Replay g_Replay;
extern const char *g_strReplayPauseLayerDef[]; /* REPLAY_PAUSE, REPLAY_PAUSE_ADD_ITEM */
extern int titleDemoFinishFlag;
extern int D_0017B230; /* menu animation done flags, one per sprite menu */
extern int D_0017B234;
extern int D_0017B238;
extern int D_0017B23C;
extern int D_0017B240;
extern int D_0017B244;
extern int D_0017B248;
extern int D_0017B258;
extern int D_0017B25C;
extern int D_0017B260;
extern int D_0017B264;
extern int D_0017B268;
extern int D_0017B26C;
extern int D_0017B274; /* title menu state */
extern int D_0017B278;
extern int D_0017B27C;
extern int D_0017B280;
extern int B_0019CF40; /* omake character loaded */
extern int B_0019CF44;

/* Layer and item names in .rodata. */
extern const char RO_00180720[]; /* "TIME_ATTACK_IN" */
extern const char RO_00180730[]; /* "TIMEATTACK_HAI" */
extern const char RO_00180740[]; /* "TIMEATTACK_IIE" */
extern const char RO_00180780[]; /* "TIMEATTACK_RETRY" */
extern const char RO_00180798[]; /* "TIMEATTACK_TIMEATTACK_END" */
extern const char RO_001807B8[]; /* "PAUSE_OPTIONS" */
extern const char RO_001807C8[]; /* "TIME_ATTACK_RETRY" */
extern const char RO_001807E0[]; /* "TIME_ATTACK_END" */
extern const char RO_001807F0[]; /* "TIMEATTACK_OVER" */
extern const char RO_00180910[]; /* "0" */
extern const char RO_00180918[]; /* "ITEM_CHECKBOX" */
extern const char RO_00180928[]; /* "REPLAY_PAUSE_ADD_ITEM" */
extern const char RO_00180950[]; /* "REPLAY_IN" */
extern const char RO_00180960[]; /* "REPLAYMODE_HAI" */
extern const char RO_00180970[]; /* "REPLAYMODE_IIE" */
extern const char RO_00180980[]; /* "REPLAYMODE_ITEM" */
extern const char RO_00180990[]; /* "st_load_omake" */
extern const char RO_001809A0[]; /* "REPLAYMODE_CONTINUE" */
extern const char RO_001809B8[]; /* "REPLAYMODE_RETRY" */
extern const char RO_001809D0[]; /* "REPLAYMODE_KAISOU" */
extern const char RO_001809E8[]; /* "REPLAY_RETRY" */
extern const char RO_001809F8[]; /* "REPLAY_END" */
extern const char RO_00180A08[]; /* "REPLAY_OVER" */
extern const char RO_00180A58[]; /* "REPLAY_OVER_BG" */
extern const char RO_00180A68[]; /* "TITLE_LAYOUT2" */
extern const char RO_00180A78[]; /* "TITLE_LAYOUT" */
extern const char RO_00180A88[]; /* "TITLE_LOGO" */
extern const char RO_00180A98[]; /* "TITLE_LOAD" */
extern const char RO_00180AA8[]; /* "TITLE_LOAD2" */

void ReplayPauseScriptBegin(void);
static void openReplayRetryMenu(void);
static void openReplayEndMenu(void);
static void openReplayOverAlert(void);
static void replayInMenuPad(unsigned char *menu, int *st, int flags, int id);
static void replayRetryPad(unsigned char *menu, int *st, int flags, int id);
static void replayEndPad(unsigned char *menu, int *st, int flags, int id);
static void replayOverAlertPad(unsigned char *menu, int *state, int flags, int id);
static void titleLoadResult(int ok);

static inline int *getItemMenu(void)
{
    return DldSysUndefSymbol != SH_ItemMenuDEFAULT ? SH_ItemMenuDEFAULT : 0;
}

static inline void updateCheckBoxes(unsigned char *menu)
{
    int *sh = getItemMenu();
    int cnt = sh[3];
    OmakeItem *it = (OmakeItem *)sh[4];
    int box = MakeStrHashValue(RO_00180918);
    int i;
    int h;

    for (i = 0; i < cnt; i++) {
        if (getGameHardMode())
            h = it[i].hashHard;
        else
            h = it[i].hash;
        if (h == MakeStrHashValue(RO_00180910))
            continue;
        SpriteMenuSetCheckBoxByHash(menu, box, h, _omakeSelectFlagChk(it[i].flag));
    }
}

void SetItemMenuDisp(unsigned char *menu)
{
    {
        int *sh = getItemMenu();
        int cnt = sh[3];
        OmakeItem *it = (OmakeItem *)sh[4];
        int box = MakeStrHashValue(RO_00180918);
        int i;
        int h;
        int menuId;
        int flag;
        int on;

        for (i = 0; i < cnt; i++) {
            if (getGameHardMode())
                h = it[i].hashHard;
            else
                h = it[i].hash;
            if (h == MakeStrHashValue(RO_00180910))
                continue;
            flag = it[i].flag;
            menuId = SpriteMenuGetMenuIdByHash(menu, box, h);
            on = _omakeGetFlagChk(flag);
            SpriteMenuSetMenuDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, box), menuId, on);
            SpriteMenuSetPartsDefValueByHash(menu, box, getGameHardMode() ? it[i].valueHard : it[i].value, i);
        }
    }
    updateCheckBoxes(menu);
}

void SelectOmakeItem(unsigned char *menu, int id)
{
    {
        int *sh = getItemMenu();
        int cnt = sh[3];
        OmakeItem *it = (OmakeItem *)sh[4];
        int box = MakeStrHashValue(RO_00180918);
        int i;
        int h;
        int flag;

        for (i = 0; i < cnt; i++) {
            if (getGameHardMode())
                h = it[i].hashHard;
            else
                h = it[i].hash;
            if (h == MakeStrHashValue(RO_00180910))
                continue;
            if (id != SpriteMenuGetMenuIdByHash(menu, box, h))
                continue;
            flag = it[i].flag;
            if (_omakeSelectFlagChk(flag)) {
                if (((it[i].weapon >> 18) & 0xFFF) != getSelectWeapon())
                    _omakeSelectFlagCls(flag);
            } else {
                _omakeSelectFlagSet(flag);
            }
        }
    }
    updateCheckBoxes(menu);
}

/* Replay pause menu callback. */
static void replayPausePad(unsigned char *menu, Replay *ctx, int event, int id)
{
    const char *name;

    switch (ctx->state) {
    case 0xE:
        if (event & 1) {
            SelectOmakeItem(menu, id);
            return;
        }
        if (event & 2) {
            SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180918)), 0);
            SpriteMenuSetLayer(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180928)));
            SpriteMenuSetSelectMenuId(menu, SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_00180928), MakeStrHashValue(RO_00180980)));
            ctx->state = 0xF;
            B_0019CF40 = 0;
            gcCreateScriptObj(st_pausemenu_load_omake_chara, &B_0019CF40, rootPtn, 0x1000, 0, 8, RO_00180990);
            return;
        }
        break;
    case 0x10:
        break;
    default:
    if (event & 1) {
        name = g_strReplayPauseLayerDef[ctx->layerIdx];
        if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(name), MakeStrHashValue(RO_001809A0)))
            ctx->state = 9;
        else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(name), MakeStrHashValue(RO_001809B8)))
            ctx->state = 3;
        else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(name), MakeStrHashValue(RO_001809D0)))
            ctx->state = 4;
        else if (ctx->layerIdx != 0 && id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(name), MakeStrHashValue(RO_00180980)))
            ctx->state = 0xE;
        else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(name), MakeStrHashValue(RO_001807B8)))
            ctx->state = 0x10;
    } else if (event & 2) {
        ctx->state = 9;
    }
    }
}

/* Replay pause menu check; jump table at 0x180A20, cases written out (5-8 and 10-12 fall to the common tail). State
   9 is forced when the pad menu button (0x800) is pressed outside state 14. */
static int replayPauseStep(unsigned char *menu, Replay *ctx)
{
    const char *layerName = g_strReplayPauseLayerDef[ctx->layerIdx];

    if (SpriteMenuIsFadeCheckAllLayer(menu) != 0)
        return 0;
    if (ctx->state != 0xE && (padManagerData.trig & 0x800))
        ctx->state = 9;
    switch (ctx->state) {
    case 13:
        if (SpriteMenuIsFadeCheckAllLayer(menu) == 0) {
            SpriteMenuSetDispFlagAll(menu, 0);
            return 1;
        }
        break;
    case 9:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(layerName)), 0);
        return 1;
    case 3:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(layerName)), 0);
        openReplayRetryMenu();
        return 1;
    case 4:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(layerName)), 0);
        ctx->unk18 = 0;
        openReplayEndMenu();
        return 1;
    case 14:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180918)), 1);
        SpriteMenuSetLayer(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180918)));
        SetItemMenuDisp(menu);
        break;
    case 15:
        if (B_0019CF40 != 0)
            ctx->state = 2;
        break;
    case 16: {
        int done = 0;
        SpriteMenu *cls = GetSpriteMenuClass(menu);

        OptionMenuStart(&done, 0);
        while (done == 0) {
            cls->draw(menu);
            scrRun();
        }
        ctx->state = 2;
        break;
    }
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    default:
        break;
    }
    if (ctx->flags & 4) {
        ctx->flags = ctx->flags & ~4U;
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(layerName)), 0);
        return 1;
    }
    return 0;
}

/* Replay end menu check. */
static int replayEndStep(unsigned char *menu, Replay *rp)
{
    switch (rp->state) {
    case 0xB:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_001809F8)), 0);
        return 1;
    case 2:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_001809F8)), 0);
        ReplayPauseScriptBegin();
        return 1;
    case 0xA:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_001809F8)), 0);
        openReplayOverAlert();
        return 1;
    default:
        if (rp->flags & 0x10) {
            rp->flags &= ~0x10;
            SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_001809F8)), 0);
            return 1;
        }
        return 0;
    }
}

static inline int ReplayInCheck(unsigned char *thread, Replay *rp)
{
    switch (rp->state) {
    case 8:
    case 0xD:
        if (!SpriteMenuIsFadeCheckAllLayer(thread)) {
            SpriteMenuSetDispFlagAll(thread, 0);
            return 1;
        }
    }
    if (rp->flags & 0x2) {
        rp->flags &= ~0x2;
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180950)), 0);
        return 1;
    }
    return 0;
}

void ReplayInScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int layer;
    Replay *rp;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    rp = &g_Replay;
    ScrSpriteParamSetup(&local, parameters);
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180950)), 1);
    SpriteMenuSetLayer(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180950)));
    layer = MakeStrHashValue(RO_00180950);
    SpriteMenuSetSelectMenuId(thread, SpriteMenuGetMenuIdByHash(thread, layer, MakeStrHashValue(RO_00180970)));
    while (1) {
        PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, replayInMenuPad, rp);
        if (ReplayInCheck(thread, rp)) {
            break;
        }
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
}

void ReplayPauseScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int layer;
    Replay *rp;
    const char *name;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    rp = &g_Replay;
    name = g_strReplayPauseLayerDef[g_Replay.layerIdx];
    ScrSpriteParamSetup(&local, parameters);
    rp->thread = thread;
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(name)), 1);
    SpriteMenuSetLayer(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(name)));
    layer = MakeStrHashValue(name);
    SpriteMenuSetSelectMenuId(thread, SpriteMenuGetMenuIdByHash(thread, layer, MakeStrHashValue(RO_001809A0)));
    while (1) {
        PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, replayPausePad, rp);
        if (replayPauseStep(thread, rp)) {
            break;
        }
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
    switch (rp->state) {
    case 3:
    case 4:
        break;
    case 9:
        scriptIntrSignal(ScrIntrDef_MENU_CONTINUE);
        break;
    }
}

static inline int ReplayRetryCheck(unsigned char *thread, Replay *rp)
{
    switch (rp->state) {
    case 8:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001809E8)), 0);
        return 1;
    case 2:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001809E8)), 0);
        ReplayPauseScriptBegin();
        return 1;
    }
    if (rp->flags & 0x8) {
        rp->flags &= ~0x8;
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001809E8)), 0);
        return 1;
    }
    return 0;
}

void ReplayRetryScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int layer;
    Replay *rp;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    rp = &g_Replay;
    ScrSpriteParamSetup(&local, parameters);
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001809E8)), 1);
    SpriteMenuSetLayer(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001809E8)));
    layer = MakeStrHashValue(RO_001809E8);
    SpriteMenuSetSelectMenuId(thread, SpriteMenuGetMenuIdByHash(thread, layer, MakeStrHashValue(RO_00180970)));
    while (1) {
        PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, replayRetryPad, rp);
        if (ReplayRetryCheck(thread, rp)) {
            break;
        }
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
    if (rp->state == 8) {
        scriptIntrSignal(ScrIntrDef_TIMEATTACK_RETRY);
    }
}

void ReplayEndScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int layer;
    Replay *rp;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    rp = &g_Replay;
    ScrSpriteParamSetup(&local, parameters);
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001809F8)), 1);
    SpriteMenuSetLayer(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001809F8)));
    layer = MakeStrHashValue(RO_001809F8);
    SpriteMenuSetSelectMenuId(thread, SpriteMenuGetMenuIdByHash(thread, layer, MakeStrHashValue(RO_00180970)));
    while (PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, replayEndPad, rp), !replayEndStep(thread, rp)) {
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
    if (rp->state == 0xB)
        scriptIntrSignal(ScrIntrDef_GAME_CANCEL);
}

static inline int ReplayOverBGCheck(unsigned char *thread, Replay *rp)
{
    switch (rp->state) {
    case 8:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A58)), 0);
        return 1;
    case 11:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A58)), 0);
        return 1;
    }
    if (rp->flags & 0x80) {
        rp->flags &= ~0x80;
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A58)), 0);
        return 1;
    }
    return 0;
}

void ReplayOverBGScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    Replay *rp;
    int saved;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    rp = &g_Replay;
    saved = rp->busy;
    ScrSpriteParamSetup(&local, parameters);
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A58)), 1);
    while (1) {
        rp->busy = 1;
        PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, 0, rp);
        if (ReplayOverBGCheck(thread, rp)) {
            break;
        }
        menu->draw(thread);
        scrRun();
    }
    rp->busy = saved;
    ScrSpriteParamEnd(&local, 1);
}

static inline int ReplayOverAlertCheck(unsigned char *thread, Replay *rp)
{
    switch (rp->state) {
    case 8:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A08)), 0);
        return 1;
    case 4:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A08)), 0);
        rp->unk18 = 0;
        openReplayEndMenu();
        return 1;
    }
    if (rp->flags & 0x40) {
        rp->flags &= ~0x40;
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A08)), 0);
        return 1;
    }
    return 0;
}

void ReplayOverAlertScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int layer;
    Replay *rp;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    rp = &g_Replay;
    ScrSpriteParamSetup(&local, parameters);
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A08)), 1);
    SpriteMenuSetLayer(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A08)));
    layer = MakeStrHashValue(RO_00180A08);
    SpriteMenuSetSelectMenuId(thread, SpriteMenuGetMenuIdByHash(thread, layer, MakeStrHashValue(RO_001809B8)));
    while (1) {
        PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, replayOverAlertPad, rp);
        if (ReplayOverAlertCheck(thread, rp)) {
            break;
        }
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
}

void ReplayPauseScriptBegin(void)
{
    Replay *r = &g_Replay;
    int cnt;
    OmakeMenu *m;
    int n;
    int count;
    OmakeItem *e;

    cnt = 0;
    r->state = 2;
    r->busy = 0;
    r->flags &= ~4;
    m = DldSysUndefSymbol == SH_ItemMenuDEFAULT ? 0 : (OmakeMenu *)SH_ItemMenuDEFAULT;
    count = m->count;
    e = m->items;
    for (n = 0; n < count; n++) {
        int hash;
        if (getGameHardMode())
            hash = e[n].hashHard;
        else
            hash = e[n].hash;
        if (hash != MakeStrHashValue(RO_00180910)) {
            if (_omakeGetFlagChk(e[n].flag))
                cnt++;
        }
    }
    count = cnt != 0;
    r->layerIdx = count;
    if (D_0017B25C != 0) {
        D_0017B25C = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_PAUSE, 0, 0, &D_0017B25C, 0, 0);
    }
}

void timeAttackInScriptBegin(void)
{
    g_TimeAttack.busy = 0;
    g_TimeAttack.state = 1;
    g_TimeAttack.flags &= ~2;
    if (D_0017B230 != 0) {
        D_0017B230 = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_IN, 0, 0, &D_0017B230, 0, 0);
    }
}

void timeAttackPauseScriptBegin(void)
{
    g_TimeAttack.busy = 0;
    g_TimeAttack.state = 2;
    g_TimeAttack.flags &= ~4;
    if (D_0017B234 != 0) {
        D_0017B234 = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_PAUSE, 0, 0, &D_0017B234, 0, 0);
    }
}

void timeAttackTimeScriptBegin(float limit)
{
    g_TimeAttack.limit = limit;
    g_TimeAttack.flags &= ~0x20;
    g_TimeAttack.elapsed = 0;
    g_TimeAttack.active = 0;
    if (D_0017B248 != 0) {
        D_0017B248 = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_TIME, 0, 0, &D_0017B248, 0, 0);
    }
}

void timeAttackGameOverScriptBegin(void)
{
    g_TimeAttack.busy = 1;
    g_TimeAttack.flags &= ~0x80;
    g_TimeAttack.state = 7;
    if (D_0017B240 != 0) {
        D_0017B240 = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_OVER_BG, 0, 0, &D_0017B240, 0, 0);
    }
    g_TimeAttack.busy = 1;
    g_TimeAttack.state = 7;
    g_TimeAttack.flags &= ~0x40;
    if (D_0017B244 != 0) {
        D_0017B244 = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_OVER_ALERT, 0, 0, &D_0017B244, 0, 0);
    }
}

int GetTimeAttackNextPhase(void)
{
    switch (g_TimeAttack.state) {
    case 8:
        return 1;
    case 9:
        return 2;
    case 11:
        return 3;
    case 13:
        return 4;
    }
    return 0;
}

float GetTimeAttackTimer(void)
{
    return g_TimeAttack.elapsed;
}

void SetTimeAttackTimeFlag(int arg0)
{
    g_TimeAttack.active = arg0;
}

/* Reads both fields as volatile, elapsed first. */
float GetTimeAttackTimeLimit(void)
{
    float elapsed = ((volatile TimeAttack *)&g_TimeAttack)->elapsed;
    float limit = ((volatile TimeAttack *)&g_TimeAttack)->limit;
    return limit - elapsed;
}

void ReplayInScriptBegin(void)
{
    g_Replay.busy = 0;
    g_Replay.state = 1;
    g_Replay.flags &= ~2;
    if (D_0017B258 != 0) {
        D_0017B258 = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_IN, 0, 0, &D_0017B258, 0, 0);
    }
}

int GetReplayNextPhase(void)
{
    switch (g_Replay.state) {
    case 8:
        return 1;
    case 9:
        return 2;
    case 11:
        return 3;
    case 13:
        return 4;
    }
    return 0;
}

void ReplayGameOverScriptBegin(void)
{
    g_Replay.busy = 1;
    g_Replay.state = 7;
    g_Replay.flags &= ~0x80;
    if (D_0017B268 != 0) {
        D_0017B268 = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_OVER_BG, 0, 0, &D_0017B268, 0, 0);
    }
    g_Replay.busy = 1;
    g_Replay.state = 7;
    g_Replay.flags &= ~0x40;
    if (D_0017B26C != 0) {
        D_0017B26C = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_OVER_ALERT, 0, 0, &D_0017B26C, 0, 0);
    }
}

/* Opens the time attack retry menu. */
static void func_000C8480(void)
{
    int *retry = &D_0017B238;

    g_TimeAttack.state = 3;
    g_TimeAttack.flags &= ~8;
    if (*retry != 0) {
        *retry = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_RETRY, 0, 0, retry, 0, 0);
    }
}

/* Opens the time attack end menu. */
static void func_000C84F8(void)
{
    int *pending = &D_0017B23C;

    g_TimeAttack.state = 4;
    g_TimeAttack.flags &= ~0x10;
    if (*pending != 0) {
        *pending = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_END, 0, 0, pending, 0, 0);
    }
}

/* Opens the time attack over alert. */
static void func_000C8570(void)
{
    g_TimeAttack.busy = 1;
    g_TimeAttack.state = 7;
    g_TimeAttack.flags &= ~0x40;
    if (D_0017B244) {
        D_0017B244 = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_TIME_ATTACK_OVER_ALERT, 0, 0, &D_0017B244, 0, 0);
    }
}

void CloseTimeAttackMenu(int a)
{
    if (a == 1)
        g_TimeAttack.flags |= 0xFE;
    else
        g_TimeAttack.flags |= a;
}

/* Time attack in menu callback. */
static void func_000C8628(unsigned char *menu, int *state, int flags, int id)
{
    if (flags & 1) {
        if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_00180720), MakeStrHashValue(RO_00180730))) {
            state[1] = 8;
        } else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_00180720), MakeStrHashValue(RO_00180740))) {
            state[1] = 0xD;
        }
    } else if (flags & 2) {
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180720)), 0);
        state[1] = 0xD;
    }
}

/* Time attack retry menu callback. */
static void func_000C8730(unsigned char *menu, int *state, int flags, int id)
{
    if (flags & 1) {
        if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_001807C8), MakeStrHashValue(RO_00180730))) {
            state[1] = 8;
        } else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_001807C8), MakeStrHashValue(RO_00180740))) {
            state[1] = 2;
        }
    } else if (flags & 2) {
        state[1] = 2;
    }
}

/* Time attack end menu callback. */
static void func_000C8810(unsigned char *menu, int *state, int flags, int id)
{
    if (flags & 1) {
        if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_001807E0), MakeStrHashValue(RO_00180730))) {
            state[1] = 11;
        } else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_001807E0), MakeStrHashValue(RO_00180740))) {
            if (state[2] == 1) {
                state[1] = 10;
            } else {
                state[1] = 2;
            }
        }
    } else if (flags & 2) {
        if (state[2] == 1) {
            state[1] = 10;
        } else {
            state[1] = 2;
        }
    }
}

/* Time attack over alert callback. */
static void func_000C8900(unsigned char *menu, int *state, int flags, int id)
{
    if (flags & 1) {
        if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_001807F0), MakeStrHashValue(RO_00180780))) {
            state[1] = 8;
        } else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_001807F0), MakeStrHashValue(RO_00180798))) {
            state[1] = 4;
        }
    }
}

int GetNumOmakeItem(void)
{
    int *sh = getItemMenu();
    int cnt = sh[3];
    OmakeItem *it = (OmakeItem *)sh[4];
    int n = 0;
    int i;

    for (i = 0; i < cnt; i++) {
        int h;

        if (getGameHardMode())
            h = it[i].hashHard;
        else
            h = it[i].hash;
        if (h != MakeStrHashValue(RO_00180910) && _omakeGetFlagChk(it[i].flag))
            n++;
    }
    return n;
}

void CheckSelectDisp(unsigned char *menu)
{
    updateCheckBoxes(menu);
}

/* Opens the replay retry menu. */
static void openReplayRetryMenu(void)
{
    int *pending = &D_0017B260;

    g_Replay.state = 3;
    g_Replay.flags &= ~8;
    if (*pending != 0) {
        *pending = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_RETRY, 0, 0, pending, 0, 0);
    }
}

/* Opens the replay end menu. */
static void openReplayEndMenu(void)
{
    int *pending = &D_0017B264;

    g_Replay.state = 4;
    g_Replay.flags &= ~0x10;
    if (*pending != 0) {
        *pending = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_END, 0, 0, pending, 0, 0);
    }
}

/* Opens the replay over alert. */
static void openReplayOverAlert(void)
{
    int *pending = &D_0017B26C;

    g_Replay.busy = 1;
    g_Replay.state = 7;
    g_Replay.flags &= ~0x40;
    if (*pending != 0) {
        *pending = 0;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_REPLAY_MODE_OVER_ALERT, 0, 0, pending, 0, 0);
    }
}

/* Replay in menu callback. */
static void replayInMenuPad(unsigned char *menu, int *st, int flags, int id)
{
    if (flags & 1) {
        if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_00180950), MakeStrHashValue(RO_00180960)))
            st[1] = 8;
        else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_00180950), MakeStrHashValue(RO_00180970)))
            st[1] = 0xD;
    } else if (flags & 2) {
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180950)), 0);
        st[1] = 0xD;
    }
}

/* Replay retry menu callback. */
static void replayRetryPad(unsigned char *menu, int *st, int flags, int id)
{
    if (flags & 1) {
        if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_001809E8), MakeStrHashValue(RO_00180960)))
            st[1] = 8;
        else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_001809E8), MakeStrHashValue(RO_00180970)))
            st[1] = 2;
    } else if (flags & 2) {
        st[1] = 2;
    }
}

/* Replay end menu callback. */
static void replayEndPad(unsigned char *menu, int *st, int flags, int id)
{
    if (flags & 1) {
        if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_001809F8), MakeStrHashValue(RO_00180960))) {
            st[1] = 0xB;
        } else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_001809F8), MakeStrHashValue(RO_00180970))) {
            if (st[2] == 1)
                st[1] = 0xA;
            else
                st[1] = 2;
        }
    } else if (flags & 2) {
        if (st[2] == 1)
            st[1] = 0xA;
        else
            st[1] = 2;
    }
}

/* Replay over alert callback. */
static void replayOverAlertPad(unsigned char *menu, int *state, int flags, int id)
{
    if (flags & 1) {
        if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_00180A08), MakeStrHashValue(RO_001809B8))) {
            state[1] = 8;
        } else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_00180A08), MakeStrHashValue(RO_001809D0))) {
            state[1] = 4;
        }
    }
}

/* Title demo end, also its delete callback. */
static void titleDemoFinish(void *o, int *work)
{
    int r = opflowChkLoadStart();
    char *p;

    titleDemoFinishFlag = 1;
    if (r == 1) {
        fadeOut(1, 0.39999998f, 0);
        setNowLoadingMessageDisplayFlag(1);
    } else if (r != 2) {
        fadeOut(1, 0.39999998f, 0);
    }
    p = (char *)&gcGlobalVar + 0x2B0;
    SetCharacterObjDemoMotionMode(SCRGetFirstObj(p), 0, 10.0f, 0);
    *(int *)(GetScriptCharacterClass(SCRGetFirstObj(p)) + 0x1204) = 0;
    SetCharacterObjDemoMotionMode(SCRGetFirstObj(p + 4), 0, 10.0f, 0);
    *(int *)(GetScriptCharacterClass(SCRGetFirstObj(p + 4)) + 0x1204) = 0;
    isysRequestDeleteObj((void *)work[1]);
    FinishDemoCameraOrient((void *)work[0]);
    demoManEnd(*(void **)(GameObject_DEMO_TITLE_STARTER + 8));
    opflowTitleDmoeEnd();
}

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

/* The gcGlobalVar +0x1AC wait loop tests through the address computed for the
 * first test and then loops on a copy made by an empty asm, so the base is
 * computed in $v0 and copied to $s0 in the branch delay slot. */
void demo_title(void)
{
    int flag;
    register int s2 REGPIN("$18") = *(int *)(GameObject_DEMO_TITLE_STARTER + 8);
    int s4 = (int)isysGetThisSubThread();
    register char *s0 REGPIN("$16");
    register char *s1 REGPIN("$17");
    register char *lay REGPIN("$18");
    int *s5;
    float t, f21;
    register int cam REGPIN("$17");
#ifdef TARGET_PC
    /* The title menu reads p after this thread has ended: the PS2 leaves a dead
     * stack readable, the port frees it. */
    static int p;
    int q;
#else
    int p, q;
#endif
    register int one REGPIN("$19") = 1;

    s0 = (char *)iosCreatePartition(rootPtn, 0x3B);
    *(char **)(GetScriptLayoutClass(s4) + 0x2D4) = s0;
    SetScriptLayoutObjLetterProcMode(s4, 1);
    s1 = GetScriptLayoutClass(s4);
    s5 = (int *)_SCRMallocAlign(s0, 8, 0x10);
    *(int **)(s1 + 0x2D8) = s5;
    titleDemoFinishFlag = 0;
    demoManBootRequest(s2);
    while (demoManBootChk(s2) != one)
        scrRun();
    while (!opflowChkTitleDemoStart())
        scrRun();
    {
        char *gc = (char *)&gcGlobalVar;
        if (*(int *)(gc + 0x1AC)) {
            char *g2;
            ASM_COPY(g2, gc);
            do
                scrRun();
            while (*(int *)(g2 + 0x1AC));
        }
    }
    t = 1.0f;
    fadeIn(0, 0, t);
    cam = get_main_cameraman_camera_obj();
    lay = GetLayoutClass(s4);
    {
        float u;
        if (*(int *)(GetScriptLayoutClass(*(int *)(GameObject_DEMO_TITLE_STARTER + 8)) + 0x2DC))
            u = *(float *)(resourceData((unsigned int *)*(int *)(GetScriptLayoutClass(*(int *)(GameObject_DEMO_TITLE_STARTER + 8)) + 0x2DC)) + 0x10);
        else
            u = t;
        s5[0] = PlayDemoCameraOrient(cam, SDemoStationedMotOriData_TITLEDEMO_CAMERA + 4, (void *)((ObjLayout *)lay)->worldPos, s4, *(int *)(GameObject_DEMO_TITLE_STARTER + 8), u);
    }
    begin_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    s0 = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0);
    *(int *)(GetScriptCharacterClass(s0) + 0x1204) = 1;
    SetCharacterObjDemoMotionMode(s0, SDemoStationedMotOriData_TITLEDEMO_PLAYER + 4, 0.0f, (void *)GetLayoutClass(s4)->worldPos);
    isysAddGroupWithLinkParam((int)s0, s5[0], 0, 0);
    s0 = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B4);
    *(int *)(GetScriptCharacterClass(s0) + 0x1204) = 1;
    SetCharacterObjDemoMotionMode(s0, SDemoStationedMotOriData_TITLEDEMO_HORSE + 4, 0.0f, (void *)GetLayoutClass(s4)->worldPos);
    isysAddGroupWithLinkParam((int)s0, s5[0], 0, 0);
    s5[1] = _SCRStartLwsDemoOrient(s5[0], SDemoStationedMotOriData_TITLEDEMO_LWS + 4, (void *)GetLayoutClass(s4)->worldPos, s4);
    demoManStart(*(int *)(GameObject_DEMO_TITLE_STARTER + 8), s5[0]);
    SetScriptObjDeleteCallBackFunc(s4, (void *)titleDemoFinish, (int)s5);
    p = 1;
    _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_TITLE, s4, 0, 0, &p, 0);
    B_0019CF44 = 0;
    f21 = 0.0f;
    for (;;) {
        if (p) {
            if (padManagerData.on & 0x5040)
                f21 = 30.0f;
            if (0.0f < f21)
                { char *g = (char *)&gcGlobalVar; f21 -= *(float *)(g + 0x180); }
            if ((B_0019CF44 = opflowChkAbort()) != 0)
                goto end;
            if (CheckDemoCameraOrientFinished(s5[0]) && f21 <= 0.0f)
                goto end;
        }
        scrRun();
    }
end:
    titleDemoFinish((void *)s4, s5);
    p = 0;
    SetScriptObjDeleteCallBackFunc(s4, 0, 0);
}

#define SET_XYZ(x, y, z) ((unsigned EE_LONG)(x) | ((unsigned EE_LONG)(y) << 16) | ((unsigned EE_LONG)(z) << 32))
#define SET_RGBAQ(r, g, b, a, q) ((unsigned EE_LONG)(r) | ((unsigned EE_LONG)(g) << 8) | ((unsigned EE_LONG)(b) << 16) | ((unsigned EE_LONG)(a) << 24) | ((unsigned EE_LONG)(q) << 32))

/* Darkens the top of the screen under the title menu. */
static void drawTitleMenuShade(float alpha)
{
    int a = alpha * 64.0f;
    int x = -getDrawScreenWidth() / 2;
    int y = -getDrawScreenHeight() / 2;
    int x1 = -x;

    iosDlPushLayer(0x19);
    gsRegBegin();
    gsReg(0x47, 0x31001);
    gsReg(0x42, 0x8000000044);
    gsReg(0, 0x4C);
    gsReg(1, SET_RGBAQ(0, 0, 0, a, 0x3F800000));
    gsReg(4, SET_XYZ((x + 0x800) << 4, (y + 0x800) << 4, 0xFFFE524F));
    gsReg(4, SET_XYZ((x1 + 0x800) << 4, (y + 0x800) << 4, 0xFFFE524F));
    gsReg(1, SET_RGBAQ(0, 0, 0, 0, 0x3F800000));
    gsReg(4, SET_XYZ((x + 0x800) << 4, (y + 0x80 + 0x800) << 4, 0xFFFE524F));
    gsReg(4, SET_XYZ((x1 + 0x800) << 4, (y + 0x80 + 0x800) << 4, 0xFFFE524F));
    gsRegEnd();
    iosDlPopLayer();
}

void titlemenu(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    void *buf;
    int last;
    int i;
    int r;
    int idx;
    int layer;
    int flags;

    last = -1;
    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    ScrSpriteParamSetup(&local, parameters);
    buf = iosMallocAlign(rootPtn, 0x6C8, 0x10);
    for (i = 0; i < 2; i++) {
        r = mcGetInfo(i, 0);
        if (r == 0 || r == 2) {
            if (mcGetMainDataInfo(i, 0, buf) == 0) {
                idx = mcGetLastSaveGameDataIndex(buf);
                if (idx != -1) {
                    last = idx;
                }
            }
        }
    }
    iosFree(buf);
    if (mcGetGameClearFlag()) {
        layer = SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A68));
    } else {
        layer = SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A78));
    }
    D_0017B274 = 1;
    D_0017B278 = 0;
    D_0017B27C = 0;
    D_0017B280 = 1;
    SpriteMenuSetDispFlag(thread, layer, 1);
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A88)), 1);
    SpriteMenuSetLayer(thread, layer);
    if (last != -1) {
        if (layer == SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180A78))) {
            SpriteMenuSetDefaultSelectMenu(thread, layer,
                SpriteMenuGetMenuIdByHash(thread, MakeStrHashValue(RO_00180A78), MakeStrHashValue(RO_00180A98)));
        } else {
            SpriteMenuSetDefaultSelectMenu(thread, layer,
                SpriteMenuGetMenuIdByHash(thread, MakeStrHashValue(RO_00180A68), MakeStrHashValue(RO_00180AA8)));
        }
    }
    while (*local.active) {
        if (D_0017B280 == 1 && !titleDemoFinishFlag) {
            flags = 9;
        } else {
            flags = 0;
        }
        if (D_0017B278 == 0 && getFadeValue() == 0.0f) {
            PS2_CALL(menu->exec, thread, gcGlobalVar.speed, flags, 0, 0);
        }
        if (D_0017B27C == 0) {
            drawTitleMenuShade(menu->layers[layer].fade);
            menu->draw(thread);
        }
        scrRun();
    }
    SpriteMenuSetDispFlagAll(thread, 0);
    while (SpriteMenuIsFadeCheckAllLayer(thread)) {
        PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 0, 0, 0);
        drawTitleMenuShade(menu->layers[layer].fade);
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
}

int title_newfile(void)
{
    D_0017B274 = 0;
    D_0017B280 = 0;
    setGameHardMode(0);
    return scriptIntrSignal(ScrIntrDef_GAME_NEWSTART);
}

int title_newfile_hard(void)
{
    D_0017B274 = 0;
    D_0017B280 = 0;
    setGameHardMode(1);
    return scriptIntrSignal(ScrIntrDef_GAME_NEWSTART);
}

void title_loadfile(void)
{
    checkPointChangeHorse = spriteMenuObjPadChangeHorse();
    D_0017B278 = 1;
    bootMemoryCardLoadScriptNoBlock(titleLoadResult, opflowCompareOptionData);
}

void title_options(void *m)
{
    SpriteMenu *s = GetSpriteMenuClass(m);
    int done;
    int r;

    PauseGame(1);
    done = 0;
    r = 0;
    OptionMenuStart(&done, &r);
    while (done == 0) {
        drawTitleMenuShade(s->layers[SpriteMenuGetSelectLayer(m)].fade);
        s->draw(m);
        scrRun();
    }
    ReleaseGame(1);
}

/* Memory card load result. */
static void titleLoadResult(int ok)
{
    if (ok != 0) {
        D_0017B27C = 1;
        D_0017B274 = 0;
        scriptIntrSignal(ScrIntrDef_GAME_LOADSTART);
    } else {
        D_0017B278 = 0;
    }
}
