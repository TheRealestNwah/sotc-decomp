#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Boss status: the BossStatus sheet (SH_BossStatusDEFAULT, 0xEC-byte entries),
 * which boss is active, dead bosses and their flags, the boss demo start with
 * its check-point save, the cloud layouts, and the time-attack jump to a
 * sekiban with the player's max HP and grip adjusted to the bosses beaten. */

#include "port.h"
#include "object_class.h"
#include "dld.h"
#include "gc_global.h"
#include "vu0.h"
#include "gamecore/boss_stat.h"

extern int SH_BossStatusDEFAULT[];
extern int SH_GameObjectStatusDEFAULT[];
extern int D_00179F90;
extern BossStatus *D_00179F94;
extern BossStatus *D_00179F98;
extern BossStatus *B_00183DA8;
extern int B_00183E0C;
extern int gameflowBootBossWait;
extern int gstatTimeAttackMode;
extern int gstatKaisouMode;
extern int ScrIntrDef_JUMP_SEKIBAN;
extern void _gameFlagCls(int);
extern void _gameFlagSet(int);
extern int _gameFlagChk(int);
extern void _gameWorkSet(int, int);
extern int _gameWorkChk(int);
extern void setBossClearCnt(int);
extern void *SCRGetFirstObj(void *);
extern ObjLayout *GetLayoutClass(void *);
extern int GetStageAreaNumberByPos(int);
extern void *memset(void *, int, unsigned int);
extern void gStatCheckPointSave(void);
extern void YattsukeGetSeamlessAreaCenter(void *, int);
extern void gStatChekcPointSaveHookPlayerHorsePos(void *, void *, void *, void *, int);
extern void gameflowSetJumpSekiban(int);
extern void gameflowSetPos(void *, float, float, float, float, float, float);
extern void bossCloudStart(void);
extern void gStatStartTimeAttack(void);
extern void SCRSetDispFlag(int, int);
extern void addPlayerMaxHp(float);
extern void addPlayerMaxGrip(float);
extern int gStatGetGObjAdrs(void *);
extern void ExchangeLWVector(float *, float *);
extern void setPlayerMaxHp(float);
extern void setPlayerMaxGrip(float);
extern void scriptIntrSignal(int);

static inline int *bossSheet(void)
{
    return DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
}

static inline int *bossTable(void)
{
    return DldSysUndefSymbol == SH_BossStatusDEFAULT ? 0 : SH_BossStatusDEFAULT;
}

/* bossStatGetActiveBoss, inlined. */
static inline BossStatus *getBossStatus(void)
{
    int w = _gameWorkChk(8);

    if (w == D_00179F90)
        return D_00179F94;
    D_00179F90 = w;
    if (w == -1) {
        D_00179F94 = 0;
        return 0;
    }
    {
        int *sh = DldSysUndefSymbol == SH_BossStatusDEFAULT ? 0 : SH_BossStatusDEFAULT;

        D_00179F94 = (BossStatus *)sh[4] + w;
    }
    return D_00179F94;
}

void bossStatSetActiveBoss(BossStatus *boss)
{
    int *sh = bossSheet();
    BossStatus *e = (BossStatus *)sh[4];
    int i;

    for (i = 0; i < sh[3]; i++) {
        int flag = *(int *)(dldResolve(&e->layout) + 0xC);

        if (boss == e)
            _gameFlagCls(flag);
        else
            _gameFlagSet(flag);
        e++;
    }
    if (boss == 0) {
        _gameWorkSet(8, -1);
        setBossClearCnt(0);
        return;
    }
    {
        int n = (unsigned int)((char *)boss - (char *)bossSheet()[4]) / sizeof(BossStatus);

        _gameWorkSet(8, n);
        setBossClearCnt(n);
    }
    _gameFlagSet(boss->flag);
    {
        int *s = DldSysUndefSymbol == SH_BossStatusDEFAULT ? 0 : SH_BossStatusDEFAULT;
        BossStatus *p = (BossStatus *)s[4];
        int n = s[3];
        int j;

        for (j = 0; j < n; j++) {
            if (p->clearFlag != 0)
                _gameFlagCls(p->clearFlag);
            p++;
        }
    }
}

