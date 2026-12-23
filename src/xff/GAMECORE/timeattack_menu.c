/* Time attack menu scripts: the TIME_ATTACK_* sprite menu layers (in, pause, retry, end, over and the timer), their
   state checks and the pause/end/timer per-frame callbacks. First part of the GAMECORE Source group
   timeAttackTimeScriptEnd .. title_options; replay_title_menu.c holds the rest. The group is split in two because its
   two switch jump tables (0x180800 and 0x180A20) sit 0x220 bytes apart in .rodata with the layer name strings
   between them, so one object can't place both. The strings are referenced by their Placeholder names: the
   Original's string literals are laid out in an order the text order doesn't give (the TIME_ATTACK_IN strings of
   func_000C8628 come first), so C literals can't reproduce them yet. */
#include "port.h"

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

typedef struct {
    char pad0[0xC];
    int value;
} SpritePartsDef;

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

typedef struct {
    char pad0[0x14];
    int count;
    char pad18[0xAC];
    float normalTime; /* 0xC4 */
    float hardTime;   /* 0xC8 */
} BossStatus;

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
extern SpritePartsDef *SpriteMenuGetPartsDefByHash(unsigned char *menu, int layer, int name);
extern void SpriteMenuSetDispFlag(unsigned char *menu, int layer, int disp);
extern void SpriteMenuSetDispFlagAll(unsigned char *menu, int disp);
extern void SpriteMenuSetLayer(unsigned char *menu, int layer);
extern void SpriteMenuSetSelectMenuId(unsigned char *menu, int id);
extern int SpriteMenuIsFadeCheckAllLayer(unsigned char *menu);
extern void OptionMenuStart(int *done, int *result);
extern void scrRun(void);
extern int scriptIntrSignal(int intr);
extern BossStatus *time_attack_get_boss_status(void);
extern float time_attack_get_best_time(void);
extern int getGameHardMode(void);
extern float getDemoBarFade(void);
extern float getFadeValue(void);

extern int ScrIntrDef_MENU_CONTINUE;
extern int ScrIntrDef_TIMEATTACK_RETRY;
extern int ScrIntrDef_GAME_CANCEL;
extern GcGlobal gcGlobalVar;
extern PadData padManagerData;
extern TimeAttack g_TimeAttack;

/* Layer and item names in .rodata. */
extern const char RO_00180720[]; /* "TIME_ATTACK_IN" */
extern const char RO_00180740[]; /* "TIMEATTACK_IIE" */
extern const char RO_00180750[]; /* "TIME_ATTACK_PAUSE" */
extern const char RO_00180768[]; /* "TIMEATTACK_CONTINUE" */
extern const char RO_00180780[]; /* "TIMEATTACK_RETRY" */
extern const char RO_00180798[]; /* "TIMEATTACK_TIMEATTACK_END" */
extern const char RO_001807B8[]; /* "PAUSE_OPTIONS" */
extern const char RO_001807C8[]; /* "TIME_ATTACK_RETRY" */
extern const char RO_001807E0[]; /* "TIME_ATTACK_END" */
extern const char RO_001807F0[]; /* "TIMEATTACK_OVER" */
extern const char RO_00180838[]; /* "TIMEATTACK_OVER_BG" */
extern const char RO_00180850[]; /* "TIME_ATTACK_TIME" */
extern const char RO_00180868[]; /* "TIMEATTACK_PROGRESS_TIME" */
extern const char RO_00180888[]; /* "TIMEATTACK_REST_TIME" */
extern const char RO_001808A0[]; /* "TIMEATTACK_REGULATION_TIME" */
extern const char RO_001808C0[]; /* "TIMEATTACK_RECORD_TIME" */
extern const char RO_001808D8[]; /* "TIMEATTACK_BOSS_ICON_POS" */
extern const char RO_001808F8[]; /* "TIME_ATTACK_CHECK" */

