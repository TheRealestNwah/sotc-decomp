#include "gamecore/mc_boot.h"
#include "gamecore/script_main.h"
#include "omake_stat.h"

extern int mcGetInfo(int, int);
extern int mcReqGetDir(int, int, const char *, int, int, McDirEnt *, int *);
extern int strcmp(const char *, const char *);
extern void gstatBootMcSetExistIcoData(int);

typedef struct { char c[8]; int *result; char pad[4]; } SpriteParam;
typedef struct {
    char pad0[0x8];
    int count;
    char padC[0x4];
    int flags;
    char pad14[0x14];
    void (*exec)(unsigned char *, float, int, int, int);
    void (*draw)(unsigned char *);
} SpriteMenu;
typedef struct { char pad[0x170]; float speed; } GcGlobal;
extern int D_0017A98C;
extern unsigned char *D_0017A990;
extern SpriteMenu *D_0017A994;
extern int mcMainNeedCluster;
extern GcGlobal gcGlobalVar;
extern unsigned char *isysGetThisSubThread(void);
extern SpriteMenu *GetSpriteMenuClass(unsigned char *);
extern void ScrSpriteParamSetup(SpriteParam *, void *);
extern void ScrSpriteParamEnd(SpriteParam *, int);
extern void SpriteMenuSetPartsDefValueByHashStr(unsigned char *, const char *, const char *, int);
extern void SpriteMenuSetNumPartsFormatByHashStr(unsigned char *, const char *, const char *, int);
extern void SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(unsigned char *, const char *, const char *, int);
extern void SpriteMenuSetDispFlag(unsigned char *, int, int);
extern void SpriteMenuSetLayer(unsigned char *, int);
extern int SpriteMenuIsFadeCheckLayer(unsigned char *, int);
extern int SpriteMenuGetSelectMenuIdBySpriteMenuClass(SpriteMenu *);
extern int ScriptSpriteMenuObjDef_SPRITE_BOOT_ALERT_LAYOUT;
extern void _SCRStartSpriteMenuAnim(int, int, int, int, int, int);

static void func_00035470(int mask) {
    char *names[6] = {
        "BISCPS-11003ico", "BASCUS-97113ico", "BESCES-50760ico",
        "BISCPS-56001ico", "BISCPS-55001ico", "BISCCS-40005ico",
    };
    McDirEnt dir[5];
    int count;
    int found;
    int port;
    int off;
    int i;
    char *nm;
    unsigned int j;

    found = 0;
    for (port = 0; mask > 0; mask >>= 1, port++) {
        if (mcGetInfo(port, 0) != 0) {
            continue;
        }
        off = 0;
        if (mask & 1) {
            do {
                if (mcReqGetDir(port, 0, "/*ico", off, 5, dir, &count) != 0) {
                    goto next;
                }
                i = 0;
                if (i < count) {
                    nm = dir[0].name;
                    do {
                        for (j = 0; j < 6; j++) {
                            if (strcmp(names[j], nm) == 0) {
                                found = 1;
                                goto end;
                            }
                        }
                        nm += sizeof(McDirEnt);
                    } while (++i < count);
                }
                off += count;
            } while (count == 5);
        }
    next:;
    }
end:
    gstatBootMcSetExistIcoData(found);
}

extern int mcGetMainDataInfo(int, int, void *);
extern int mcLoadOptionData(int, int);
extern void mcReqSetWaitFunc(void (*)(void));
extern void gstatBootMcSetExistNicoData(int, int);

extern int D_0017A988;
extern McMainInfo B_00189E10;
extern int opflowMcBootLoadedOptionData;

void st_mcBootChk(int *done)
{
    int found;
    int stat;
    long long time;
    int mask;
    int slot;
    int res;
    int port;
    int i;
    int r;
    int m;
    int cur;
    int ret;

    mcReqSetWaitFunc(scrRun);
    while (D_0017A984 == 0)
        scrRun();
retry:
    D_0017A980 = -1;
    B_0018A4D8 = 1;
    D_0017A97C = 0;
top:
    do {
        found = 0;
        D_0017A97C = 0;
        mask = 0;
        stat = 0;
        slot = 0;
        res = 0;
        for (i = 0; i < 2; i++) {
            do
                r = mcGetInfo(i, 0);
            while (r == 2);
            if (r != 1)
                mask |= 1 << i;
            if (res == 0 && (r == 3 || r == 5))
                res = 1;
        }
        port = 0;
        if (mask != 0) {
            m = mask;
            found = 0;
            stat = 0;
            for (; m > 0; m >>= 1, port++) {
                McMainInfo *p;

                if (!(m & 1))
                    continue;
                p = &B_00189E10;
                ret = mcGetMainDataInfo(port, 0, p);
                if (ret == 0) {
                    if (p->kind == 1) {
                        McSaveHead *h = &p->head;

                        res = 1;
                        if (h->valid == 1 && (found == 0 || time < h->time)) {
                            stat = h->stat;
                            slot = port;
                            time = h->time;
                            found = 1;
                            gstatBootMcSetLastSaveOmakeStat((OmakeStat *)((char *)p + 0x58));
                        }
                    } else if (res != 1) {
                        res = 3;
                        D_0017A980 = port;
                    }
                } else if (ret == 3 || ret == 5 || ret == 4) {
                    res = 1;
                }
            }
            if (found != 0 && D_0017A988 != 0) {
                res = 4;
                D_0017A97C = res;
                res = 0;
                B_0018A4DC = slot;
                r = mcLoadOptionData(slot, 0);
                D_0017A97C = 0;
                if (r != 0)
                    goto retry;
                D_0017A988 = 0;
                opflowMcBootLoadedOptionData = 1;
            }
        } else {
            res = 2;
            D_0017A980 = 0;
        }
        D_0017A97C = res;
        if (res != 0) {
            if (B_0018A4D8 != 0) {
            again:
                if (mask != 0) {
                    cur = 0;
                    for (i = 0; i < 2; i++) {
                        r = mcGetInfo(i, 0);
                        if (r != 1) {
                            cur |= 1 << i;
                            if ((unsigned int)r - 2U < 2 || r == 5) {
                                D_0017A97C = 0;
                                scrRunM(10);
                            }
                        }
                    }
                    if (cur != mask) {
                        D_0017A97C = 0;
                        scrRunM(10);
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        if (mcGetInfo(i, 0) != 1) {
                            D_0017A97C = 0;
                            scrRunM(10);
                        }
                    }
                }
                if (D_0017A97C != 0 && B_0018A4D8 != 0)
                    goto again;
            }
        }
    } while (B_0018A4D8 != 0);
    func_00035470(mask);
    gstatBootMcSetExistNicoData(found, stat);
    if (B_0018A4D8 != 0)
        goto top;
    *done = 1;
}