/* Finds the boss status entry whose icon is icon, or failing that the first boss of the player's current stage area (byArea set). idx receives the entry index, -1 when none. */
BossStatus *bossStatGetFromIconGObj(char *icon, int *idx, int *byArea)
{
    int *sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    BossStatus *e = (BossStatus *)sh[4];
    int area =
        GetStageAreaNumberByPos((int)GetLayoutClass(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]))->worldPos);

    int n = sh[3];

    *byArea = 0;
    for (*idx = 0; *idx < n; (*idx)++, e++) {
        if (icon != 0) {
            if (dldResolve(&e->icon) == icon || dldResolve(&e->icon2) == icon)
                return e;
        }
        if (area == e->area) {
            *byArea = 1;
            return e;
        }
    }
    *idx = -1;
    return 0;
}

/* Boss check-point save: player and horse position records built from the status floats, offset by the seamless-area centre with VU0, then the save hook. */
static void bossCheckPointSave(void)
{
    struct {
        Vec center;
        Vec a;
        Vec b;
        Vec3 c;
        Vec d;
        Vec e;
    } L __attribute__((aligned(16)));
    BossStatus *s = getBossStatus();
    float z;

    if (s == 0) {
        gStatCheckPointSave();
        return;
    }
    memset(&L.b, 0, 0x10);
    L.b.x = -s->playerPos[0];
    L.b.y = s->playerPos[1];
    L.b.z = -s->playerPos[2];
    L.a = L.b;
    L.c.a = 0.0f;
    L.c.b = s->playerYaw;
    L.c.c = 0.0f;
    *(Vec3 *)&L.b = L.c;
    memset(&L.e, 0, 0x10);
    L.e.x = -s->horsePos[0];
    L.e.y = s->horsePos[1];
    L.e.z = -s->horsePos[2];
    L.d = L.e;
    L.e.x = 0.0f;
    L.e.y = s->horseYaw;
    L.e.z = 0.0f;
    L.c = *(Vec3 *)&L.e;
    YattsukeGetSeamlessAreaCenter(&L.center, s->area);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&L.center);
        EeReg o1 = EE_REG(&L.a);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o1, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         :
                         : "r"(&L.center), "r"(&L.a)
                         : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&L.center);
        EeReg o1 = EE_REG(&L.d);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o1, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         :
                         : "r"(&L.center), "r"(&L.d)
                         : "memory");
#endif
    _gameFlagSet(0x1D);
    gStatChekcPointSaveHookPlayerHorsePos(&L.a, &L.b, &L.d, &L.c, s->variation);
    _gameFlagCls(0x1D);
}

/* Boss demo start: a VU0 vadd.xyz of the seamless-area centre onto the negated boss offset (one asm run). The 16-byte copy of the offset vector uses a union with a two-long view so gcc emits ld/sd, not ldl/ldr; the y component is pinned to $f1 for the Original register choice. */
void bossStatStartDemo(void)
{
    BossStatus *s = getBossStatus();
    Vec center;
    Vec v;
    Vec tmp;
    void *obj;

    gameflowBootBossWait = 0;
    if (s->moveHorse) {
        gameflowSetJumpSekiban(1);
        obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]);
        if (obj != 0) {
            tmp.x = -s->horsePos[0];
            {
                register float y REGPIN("$f1") = s->horsePos[1];

                tmp.y = y;
            }
            tmp.z = -s->horsePos[2];
            tmp.w = 1.0f;
            v = tmp;
            YattsukeGetSeamlessAreaCenter(&center, s->area);
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(&center);
                EeReg o1 = EE_REG(&v);
                vu0_load(5, EE_ADDR(o0, 0x0));
                vu0_load(6, EE_ADDR(o1, 0x0));
                vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
                vu0_store(EE_ADDR(o1, 0x0), 5);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "lqc2 vf6, 0x0(%1)\n"
                                 "vadd.xyz vf5, vf5, vf6\n"
                                 "sqc2 vf5, 0x0(%1)\n"
                                 :
                                 : "r"(&center), "r"(&v)
                                 : "memory");