/* In replay_title_menu.c (same Original source file). */
extern void timeAttackPauseScriptBegin(void);
extern void func_000C8480(void);
extern void func_000C84F8(void);
extern void func_000C8570(void);
extern void func_000C8628(unsigned char *menu, int *state, int flags, int id);
extern void func_000C8730(unsigned char *menu, int *state, int flags, int id);
extern void func_000C8810(unsigned char *menu, int *state, int flags, int id);
extern void func_000C8900(unsigned char *menu, int *state, int flags, int id);

float timeAttackTimeScriptEnd(void)
{
    g_TimeAttack.flags |= 0x20;
    return g_TimeAttack.elapsed;
}

/* Pause menu callback. */
static void timeAttackPausePad(unsigned char *menu, int *state, int flags, int id)
{
    if (flags & 1) {
        if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_00180750), MakeStrHashValue(RO_00180768))) {
            state[1] = 9;
        } else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_00180750), MakeStrHashValue(RO_00180780))) {
            state[1] = 3;
        } else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_00180750), MakeStrHashValue(RO_00180798))) {
            state[1] = 4;
        } else if (id == SpriteMenuGetMenuIdByHash(menu, MakeStrHashValue(RO_00180750), MakeStrHashValue(RO_001807B8))) {
            state[1] = 0x10;
        }
    } else if (flags & 2) {
        state[1] = 9;
    }
}

/* Pause menu check; jump table at 0x180800. */
static int timeAttackPauseStep(unsigned char *menu, TimeAttack *st)
{
    if (SpriteMenuIsFadeCheckAllLayer(menu))
        return 0;
    if (padManagerData.trig & 0x800)
        st->state = 9;
    switch (st->state) {
    case 13:
        if (SpriteMenuIsFadeCheckAllLayer(menu))
            break;
        SpriteMenuSetDispFlagAll(menu, 0);
        return 1;
    case 9:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180750)), 0);
        return 1;
    case 3:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180750)), 0);
        func_000C8480();
        return 1;
    case 4:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180750)), 0);
        func_000C84F8();
        return 1;
    case 16: {
        int done = 0;
        SpriteMenu *cls = GetSpriteMenuClass(menu);

        OptionMenuStart(&done, 0);
        while (!done) {
            cls->draw(menu);
            scrRun();
        }
        st->state = 2;
        break;
    }
    }
    if (st->flags & 4) {
        st->flags &= ~4;
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180750)), 0);
        return 1;
    }
    return 0;
}

/* End menu check. */
static int timeAttackEndStep(unsigned char *menu, TimeAttack *ta)
{
    switch (ta->state) {
    case 0xB:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_001807E0)), 0);
        return 1;
    case 2:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_001807E0)), 0);
        timeAttackPauseScriptBegin();
        return 1;
    case 0xA:
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_001807E0)), 0);
        func_000C8570();
        return 1;
    }
    if (ta->flags & 0x10) {
        ta->flags &= ~0x10;
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_001807E0)), 0);
        return 1;
    }
    return 0;
}

/* Timer update and check. */
static int timeAttackTimerStep(unsigned char *menu, TimeAttack *ta, int *state)
{
    int limit;
    int time;

    if (ta->active) {
        if (getDemoBarFade() == 1.0f && getFadeValue() == 0.0f) {
            ta->elapsed += gcGlobalVar.dt;
        }
        limit = ta->limit * 100.0f;
        time = ta->elapsed * 100.0f;
        SpriteMenuGetPartsDefByHash(menu, MakeStrHashValue(RO_00180850), MakeStrHashValue(RO_00180868))->value = time;
        SpriteMenuGetPartsDefByHash(menu, MakeStrHashValue(RO_00180850), MakeStrHashValue(RO_00180888))->value = limit - time;
    }
    if (ta->flags & 0x20) {
        ta->flags &= ~0x20;
        SpriteMenuSetDispFlag(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180850)), 0);
        return 1;
    }
    return 0;
}

