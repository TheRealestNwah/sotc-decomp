/* Option menu (GAMECORE): loads and applies the saved options, and runs the option menu script with its pages
   (top, screen position, progressive-scan test, button config). */

#include "port.h"
#include "gc_global.h"
#include "gamecore/option_menu.h"

extern int *_optionWorkPtr(int);
extern void setVibrationEnableWorkAdrs(int *);
extern void _SCRStartSpriteMenuAnim(int, int, int, int, int, int);
extern int ScriptSpriteMenuObjDef_SPRITE_OPTION;

extern OptionSave B_0018B6A8;
extern int B_0018B6B8;
extern int B_0018B700[16];
extern int (*D_0017AD70[])(void);
extern void (*D_0017ADA8[])(int);
extern int *D_0017ADE0[];
extern int D_0017AE18[16];
extern char *D_STR_0017AE58[];
extern int SeList_decide, SeList_cancel;
extern OptionBlock *PlayerControlButtonContext_control_default;

extern void *memcpy(void *, const void *, unsigned int);
extern int _optionWorkChk(int);
extern void _optionWorkSet(int, int);
extern void *getBrightness(void), *getScreenOffsetX(void), *getScreenOffsetY(void);
extern void *getFreeModeRevControlUD(void), *getFreeModeRevControlLR(void);
extern void *getFreeModeRevAngleVelRatio(void);
extern void *getSightOnRevCntrlUD(void), *getSightOnRevCntrlLR(void);
extern void setAspect(int);
extern int setSoundMode(int);
extern void setZoomKey(int), setInterestKey(int), setBossInterestKey(int);
extern int getZoomKey(void), getInterestKey(void), getBossInterestKey(void);
extern int *getProgressiveMode(void);
extern void graphFrameBufferReInitializeRequest(void);
extern void iosGsChangeScreenOffset(void);
extern void controllerAlertDisable(int);
extern int sePlaySystemSound(int);
extern int MakeStrHashValue(const char *);
extern int SpriteMenuGetLayerNoByHash(void *, int);
extern char *SpriteMenuGetLayerByHash(void *, int);
extern int SpriteMenuGetSelectLayer(); /* unprototyped: optionSliderPad's call passes no argument */
extern int SpriteMenuGetSelectMenuMode(void *);
extern int SpriteMenuGetSelectSubMenuId(void *);
extern int SpriteMenuGetPadEvent(void *);
extern int SpriteMenuGetPartsDefValueByHashStr(void *, const char *, const char *);
extern int SpriteMenuIsFadeCheckSelectLayer(void *);
extern void SpriteMenuSetDispFlag(void *, int, int);
extern void SpriteMenuSetLayer(void *, int);
extern void SpriteMenuSetLayerPriority(void *, int, int);
extern void SpriteMenuSetLayerPriorityAllLayer(void *, int);
extern void SpriteMenuSetPartsDefValueByHashStr(void *, const char *, const char *, int);
extern void SpriteMenuSetSelectMenuId(void *, int);
extern void SpriteMenuSetSelectMenuMode(void *, int);
extern void SpriteMenuSetSelectSubMenuId(void *, int);
extern void SpriteMenuSetSliderValueByHashStr(void *, const char *, const char *, int);
extern void SpriteSubMenuSetPadEventCallback(void *, int, void *);
extern void *isysGetThisSubThread(void);
extern SpriteMenu *GetSpriteMenuClass(void *);
extern void ScrSpriteParamSetup(SpriteParam *, SpriteParam *);
extern void ScrSpriteParamEnd(SpriteParam *, int);
extern void *texSearchMopByName(char *);
extern float texAnimationOne(void *, float, float);
extern void scrRun(void);

#define LAYER(m, s) SpriteMenuGetLayerNoByHash(m, MakeStrHashValue(s))