#endif
            gameflowSetPos(obj, -v.x, v.y, -v.z, 0.0f, s->horseYaw, 0.0f);
        }
    }
    if (s->startCloud)
        bossCloudStart();
    bossCheckPointSave();
    if (gstatTimeAttackMode != 0)
        gStatStartTimeAttack();
}

void bossStatInitCloudLayout(void)
{
    int *sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    BossStatus *e = (BossStatus *)sh[4];
    int n = sh[3];
    int i;

    for (i = 0; i < n; i++) {
        char *l = dldResolve(&e->cloudLayout);

        if (l != 0) {
            char *c = dldResolve((unsigned int *)(l + 4));

            if (_gameFlagChk(e->flag))
                SCRSetDispFlag(*(int *)(c + 8), 0);
            else
                SCRSetDispFlag(*(int *)(c + 8), 1);
        }
        e++;
    }
}

/* Links each boss status entry to its game object (type 0x303) in the game object sheet sh and sets its flag. */
static void linkBossGameObjects(int *sh)
{
    unsigned int *e = (unsigned int *)sh[4];
    int i;

    for (i = 0; i < sh[3]; i++, e += 5) {
        int *t = dldModule(e);
        int *cls = (t != 0 && t != DldSysUndefSymbol) ? t : 0;

        if (cls == (DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0)) {
            char *c = dldResolve(e);

            if (e[1] == 0x303) {
                ((BossStatus *)c)->gameObject = e;
                _gameFlagSet(((BossStatus *)c)->flag);
            }
        }
    }
}

void bossStatInit(void)
{
    int *sh;
    BossStatus *e;
    int i;

    linkBossGameObjects(DldSysUndefSymbol != SH_GameObjectStatusDEFAULT ? SH_GameObjectStatusDEFAULT : 0);
    _gameWorkSet(8, -1);
    sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    e = (BossStatus *)sh[4];
    for (i = 0; i < sh[3]; i++) {
        char *c = dldResolve(&e->layout);
#ifdef TARGET_PC
        /* A boss whose stage isn't loaded: the Original reads address 0xC. */
        if (c == 0) {
            e++;
            continue;
        }
#endif

        int flag = *(int *)(c + 0xC);

        if (e == 0)
            _gameFlagCls(flag);
        else
            _gameFlagSet(flag);
        e++;
    }
    setBossClearCnt(0);
}

/* Marks the first n bosses dead (B_00183E0C) and the rest alive, then makes the next one active. */
static void selectBossByCount(void)
{
    int *sh = bossTable();
    BossStatus *base = (BossStatus *)sh[4];
    int n = sh[3];
    BossStatus *p;
    int i;

    for (i = 0; i < B_00183E0C; i++) {
        D_00179F98 = &base[i];
        _gameFlagCls(base[i].flag);
    }
    for (; i < n; i++)
        _gameFlagSet(base[i].flag);
    {
    int *sh2 = bossTable();
    int j;
    p = (BossStatus *)sh2[4];
    for (j = 0; j < sh2[3]; j++, p++) {
        int f = *(int *)(dldResolveReload(&p->layout) + 0xC);

        if (p == 0)
            _gameFlagCls(f);
        else
            _gameFlagSet(f);
    }
    }
    base += B_00183E0C;
    B_00183DA8 = base;
    bossStatSetActiveBoss(base);
}