static inline int timeAttackInCheck(unsigned char *thread, TimeAttack *ta)
{
    switch (ta->state) {
    case 8:
    case 0xD:
        if (!SpriteMenuIsFadeCheckAllLayer(thread)) {
            SpriteMenuSetDispFlagAll(thread, 0);
            return 1;
        }
    }
    if (ta->flags & 0x2) {
        ta->flags &= ~0x2;
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180720)), 0);
        return 1;
    }
    return 0;
}

void timeAttackInScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int layer;
    TimeAttack *ta;
    BossStatus *boss;
    SpritePartsDef *parts;
    float limit;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    ta = &g_TimeAttack;
    ScrSpriteParamSetup(&local, parameters);
    boss = time_attack_get_boss_status();
    if (getGameHardMode()) {
        limit = boss->hardTime;
    } else {
        limit = boss->normalTime;
    }
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180720)), 1);
    SpriteMenuSetLayer(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180720)));
    layer = MakeStrHashValue(RO_00180720);
    SpriteMenuSetSelectMenuId(thread, SpriteMenuGetMenuIdByHash(thread, layer, MakeStrHashValue(RO_00180740)));
    layer = MakeStrHashValue(RO_00180720);
    SpriteMenuGetPartsDefByHash(thread, layer, MakeStrHashValue(RO_001808A0))->value = limit * 100.0f;
    layer = MakeStrHashValue(RO_00180720);
    parts = SpriteMenuGetPartsDefByHash(thread, layer, MakeStrHashValue(RO_001808C0));
    parts->value = time_attack_get_best_time() * 100.0f;
    layer = MakeStrHashValue(RO_00180720);
    SpriteMenuGetPartsDefByHash(thread, layer, MakeStrHashValue(RO_001808D8))->value = boss->count - 1;
    if (time_attack_get_best_time() != 0.0f && time_attack_get_best_time() <= limit) {
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001808F8)), 1);
    }
    while (1) {
        PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, func_000C8628, ta);
        if (timeAttackInCheck(thread, ta)) {
            break;
        }
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
}

void timeAttackPauseScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int layer;
    TimeAttack *ta;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    ta = &g_TimeAttack;
    ScrSpriteParamSetup(&local, parameters);
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180750)), 1);
    SpriteMenuSetLayer(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180750)));
    layer = MakeStrHashValue(RO_00180750);
    SpriteMenuSetSelectMenuId(thread, SpriteMenuGetMenuIdByHash(thread, layer, MakeStrHashValue(RO_00180768)));
    while (PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, timeAttackPausePad, ta), !timeAttackPauseStep(thread, ta)) {
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
    if (ta->state < 3) {
    } else if (ta->state < 5) {
    } else if (ta->state == 9) {
        scriptIntrSignal(ScrIntrDef_MENU_CONTINUE);
    }
}

static inline int timeAttackRetryCheck(unsigned char *thread, TimeAttack *ta)
{
    switch (ta->state) {
    case 8:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807C8)), 0);
        return 1;
    case 2:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807C8)), 0);
        timeAttackPauseScriptBegin();
        return 1;
    }
    if (ta->flags & 0x8) {
        ta->flags &= ~0x8;
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807C8)), 0);
        return 1;
    }
    return 0;
}

void timeAttackRetryScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int layer;
    TimeAttack *ta;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    ta = &g_TimeAttack;
    ScrSpriteParamSetup(&local, parameters);
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807C8)), 1);
    SpriteMenuSetLayer(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807C8)));
    layer = MakeStrHashValue(RO_001807C8);
    SpriteMenuSetSelectMenuId(thread, SpriteMenuGetMenuIdByHash(thread, layer, MakeStrHashValue(RO_00180740)));
    while (1) {
        PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, func_000C8730, ta);
        if (timeAttackRetryCheck(thread, ta)) {
            break;
        }
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
    if (ta->state == 8) {
        scriptIntrSignal(ScrIntrDef_TIMEATTACK_RETRY);
    }
}

void timeAttackEndScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int layer;
    TimeAttack *ta;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    ta = &g_TimeAttack;
    ScrSpriteParamSetup(&local, parameters);
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807E0)), 1);
    SpriteMenuSetLayer(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807E0)));
    layer = MakeStrHashValue(RO_001807E0);
    SpriteMenuSetSelectMenuId(thread, SpriteMenuGetMenuIdByHash(thread, layer, MakeStrHashValue(RO_00180740)));
    while (PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, func_000C8810, ta), !timeAttackEndStep(thread, ta)) {
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
    if (ta->state == 0xB)
        scriptIntrSignal(ScrIntrDef_GAME_CANCEL);
}

static inline int timeAttackOverBGCheck(unsigned char *thread, TimeAttack *rp)
{
    switch (rp->state) {
    case 8:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180838)), 0);
        return 1;
    case 11:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180838)), 0);
        return 1;
    }
    if (rp->flags & 0x80) {
        rp->flags &= ~0x80;
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180838)), 0);
        return 1;
    }
    return 0;
}

void timeAttackOverBGScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    TimeAttack *rp;
    int saved;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    rp = &g_TimeAttack;
    saved = rp->busy;
    ScrSpriteParamSetup(&local, parameters);
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180838)), 1);
    while (1) {
        rp->busy = 1;
        PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, 0, rp);
        if (timeAttackOverBGCheck(thread, rp)) {
            break;
        }
        menu->draw(thread);
        scrRun();
    }
    rp->busy = saved;
    ScrSpriteParamEnd(&local, 1);
}

static inline int timeAttackOverAlertCheck(unsigned char *thread, TimeAttack *ta)
{
    switch (ta->state) {
    case 8:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807F0)), 0);
        return 1;
    case 4:
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807F0)), 0);
        ta->elapsed = 0;
        func_000C84F8();
        return 1;
    }
    if (ta->flags & 0x40) {
        ta->flags &= ~0x40;
        SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807F0)), 0);
        return 1;
    }
    return 0;
}

void timeAttackOverAlertScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int layer;
    TimeAttack *ta;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    ta = &g_TimeAttack;
    ScrSpriteParamSetup(&local, parameters);
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807F0)), 1);
    SpriteMenuSetLayer(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_001807F0)));
    layer = MakeStrHashValue(RO_001807F0);
    SpriteMenuSetSelectMenuId(thread, SpriteMenuGetMenuIdByHash(thread, layer, MakeStrHashValue(RO_00180780)));
    while (1) {
        PS2_CALL(menu->exec, thread, gcGlobalVar.speed, 1, func_000C8900, ta);
        if (timeAttackOverAlertCheck(thread, ta)) {
            break;
        }
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
}

void timeAttackTimeScript(SpriteParam *parameters)
{
    SpriteParam local;
    int state;
    unsigned char *thread;
    SpriteMenu *menu;
    int layer;
    TimeAttack *ta;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    state = 0;
    ta = &g_TimeAttack;
    ScrSpriteParamSetup(&local, parameters);
    layer = MakeStrHashValue(RO_00180850);
    SpriteMenuGetPartsDefByHash(thread, layer, MakeStrHashValue(RO_00180868))->value = 0;
    layer = MakeStrHashValue(RO_00180850);
    SpriteMenuGetPartsDefByHash(thread, layer, MakeStrHashValue(RO_00180888))->value = ta->limit * 100.0f;
    SpriteMenuSetDispFlag(thread, SpriteMenuGetLayerNoByHash(thread, MakeStrHashValue(RO_00180850)), 1);
    while (PS2_CALL(menu->exec, thread, gcGlobalVar.dt, 1, 0, ta), !timeAttackTimerStep(thread, ta, &state)) {
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
}