void optionMenuParamSetDefault(void)
{
    GcGlobalVar *defaults = &gcGlobalVar;
    _optionWorkSet(0x11, 1);
    _optionWorkSet(3, 0);
    setVibrationEnableWorkAdrs(_optionWorkPtr(0x11));
    _optionWorkSet(1, *(int *)getBrightness());
    _optionWorkSet(4, *(int *)getScreenOffsetX());
    _optionWorkSet(5, *(int *)getScreenOffsetY());
    _optionWorkSet(2, 0);
    _optionWorkSet(6, 0);
    setAspect(-1);
    _optionWorkSet(0x12, *(int *)getFreeModeRevControlUD());
    _optionWorkSet(0x13, *(int *)getFreeModeRevControlLR());
    _optionWorkSet(0x14, *(int *)getFreeModeRevAngleVelRatio());
    _optionWorkSet(0x15, *(int *)getSightOnRevCntrlUD());
    _optionWorkSet(0x16, *(int *)getSightOnRevCntrlLR());
    _optionWorkSet(7, defaults->button[6]);
    _optionWorkSet(8, defaults->button[2]);
    _optionWorkSet(9, defaults->button[4]);
    _optionWorkSet(10, defaults->button[3]);
    _optionWorkSet(11, defaults->button[5]);
    _optionWorkSet(12, defaults->button[7]);
    _optionWorkSet(13, defaults->button[8]);
    _optionWorkSet(14, defaults->button[9]);
    _optionWorkSet(15, defaults->button[0]);
    _optionWorkSet(16, defaults->button[1]);
}

void optionMenuParamSetLoadData(void)
{
    int *setting;
    setting = getBrightness();
    *setting = _optionWorkChk(1);
    setting = getScreenOffsetX();
    *setting = _optionWorkChk(4);
    setting = getScreenOffsetY();
    *setting = _optionWorkChk(5);
    setAspect(-1);
    setSoundMode(_optionWorkChk(3));
    setting = getFreeModeRevControlUD();
    *setting = _optionWorkChk(0x12);
    setting = getFreeModeRevControlLR();
    *setting = _optionWorkChk(0x13);
    setting = getFreeModeRevAngleVelRatio();
    *setting = _optionWorkChk(0x14);
    setting = getSightOnRevCntrlUD();
    *setting = _optionWorkChk(0x15);
    setting = getSightOnRevCntrlLR();
    *setting = _optionWorkChk(0x16);
    gcGlobalVar.button[6] = _optionWorkChk(7);
    gcGlobalVar.button[2] = _optionWorkChk(8);
    gcGlobalVar.button[4] = _optionWorkChk(9);
    gcGlobalVar.button[3] = _optionWorkChk(10);
    gcGlobalVar.button[5] = _optionWorkChk(11);
    gcGlobalVar.button[7] = _optionWorkChk(12);
    gcGlobalVar.button[8] = _optionWorkChk(13);
    gcGlobalVar.button[9] = _optionWorkChk(14);
    gcGlobalVar.button[0] = _optionWorkChk(15);
    gcGlobalVar.button[1] = _optionWorkChk(16);
    setZoomKey(_optionWorkChk(13));
    setInterestKey(_optionWorkChk(14));
    setBossInterestKey(_optionWorkChk(12));
}

/* Snapshots the current options into B_0018B6A8. */
static void optionSnapshotSave(void)
{
    B_0018B6A8.unk0[0] = D_0017AD70[0]();
    B_0018B6A8.unk0[1] = D_0017AD70[1]();
    B_0018B6A8.unk0[2] = D_0017AD70[2]();
    B_0018B6A8.unk0[3] = D_0017AD70[3]();
    B_0018B6A8.unk0[4] = D_0017AD70[4]();
    B_0018B6A8.unk0[5] = D_0017AD70[5]();
    B_0018B6A8.unk0[6] = D_0017AD70[6]();
    memcpy(B_0018B6A8.block.v, gcGlobalVar.button, sizeof(gcGlobalVar.button));
    B_0018B6A8.block.v[8] = getZoomKey();
    B_0018B6A8.block.v[9] = getInterestKey();
    B_0018B6A8.block.v[7] = getBossInterestKey();
    B_0018B6A8.unk44[0] = D_0017AD70[7]();
    B_0018B6A8.unk44[1] = D_0017AD70[8]();
    B_0018B6A8.unk44[2] = D_0017AD70[9]();
    B_0018B6A8.unk44[3] = D_0017AD70[10]();
    B_0018B6A8.unk44[4] = D_0017AD70[11]();
}

