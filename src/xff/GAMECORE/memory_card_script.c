/* The memory card script: the save and load menus run from game scripts and at boot, and the thread that
 * accesses the card for them. Needs -fno-strict-aliasing (config/ee_cflags.json).
 * saveMenuStep and loadMenuStep need mcGetSelectableSlot defined earlier in this file: their delay slots
 * depend on it. */
#include "port.h"
#include "script_ctrl_def.h"
#include "gc_global.h"
#include "gamecore/memory_card_script.h"
#include "vu0.h"
#ifdef TARGET_PC
extern void gStatChekcPointSaveHookPlayerHorsePos(void *, void *, void *, void *, int);
#endif

extern McWork B_0018AF98;
extern int (*B_0018B6A0)(void);
extern int D_0017AC40; /* 1 while the boot save menu runs, 2 while the load menu does */
extern int D_0017AD10; /* save menu mode */
extern int D_0017AD14;
extern int D_0017AD18; /* load menu mode */
extern float D_0017AD1C, D_0017AD20, D_0017AD24, D_0017AD28; /* map offset and its target */
extern int D_0017AD2C, D_0017AD30; /* place and area shown on the map */
extern char rootPtn[];
extern void *DldSysUndefSymbol;
extern SavePointList SH_SavePointDEFAULT;
extern int mcMainNeedCluster;
extern int SeList_cancel2;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerPrayEnd;
extern int ScriptSpriteMenuObjDef_SPRITE_SAVE;
extern int ScriptSpriteMenuObjDef_SPRITE_LOAD;
extern int vschedGameTimeExec;

/* Used by the inline helpers before its definition. */
static void loadMapSetPlace(void *, SavePoint *);

extern void *memset(void *, int, unsigned int);
extern unsigned char *isysGetThisSubThread(void);
extern SpriteMenu *GetSpriteMenuClass(unsigned char *);
extern int MakeStrHashValue(const char *);
extern int SpriteMenuGetLayerNoByHash(void *, int);
extern void SpriteMenuSetLayer(void *, int);
extern void SpriteMenuSetDispFlag(void *, int, int);
extern void SpriteMenuSetDispFlagByHash(void *, int, int);
extern void SpriteMenuSetDispFlagAll(void *, int);
extern int SpriteMenuIsFadeCheckSelectLayer(void *);
extern int SpriteMenuIsFadeCheckAllLayer(void *);
extern int SpriteMenuGetSelectMenuIdBySpriteMenuClass(SpriteMenu *);
extern void SpriteMenuSetLayerPriorityAllLayer(void *, int);
extern void SpriteMenuSetNumPartsFormatByPartsParam(void *, void *, int);
extern void SpriteMenuSetPartsDefValueByHashStr(void *, const char *, const char *, int);
extern void SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(void *, const char *, const char *, int);
extern void ScrSpriteParamSetup(SpriteParam *, SpriteParam *);
extern void ScrSpriteParamEnd(SpriteParam *, int);
extern void _SCRStartSpriteMenuAnim(int, int, void *, int *, int, void *);
extern void gcCreateScriptObj(void (*)(void), int, void *, int, int, int, const char *);
extern int _gcCreateChildScriptObj(void (*)(), void *, void *, int, int, int, const char *, void *);
extern void LoadWaitScript(void);
extern void LoadWaitCancel(int);
extern void setNowLoadingMessageDisplayFlag(int);
#ifdef TARGET_PC
#define setNowLoadingMessageDisplayFlag(a, ...) ((int (*)())setNowLoadingMessageDisplayFlag)(a, 0, 0, 0)
#endif
extern void fadeOut(float, int, int);
#ifdef TARGET_PC
#define fadeOut(a0, a1, a2) ((void (*)(int, int, float))fadeOut)(a1, a2, a0)
#endif
extern void scrRun(void);
extern void sePlaySystemSound(int);
extern void controllerAlertDisable(int);
extern void PauseGame(int);
extern void ReleaseGame(int);
extern void gameModeSet(int);
extern void gameModeCls(int);
extern void _gameFlagSet(int);
extern int _gameFlagChk(int);
extern void _gameFlagCls(int);
extern int getClearGameHotStartFlag(void);
extern SavePoint *gStatPlaceIdToSavePoint(int);
extern void gStatCheckPointSave(void);
extern EE_LONG *gStatGetOmakeStatAdrs(void);
extern void gstatBootMcCurSetLastSaveOmakeStat(void);
extern int getSavedPlaceId(void);
extern void setSavedPlaceId(int);
extern void YattsukeGetSeamlessAreaCenter(void *, int);
extern void getPosOnMap(const float *, float *, float *);
extern void setLoadMapOffset(float, float, int, int);
#ifdef TARGET_PC
#define setLoadMapOffset(a0, a1, a2, a3) ((void (*)(int, int, float, float))setLoadMapOffset)(a2, a3, a0, a1)
#endif
extern void *SCRGetFirstObj(void *);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern int mcGetInfo(int, int);
extern int mcGetMainDataInfo(int, int, void *);
extern int mcGetLastSaveGameDataIndex(void *);
extern int mcLoadGameData(int, int, int, void *);
extern int mcLoadOptionData(int, int);
extern int mcSaveGameData(int, int, int, void *, void *);
extern int mcFormat(int, int);
extern float mcGetProcessPer(void);
extern void mcReqSetWaitFunc(void (*)(void));

static inline int mcOk(int r)
{
    int ok;
    if (r == 0 || r == 2 || r == 3 || r == 5)
        ok = 1;
    else
        ok = 0;
    return ok;
}

static inline int mcNeedFormat(int r)
{
    int ok;
    if (r == 3 || r == 5)
        ok = 1;
    else
        ok = 0;
    return ok;
}

