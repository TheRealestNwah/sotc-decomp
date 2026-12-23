/* Time attack: finding the boss statue the player faces, the best times, and starting and ending a run. */

#include "object_class.h"

typedef struct {
    unsigned int h;
    char unk4[0x10];
} GObjStatus;

typedef struct {
    char unk0[0xCC];
    int flag;
    char unkD0[0x1C];
} BossEnt;

extern int *DldSysUndefSymbol;
extern int SH_BossStatusDEFAULT[];
extern int SH_GameObjectStatusDEFAULT[];
extern int SH_TimeAttackItemListDEFAULT[];
extern int B_001887B8; /* boss to jump to */
extern int B_001887BC; /* memories (kaisou) mode */
extern unsigned int B_001887C0; /* boss index */
extern float D_0017A928; /* best time */
extern unsigned int D_0017A92C; /* boss status */
extern int gameflowStartMenuKaisou;
extern int gstatKaisouMode;
extern int gstatTimeAttackMode;

extern ObjCharacter *GetCharacterClass(void *);
extern ObjLayout *GetLayoutClass(void *);
extern void *GetGeometryPointerObject(char *);
extern unsigned int bossStatGetFromIconGObj(int, int *, int *);
extern void bossStatTimeAttackJumpSekiban(int);
extern float getBossIndexTimeAttackBestTime(int);
extern void setBossIndexTimeAttackBestTime(int, float);
extern float getPlayerMaxHp(void);
extern float getPlayerMaxGrip(void);
extern void setPlayerMaxHp(float);
extern void setPlayerMaxGrip(float);
extern void gStatCheckPointSave(void);
extern void gStatInitNotOmakeInit(void);
extern int gstatBootMcChkExistIcoData(void);
extern int getGameHardMode(void);
extern void omakeStatInit(int, int, int);
extern void omakeGetAndSelectCls(int);
extern void setSmallManagerSystemLock(int);
extern int _gameFlagChk(int);

void time_attack_search(void *actor)
{
    int icon1 = 0;
    unsigned int boss = 0;
    int icon2 = 0;
    char *chara = GetCharacterClass(actor);
    ObjLayout *layout = GetLayoutClass(actor);
    void *g1 = GetGeometryPointerObject(chara + 0xEF0);
    void *g2 = GetGeometryPointerObject(layout->parentPoint);
    int *sh;
    float best;

    if (g1 != 0 && *(int *)(chara + 0xF3C) != 0)
        icon1 = *(int *)((char *)GetLayoutClass(g1) + 0x1A4);
    if (g2 != 0 && layout->hasParent != 0)
        icon2 = *(int *)((char *)GetLayoutClass(g2) + 0x1A4);
    if (icon1 != 0)
        boss = bossStatGetFromIconGObj(icon1, &B_001887B8, &B_001887BC);
    if (boss == 0)
        boss = bossStatGetFromIconGObj(icon2, &B_001887B8, &B_001887BC);
    D_0017A92C = boss;
    sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    B_001887C0 = (boss - sh[4]) / 0xEC;
    best = getBossIndexTimeAttackBestTime(B_001887C0);
    D_0017A928 = best;
    setBossIndexTimeAttackBestTime(B_001887C0, best);
    gameflowStartMenuKaisou = B_001887BC;
}

static inline int *dldTable(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? t : 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

void time_attack_init_gstat_adrs(void)
{
    int *sh = DldSysUndefSymbol == SH_GameObjectStatusDEFAULT ? 0 : SH_GameObjectStatusDEFAULT;
    GObjStatus *e = (GObjStatus *)sh[4];
    int i;

    for (i = 0; i < sh[3]; i++, e++) {
        if (dldTable(&e->h) == (DldSysUndefSymbol != SH_TimeAttackItemListDEFAULT ? SH_TimeAttackItemListDEFAULT : 0))
            *(int *)(dldResolve(&e->h) + 0x10) = (int)e;
    }
}

float time_attack_get_best_time(void)
{
    return D_0017A928;
}

void time_attack_set_best_time(float time)
{
    D_0017A928 = time;
    setBossIndexTimeAttackBestTime(B_001887C0, time);
}

int time_attack_get_boss_status(void)
{
    return D_0017A92C;
}

void time_attack_end(void)
{
    gstatTimeAttackMode = 0;
    gstatKaisouMode = 0;
}

void time_attack_start(void)
{
    float hp = getPlayerMaxHp();
    float grip = getPlayerMaxGrip();

    gStatCheckPointSave();
    gstatTimeAttackMode = 1;
    gstatKaisouMode = B_001887BC;
    gStatInitNotOmakeInit();
    if (gstatKaisouMode == 0) {
        int e = gstatBootMcChkExistIcoData();

        omakeStatInit(e, 0, getGameHardMode());
    } else {
        setPlayerMaxHp(hp);
        setPlayerMaxGrip(grip);
    }
    setSmallManagerSystemLock(1);
    bossStatTimeAttackJumpSekiban(B_001887B8);
}

void time_attack_retry(void)
{
    float hp = getPlayerMaxHp();
    float grip = getPlayerMaxGrip();
    gStatInitNotOmakeInit();
    omakeGetAndSelectCls(16);
    if (gstatKaisouMode != 0) {
        setPlayerMaxHp(hp);
        setPlayerMaxGrip(grip);
    }
    bossStatTimeAttackJumpSekiban(B_001887B8);
}

int time_attack_get_clear_num(void)
{
    char *t = (char *)(DldSysUndefSymbol == SH_BossStatusDEFAULT ? 0 : SH_BossStatusDEFAULT);
    int n = 0;
    int i;
    int cnt = *(int *)(t + 0xC);
    BossEnt *e = *(BossEnt **)(t + 0x10);
    for (i = 0; i < cnt; i++) {
        int f = e->flag;
        e++;
        if (_gameFlagChk(f))
            n++;
    }
    return n;
}