/* Reapplies the options snapshot. */
static void optionSnapshotApply(void)
{
    OptionSave *s = &B_0018B6A8;
    void (**f)(int) = D_0017ADA8;

    f[0](s->unk0[0]);
    f[1](s->unk0[1]);
    f[2](s->unk0[2]);
    f[3](s->unk0[3]);
    f[4](s->unk0[4]);
    f[5](s->unk0[5]);
    f[6](s->unk0[6]);
    *(OptionBlock *)gcGlobalVar.button = s->block;
    _optionWorkSet(7, s->block.v[6]);
    _optionWorkSet(8, s->block.v[2]);
    _optionWorkSet(9, s->block.v[4]);
    _optionWorkSet(10, s->block.v[3]);
    _optionWorkSet(11, s->block.v[5]);
    _optionWorkSet(12, s->block.v[7]);
    _optionWorkSet(13, s->block.v[8]);
    _optionWorkSet(14, s->block.v[9]);
    _optionWorkSet(15, s->block.v[0]);
    _optionWorkSet(16, s->block.v[1]);
    setZoomKey(_optionWorkChk(13));
    setInterestKey(_optionWorkChk(14));
    setBossInterestKey(_optionWorkChk(12));
    f[7](s->unk44[0]);
    f[8](s->unk44[1]);
    f[9](s->unk44[2]);
    f[10](s->unk44[3]);
    f[11](s->unk44[4]);
}

static const Keys RO_0017E070 = {{&B_0018B6A8.block.v[2], &B_0018B6A8.block.v[4], &B_0018B6A8.block.v[5],
                                 &B_0018B6A8.block.v[3], &B_0018B6A8.block.v[6], &B_0018B6A8.block.v[7],
                                 &B_0018B6A8.block.v[0], &B_0018B6A8.block.v[1], &B_0018B6A8.block.v[9],
                                 &B_0018B6A8.block.v[8]}};

/* Hides the option menu, closes it and reapplies the saved options. */
static inline void closeOption(void *menu, int *work)
{
    SpriteMenuSetDispFlag(menu, LAYER(menu, "OPTION_TOP"), 0);
    SpriteMenuSetDispFlag(menu, LAYER(menu, "OPTION_BG"), 0);
    work[3] = 3;
    optionSnapshotApply();
}

/* Option menu callback: opens the screen-position or button-config page, or closes the menu on cancel. */
static void optionTopPad(void *menu, int *work, unsigned int flags, unsigned int sel)
{
    unsigned int i, j;

    if (flags & 1) {
        switch (sel) {
        case 0:
        case 8:
            SpriteMenuSetSelectSubMenuId(menu, *D_0017ADE0[sel]);
            break;
        case 1:
            SpriteMenuSetDispFlag(menu, LAYER(menu, "OPTION_TOP"), 0);
            SpriteMenuSetDispFlag(menu, LAYER(menu, "SCR_POS_CURSOR"), 1);
            SpriteMenuSetLayer(menu, LAYER(menu, "SCR_POS_CURSOR"));
            break;
        case 11: {
            char *bc = "BUTTON_CONFIG";
            SpriteMenuSetDispFlag(menu, LAYER(menu, "OPTION_TOP"), 0);
            for (i = 0; i < 16; i++) {
                for (j = 0; j < 16; j++) {
                    if (D_0017AE18[j] == i) {
                        B_0018B700[i] = j;
                        break;
                    }
                }
            }
            for (i = 0; i < 10; i++) {
                Keys keys = RO_0017E070;
                int *t = D_0017AE18;
                SpriteMenuSetPartsDefValueByHashStr(menu, bc, D_STR_0017AE58[i], t[*keys.p[i]]);
            }
            SpriteMenuSetDispFlag(menu, LAYER(menu, "BUTTON_CONFIG"), 1);
            SpriteMenuSetLayer(menu, LAYER(menu, "BUTTON_CONFIG"));
        }
            break;
        default:
            if (D_0017ADE0[sel])
                SpriteMenuSetSelectSubMenuId(menu, *D_0017ADE0[sel]);
            break;
        case 12:
            closeOption(menu, work);
            break;
        }
    } else if (flags & 2) {
        if (SpriteMenuGetSelectMenuMode(menu) != 1) {
            closeOption(menu, work);
        }
    } else if (flags & 0x200) {
        if (SpriteMenuGetSelectMenuMode(menu) != 1) {
            sePlaySystemSound(SeList_cancel);
            closeOption(menu, work);
            if (work[7])
                *(int *)work[7] = 1;
        }
    }
}