static void mcAccessThread(McWork *w)
{
    int i;
    int old;

    int saved;

    while (w->busy) {
        old = w->mask;
        switch (w->step) {
        case 1:
            for (i = 0; i < 2; i++) {
                if (mcOk(w->status[i] = mcGetInfo(i, 0)))
                    w->mask |= 1 << i;
                else
                    w->mask &= ~(1 << i);
            }
            if (old != w->mask)
                w->request = 1;
            break;
        case 2:
            w->percent.i = 0;
            for (i = 0; i < 2; i++) {
                if (mcOk(w->status[i] = mcGetInfo(i, 0)))
                    w->mask |= 1 << i;
                else
                    w->mask &= ~(1 << i);
            }
            goto done;
        case 3:
            w->percent.i = 0;
            if (mcOk(w->status[w->shift] = mcGetInfo(w->shift, 0))) {
                if ((w->status[w->shift] = mcGetMainDataInfo(w->shift, 0, &w->free)) == 0) {
                    w->slotNo = mcGetLastSaveGameDataIndex(&w->free);
                    if ((unsigned int)w->slotNo >= 10)
                        w->slotNo = 0;
                }
            }
            goto done;
        case 4:
            w->percent.i = 0;
            if (!mcOk(w->status[w->shift] = mcGetInfo(w->shift, 0)))
                goto fail;
            i = 0;
            if (B_0018B6A0 != 0)
                i = B_0018B6A0() == 0;
            if ((w->status[w->shift] = mcLoadGameData(w->shift, 0, w->slotNo, &w->free)) != 0)
                goto fail;
            if (i && mcLoadOptionData(w->shift, 0) != 0)
                goto fail;
        loaded:
            w->result = 1;
            goto done;
        case 5:
            w->percent.i = 0;
            if (!mcOk(w->status[w->shift] = mcGetInfo(w->shift, 0)))
                goto fail;
            saved = getSavedPlaceId();
            setSavedPlaceId(w->scriptParam != 0 ? w->scriptParam[1] : 99);
            if ((w->status[w->shift] = mcSaveGameData(w->shift, 0, w->slotNo, gStatGetOmakeStatAdrs(), &w->free)) != 0) {
                w->result = 0;
                w->slotNo = -1;
                setSavedPlaceId(saved);
                goto done;
            }
            gstatBootMcCurSetLastSaveOmakeStat();
            goto loaded;
        fail:
            w->result = 0;
            w->slotNo = -1;
            goto done;
        case 6:
            w->percent.i = 0;
            if (mcNeedFormat(w->status[w->shift] = mcGetInfo(w->shift, 0)))
                w->status[w->shift] = mcFormat(w->shift, 0);
            goto done;
        done:
            w->step = 0;
            w->timer = 1;
            break;
        }
        scrRun();
    }
}

/* The name and the part tables come between mcAccessThread's jump table and setSaveFileParts's strings in
 * the Original's .rodata, so they are defined here. */
static const char sMcCheckScriptName[] = "createMcCheckScript";

static char *sSlotChild1Names[10] = {
    "SP_POS0_child1",
    "SP_POS1_child1",
    "SP_POS2_child1",
    "SP_POS3_child1",
    "SP_POS4_child1",
    "SP_POS5_child1",
    "SP_POS6_child1",
    "SP_POS7_child1",
    "SP_POS8_child1",
    "SP_POS9_child1",
};

static char *sSlotChild3Names[10] = {
    "SP_POS0_child3",
    "SP_POS1_child3",
    "SP_POS2_child3",
    "SP_POS3_child3",
    "SP_POS4_child3",
    "SP_POS5_child3",
    "SP_POS6_child3",
    "SP_POS7_child3",
    "SP_POS8_child3",
    "SP_POS9_child3",
};

static char *sSlotChild4Names[10] = {
    "SP_POS0_child4",
    "SP_POS1_child4",
    "SP_POS2_child4",
    "SP_POS3_child4",
    "SP_POS4_child4",
    "SP_POS5_child4",
    "SP_POS6_child4",
    "SP_POS7_child4",
    "SP_POS8_child4",
    "SP_POS9_child4",
};

static char *sSlotChild5Names[10] = {
    "SP_POS0_child5",
    "SP_POS1_child5",
    "SP_POS2_child5",
    "SP_POS3_child5",
    "SP_POS4_child5",
    "SP_POS5_child5",
    "SP_POS6_child5",
    "SP_POS7_child5",
    "SP_POS8_child5",
    "SP_POS9_child5",
};

static char *sSlotChild2Names[10] = {
    "SP_POS0_child2",
    "SP_POS1_child2",
    "SP_POS2_child2",
    "SP_POS3_child2",
    "SP_POS4_child2",
    "SP_POS5_child2",
    "SP_POS6_child2",
    "SP_POS7_child2",
    "SP_POS8_child2",
    "SP_POS9_child2",
};

static int mcGetSelectableSlot(McWork *o)
{
    int i;
    int found;
    int s;
    int r;

    found = 0;
    if (o->shift != -1) {
        s = o->status[o->shift];
        if (s == 0) {
            for (i = 0; i < 10; i++) {
                if (o->slot[i].state == 1) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                r = o->slotNo;
                if (r < 0) {
                    r = 0;
                }
            } else {
                r = -1;
            }
        } else if (s == 1) {
            r = -3;
        } else if (s == 3 || s == 5) {
            r = -2;
        } else {
            r = -4;
        }
    } else {
        r = -3;
    }
    return r;
}

static inline int getLayerNo(void *menu, const char *name)
{
    if (name != 0)
        return SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(name));
    return -1;
}

static inline void hideLayer(void *menu, const char *name)
{
    SpriteMenuSetDispFlagByHash(menu, MakeStrHashValue(name), 0);
}

static inline void showLayer(void *menu, const char *name)
{
    SpriteMenuSetDispFlagByHash(menu, MakeStrHashValue(name), 1);
}

static inline void changeMode(void *menu, int mode, const char *name)
{
    int layer = getLayerNo(menu, name);

    D_0017AD18 = mode;
    if (layer != -1) {
        SpriteMenuSetLayer(menu, layer);
        SpriteMenuSetDispFlag(menu, layer, 1);
    }
}

static inline void changeSaveMode(void *menu, int mode, const char *name)
{
    int layer = getLayerNo(menu, name);

    D_0017AD10 = mode;
    if (layer != -1) {
        SpriteMenuSetLayer(menu, layer);
        SpriteMenuSetDispFlag(menu, layer, 1);
    }
}

static inline void changeSaveModeNoLayer(void *menu, int mode, const char *name)
{
    int layer = getLayerNo(menu, name);

    D_0017AD10 = mode;
    if (layer != -1)
        SpriteMenuSetDispFlag(menu, layer, 1);
}

static inline void changeModeNoLayer(void *menu, int mode, const char *name)
{
    int layer = getLayerNo(menu, name);

    D_0017AD18 = mode;
    if (layer != -1)
        SpriteMenuSetDispFlag(menu, layer, 1);
}

static inline void setSelect(void *menu, SpriteMenu *sprite, const char *name, int no)
{
    Layer *l = &sprite->layer[getLayerNo(menu, name)];

    l->select = no;
}

static inline int slotUsed(McWork *w, int i)
{
    return w->slot[i].state == 1;
}

static inline int clamp0(int v)
{
    if (v < 0)
        v = 0;
    return v;
}

/* Keeps the status in its own register in the third loop, as in the Original. */
static inline int copyOf(int v)
{
    int r;

    ASM_COPY(r, v);
    return r;
}

static inline int slotEnabled(McWork *w, int i)
{
    return slotUsed(w, i) ? w->slot[i].place : 0;
}

static inline int slotStatus(McWork *w, int i)
{
    return slotUsed(w, i) ? w->slot[i].status : -1;
}

/* Fills one layer of the memory card menu from the save slots: parts flagged 0x10 show whether a slot is enabled, 0x40 its numbers (hours, status, loop) and the rest its progress bar and icon. Parts of slots without a usable status are drawn at half alpha. */