static const char RO_0017D030[] = "MEMOCA_NOT_ENOUGH";
static const char RO_0017D048[] = "SAVE_MEMOCASLOT_NUMBER";
static const char RO_0017D060[] = "MEMOCA_NOTHING";
static const char RO_0017D070[] = "BOOT_FILESIZE";
static const char RO_0017D080[] = "MEMOCA_LOAD_ALERT";

static inline void dispLayer(unsigned char *th, int layer)
{
    SpriteMenu *m = GetSpriteMenuClass(th);
    int i;

    for (i = 0; i < m->count; i++)
        SpriteMenuSetDispFlag(th, i, i == layer);
}

/* Boot memory card alert script: shows the alert for the card state until the player continues. */
void bootmccheck(void *arg)
{
    SpriteParam param;
    unsigned char *th;
    SpriteMenu *menu;
    int loop;
    int slot;

    loop = 1;
    th = isysGetThisSubThread();
    menu = GetSpriteMenuClass(th);
    ScrSpriteParamSetup(&param, arg);
    D_0017A990 = th;
    D_0017A994 = menu;
    D_0017A98C = -1;
    D_0017A984 = 1;
    SpriteMenuSetPartsDefValueByHashStr(th, RO_0017D060, RO_0017D070, mcMainNeedCluster);
    SpriteMenuSetNumPartsFormatByHashStr(th, RO_0017D060, RO_0017D070, 3);
    SpriteMenuSetPartsDefValueByHashStr(th, RO_0017D030, RO_0017D070, mcMainNeedCluster);
    SpriteMenuSetNumPartsFormatByHashStr(th, RO_0017D030, RO_0017D070, 3);
    do {
        slot = D_0017A980;
        if (slot != -1) {
            SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(th, RO_0017D030, RO_0017D048, slot);
            SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(th, RO_0017D060, RO_0017D048, slot);
        }
        switch (D_0017A97C) {
        case 0:
            dispLayer(th, -1);
            break;
        case 1:
            if (!SpriteMenuIsFadeCheckLayer(th, 0))
                loop = 0;
            break;
        case 2:
            dispLayer(th, 0);
            SpriteMenuSetLayer(th, 0);
            if (menu->flags & 1) {
                switch (SpriteMenuGetSelectMenuIdBySpriteMenuClass(menu)) {
                case 0:
                    dispLayer(th, -1);
                    D_0017A97C = 0;
                    break;
                case 1:
                    dispLayer(th, -1);
                    loop = 0;
                    break;
                }
            }
            menu->flags = 0;
            break;
        case 3:
            dispLayer(th, 1);
            SpriteMenuSetLayer(th, 1);
            if (menu->flags & 1) {
                switch (SpriteMenuGetSelectMenuIdBySpriteMenuClass(menu)) {
                case 0:
                    dispLayer(th, -1);
                    D_0017A97C = 0;
                    break;
                case 1:
                    dispLayer(th, -1);
                    loop = 0;
                    break;
                }
            }
            menu->flags = 0;
            break;
        case 4:
            dispLayer(th, 2);
            SpriteMenuSetLayer(th, 2);
            SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(th, RO_0017D080, RO_0017D048, B_0018A4DC);
            break;
        }
        menu->exec(th, gcGlobalVar.speed, 1, 0, 0);
        menu->draw(th);
        scrRun();
    } while (loop);
    *param.result = D_0017A98C;
    ScrSpriteParamEnd(&param, 1);
    B_0018A4D8 = 0;
    D_0017A984 = 0;
}

/* Starts the boot alert sprite menu. */
void bootmccheckscript(int a, int b)
{
    _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_BOOT_ALERT_LAYOUT, 0, 0, a, 0, b);
}

/* Clears the boot memory card check's busy flag. */
void bootmccheckscriptNoBoot(void)
{
    B_0018A4D8 = 0;
}