/* Screen-position page callback. */
static void optionScreenPosPad(void *menu, int *p, unsigned flags)
{
    if (flags & 1) {
        sePlaySystemSound(SeList_decide);
        B_0018B6A8.unk0[1] += p[1];
        B_0018B6A8.unk0[2] += p[2];
        p[2] = 0;
        p[1] = 0;
        SpriteMenuSetDispFlag(menu, LAYER(menu, "SCR_POS_CURSOR"), 0);
        SpriteMenuSetDispFlag(menu, LAYER(menu, "OPTION_TOP"), 1);
        SpriteMenuSetLayer(menu, LAYER(menu, "OPTION_TOP"));
        D_0017ADA8[1](B_0018B6A8.unk0[1]);
        D_0017ADA8[2](B_0018B6A8.unk0[2]);
        iosGsChangeScreenOffset();
        return;
    }
    if (flags & 2) {
        sePlaySystemSound(SeList_cancel);
        B_0018B6A8.unk0[1] += p[1];
        B_0018B6A8.unk0[2] += p[2];
        p[2] = 0;
        p[1] = 0;
        SpriteMenuSetDispFlag(menu, LAYER(menu, "SCR_POS_CURSOR"), 0);
        SpriteMenuSetDispFlag(menu, LAYER(menu, "OPTION_TOP"), 1);
        SpriteMenuSetLayer(menu, LAYER(menu, "OPTION_TOP"));
        D_0017ADA8[1](B_0018B6A8.unk0[1]);
        D_0017ADA8[2](B_0018B6A8.unk0[2]);
        iosGsChangeScreenOffset();
        return;
    }
}

/* Progressive-scan prompt page callback. */
static void optionProgressiveAlertPad(void *menu, int *x, unsigned flags, int mode)
{
    if (flags & 1) {
        switch (mode) {
        case 0:
        {
            SpriteMenuSetDispFlag(menu, LAYER(menu, "PROGRESSIVE_ALERT"), 0);
            controllerAlertDisable(1);
            SpriteMenuSetDispFlag(menu, LAYER(menu, "PROGRESSIVE_TEST"), 1);
            SpriteMenuSetLayer(menu, LAYER(menu, "PROGRESSIVE_TEST"));
            SpriteMenuSetSelectMenuId(menu, 0);
            *(float *)(x + 5) = gcGlobalVar.realTime;
            if (*getProgressiveMode() != 1) {
                *getProgressiveMode() = 1;
                graphFrameBufferReInitializeRequest();
            }
            B_0018B6B8 = 1;
            SpriteMenuSetSelectSubMenuId(menu, 1);
            *(float *)(x + 6) = gcGlobalVar.realTime;
            return;
        }
        case 1:
        {
            SpriteMenuSetDispFlag(menu, LAYER(menu, "PROGRESSIVE_ALERT"), 0);
            SpriteMenuSetLayer(menu, LAYER(menu, "OPTION_TOP"));
            x[4] &= -5;
            if (*getProgressiveMode() != 0) {
                *getProgressiveMode() = 0;
                graphFrameBufferReInitializeRequest();
            }
            B_0018B6B8 = 0;
            SpriteMenuSetSelectSubMenuId(menu, 0);
            return;
        }
        }
        return;
    }
    if (flags & 2) {
        SpriteMenuSetDispFlag(menu, LAYER(menu, "PROGRESSIVE_ALERT"), 0);
        SpriteMenuSetLayer(menu, LAYER(menu, "OPTION_TOP"));
        x[4] &= -5;
        if (*getProgressiveMode() != 0) {
            *getProgressiveMode() = 0;
            graphFrameBufferReInitializeRequest();
        }
        B_0018B6B8 = 0;
        SpriteMenuSetSelectSubMenuId(menu, 0);
        return;
    }
}