static void setSaveFilePartsAll(void *menu, SpriteMenu *sheet, McWork *w, const char *name, int keep, float alpha)
{
    Layer *layer = &sheet->layer[getLayerNo(menu, name)];
    int j;

    for (j = 0; j < (int)layer->num; j++) {
        Parts *parts = &layer->parts[j];
        PartsParam *o = parts->param;
        unsigned int i;
        int st;

        if ((o->flags & 0x10) != 0) {
            int v = slotEnabled(w, o->id);

            o->value = v;
            parts->alpha = alpha;
            if (v == 0) {
                parts->alpha = alpha * 0.5f;
                if (keep == 0)
                    parts->mode = 0;
            }
        } else if ((o->flags & 0x40) != 0) {
            Slot *info = w->slot;
            int on = slotEnabled(w, o->id);

            for (i = 0; i < 10; i++) {
                if (o->hash == MakeStrHashValue(sSlotChild1Names[i])) {
                    Slot *s;
                    int v;

                    st = slotStatus(w, o->id);
                    s = (Slot *)(o->id * 0x98 + (int)info);
                    v = clamp0(s->area);
                    o->value = v;
                    if (v > 16)
                        o->value = 16;
                    parts->alpha = alpha;
                    if (st == -1)
                        parts->alpha = alpha * 0.5f;
                    SpriteMenuSetNumPartsFormatByPartsParam(menu, parts, 2);
                }
            }
            for (i = 0; i < 10; i++) {
                if (o->hash == MakeStrHashValue(sSlotChild3Names[i])) {
                    st = slotStatus(w, o->id);

                    o->value = st;
                    parts->alpha = alpha;
                    if (st == -1)
                        parts->alpha = alpha * 0.5f;
                    SpriteMenuSetNumPartsFormatByPartsParam(menu, parts, 0);
                }
            }
            for (i = 0; i < 10; i++) {
                if (o->hash == MakeStrHashValue(sSlotChild4Names[i])) {
                    Slot *s;
                    int v;

                    st = copyOf(slotStatus(w, o->id));
                    s = (Slot *)(o->id * 0x98 + (int)info);
                    v = clamp0(s->loop + 1);
                    o->value = v;
                    if (v > 99)
                        o->value = 99;
                    parts->alpha = alpha;
                    if (st == -1)
                        parts->alpha = alpha * 0.5f;
                    SpriteMenuSetNumPartsFormatByPartsParam(menu, parts, o->value < 2 ? 0 : 2);
                }
            }
            if (on == 0 && keep == 0)
                parts->mode = 0;
        } else {
            Slot *info = w->slot;
            int on = slotEnabled(w, o->id);

            for (i = 0; i < 10; i++) {
                if (o->hash == MakeStrHashValue(sSlotChild5Names[i])) {
                    Slot *s = (Slot *)(o->id * 0x98 + (int)info);
                    float r = (float)s->rate;
                    int st = slotStatus(w, o->id);

                    parts->alpha = r * alpha;
                    if (st == -1)
                        parts->alpha *= 0.5f;
                }
            }
            for (i = 0; i < 10; i++) {
                if (o->hash == MakeStrHashValue(sSlotChild2Names[i])) {
                    int st = slotStatus(w, o->id);

                    parts->alpha = alpha;
                    if (st == -1)
                        parts->alpha = alpha * 0.5f;
                }
            }
            if (on == 0 && keep == 0)
                parts->mode = 0;
        }
    }
    {
        int color = w->slotNo;
        Layer *l = &sheet->layer[getLayerNo(menu, name)];

        l->select = color;
    }
}

/* Walks the parts of one SpriteMenu sub-record and fills each part from the save-slot block at base + 0x110 + idx * 152. Strings SP_FILE_NAME_child1/3/4/5 (rodata order: 3, 1, 4, 5); child3 shows slot+0x11C/0x13C or -1 (format 0), child1 the +0x30 value (format 2), child4 the +0x34 value + 1 clamped to 0..99 (format 0 below 2, else 2), and child5 a 1.0f/0.0f scale from +0x3C on parts without flag 0x40.
 * The Original keeps idx * 19 in $s6 and shifts it by 3 again for child3 instead of sharing idx * 152, with a pointer copy before the 0x13C load. No plain struct or inline-accessor form reproduced that (gcc shares idx * 152 every time), so the register pins and empty asm statements below steer it. */
static void setSaveFileParts(void *menu_, SpriteMenu *sprite, McWork *w, int idx)
{
    register void *menu REGPIN("$19") = menu_;
    register char *base REGPIN("$21") = (char *)w;
    int n = sprite->current;
    register char *parts REGPIN("$4") = (char *)sprite->layer;
    register int poff REGPIN("$3") = n * 0x44;
    register char *part REGPIN("$20") = parts + poff;
    char *slot;
    int j = 0;
    register int off REGPIN("$23");
    int k;

    if (((*(unsigned int *)(part + 8) >> 4) & 0x3FF) == 0)
        return;
    k = idx * 19;
    slot = (char *)(k * 8 + (unsigned)(base + 0x110));
    ASM_BARRIER("" : "+r"(k)); /* stops k * 8 being shared with the loop */
    off = 0;
    do {
        char *e = *(char **)(part + 4) + off;
        int *o = *(int **)e;

        if (*(unsigned int *)((char *)o + 0x10) & 0x40) {
            if (o[1] == MakeStrHashValue("SP_FILE_NAME_child3")) {
                register int i REGPIN("$4");
                register char *b REGPIN("$3");
                register int val REGPIN("$2");

                i = k * 8;
                b = (char *)(i + (unsigned)base);
                ASM_BARRIER("" : : "r"(b), "r"(i));
                val = *(int *)(b + 0x11C) ^ 1;
                ASM_BARRIER("" : "+r"(val) : "r"(i));
                if (val == 0) {
                    val = (int)b;
                    ASM_BARRIER("" : "+r"(val));
                    val = *(int *)(val + 0x13C);
                } else
                    val = -1;
                o[3] = val;
                SpriteMenuSetNumPartsFormatByPartsParam(menu, e, 0);
            }
            if (o[1] == MakeStrHashValue("SP_FILE_NAME_child1")) {
                o[3] = *(int *)(slot + 0x30);
                SpriteMenuSetNumPartsFormatByPartsParam(menu, e, 2);
            }
            if (o[1] == MakeStrHashValue("SP_FILE_NAME_child4")) {
                int v = *(int *)(slot + 0x34) + 1;
                int c;

                if (v < 0)
                    v = 0;
                o[3] = v;
                c = v;
                if (c >= 100) {
                    o[3] = 99;
                    c = 99;
                }
                SpriteMenuSetNumPartsFormatByPartsParam(menu, e, c < 2 ? 0 : 2);
            }
        } else if (o[1] == MakeStrHashValue("SP_FILE_NAME_child5")) {
            *(float *)(e + 0x14) = *(int *)(slot + 0x3C) != 0 ? 1.0f : 0.0f;
        }
        j++;
        off += 0x1C;
    } while (j < (int)((*(unsigned int *)(part + 8) >> 4) & 0x3FF));
}

