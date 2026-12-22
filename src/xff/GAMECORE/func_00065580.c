typedef struct {
    int state;
    char pad04[0x94];
} Slot65580;

typedef struct {
    char pad00[0x8];
    int status[7];
    int cur;
    int result;
    char pad2C[0xF0];
    Slot65580 slots[10];
} Obj65580;

static int func_00065580(Obj65580 *o)
{
    int i;
    int found;
    int s;
    int r;

    found = 0;
    if (o->cur != -1) {
        s = o->status[o->cur];
        if (s == 0) {
            for (i = 0; i < 10; i++) {
                if (o->slots[i].state == 1) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                r = o->result;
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

typedef struct {
    char pad00[0xC];
    int state;
    char pad10[8];
    signed char place;
    char pad19[0x17];
    int area;
    int pad34;
    long time[12];
} Slot;

typedef struct {
    int busy;
    int step;
    int status[2];
    int request;
    int mask;
    int x18;
    int timer;
    int result;
    int shift;
    int slotNo;
    union { int i; float f; } percent;
    int hasBoth;
    int x34;
    int free;
    int pad3C[0x35];
    Slot slot[10];
} McWork;

typedef struct {
    int pad0;
    int hash;
    int pad8;
    int value;
    int flags;
    int id;
} PartsParam;

typedef struct {
    PartsParam *param;
    char pad04[0x18];
} Parts;

typedef struct {
    int pad0;
    Parts *parts;
    unsigned int kind : 4;
    unsigned int num : 10;
    unsigned int rest : 18;
    char pad0C[0x2C];
    unsigned int lo : 11;
    int select : 10;
    unsigned int hi : 11;
    char pad3C[8];
} Layer;

typedef struct {
    int pad0;
    Layer *layer;
    int pad8;
    int current;
    int pad;
} SpriteMenu;

typedef struct { signed char area; signed char place; char pad2[0x42]; } SavePoint;
typedef struct { char pad[0xC]; int n; SavePoint *list; } SavePointList;

extern const char RO_0017DB80[];
extern const char RO_0017DBA8[];
extern const char RO_0017DBC0[];
extern const char RO_0017DBD8[];
extern const char RO_0017DBF0[];
extern const char RO_0017DC00[];
extern const char RO_0017DCB8[];
extern const char RO_0017DCC8[];
extern const char RO_0017DD00[];
extern const char RO_0017D7E8[];
extern const char RO_0017DB90[];
extern const char RO_0017DC18[];
extern const char RO_0017DC28[];
extern const char RO_0017DC48[];
extern const char RO_0017DC60[];
extern const char RO_0017DC70[];
extern const char RO_0017DC88[];
extern const char RO_0017DCA0[];
extern const char RO_0017DCF0[];
extern const char RO_0017DD10[];
extern int D_0017AD10;
extern int D_0017AD14;
extern int mcMainNeedCluster;
extern int _gameFlagChk(int);
extern int getClearGameHotStartFlag(void);
extern void SpriteMenuSetPartsDefValueByHashStr(void *, const char *, const char *, int);
extern int func_00065E68(void *, McWork *);
extern void func_000660D8(void *, int);
extern int D_0017AD18;
extern float D_0017AD1C;
extern float D_0017AD20;
extern float D_0017AD24;
extern float D_0017AD28;
extern int D_0017AD2C;
extern int D_0017AD30;
extern SavePointList SH_SavePointDEFAULT;
extern SavePointList *DldSysUndefSymbol;
extern int SeList_cancel2;
extern char rootPtn[];
extern int MakeStrHashValue(const char *);
extern int SpriteMenuGetLayerNoByHash(void *, int);
extern void SpriteMenuSetLayer(void *, int);
extern void SpriteMenuSetDispFlag(void *, int, int);
extern void SpriteMenuSetDispFlagByHash(void *, int, int);
extern void SpriteMenuSetDispFlagAll(void *, int);
extern int SpriteMenuIsFadeCheckSelectLayer(void *);
extern int SpriteMenuGetSelectMenuIdBySpriteMenuClass(SpriteMenu *);
extern float mcGetProcessPer(void);
extern void mcReqSetWaitFunc(void (*)(void));
extern void scrRun(void);
extern void sePlaySystemSound(int);
extern int _gcCreateChildScriptObj(void (*)(), void *, void *, int, int, int, const char *, void *);
extern void func_000650F0();
extern void func_00065640(void *, SpriteMenu *, McWork *, const char *, int, float);
extern void func_00065C70(void *, SpriteMenu *, McWork *, int);
extern void func_00068168(void *, SavePoint *);
extern int func_000682B8(void *, McWork *);
extern void func_000684E8(void *, int);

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
    func_00068168(menu, 0);
}

static inline int slotUsed(McWork *w, int i)
{
    return w->slot[i].state == 1;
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
            func_00068168(menu, p);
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
    changeSaveMode(menu, 15, RO_0017DCF0);
    setSelect(menu, sprite, RO_0017DCF0, 1);
}

static inline void askRetry(void *menu, SpriteMenu *sprite)
{
    changeSaveMode(menu, 19, RO_0017DC88);
    setSelect(menu, sprite, RO_0017DC88, 0);
}

/* The save menu's state machine, the counterpart of func_000685E0 with its mode in D_0017AD10. D_0017AD14 is set once there is nothing to lose by leaving, so cancelling skips the confirmation (mode 15). */
static int func_000661D0(void *menu, SpriteMenu *sprite, McWork *w)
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
        _gcCreateChildScriptObj(func_000650F0, w, rootPtn, 0x4000, 0, 4, RO_0017D7E8, menu);
        changeSaveMode(menu, 2, RO_0017DCA0);
        setSelect(menu, sprite, RO_0017DCA0, 0);
        break;
    case 2:
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0)
                D_0017AD10 = 3;
            else if (D_0017AD14 == 0)
                askContinue(menu, sprite);
            else
                D_0017AD10 = 16;
            hideLayer(menu, RO_0017DCA0);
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
                changeSaveMode(menu, 5, RO_0017DD00);
                setSelect(menu, sprite, RO_0017DD00, 0);
                hideLayer(menu, RO_0017DB80);
            } else if ((w->mask & 3) != 0) {
                w->shift = w->mask - 1;
                changeSaveModeNoLayer(menu, 5, RO_0017DD00);
                setSelect(menu, sprite, RO_0017DD00, w->shift);
                changeSaveMode(menu, 6, RO_0017DB80);
            }
        } else {
            SpriteMenuSetDispFlagAll(menu, 0);
            changeSaveMode(menu, 18, RO_0017DCC8);
        }
        break;
    case 5:
        if ((sprite->pad & 1) != 0) {
            w->hasBoth = 1;
            w->shift = SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite);
            changeSaveMode(menu, 6, RO_0017DB80);
        } else if ((sprite->pad & 2) != 0) {
            if (D_0017AD14 != 0)
                D_0017AD10 = 16;
            else
                askContinue(menu, sprite);
            hideLayer(menu, RO_0017DD00);
        }
        break;
    case 6:
        func_000660D8(menu, w->shift);
        setStep(w, 3);
        changeSaveMode(menu, 7, RO_0017DB80);
        break;
    case 7:
        updatePercent(sprite, w, 2);
        if (w->timer != 0) {
            int r = func_00065580((Obj65580 *)w);

            w->timer = 0;
            updatePercent(sprite, w, 100);
            if (r >= -1) {
                if (!cardFull(w)) {
                    D_0017AD10 = 8;
                    setStep(w, 1);
                } else {
                    changeSaveMode(menu, 20, RO_0017DB90);
                    SpriteMenuSetPartsDefValueByHashStr(menu, RO_0017DB90, RO_0017DD10, mcMainNeedCluster);
                }
            } else if (r == -3) {
                changeSaveMode(menu, 18, RO_0017DCC8);
            } else if (r == -2) {
                changeSaveMode(menu, 12, RO_0017DBC0);
                setSelect(menu, sprite, RO_0017DBC0, 1);
                setStep(w, 1);
            } else {
                changeSaveMode(menu, 21, RO_0017DBA8);
            }
            hideLayer(menu, RO_0017DB80);
        }
        break;
    case 8:
        if (func_00065E68(menu, w))
            break;
        changeSaveMode(menu, 9, RO_0017DC18);
        func_00065640(menu, sprite, w, RO_0017DC18, 1, 128.0f);
        showLayer(menu, RO_0017DCB8);
        break;
    case 9:
        if (func_00065E68(menu, w))
            break;
        if ((sprite->pad & 1) != 0) {
            w->slotNo = SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite);
            if (slotUsed(w, w->slotNo)) {
                changeSaveMode(menu, 10, RO_0017DC28);
                setSlotFlags(sprite, w, w->slotNo);
                func_00065C70(menu, sprite, w, w->slotNo);
                setSelect(menu, sprite, RO_0017DC28, 1);
            } else {
                setStep(w, 5);
                changeSaveMode(menu, 11, RO_0017DC48);
            }
            hideLayer(menu, RO_0017DCB8);
        } else if ((sprite->pad & 2) != 0) {
            if (w->hasBoth != 0) {
                changeSaveMode(menu, 5, RO_0017DD00);
                setSelect(menu, sprite, RO_0017DD00, 0);
            } else if (D_0017AD14 != 0) {
                D_0017AD10 = 16;
            } else {
                askContinue(menu, sprite);
            }
            hideLayer(menu, RO_0017DC18);
            hideLayer(menu, RO_0017DCB8);
        }
        break;
    case 10:
        if (func_00065E68(menu, w))
            break;
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0) {
                setStep(w, 5);
                hideLayer(menu, RO_0017DC28);
                changeSaveMode(menu, 11, RO_0017DC48);
            } else {
                hideLayer(menu, RO_0017DC28);
                changeSaveMode(menu, 9, RO_0017DC18);
                showLayer(menu, RO_0017DCB8);
            }
        } else if ((sprite->pad & 2) != 0) {
            hideLayer(menu, RO_0017DC28);
            changeSaveMode(menu, 9, RO_0017DC18);
            showLayer(menu, RO_0017DCB8);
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
                hideLayer(menu, RO_0017DC48);
                func_00065640(menu, sprite, w, RO_0017DC18, 1, 128.0f);
                changeSaveMode(menu, 23, RO_0017DC70);
            } else {
                SpriteMenuSetDispFlagAll(menu, 0);
                changeSaveMode(menu, 22, RO_0017DC60);
            }
        }
        break;
    case 12:
        if (func_00065E68(menu, w))
            break;
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0) {
                setStep(w, 6);
                changeSaveMode(menu, 13, RO_0017DBD8);
            } else {
                askRetry(menu, sprite);
            }
            hideLayer(menu, RO_0017DBC0);
        } else if ((sprite->pad & 2) != 0) {
            askRetry(menu, sprite);
            hideLayer(menu, RO_0017DBC0);
        }
        break;
    case 13:
        updatePercent(sprite, w, 1);
        if (w->timer != 0) {
            int r = getResult(w);

            w->timer = 0;
            updatePercent(sprite, w, 100);
            if (r == 0)
                changeSaveMode(menu, 14, RO_0017DBF0);
            else
                changeSaveMode(menu, 24, RO_0017DC00);
            hideLayer(menu, RO_0017DBD8);
        }
        break;
    case 14:
        if ((sprite->pad & 3) != 0) {
            changeSaveMode(menu, 6, RO_0017DB80);
            hideLayer(menu, RO_0017DBF0);
        }
        break;
    case 24:
        if ((sprite->pad & 3) != 0) {
            hideLayer(menu, RO_0017DC00);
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
            hideLayer(menu, RO_0017DCF0);
        } else if ((sprite->pad & 2) != 0) {
            setStep(w, 2);
            D_0017AD10 = 4;
            hideLayer(menu, RO_0017DCF0);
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
            hideLayer(menu, RO_0017DCC8);
            askRetry(menu, sprite);
        }
        break;
    case 20:
        if ((sprite->pad & 3) != 0) {
            hideLayer(menu, RO_0017DB90);
            askRetry(menu, sprite);
        }
        break;
    case 19:
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0) {
                setStep(w, 2);
                D_0017AD10 = 4;
                hideLayer(menu, RO_0017DCC8);
                hideLayer(menu, RO_0017DC88);
            } else {
                D_0017AD10 = 16;
            }
        }
        break;
    case 21:
        if ((sprite->pad & 3) != 0) {
            hideLayer(menu, RO_0017DBA8);
            askRetry(menu, sprite);
        }
        break;
    case 22:
        if ((sprite->pad & 3) != 0) {
            hideLayer(menu, RO_0017DC60);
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
static const char RO_0017DD90[] = "LOADFILE_SELECT";
static const char RO_0017DDA0[] = "SAVEDATA_NOTHING";
static const char RO_0017DDB8[] = "DATALOAD_ALERT";
static const char RO_0017DDC8[] = "MAMOCA_EJECT_ALERT";
static const char RO_0017DDE0[] = "DATALOAD_FAIL";
static const char RO_0017DDF0[] = "LOAD_MEMOCASLOT_NUMBER";

/* The load menu's state machine, run once a frame while D_0017AD18 holds the mode (1 start, 2-3 card check, 4 reading, 5-7 choosing a slot, 8 loading, 13-14 leaving, the rest messages). Returns 1 when the menu is done. It must follow func_00065580 in this file: its delay slots depend on that. */
static int func_000685E0(void *menu, SpriteMenu *sprite, McWork *w)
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
        _gcCreateChildScriptObj(func_000650F0, w, rootPtn, 0x4000, 0, 4, RO_0017D7E8, menu);
        changeMode(menu, 2, RO_0017DB80);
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
                changeMode(menu, 3, RO_0017DD00);
                setSelect(menu, sprite, RO_0017DD00, 0);
                hideLayer(menu, RO_0017DB80);
            } else if ((w->mask & 3) != 0) {
                w->shift = w->mask - 1;
                changeModeNoLayer(menu, 3, RO_0017DD00);
                setSelect(menu, sprite, RO_0017DD00, w->shift);
                changeMode(menu, 4, RO_0017DB80);
                setStep(w, 3);
            }
        } else {
            setStep(w, 2);
            changeMode(menu, 15, RO_0017DCC8);
            hideLayer(menu, RO_0017DB80);
        }
        break;
    case 3:
        resetPlace(menu);
        if ((sprite->pad & 1) != 0) {
            w->hasBoth = 1;
            w->shift = SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite);
            changeMode(menu, 4, RO_0017DB80);
            setStep(w, 3);
        } else if ((sprite->pad & 2) != 0) {
            D_0017AD18 = 13;
            hideLayer(menu, RO_0017DD00);
        }
        break;
    case 4:
        func_000684E8(menu, w->shift);
        updatePercent(sprite, w, 2);
        if (w->timer != 0) {
            int r = func_00065580((Obj65580 *)w);

            w->timer = 0;
            updatePercent(sprite, w, 100);
            setStep(w, 1);
            if (r >= 0) {
                D_0017AD18 = 5;
            } else if (r == -3) {
                setStep(w, 2);
                changeMode(menu, 15, RO_0017DCC8);
            } else if (r == -2 || r == -1) {
                changeMode(menu, 18, RO_0017DDA0);
            } else {
                changeMode(menu, 20, RO_0017DBA8);
            }
            hideLayer(menu, RO_0017DB80);
        }
        break;
    case 5:
        if (func_000682B8(menu, w))
            break;
        changeMode(menu, 6, RO_0017DD90);
        func_00065640(menu, sprite, w, RO_0017DD90, 0, 128.0f);
        showLayer(menu, RO_0017DCB8);
        break;
    case 6: {
        Layer *l;

        if (func_000682B8(menu, w))
            break;
        l = &sprite->layer[SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_0017DD90))];
        updatePlace(menu, w, l);
        if ((sprite->pad & 1) != 0) {
            if (slotUsed(w, SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite))) {
                w->slotNo = SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite);
                changeMode(menu, 7, RO_0017DDB8);
                setSlotFlags(sprite, w, w->slotNo);
                func_00065C70(menu, sprite, w, w->slotNo);
                setSelect(menu, sprite, RO_0017DDB8, 0);
                hideLayer(menu, RO_0017DCB8);
            } else {
                sePlaySystemSound(SeList_cancel2);
            }
        } else if ((sprite->pad & 2) != 0) {
            if (w->hasBoth != 0) {
                changeMode(menu, 3, RO_0017DD00);
                setSelect(menu, sprite, RO_0017DD00, 0);
                hideLayer(menu, RO_0017DD90);
                hideLayer(menu, RO_0017DCB8);
            } else {
                D_0017AD18 = 13;
                hideLayer(menu, RO_0017DD90);
                hideLayer(menu, RO_0017DCB8);
            }
        }
        break;
    }
    case 7:
        if (func_000682B8(menu, w))
            break;
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0) {
                setStep(w, 4);
                changeMode(menu, 8, RO_0017DDC8);
            } else {
                changeMode(menu, 6, RO_0017DD90);
                showLayer(menu, RO_0017DCB8);
            }
            hideLayer(menu, RO_0017DDB8);
        } else if ((sprite->pad & 2) != 0) {
            changeMode(menu, 6, RO_0017DD90);
            showLayer(menu, RO_0017DCB8);
            hideLayer(menu, RO_0017DDB8);
        }
        break;
    case 8:
        updatePercent(sprite, w, 8);
        if (w->timer != 0) {
            int r = getResult(w);

            w->timer = 0;
            updatePercent(sprite, w, 100);
            if (r == 0) {
                hideLayer(menu, RO_0017DD90);
                hideLayer(menu, RO_0017DDC8);
                D_0017AD18 = 13;
            } else {
                hideLayer(menu, RO_0017DD90);
                hideLayer(menu, RO_0017DDC8);
                changeMode(menu, 21, RO_0017DDE0);
            }
        }
        break;
    case 9:
        if (func_000682B8(menu, w))
            break;
        if ((sprite->pad & 1) != 0) {
            if (SpriteMenuGetSelectMenuIdBySpriteMenuClass(sprite) == 0) {
                setStep(w, 6);
                changeSaveMode(menu, 10, RO_0017DBD8);
                hideLayer(menu, RO_0017DBC0);
            } else {
                setStep(w, 2);
                changeSaveMode(menu, 15, RO_0017DCC8);
                hideLayer(menu, RO_0017DBC0);
            }
        } else if ((sprite->pad & 2) != 0) {
            D_0017AD18 = 13;
            hideLayer(menu, RO_0017DBC0);
        }
        break;
    case 10:
        updatePercent(sprite, w, 1);
        if (w->timer != 0) {
            int r = getResult(w);

            w->timer = 0;
            updatePercent(sprite, w, 100);
            if (r == 0) {
                changeSaveMode(menu, 11, RO_0017DBF0);
                hideLayer(menu, RO_0017DBD8);
            } else {
                changeSaveMode(menu, 12, RO_0017DC00);
                hideLayer(menu, RO_0017DBD8);
            }
        }
        break;
    case 11:
        if (func_000682B8(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            changeSaveMode(menu, 4, RO_0017DB80);
            hideLayer(menu, RO_0017DBF0);
        }
        break;
    case 12:
        if (func_000682B8(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            changeSaveMode(menu, 4, RO_0017DB80);
            hideLayer(menu, RO_0017DC00);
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
                changeMode(menu, 2, RO_0017DB80);
                hideLayer(menu, RO_0017DCC8);
            }
            setStep(w, 2);
        } else if ((sprite->pad & 3) != 0) {
            D_0017AD18 = 13;
            hideLayer(menu, RO_0017DCC8);
        }
        break;
    case 17:
        if (func_000682B8(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            D_0017AD18 = 5;
            hideLayer(menu, RO_0017DDA0);
        }
        break;
    case 18:
        if (func_000682B8(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            if ((w->mask & 3) == 3) {
                changeMode(menu, 3, RO_0017DD00);
                setSelect(menu, sprite, RO_0017DD00, 0);
            } else {
                D_0017AD18 = 13;
            }
            hideLayer(menu, RO_0017DDA0);
        }
        break;
    case 20:
        if (func_000682B8(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            D_0017AD18 = 13;
            hideLayer(menu, RO_0017DBA8);
        }
        break;
    case 21:
        if (func_000682B8(menu, w))
            break;
        if ((sprite->pad & 3) != 0) {
            D_0017AD18 = 13;
            hideLayer(menu, RO_0017DDE0);
        }
        break;
    }
    return done;
}