/* Progressive-scan test page callback. */
static void optionProgressiveTestPad(void *menu, int *x, unsigned flags, int mode)
{
    if (flags & 1) {
        if (mode != 0) {
            if (mode == 1) {
                controllerAlertDisable(0);
                SpriteMenuSetDispFlag(menu, LAYER(menu, "PROGRESSIVE_TEST"), 0);
                SpriteMenuSetLayer(menu, LAYER(menu, "OPTION_TOP"));
                x[4] &= -5;
            }
        } else {
            controllerAlertDisable(0);
            SpriteMenuSetDispFlag(menu, LAYER(menu, "PROGRESSIVE_TEST"), 0);
            SpriteMenuSetLayer(menu, LAYER(menu, "OPTION_TOP"));
            /* The union store keeps the float load below it, like the Original. */
            ((union { int i; float f; } *)&x[4])->i &= -5;
            *(float *)(x + 5) = gcGlobalVar.realTime - 3.0f + 1.0f;
            if (*getProgressiveMode() != 0) {
                *getProgressiveMode() = 0;
                graphFrameBufferReInitializeRequest();
            }
            B_0018B6B8 = 0;
            SpriteMenuSetSelectSubMenuId(menu, 0);
        }
        return;
    }
    if (flags & 2) {
        controllerAlertDisable(0);
        SpriteMenuSetDispFlag(menu, LAYER(menu, "PROGRESSIVE_TEST"), 0);
        SpriteMenuSetLayer(menu, LAYER(menu, "OPTION_TOP"));
        ((union { int i; float f; } *)&x[4])->i &= -5;
        *(float *)(x + 5) = gcGlobalVar.realTime - 3.0f + 1.0f;
        if (*getProgressiveMode() != 0) {
            *getProgressiveMode() = 0;
            graphFrameBufferReInitializeRequest();
        }
        B_0018B6B8 = 0;
        SpriteMenuSetSelectSubMenuId(menu, 0);
        return;
    }
}

static inline int *keyOf(int i)
{
    Keys k = RO_0017E070;

    return k.p[i];
}

/* Reading the default key through an inline call moves the case 10 loop's load like the Original (18 -> 17). */
static inline int keyValue(int *p)
{
    return *p;
}

/* Reads the edited keys back from the page. As an inline function its local copy of the
   key table gets its own frame slot (sp+0x30), whose address is set before the loop like
   the Original's, instead of being hoisted out of it after i = 0. */
static inline void readKeys(void *menu)
{
    unsigned int i;
    char *bc = "BUTTON_CONFIG";

    for (i = 0; i < 10; i++) {
        int v = SpriteMenuGetPartsDefValueByHashStr(menu, bc, D_STR_0017AE58[i]);
        Keys k = RO_0017E070;
        *k.p[i] = B_0018B700[v];
    }
}

/* Button-config page callback: confirms a row, restores the defaults or applies the edited keys. */
static void optionButtonConfigPad(void *menu, unsigned int flags, unsigned int sel)
{
    unsigned int i;

    if (flags & 1) {
        switch (sel) {
        case 10: {
            char *bc = "BUTTON_CONFIG";
            unsigned int i, j; /* case 10's own counters give i $s0 like the Original (17 -> 6) */
            B_0018B6A8.block = *PlayerControlButtonContext_control_default;
            for (i = 0; i < 16; i++) {
                for (j = 0; j < 16; j++) {
                    if (D_0017AE18[j] == i) {
                        B_0018B700[i] = j;
                        break;
                    }
                }
            }
            for (i = 0; i < 10; i++) {
                Keys k0 = RO_0017E070;
                SpriteMenuSetPartsDefValueByHashStr(menu, bc, D_STR_0017AE58[i], D_0017AE18[keyValue(k0.p[i])]);
            }
        }
            break;
        case 11: {
            readKeys(menu);
            SpriteMenuSetDispFlag(menu, LAYER(menu, "BUTTON_CONFIG"), 0);
            SpriteMenuSetDispFlag(menu, LAYER(menu, "OPTION_TOP"), 1);
            SpriteMenuSetLayer(menu, LAYER(menu, "OPTION_TOP"));
        }
            break;
        default:
            SpriteMenuSetDispFlag(menu, LAYER(menu, "BUTTON_SELECT_WINDOW"), 1);
            SpriteMenuSetLayer(menu, LAYER(menu, "BUTTON_SELECT_WINDOW"));
            {
                int *p = keyOf(sel);
                SpriteMenuSetSelectMenuId(menu, D_0017AE18[*p]);
            }
            break;
        }
    } else if (flags & 2) {
        char *bc = "BUTTON_CONFIG";
        for (i = 0; i < 10; i++) {
            int v = SpriteMenuGetPartsDefValueByHashStr(menu, bc, D_STR_0017AE58[i]);
            Keys k0 = RO_0017E070;
            *k0.p[i] = B_0018B700[v];
        }
        SpriteMenuSetDispFlag(menu, LAYER(menu, "BUTTON_CONFIG"), 0);
        SpriteMenuSetDispFlag(menu, LAYER(menu, "OPTION_TOP"), 1);
        SpriteMenuSetLayer(menu, LAYER(menu, "OPTION_TOP"));
    }
}