static int saveMenuCheckEject(void *menu, McWork *w)
{
    if (w->request != 0) {
        w->request = 0;
        if (!((w->mask >> w->shift) & 1)) {
            hideLayer(menu, "MEMOCA_CHECK");
            hideLayer(menu, "MEMOCA_VOL_NOTHING");
            hideLayer(menu, "MEMOCA_ACCESS_FAIL");
            hideLayer(menu, "MEMOCA_FORMAT_ALERT");
            hideLayer(menu, "MEMOCA_FORMATING");
            hideLayer(menu, "MEMOCA_FORMATED");
            hideLayer(menu, "MEMOCA_FORMAT_FAIL");
            hideLayer(menu, "SAVEFILE_SELECT");
            hideLayer(menu, "SAVEFILE_OVERWRITE_ALERT");
            hideLayer(menu, "FILE_SAVING_ALERT");
            hideLayer(menu, "FILE_SAVE_FAIL");
            hideLayer(menu, "FILE_SAVE_FINISH");
            hideLayer(menu, "BACKHOME_NO_MEMOCA");
            hideLayer(menu, "SAVE_START_ALERT");
            hideLayer(menu, "BUTTON_MANUAL");
            changeSaveMode(menu, 18, "MEMOCA_NOTHING");
            w->timer = 0;
            w->step = 1;
            w->request = 0;
            return 1;
        }
    }
    return 0;
}

static void saveMenuSetSlotNumber(void *menu, int value)
{
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "FILE_SAVE_FAIL", "SAVE_MEMOCASLOT_NUMBER", value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_ACCESS_FAIL", "SAVE_MEMOCASLOT_NUMBER", value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_CHECK", "SAVE_MEMOCASLOT_NUMBER", value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_FORMATING", "SAVE_MEMOCASLOT_NUMBER", value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_FORMAT_ALERT", "SAVE_MEMOCASLOT_NUMBER", value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_FORMAT_FAIL", "SAVE_MEMOCASLOT_NUMBER", value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_NOTHING", "SAVE_MEMOCASLOT_NUMBER", value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_VOL_NOTHING", "SAVE_MEMOCASLOT_NUMBER", value);
}

static inline void setStep(McWork *w, int step)
{
    w->request = 0;
    w->timer = 0;
    w->step = step;
}

static inline void updatePercent(SpriteMenu *sprite, McWork *w, int add)
{
    Layer *l = &sprite->layer[sprite->current];
    int i;

    w->percent.i += add;
    if (w->percent.i > 100)
        w->percent.i = 100;
    w->percent.i = (int)(mcGetProcessPer() * 100.0f);
    for (i = 0; i < (int)l->num; i++) {
        PartsParam *o = l->parts[i].param;

        if ((o->flags & 0x200) != 0)
            o->value = w->percent.i;
    }
}

static inline int getResult(McWork *w)
{
    int r = -3;

    if (w->shift != -1) {
        int s = w->status[w->shift];

        if (s == 0)
            r = 0;
        else if (s == 3 || s == 5)
            r = -2;
    }
    return r;
}

static inline void resetPlace(void *menu)
{
    D_0017AD2C = 0x17;
    D_0017AD30 = 0;
    loadMapSetPlace(menu, 0);
}

static inline void updatePlace(void *menu, McWork *w, Layer *layer)
{
    SavePointList *l = DldSysUndefSymbol == &SH_SavePointDEFAULT ? 0 : &SH_SavePointDEFAULT;
    SavePoint *p = l->list;
    int i;

    for (i = 0; i < l->n; i++, p++) {
        if (p->place == w->slot[layer->select].place) {
            D_0017AD2C = p->place;
            D_0017AD30 = w->slot[layer->select].area;
            loadMapSetPlace(menu, p);
            return;
        }
    }
    resetPlace(menu);
}

static inline void setSlotFlags(SpriteMenu *sprite, McWork *w, int no)
{
    Layer *l = &sprite->layer[sprite->current];
    int i;

    for (i = 0; i < (int)l->num; i++) {
        PartsParam *o = l->parts[i].param;

        if ((o->flags & 0x10) != 0)
            o->value = w->slot[no].state == 1 ? w->slot[no].place : 0;
    }
}

static inline int cardFull(McWork *w)
{
    return w->free == 2;
}

static inline void askContinue(void *menu, SpriteMenu *sprite)
{
    changeSaveMode(menu, 15, "CONTINUE_GAME");
    setSelect(menu, sprite, "CONTINUE_GAME", 1);
}

static inline void askRetry(void *menu, SpriteMenu *sprite)
{
    changeSaveMode(menu, 19, "BACKHOME_NO_MEMOCA");
    setSelect(menu, sprite, "BACKHOME_NO_MEMOCA", 0);
}

/* The save menu's state machine, the counterpart of loadMenuStep with its mode in D_0017AD10. D_0017AD14 is set
   once there is nothing to lose by leaving, so cancelling skips the confirmation (mode 15). */