/* Unused: takes the max HP and grip of every living boss off the player and adds those of the first B_00183E0C bosses. */
static void func_000103A8(void)
{
    int *sh = DldSysUndefSymbol == SH_BossStatusDEFAULT ? 0 : SH_BossStatusDEFAULT;
    int n = sh[3];
    BossStatus *base = (BossStatus *)sh[4];
    BossStatus *p;
    int i;

    for (i = 0; i < n; i++) {
        p = &base[i];
        if (!_gameFlagChk(p->flag)) {
            addPlayerMaxHp(-p->hp);
            addPlayerMaxGrip(-p->grip);
        }
    }
    for (i = 0; i < B_00183E0C; i++) {
        addPlayerMaxHp(base[i].hp);
        addPlayerMaxGrip(base[i].grip);
    }
}

int bossStatLayoutChk(BossStatus *b)
{
    return _gameFlagChk(*(int *)(dldResolve(&b->layout) + 0xC)) == 0;
}

void bossStatSetDeadBoss(BossStatus *boss)
{
    D_00179F98 = boss;
    _gameFlagCls(boss->flag);
}

BossStatus *bossStatGetDeadBoss(void)
{
    return D_00179F98;
}

int bossStatChkDeadBoss(BossStatus *boss)
{
    return _gameFlagChk(boss->flag) == 0;
}

int bossStatGetDeadBossNum(void)
{
    int *sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    BossStatus *e = (BossStatus *)sh[4];
    int n = 0;
    int i;

    for (i = 0; i < sh[3]; i++) {
        if (!_gameFlagChk(e->flag))
            n++;
        e++;
    }
    return n;
}

int bossStatBootChk(void)
{
    BossStatus *boss = bossStatGetActiveBoss();

    if (boss != 0 && boss->gameObject != 0 &&
        gStatGetGObjAdrs(boss->gameObject) != 0)
        return _gameFlagChk(boss->bootFlag) != 0;
    return -1;
}

BossStatus *bossStatGetActiveBoss(void)
{
    int n = _gameWorkChk(8);
    int *sh;

    if (n == D_00179F90)
        return D_00179F94;
    D_00179F90 = n;
    if (n == -1) {
        D_00179F94 = 0;
        return 0;
    }
    sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    D_00179F94 = (BossStatus *)sh[4] + n;
    return D_00179F94;
}

BossStatus *bossStatSrhSheetAliveBoss(void)
{
    int *sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    BossStatus *e = (BossStatus *)sh[4];
    int i;

    for (i = 0; i < sh[3]; i++) {
        if (_gameFlagChk(e->flag))
            return e;
        e++;
    }
    return 0;
}

void bossStatSekibanJumpSetHorsePos(BossStatus *boss)
{
    float center[4] __attribute__((aligned(16)));
    Vector pos __attribute__((aligned(16)));
    void *horse = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]);

    if (horse != 0) {
        pos = (Vector){ -boss->horsePos[0], boss->horsePos[1], -boss->horsePos[2], 1.0f };
        YattsukeGetSeamlessAreaCenter(center, boss->area);
        vu0_add3(&pos, center, &pos);
        gameflowSetPos(horse, -pos.x, pos.y, -pos.z, 0.0f, boss->horseYaw, 0.0f);
    }
}

void bossStatGetBossCloudPos(float *out, float *in)
{
    out[0] = in[1];
    out[1] = in[2];
    out[2] = in[3];
    out[3] = 1.0f;
    ExchangeLWVector(out, out);
}

void bossStatTimeAttackJumpSekiban(int n)
{
    B_00183E0C = n;
    selectBossByCount();
    if (gstatKaisouMode == 0) {
        BossStatus *s = getBossStatus();

        setPlayerMaxHp(s->maxHp);
        setPlayerMaxGrip(s->maxGrip);
    }
    scriptIntrSignal(ScrIntrDef_JUMP_SEKIBAN);
}