/* Button-select window callback: swaps the chosen button with the row that already used it. */
static void optionButtonSelectPad(void *menu, int val)
{
    int *f;
    char **p;
    int cur;
    unsigned i = 0;
    int v;
    f = (int *)(SpriteMenuGetLayerByHash(menu, MakeStrHashValue("BUTTON_CONFIG")) + 0x34);
    v = SpriteMenuGetPartsDefValueByHashStr(menu, "BUTTON_CONFIG", D_STR_0017AE58[(f[1] << 11) >> 22]);
    p = D_STR_0017AE58;
    cur = v;
    while (i < 10) {
        i++;
        if (SpriteMenuGetPartsDefValueByHashStr(menu, "BUTTON_CONFIG", *p) == val) {
            SpriteMenuSetPartsDefValueByHashStr(menu, "BUTTON_CONFIG", *p, cur);
            break;
        }
        p++;
    }
    SpriteMenuSetPartsDefValueByHashStr(menu, "BUTTON_CONFIG", D_STR_0017AE58[(f[1] << 11) >> 22], val);
}

/* Dispatches a menu event to the callback of the selected page. */
static void optionMenuPad(void *menu, int *a1, unsigned a2, int a3)
{
    if (SpriteMenuGetSelectLayer(menu) == LAYER(menu, "OPTION_TOP")) {
        optionTopPad(menu, a1, a2, a3);
        return;
    }
    if (SpriteMenuGetSelectLayer(menu) == LAYER(menu, "SCR_POS_CURSOR")) {
        optionScreenPosPad(menu, a1, a2);
        return;
    }
    if (SpriteMenuGetSelectLayer(menu) == LAYER(menu, "PROGRESSIVE_ALERT")) {
        optionProgressiveAlertPad(menu, a1, a2, a3);
        return;
    }
    if (SpriteMenuGetSelectLayer(menu) == LAYER(menu, "PROGRESSIVE_TEST")) {
        optionProgressiveTestPad(menu, a1, a2, a3);
        return;
    }
    if (SpriteMenuGetSelectLayer(menu) == LAYER(menu, "BUTTON_CONFIG")) {
        optionButtonConfigPad(menu, a2, a3);
        return;
    }
    if (SpriteMenuGetSelectLayer(menu) == LAYER(menu, "BUTTON_SELECT_WINDOW")) {
        if (!(a2 & 3)) return;
        SpriteMenuSetDispFlag(menu, LAYER(menu, "BUTTON_SELECT_WINDOW"), 0);
        SpriteMenuSetDispFlag(menu, LAYER(menu, "BUTTON_CONFIG"), 1);
        SpriteMenuSetLayer(menu, LAYER(menu, "BUTTON_CONFIG"));
        optionButtonSelectPad(menu, a3);
        return;
    }
}

static void optionSliderPad(void *menu, int *x, unsigned flags, int mode, int value)
{
    if (flags & 1)
        return;
    if (!(flags & 0x30))
        return;
    if (SpriteMenuGetSelectLayer(PS2_IMPLICIT(menu)) != LAYER(menu, "OPTION_TOP"))
        return;
    switch (mode) {
    case 0:
    case 8:
        if (D_0017ADE0[mode] != 0)
            *D_0017ADE0[mode] = value;
        optionSnapshotApply();
        return;
    case 3:
    {
        int **b = D_0017ADE0;
        int **p = b + 3;
        if (*p != 0)
            **p = SpriteMenuGetSelectSubMenuId(menu);
        SpriteMenuSetSelectMenuMode(menu, 0);
        if (**p == 1) {
            x[4] |= 4;
            SpriteMenuSetLayer(menu, LAYER(menu, "PROGRESSIVE_ALERT"));
            SpriteMenuSetDispFlag(menu, LAYER(menu, "PROGRESSIVE_ALERT"), 1);
            SpriteMenuSetSelectMenuId(menu, 1);
            return;
        }
        *(float *)(x + 5) = gcGlobalVar.realTime - 3.0f + 1.0f;
        if (*getProgressiveMode() != 0) {
            *getProgressiveMode() = 0;
            graphFrameBufferReInitializeRequest();
        }
        B_0018B6B8 = 0;
        SpriteMenuSetSelectSubMenuId(menu, 0);
        return;
    }
    default:
        if (D_0017ADE0[mode] != 0)
            *D_0017ADE0[mode] = SpriteMenuGetSelectSubMenuId(menu);
        return;
    }
}