static int saveMenuStep(void *menu, SpriteMenu *sprite, McWork *w)
{
    int done = 0;

    switch (D_0017AD10) {
    case 1:
        D_0017AD14 = _gameFlagChk(0x1B) == 0 && getClearGameHotStartFlag() == 0;
        w->step = 0;
        w->status[1] = -1;
        w->status[0] = -1;
        w->request = 0;
        w->mask = 0;
        w->timer = 0;
        w->result = 0;
        w->shift = -1;
        w->slotNo = -1;
        w->hasBoth = 0;
        w->busy = 1;
        mcReqSetWaitFunc(scrRun);
        _gcCreateChildScriptObj(mcAccessThread, w, rootPtn, 0x4000, 0, 4, sMcCheckScriptName, menu);
        changeSaveMode(menu, 2, "SAVE_START_ALERT");
        setSelect(menu, sprite, "SAVE_START_ALERT", 0);
        break;
    case 2:
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0)
                D_0017AD10 = 3;
            else if (D_0017AD14 == 0)
                askContinue(menu, sprite);
            else
                D_0017AD10 = 16;
            hideLayer(menu, "SAVE_START_ALERT");
        } else if (D_0017AD14 != 0 && (sprite->pad & 2) != 0) {
            D_0017AD10 = 16;
        }
        break;
    case 3:
        setStep(w, 2);
        D_0017AD10 = 4;
        break;
    case 4:
        updatePercent(sprite, w, 10);
        if (w->timer == 0)
            break;
        w->timer = 0;
        updatePercent(sprite, w, 100);
        if (w->mask != 0) {
            if ((w->mask & 3) == 3) {
                changeSaveMode(menu, 5, "SLOT_SELECT");
                setSelect(menu, sprite, "SLOT_SELECT", 0);
                hideLayer(menu, "MEMOCA_CHECK");
            } else if ((w->mask & 3) != 0) {
                w->shift = w->mask - 1;
                changeSaveModeNoLayer(menu, 5, "SLOT_SELECT");
                setSelect(menu, sprite, "SLOT_SELECT", w->shift);
                changeSaveMode(menu, 6, "MEMOCA_CHECK");
            }
        } else {
            SpriteMenuSetDispFlagAll(menu, 0);
            changeSaveMode(menu, 18, "MEMOCA_NOTHING");
        }
        break;
    case 5:
        if ((sprite->pad & 1) != 0) {
            w->hasBoth = 1;
            w->shift = SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite);
            changeSaveMode(menu, 6, "MEMOCA_CHECK");
        } else if ((sprite->pad & 2) != 0) {
            if (D_0017AD14 != 0)
                D_0017AD10 = 16;
            else
                askContinue(menu, sprite);
            hideLayer(menu, "SLOT_SELECT");
        }
        break;
    case 6:
        saveMenuSetSlotNumber(menu, w->shift);
        setStep(w, 3);
        changeSaveMode(menu, 7, "MEMOCA_CHECK");
        break;
    case 7:
        updatePercent(sprite, w, 2);
        if (w->timer != 0) {
            int r = mcGetSelectableSlot(w);

            w->timer = 0;
            updatePercent(sprite, w, 100);
            if (r >= -1) {
                if (!cardFull(w)) {
                    D_0017AD10 = 8;
                    setStep(w, 1);
                } else {
                    changeSaveMode(menu, 20, "MEMOCA_VOL_NOTHING");
                    SpriteMenuSetPartsDefValueByHashStr(menu, "MEMOCA_VOL_NOTHING", "SAVE_BOOT_FILESIZE", mcMainNeedCluster);
                }
            } else if (r == -3) {
                changeSaveMode(menu, 18, "MEMOCA_NOTHING");
            } else if (r == -2) {
                changeSaveMode(menu, 12, "MEMOCA_FORMAT_ALERT");
                setSelect(menu, sprite, "MEMOCA_FORMAT_ALERT", 1);
                setStep(w, 1);
            } else {
                changeSaveMode(menu, 21, "MEMOCA_ACCESS_FAIL");
            }
            hideLayer(menu, "MEMOCA_CHECK");
        }
        break;
    case 8:
        if (saveMenuCheckEject(menu, w))
            break;
        changeSaveMode(menu, 9, "SAVEFILE_SELECT");
        setSaveFilePartsAll(menu, sprite, w, "SAVEFILE_SELECT", 1, 128.0f);
        showLayer(menu, "BUTTON_MANUAL");
        break;
    case 9:
        if (saveMenuCheckEject(menu, w))
            break;
        if ((sprite->pad & 1) != 0) {
            w->slotNo = SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite);
            if (slotUsed(w, w->slotNo)) {
                changeSaveMode(menu, 10, "SAVEFILE_OVERWRITE_ALERT");
                setSlotFlags(sprite, w, w->slotNo);
                setSaveFileParts(menu, sprite, w, w->slotNo);
                setSelect(menu, sprite, "SAVEFILE_OVERWRITE_ALERT", 1);
            } else {
                setStep(w, 5);
                changeSaveMode(menu, 11, "FILE_SAVING_ALERT");
            }
            hideLayer(menu, "BUTTON_MANUAL");
        } else if ((sprite->pad & 2) != 0) {
            if (w->hasBoth != 0) {
                changeSaveMode(menu, 5, "SLOT_SELECT");
                setSelect(menu, sprite, "SLOT_SELECT", 0);
            } else if (D_0017AD14 != 0) {
                D_0017AD10 = 16;
            } else {
                askContinue(menu, sprite);
            }
            hideLayer(menu, "SAVEFILE_SELECT");
            hideLayer(menu, "BUTTON_MANUAL");
        }
        break;
    case 10:
        if (saveMenuCheckEject(menu, w))
            break;
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0) {
                setStep(w, 5);
                hideLayer(menu, "SAVEFILE_OVERWRITE_ALERT");
                changeSaveMode(menu, 11, "FILE_SAVING_ALERT");
            } else {
                hideLayer(menu, "SAVEFILE_OVERWRITE_ALERT");
                changeSaveMode(menu, 9, "SAVEFILE_SELECT");
                showLayer(menu, "BUTTON_MANUAL");
            }
        } else if ((sprite->pad & 2) != 0) {
            hideLayer(menu, "SAVEFILE_OVERWRITE_ALERT");
            changeSaveMode(menu, 9, "SAVEFILE_SELECT");
            showLayer(menu, "BUTTON_MANUAL");
        }
        break;
    case 11:
        updatePercent(sprite, w, 1);
        if (w->timer != 0) {
            int r = getResult(w);

            w->timer = 0;
            updatePercent(sprite, w, 100);
            if (r >= 0) {
                D_0017AD14 = 1;
                hideLayer(menu, "FILE_SAVING_ALERT");
                setSaveFilePartsAll(menu, sprite, w, "SAVEFILE_SELECT", 1, 128.0f);
                changeSaveMode(menu, 23, "FILE_SAVE_FINISH");
            } else {
                SpriteMenuSetDispFlagAll(menu, 0);
                changeSaveMode(menu, 22, "FILE_SAVE_FAIL");
            }
        }
        break;
    case 12:
        if (saveMenuCheckEject(menu, w))
            break;
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0) {
                setStep(w, 6);
                changeSaveMode(menu, 13, "MEMOCA_FORMATING");
            } else {
                askRetry(menu, sprite);
            }
            hideLayer(menu, "MEMOCA_FORMAT_ALERT");
        } else if ((sprite->pad & 2) != 0) {
            askRetry(menu, sprite);
            hideLayer(menu, "MEMOCA_FORMAT_ALERT");
        }
        break;
    case 13:
        updatePercent(sprite, w, 1);
        if (w->timer != 0) {
            int r = getResult(w);

            w->timer = 0;
            updatePercent(sprite, w, 100);
            if (r == 0)
                changeSaveMode(menu, 14, "MEMOCA_FORMATED");
            else
                changeSaveMode(menu, 24, "MEMOCA_FORMAT_FAIL");
            hideLayer(menu, "MEMOCA_FORMATING");
        }
        break;
    case 14:
        if ((sprite->pad & 3) != 0) {
            changeSaveMode(menu, 6, "MEMOCA_CHECK");
            hideLayer(menu, "MEMOCA_FORMATED");
        }
        break;
    case 24:
        if ((sprite->pad & 3) != 0) {
            hideLayer(menu, "MEMOCA_FORMAT_FAIL");
            askRetry(menu, sprite);
        }
        break;
    case 15:
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 1) {
                setStep(w, 2);
                D_0017AD10 = 4;
            } else {
                D_0017AD10 = 16;
            }
            hideLayer(menu, "CONTINUE_GAME");
        } else if ((sprite->pad & 2) != 0) {
            setStep(w, 2);
            D_0017AD10 = 4;
            hideLayer(menu, "CONTINUE_GAME");
        }
        break;
    case 16:
        SpriteMenuSetDispFlagAll(menu, 0);
        D_0017AD10 = 17;
        break;
    case 17:
        if (SpriteMenuIsFadeCheckSelectLayer(menu))
            break;
        w->busy = 0;
        done = 1;
        D_0017AD10 = 0;
        break;
    case 18:
        if ((sprite->pad & 3) != 0) {
            hideLayer(menu, "MEMOCA_NOTHING");
            askRetry(menu, sprite);
        }
        break;
    case 20:
        if ((sprite->pad & 3) != 0) {
            hideLayer(menu, "MEMOCA_VOL_NOTHING");
            askRetry(menu, sprite);
        }
        break;
    case 19:
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0) {
                setStep(w, 2);
                D_0017AD10 = 4;
                hideLayer(menu, "MEMOCA_NOTHING");
                hideLayer(menu, "BACKHOME_NO_MEMOCA");
            } else {
                D_0017AD10 = 16;
            }
        }
        break;
    case 21:
        if ((sprite->pad & 3) != 0) {
            hideLayer(menu, "MEMOCA_ACCESS_FAIL");
            askRetry(menu, sprite);
        }
        break;
    case 22:
        if ((sprite->pad & 3) != 0) {
            hideLayer(menu, "FILE_SAVE_FAIL");
            askRetry(menu, sprite);
        }
        break;
    case 23:
        if ((sprite->pad & 3) != 0)
            D_0017AD10 = 16;
        break;
    }
    return done;
}

/* These strings sit between the two jump tables in the Original's .rodata. */
static const char sLoadFileSelect[] = "LOADFILE_SELECT";
static const char sSaveDataNothing[] = "SAVEDATA_NOTHING";
static const char sDataLoadAlert[] = "DATALOAD_ALERT";
static const char sMemoryCardEjectAlert[] = "MAMOCA_EJECT_ALERT";
static const char sDataLoadFail[] = "DATALOAD_FAIL";
static const char sLoadSlotNumber[] = "LOAD_MEMOCASLOT_NUMBER";

static void loadMapUpdateScroll(void)
{
    float d;

    if (D_0017AD24 != D_0017AD1C)
        D_0017AD1C = D_0017AD1C + (D_0017AD24 - D_0017AD1C) * 0.6f;
    if (D_0017AD28 != D_0017AD20)
        D_0017AD20 = D_0017AD20 + (D_0017AD28 - D_0017AD20) * 0.6f;
    d = D_0017AD24 - D_0017AD1C;
    if (d < 0.0f ? -1.0f < d : d < 1.0f)
        D_0017AD1C = D_0017AD24;
    d = D_0017AD28 - D_0017AD20;
    if (d < 0.0f ? -1.0f < d : d < 1.0f)
        D_0017AD20 = D_0017AD28;
    setLoadMapOffset(D_0017AD1C, D_0017AD20, D_0017AD2C, D_0017AD30);
}

typedef struct { float f[4]; } __attribute__((aligned(8))) V4;

static void loadMapSetPlace(void *menu, SavePoint *e)
{
    SavePointList *l;
    SavePoint *lst;
    int i;
    V4 c;
    V4 v, t;
    float px, pz;

    l = DldSysUndefSymbol == &SH_SavePointDEFAULT ? 0 : &SH_SavePointDEFAULT;
    lst = l->list;

    if (e == 0) {
        for (i = 0; i < l->n; i++) {
            if (lst[i].place == D_0017AD2C) {
                e = &lst[i];
                break;
            }
        }
    }
    if (e != 0) {
        t.f[0] = -e->x;
        t.f[1] = e->y;
        t.f[2] = -e->z;
        t.f[3] = 1.0f;
        v = t;
        YattsukeGetSeamlessAreaCenter(c.f, e->area);
        vu0_add3(v.f, v.f, c.f);
        getPosOnMap(v.f, &px, &pz);
        px = px * 512.0f * 0.1f;
        pz = -pz * 512.0f * 0.1f;
        D_0017AD24 = -px;
        D_0017AD28 = -pz;
    }
}

static int loadMenuCheckEject(void *menu, McWork *w)
{
    int bit;

    if (w->request != 0) {
        bit = w->shift == -1 ? 3 : 1 << w->shift;
        w->request = 0;
        if (!(w->mask & bit)) {
            hideLayer(menu, "MEMOCA_CHECK");
            hideLayer(menu, "MEMOCA_ACCESS_FAIL");
            hideLayer(menu, sSaveDataNothing);
            hideLayer(menu, sLoadFileSelect);
            hideLayer(menu, sDataLoadAlert);
            hideLayer(menu, sMemoryCardEjectAlert);
            hideLayer(menu, sDataLoadFail);
            hideLayer(menu, "MEMOCA_FORMAT_ALERT");
            hideLayer(menu, "MEMOCA_FORMATING");
            hideLayer(menu, "MEMOCA_FORMATED");
            hideLayer(menu, "MEMOCA_FORMAT_FAIL");
            hideLayer(menu, "BUTTON_MANUAL");
            w->step = 2;
            w->timer = 0;
            w->request = 0;
            changeMode(menu, 15, "MEMOCA_NOTHING");
            return 1;
        }
    }
    return 0;
}

static void loadMenuSetSlotNumber(void *menu, int value)
{
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, sDataLoadFail, sLoadSlotNumber, value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_ACCESS_FAIL", sLoadSlotNumber, value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_CHECK", sLoadSlotNumber, value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_FORMATING", sLoadSlotNumber, value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_FORMAT_ALERT", sLoadSlotNumber, value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_FORMAT_FAIL", sLoadSlotNumber, value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, "MEMOCA_NOTHING", sLoadSlotNumber, value);
    SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(menu, sSaveDataNothing, sLoadSlotNumber, value);
}

/* The load menu's state machine, run once a frame while D_0017AD18 holds the mode (1 start, 2-3 card check, 4
   reading, 5-7 choosing a slot, 8 loading, 13-14 leaving, the rest messages). Returns 1 when the menu is done. It
   must follow mcGetSelectableSlot in this file: its delay slots depend on that. */