/* Option menu update: dims unselected values on the top page, moves the screen offset on the position page (clamped
   to +-10) and closes the progressive-scan test after 15 seconds. */
static void optionMenuUpdate(void *menu, MenuInfo *info, int *work)
{
    if (SpriteMenuGetSelectLayer(menu) == LAYER(menu, "OPTION_TOP")) {
        MenuGroup *g = &info->groups[info->cur];
        int i;

        if (g->type) {
            for (i = 0; i < g->n; i++) {
                MenuItem *it = &g->items[i];
                MenuPart *p = it->part;
                if (p->idx != -1 && p->val != -1 && !(p->flags & 0x100)) {
                    int *v = D_0017ADE0[p->idx];
                    if (v) {
                        it->alpha.f = (*v == p->val) ? 1.0f : 0.5f;
                    }
                }
            }
        }
    } else if (SpriteMenuGetSelectLayer(menu) == LAYER(menu, "SCR_POS_CURSOR")) {
        int pad = SpriteMenuGetPadEvent(menu);
        int x = work[1];
        int y = work[2];

        if (pad & 4)
            work[2]--;
        if (pad & 8)
            work[2]++;
        if (pad & 0x10)
            work[1]--;
        if (pad & 0x20)
            work[1]++;
        if (B_0018B6A8.unk0[1] + work[1] < -10)
            work[1] = -10 - B_0018B6A8.unk0[1];
        if (B_0018B6A8.unk0[1] + work[1] > 10)
            work[1] = 10 - B_0018B6A8.unk0[1];
        if (B_0018B6A8.unk0[2] + work[2] < -10)
            work[2] = -10 - B_0018B6A8.unk0[2];
        if (B_0018B6A8.unk0[2] + work[2] > 10)
            work[2] = 10 - B_0018B6A8.unk0[2];
        D_0017ADA8[1](B_0018B6A8.unk0[1] + work[1]);
        D_0017ADA8[2](B_0018B6A8.unk0[2] + work[2]);
        if (x != work[1] || y != work[2])
            iosGsChangeScreenOffset();
    } else if (SpriteMenuGetSelectLayer(menu) == LAYER(menu, "BUTTON_SELECT_WINDOW")) {
    } else if (SpriteMenuGetSelectLayer(menu) == LAYER(menu, "PROGRESSIVE_ALERT")) {
    } else if (SpriteMenuGetSelectLayer(menu) == LAYER(menu, "PROGRESSIVE_TEST")) {
        if (gcGlobalVar.realTime - *(float *)&work[6] >= 15.0f) {
            controllerAlertDisable(0);
            SpriteMenuSetDispFlag(menu, LAYER(menu, "PROGRESSIVE_TEST"), 0);
            SpriteMenuSetLayer(menu, LAYER(menu, "OPTION_TOP"));
            /* The union access keeps the gcGlobalVar.time load below this store, like the Original. */
            ((union { int i; float f; } *)&work[4])->i &= -5;
            *(float *)&work[5] = gcGlobalVar.realTime - 3.0f + 1.0f;
            if (*getProgressiveMode() != 0) {
                *getProgressiveMode() = 0;
                graphFrameBufferReInitializeRequest();
            }
            B_0018B6B8 = 0;
            SpriteMenuSetSelectSubMenuId(menu, 0);
        }
    }
}