static int loadMenuStep(void *menu, SpriteMenu *sprite, McWork *w)
{
    int done = 0;

    switch (D_0017AD18) {
    case 1:
        resetPlace(menu);
        D_0017AD1C = D_0017AD24;
        D_0017AD20 = D_0017AD28;
        w->step = 0;
        w->status[1] = -1;
        w->status[0] = -1;
        w->request = 0;
        w->mask = 0;
        w->timer = 0;
        w->result = 0;
        w->shift = -1;
        w->slotNo = -1;
        w->hasBoth = 0;
        w->busy = 1;
        mcReqSetWaitFunc(scrRun);
        _gcCreateChildScriptObj(mcAccessThread, w, rootPtn, 0x4000, 0, 4, sMcCheckScriptName, menu);
        changeMode(menu, 2, "MEMOCA_CHECK");
        setStep(w, 2);
        break;
    case 2:
        updatePercent(sprite, w, 10);
        if (w->timer == 0)
            break;
        w->timer = 0;
        updatePercent(sprite, w, 100);
        if (w->mask != 0) {
            if ((w->mask & 3) == 3) {
                changeMode(menu, 3, "SLOT_SELECT");
                setSelect(menu, sprite, "SLOT_SELECT", 0);
                hideLayer(menu, "MEMOCA_CHECK");
            } else if ((w->mask & 3) != 0) {
                w->shift = w->mask - 1;
                changeModeNoLayer(menu, 3, "SLOT_SELECT");
                setSelect(menu, sprite, "SLOT_SELECT", w->shift);
                changeMode(menu, 4, "MEMOCA_CHECK");
                setStep(w, 3);
            }
        } else {
            setStep(w, 2);
            changeMode(menu, 15, "MEMOCA_NOTHING");
            hideLayer(menu, "MEMOCA_CHECK");
        }
        break;
    case 3:
        resetPlace(menu);
        if ((sprite->pad & 1) != 0) {
            w->hasBoth = 1;
            w->shift = SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite);
            changeMode(menu, 4, "MEMOCA_CHECK");
            setStep(w, 3);
        } else if ((sprite->pad & 2) != 0) {
            D_0017AD18 = 13;
            hideLayer(menu, "SLOT_SELECT");
        }
        break;
    case 4:
        loadMenuSetSlotNumber(menu, w->shift);
        updatePercent(sprite, w, 2);
        if (w->timer != 0) {
            int r = mcGetSelectableSlot(w);

            w->timer = 0;
            updatePercent(sprite, w, 100);
            setStep(w, 1);
            if (r >= 0) {
                D_0017AD18 = 5;
            } else if (r == -3) {
                setStep(w, 2);
                changeMode(menu, 15, "MEMOCA_NOTHING");
            } else if (r == -2 || r == -1) {
                changeMode(menu, 18, sSaveDataNothing);
            } else {
                changeMode(menu, 20, "MEMOCA_ACCESS_FAIL");
            }
            hideLayer(menu, "MEMOCA_CHECK");
        }
        break;
    case 5:
        if (loadMenuCheckEject(menu, w))
            break;
        changeMode(menu, 6, sLoadFileSelect);
        setSaveFilePartsAll(menu, sprite, w, sLoadFileSelect, 0, 128.0f);
        showLayer(menu, "BUTTON_MANUAL");
        break;
    case 6: {
        Layer *l;

        if (loadMenuCheckEject(menu, w))
            break;
        l = &sprite->layer[SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(sLoadFileSelect))];
        updatePlace(menu, w, l);
        if ((sprite->pad & 1) != 0) {
            if (slotUsed(w, SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite))) {
                w->slotNo = SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite);
                changeMode(menu, 7, sDataLoadAlert);
                setSlotFlags(sprite, w, w->slotNo);
                setSaveFileParts(menu, sprite, w, w->slotNo);
                setSelect(menu, sprite, sDataLoadAlert, 0);
                hideLayer(menu, "BUTTON_MANUAL");
            } else {
                sePlaySystemSound(SeList_cancel2);
            }
        } else if ((sprite->pad & 2) != 0) {
            if (w->hasBoth != 0) {
                changeMode(menu, 3, "SLOT_SELECT");
                setSelect(menu, sprite, "SLOT_SELECT", 0);
                hideLayer(menu, sLoadFileSelect);
                hideLayer(menu, "BUTTON_MANUAL");
            } else {
                D_0017AD18 = 13;
                hideLayer(menu, sLoadFileSelect);
                hideLayer(menu, "BUTTON_MANUAL");
            }
        }
        break;
    }
    case 7:
        if (loadMenuCheckEject(menu, w))
            break;
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0) {
                setStep(w, 4);
                changeMode(menu, 8, sMemoryCardEjectAlert);
            } else {
                changeMode(menu, 6, sLoadFileSelect);
                showLayer(menu, "BUTTON_MANUAL");
            }
            hideLayer(menu, sDataLoadAlert);
        } else if ((sprite->pad & 2) != 0) {
            changeMode(menu, 6, sLoadFileSelect);
            showLayer(menu, "BUTTON_MANUAL");
            hideLayer(menu, sDataLoadAlert);
        }
        break;
    case 8:
        updatePercent(sprite, w, 8);
        if (w->timer != 0) {
            int r = getResult(w);

            w->timer = 0;
            updatePercent(sprite, w, 100);
            if (r == 0) {
                hideLayer(menu, sLoadFileSelect);
                hideLayer(menu, sMemoryCardEjectAlert);
                D_0017AD18 = 13;
            } else {
                hideLayer(menu, sLoadFileSelect);
                hideLayer(menu, sMemoryCardEjectAlert);
                changeMode(menu, 21, sDataLoadFail);
            }
        }
        break;
    case 9:
        if (loadMenuCheckEject(menu, w))
            break;
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0) {
                setStep(w, 6);
                changeSaveMode(menu, 10, "MEMOCA_FORMATING");
                hideLayer(menu, "MEMOCA_FORMAT_ALERT");
            } else {
                setStep(w, 2);
                changeSaveMode(menu, 15, "MEMOCA_NOTHING");
                hideLayer(menu, "MEMOCA_FORMAT_ALERT");
            }
        } else if ((sprite->pad & 2) != 0) {
            D_0017AD18 = 13;
            hideLayer(menu, "MEMOCA_FORMAT_ALERT");
        }
        break;
    case 10:
        updatePercent(sprite, w, 1);
        if (w->timer != 0) {
            int r = getResult(w);

            w->timer = 0;
            updatePercent(sprite, w, 100);
            if (r == 0) {
                changeSaveMode(menu, 11, "MEMOCA_FORMATED");
                hideLayer(menu, "MEMOCA_FORMATING");
            } else {
                changeSaveMode(menu, 12, "MEMOCA_FORMAT_FAIL");
                hideLayer(menu, "MEMOCA_FORMATING");
            }
        }
        break;
    case 11:
        if (loadMenuCheckEject(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            changeSaveMode(menu, 4, "MEMOCA_CHECK");
            hideLayer(menu, "MEMOCA_FORMATED");
        }
        break;
    case 12:
        if (loadMenuCheckEject(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            changeSaveMode(menu, 4, "MEMOCA_CHECK");
            hideLayer(menu, "MEMOCA_FORMAT_FAIL");
        }
        break;
    case 13:
        if (w->result == 0)
            SpriteMenuSetDispFlagAll(menu, 0);
        D_0017AD18 = 14;
        break;
    case 14:
        if (w->result == 0 && SpriteMenuIsFadeCheckSelectLayer(menu))
            break;
        w->busy = 0;
        done = 1;
        D_0017AD18 = 0;
        break;
    case 15:
        if (w->timer != 0) {
            int mask = w->shift != -1 ? 1 << w->shift : 3;

            w->timer = 0;
            if ((w->mask & mask) != 0) {
                changeMode(menu, 2, "MEMOCA_CHECK");
                hideLayer(menu, "MEMOCA_NOTHING");
            }
            setStep(w, 2);
        } else if ((sprite->pad & 3) != 0) {
            D_0017AD18 = 13;
            hideLayer(menu, "MEMOCA_NOTHING");
        }
        break;
    case 17:
        if (loadMenuCheckEject(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            D_0017AD18 = 5;
            hideLayer(menu, sSaveDataNothing);
        }
        break;
    case 18:
        if (loadMenuCheckEject(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            if ((w->mask & 3) == 3) {
                changeMode(menu, 3, "SLOT_SELECT");
                setSelect(menu, sprite, "SLOT_SELECT", 0);
            } else {
                D_0017AD18 = 13;
            }
            hideLayer(menu, sSaveDataNothing);
        }
        break;
    case 20:
        if (loadMenuCheckEject(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            D_0017AD18 = 13;
            hideLayer(menu, "MEMOCA_ACCESS_FAIL");
        }
        break;
    case 21:
        if (loadMenuCheckEject(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            D_0017AD18 = 13;
            hideLayer(menu, sDataLoadFail);
        }
        break;
    }
    return done;
}

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) VECTOR;
typedef struct { float x, y, z; } ROT;

/* Save-script menu: the menu state stores keep their source order, and the
   script pointer from local.c + 8 is read into a temporary first so gcc
   schedules its load ahead of the global address setup. */
void memoryCardSaveScript(SpriteParam *parameters)
{
    SpriteParam local;
    VECTOR center;
    VECTOR ppos;
    VECTOR a;
    ROT b;
    VECTOR hpos;
    VECTOR c;
    unsigned char *thread;
    SpriteMenu *menu;
    int wasExec;
    int place;
    SavePoint *sp;
    int mode;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    wasExec = vschedGameTimeExec != 0;
    controllerAlertDisable(1);
    ScrSpriteParamSetup(&local, parameters);
    if (wasExec)
        vschedGameTimeExec = 0;
    {
    signed char *x7 = *(signed char **)(local.c + 8);
    D_0017AD10 = 1;
    B_0018AF98.busy = 0;
    B_0018AF98.step = 0;
    B_0018AF98.status[1] = -1;
    B_0018AF98.status[0] = -1;
    B_0018AF98.request = 0;
    B_0018AF98.mask = 0;
    B_0018AF98.timer = 0;
    B_0018AF98.result = 0;
    B_0018AF98.shift = -1;
    B_0018AF98.slotNo = -1;
    B_0018AF98.hasBoth = 0;
    B_0018AF98.scriptParam = x7;
    }
    if (B_0018AF98.scriptParam != 0) {
        if (*(int *)(B_0018AF98.scriptParam + 4) != 0)
            _gameFlagSet(*(int *)(B_0018AF98.scriptParam + 4));
    }
    place = B_0018AF98.scriptParam != 0 ? B_0018AF98.scriptParam[1] : 99;
    if (place != 99 && !_gameFlagChk(0x1B) && !getClearGameHotStartFlag())
        _gameFlagSet(0x1A);
    if (B_0018AF98.scriptParam != 0) {
        sp = gStatPlaceIdToSavePoint(place);
        if (sp != 0 && !(sp->px == 0.0f && sp->py == 0.0f && sp->pz == 0.0f)) {
            memset(&a, 0, sizeof(a));
            a.x = -sp->px;
            a.y = sp->py;
            a.z = -sp->pz;
            ppos = a;
            b.x = 0.0f;
            b.y = sp->pry;
            b.z = 0.0f;
            *(ROT *)&a = b;
            memset(&c, 0, sizeof(c));
            c.x = -sp->hx;
            c.y = sp->hy;
            c.z = -sp->hz;
            hpos = c;
            ((ROT *)&c)->x = 0.0f;
            ((ROT *)&c)->y = sp->hry;
            ((ROT *)&c)->z = 0.0f;
            b = *(ROT *)&c;
            mode = 1;
            if (_gameFlagChk(0x1B) == 0)
                mode = sp->mode;
            YattsukeGetSeamlessAreaCenter(&center, sp->area);
            vu0_add3(&ppos, &center, &ppos);
            vu0_add3(&hpos, &center, &hpos);
            gStatChekcPointSaveHookPlayerHorsePos(&ppos, (ROT *)&a, &hpos, &b, mode);
        } else {
            gStatCheckPointSave();
        }
    }
    _gameFlagCls(0x1A);
    gameModeSet(1);
    while (!saveMenuStep(thread, menu, &B_0018AF98)) {
        PS2_CALL(menu->exec, thread, gcGlobalVar.realDelta, 1, 0, 0);
        menu->draw(thread);
        scrRun();
    }
    gameModeCls(1);
    CharaCtrlSetOutsideScriptCtrlStatus(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]),
                                        ScriptCtrlDef_SCRPlayerPrayEnd->status);
    if (wasExec)
        vschedGameTimeExec = 1;
    ScrSpriteParamEnd(&local, 1);
    controllerAlertDisable(0);
}

void memoryCardLoadScript(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int done;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    ScrSpriteParamSetup(&local, parameters);
    D_0017AD18 = 1;
    B_0018AF98.busy = 0;
    B_0018AF98.step = 0;
    B_0018AF98.status[1] = -1;
    B_0018AF98.status[0] = -1;
    B_0018AF98.request = 0;
    B_0018AF98.mask = 0;
    B_0018AF98.timer = 0;
    B_0018AF98.result = 0;
    B_0018AF98.shift = -1;
    B_0018AF98.slotNo = -1;
    B_0018AF98.hasBoth = 0;
    PauseGame(1);
    SpriteMenuSetLayerPriorityAllLayer(thread, 4);
    do {
        loadMapUpdateScroll();
        done = loadMenuStep(thread, menu, &B_0018AF98);
        PS2_CALL(menu->exec, thread, gcGlobalVar.realDelta, 1, 0, 0);
        menu->draw(thread);
        scrRun();
    } while (!done);
    if (B_0018AF98.result != 0) {
        while (SpriteMenuIsFadeCheckAllLayer(thread)) {
            PS2_CALL(menu->exec, thread, gcGlobalVar.realDelta, 0, 0, 0);
            menu->draw(thread);
            scrRun();
        }
        ScrSpriteParamEnd(&local, B_0018AF98.result);
        if ((int)(*gStatGetOmakeStatAdrs() >> 8) & 1) {
            setNowLoadingMessageDisplayFlag(1);
            fadeOut(1.0f, 1, 0);
            LoadWaitCancel(0);
        } else {
            LoadWaitCancel(1);
        }
    } else {
        ScrSpriteParamEnd(&local, 0);
        LoadWaitCancel(0);
    }
    ReleaseGame(1);
}

void bootMemoryCardLoadScriptNoBlock(void *done, int (*compare)(void))
{
    if (D_0017AC40 != 0)
        return;
    gcCreateScriptObj(LoadWaitScript, 0, rootPtn, 0x1000, 0, 1, "LoadWaitScript");
    B_0018B6A0 = compare;
    D_0017AC40 = 2;
    _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_LOAD, 0, done, 0, 0, 0);
    D_0017AC40 = 0;
}

void bootMemoryCardSaveScript(int param)
{
    int done;

    if (D_0017AC40 != 0)
        return;
    D_0017AC40 = 1;
    done = 0;
    _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_SAVE, 0, 0, &done, 0, (void *)param);
    if (done == 0) {
        do {
            scrRun();
        } while (done == 0);
    }
    D_0017AC40 = 0;
}

void bootMemoryCardSaveScriptNoBlock(void *param)
{
    int *p = &D_0017AC40;
    if (*p == 0) {
        *p = 1;
        _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_SAVE, 0, 0, 0, 0, param);
        *p = 0;
    }
}