static int optionMenuStep(void *menu, void *arg, OptionMenu *w)
{
    int ret = 0;

    switch (w->state) {
    case 1:
        SpriteSubMenuSetPadEventCallback(menu, LAYER(menu, "OPTION_TOP"), optionSliderPad);
        SpriteMenuSetLayerPriorityAllLayer(menu, 4);
        SpriteMenuSetLayerPriority(menu, LAYER(menu, "OPTION_BG"), 3);
        SpriteMenuSetSliderValueByHashStr(menu, "OPTION_TOP", "OPTIONS_SLIDER_BRIGHTNESS", *D_0017ADE0[0]);
        SpriteMenuSetSliderValueByHashStr(menu, "OPTION_TOP", "OPTIONS_SLIDER_CAMCONTSPEED", *D_0017ADE0[8]);
        SpriteMenuSetDispFlag(menu, LAYER(menu, "OPTION_BG"), 1);
        SpriteMenuSetDispFlag(menu, LAYER(menu, "OPTION_TOP"), 1);
        SpriteMenuSetLayer(menu, LAYER(menu, "OPTION_TOP"));
        w->state = 2;
        break;
    case 2:
        optionMenuUpdate(menu, arg, (int *)w);
        break;
    case 3:
        if (!SpriteMenuIsFadeCheckSelectLayer(menu)) {
            w->state = 0;
            ret = 1;
        }
        break;
    }
    return ret;
}

void optionMenuScript(SpriteParam *parameters)
{
    OptionMenu om;
    SpriteParam local;
    void *thread;
    SpriteMenu *menu;
    GcGlobalVar *g;
    void *mop;
    float anim;
    int ready;

    thread = isysGetThisSubThread();
    anim = 0.0f;
    menu = GetSpriteMenuClass(thread);
    ScrSpriteParamSetup(&local, parameters);
    g = &gcGlobalVar;
    om.state = 1;
    om.unk4 = 0;
    om.unk8 = 0;
    om.unk10 = 0;
    om.time = g->realTime;
    om.start = g->realTime - 3.0f;
    om.thread = thread;
    om.result = local.result;
    if (local.result != 0) {
        *local.result = 0;
    }
    optionSnapshotSave();
    mop = texSearchMopByName("menu_sandstorm");
    while (1) {
        ready = 3.0f <= gcGlobalVar.realTime - om.start;
        if (optionMenuStep(thread, menu, &om)) {
            break;
        }
        PS2_CALL(menu->exec, thread, gcGlobalVar.realDelta, ready | om.unk10, optionMenuPad, &om);
        menu->draw(thread);
        anim = texAnimationOne(mop, anim, gcGlobalVar.realDelta);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
}

static int func_00074708(void)
{
    return _optionWorkChk(1);
}

static int T_00074720(void)
{
    return _optionWorkChk(4);
}

static int T_00074738(void)
{
    return _optionWorkChk(5);
}

static int T_00074750(void)
{
    return _optionWorkChk(2);
}

static int T_00074768(void)
{
    return _optionWorkChk(6);
}

static int T_00074780(void)
{
    return _optionWorkChk(17);
}

static int T_00074798(void)
{
    return _optionWorkChk(22);
}

static int T_000747B0(void)
{
    return _optionWorkChk(21);
}

static int T_000747C8(void)
{
    return _optionWorkChk(19);
}

static int T_000747E0(void)
{
    return _optionWorkChk(18);
}

static int T_000747F8(void)
{
    return _optionWorkChk(20);
}

static void T_00074810(int v)
{
    _optionWorkSet(1, v);
    *(int *)getBrightness() = v;
}

static void func_00074848(int value)
{
    _optionWorkSet(4, value);
    *(int *)getScreenOffsetX() = value;
}

static void func_00074880(int value)
{
    _optionWorkSet(5, value);
    *(int *)getScreenOffsetY() = value;
}

static void func_000748B8(int v)
{
    _optionWorkSet(2, v);
    setAspect(v);
}

static void T_000748E8(int v)
{
    _optionWorkSet(6, v);
    setAspect(v);
}

static void T_00074918(int v)
{
    _optionWorkSet(0x11, v);
}

static void T_00074938(int v)
{
    _optionWorkSet(0x16, v);
    *(int *)getSightOnRevCntrlLR() = v;
}

static void func_00074970(int value)
{
    _optionWorkSet(21, value);
    *(int *)getSightOnRevCntrlUD() = value;
}

static void func_000749A8(int value)
{
    _optionWorkSet(19, value);
    *(int *)getFreeModeRevControlLR() = value;
}

static void func_000749E0(int value)
{
    _optionWorkSet(18, value);
    *(int *)getFreeModeRevControlUD() = value;
}

static void func_00074A18(int value)
{
    _optionWorkSet(20, value);
    *(int *)getFreeModeRevAngleVelRatio() = value;
}

static int func_00074A50(void)
{
    return _optionWorkChk(3);
}

void OptionMenuStart(int a, int b)
{
    _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_OPTION, 0, 0, a, 0, b);
}
