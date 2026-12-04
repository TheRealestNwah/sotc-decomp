/* Boss status: the BossStatus sheet (SH_BossStatusDEFAULT, 0xEC-byte entries),
 * which boss is active, dead bosses and their flags, the boss demo start with
 * its check-point save, the cloud layouts, and the time-attack jump to a
 * sekiban with the player's max HP and grip adjusted to the bosses beaten. */

typedef struct {
    char pad0[0x18];
    int flag;
    char pad1[0x8];
    unsigned int layout;
    char pad2[0x8C];
    float hp;
    float grip;
    char pad3[0x30];
} BossStatus;

typedef union {
    struct {
        float x, y, z, w;
    };
    long l[2];
} Vec;

typedef struct {
    float a, b, c;
} Vec3;

/* bossStatSekibanJumpSetHorsePos's vector. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Vector;

extern int *DldSysUndefSymbol;
extern int SH_BossStatusDEFAULT[];
extern int SH_GameObjectStatusDEFAULT[];
extern char gcGlobalVar[];
extern int D_00179F90;
extern char *D_00179F94;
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
extern char *GetLayoutClass(void *);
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

char *bossStatGetActiveBoss(void);

/* The element a dld reference h points to, or 0 when it's unresolved. */
static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* dldResolve through char pointers. */
static inline char *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol)
               ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
               : 0;
}

/* dldElem reading the reference a second time for the index. */
static inline char *dldElemReload(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

/* The class a dld reference h points to. */
static inline int *dldPtr(unsigned int *h)
{
    int off = *h & 0x3FFFF;

    return off != 0 ? *(int **)((char *)h - off) : 0;
}

static inline int *bossSheet(void)
{
    return DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
}

static inline int *bossTable(void)
{
    return DldSysUndefSymbol == SH_BossStatusDEFAULT ? 0 : SH_BossStatusDEFAULT;
}

/* bossStatGetActiveBoss, inlined. */
static inline char *getBossStatus(void)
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

        D_00179F94 = (char *)((BossStatus *)sh[4] + w);
    }
    return D_00179F94;
}

void bossStatSetActiveBoss(char *boss)
{
    int *sh = bossSheet();
    char *e = (char *)sh[4];
    int i;

    for (i = 0; i < sh[3]; i++) {
        int flag = *(int *)(dldResolve((unsigned int *)(e + 0x24)) + 0xC);

        if (boss == e)
            _gameFlagCls(flag);
        else
            _gameFlagSet(flag);
        e += 0xEC;
    }
    if (boss == 0) {
        _gameWorkSet(8, -1);
        setBossClearCnt(0);
        return;
    }
    {
        int n = (unsigned int)(boss - (char *)bossSheet()[4]) / 0xEC;

        _gameWorkSet(8, n);
        setBossClearCnt(n);
    }
    _gameFlagSet(*(int *)(boss + 0x18));
    {
        int *s = DldSysUndefSymbol == SH_BossStatusDEFAULT ? 0 : SH_BossStatusDEFAULT;
        char *p = (char *)s[4];
        int n = s[3];
        int j;

        for (j = 0; j < n; j++) {
            if (*(int *)(p + 0x20) != 0)
                _gameFlagCls(*(int *)(p + 0x20));
            p += 0xEC;
        }
    }
}

/* Finds the boss status entry whose icon (either of two dld references at +0x28 / +0x2C) is icon, or failing that the first boss of the player's current stage area (byArea set). idx receives the entry index, -1 when none. */
char *bossStatGetFromIconGObj(char *icon, int *idx, int *byArea)
{
    int *sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    char *e = (char *)sh[4];
    int area = GetStageAreaNumberByPos(*(int *)(GetLayoutClass(SCRGetFirstObj(gcGlobalVar + 0x2B0)) + 0x134));

    int n = sh[3];

    *byArea = 0;
    for (*idx = 0; *idx < n; (*idx)++, e += 0xEC) {
        if (icon != 0) {
            if (dldResolve((unsigned int *)(e + 0x28)) == icon || dldResolve((unsigned int *)(e + 0x2C)) == icon)
                return e;
        }
        if (area == *(unsigned char *)(e + 0x51)) {
            *byArea = 1;
            return e;
        }
    }
    *idx = -1;
    return 0;
}

/* Boss check-point save: player and horse position records built from the status floats, offset by the seamless-area centre with VU0, then the save hook. */
static void func_0000FA50(void)
{
    struct {
        Vec center;
        Vec a;
        Vec b;
        Vec3 c;
        Vec d;
        Vec e;
    } L __attribute__((aligned(16)));
    char *s = getBossStatus();
    float z;

    if (s == 0) {
        gStatCheckPointSave();
        return;
    }
    memset(&L.b, 0, 0x10);
    L.b.x = -*(float *)(s + 0x54);
    L.b.y = *(float *)(s + 0x58);
    L.b.z = -*(float *)(s + 0x5C);
    L.a = L.b;
    L.c.a = 0.0f;
    L.c.b = *(float *)(s + 0x60);
    L.c.c = 0.0f;
    *(Vec3 *)&L.b = L.c;
    memset(&L.e, 0, 0x10);
    L.e.x = -*(float *)(s + 0x64);
    L.e.y = *(float *)(s + 0x68);
    L.e.z = -*(float *)(s + 0x6C);
    L.d = L.e;
    L.e.x = 0.0f;
    L.e.y = *(float *)(s + 0x70);
    L.e.z = 0.0f;
    L.c = *(Vec3 *)&L.e;
    YattsukeGetSeamlessAreaCenter(&L.center, *(unsigned char *)(s + 0x51));
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         :
                         : "r"(&L.center), "r"(&L.a)
                         : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         :
                         : "r"(&L.center), "r"(&L.d)
                         : "memory");
    _gameFlagSet(0x1D);
    gStatChekcPointSaveHookPlayerHorsePos(&L.a, &L.b, &L.d, &L.c, *(unsigned char *)(s + 0x52));
    _gameFlagCls(0x1D);
}

/* Boss demo start: a VU0 vadd.xyz of the seamless-area centre onto the negated boss offset (one asm run). The 16-byte copy of the offset vector uses a union with a two-long view so gcc emits ld/sd, not ldl/ldr; the y component is pinned to $f1 for the Original register choice. */
void bossStatStartDemo(void)
{
    char *s = getBossStatus();
    Vec center;
    Vec v;
    Vec tmp;
    void *obj;

    gameflowBootBossWait = 0;
    if (*(unsigned int *)(s + 0x50) & 1) {
        gameflowSetJumpSekiban(1);
        obj = SCRGetFirstObj(gcGlobalVar + 0x2B4);
        if (obj != 0) {
            tmp.x = -*(float *)(s + 0x64);
            {
                register float y __asm__("$f1") = *(float *)(s + 0x68);

                tmp.y = y;
            }
            tmp.z = -*(float *)(s + 0x6C);
            tmp.w = 1.0f;
            v = tmp;
            YattsukeGetSeamlessAreaCenter(&center, *(unsigned char *)(s + 0x51));
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "lqc2 vf6, 0x0(%1)\n"
                                 "vadd.xyz vf5, vf5, vf6\n"
                                 "sqc2 vf5, 0x0(%1)\n"
                                 :
                                 : "r"(&center), "r"(&v)
                                 : "memory");
            gameflowSetPos(obj, -v.x, v.y, -v.z, 0.0f, *(float *)(s + 0x70), 0.0f);
        }
    }
    if ((*(unsigned int *)(s + 0x50) >> 2) & 1)
        bossCloudStart();
    func_0000FA50();
    if (gstatTimeAttackMode != 0)
        gStatStartTimeAttack();
}

void bossStatInitCloudLayout(void)
{
    int *sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    char *e = (char *)sh[4];
    int n = sh[3];
    int i;

    for (i = 0; i < n; i++) {
        char *l = dldElem((unsigned int *)(e + 0x10));

        if (l != 0) {
            char *c = dldElem((unsigned int *)(l + 4));

            if (_gameFlagChk(*(int *)(e + 0x18)))
                SCRSetDispFlag(*(int *)(c + 8), 0);
            else
                SCRSetDispFlag(*(int *)(c + 8), 1);
        }
        e += 0xEC;
    }
}

/* Links each boss status entry to its game object (type 0x303) in the game object sheet sh and sets its flag. */
static void func_0000FF60(int *sh)
{
    unsigned int *e = (unsigned int *)sh[4];
    int i;

    for (i = 0; i < sh[3]; i++, e += 5) {
        int *t = dldPtr(e);
        int *cls = (t != 0 && t != DldSysUndefSymbol) ? t : 0;

        if (cls == (DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0)) {
            char *c = dldElem(e);

            if (e[1] == 0x303) {
                *(unsigned int **)(c + 0xE8) = e;
                _gameFlagSet(*(int *)(c + 0x18));
            }
        }
    }
}

void bossStatInit(void)
{
    int *sh;
    char *e;
    int i;

    func_0000FF60(DldSysUndefSymbol != SH_GameObjectStatusDEFAULT ? SH_GameObjectStatusDEFAULT : 0);
    _gameWorkSet(8, -1);
    sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    e = (char *)sh[4];
    for (i = 0; i < sh[3]; i++) {
        char *c = dldElem((unsigned int *)(e + 0x24));

        int flag = *(int *)(c + 0xC);

        if (e == 0)
            _gameFlagCls(flag);
        else
            _gameFlagSet(flag);
        e += 0xEC;
    }
    setBossClearCnt(0);
}

/* Marks the first n bosses dead (B_00183E0C) and the rest alive, then makes the next one active. */
static void func_000101D0(void)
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
        int f = *(int *)(dldElemReload(&p->layout) + 0xC);

        if (p == 0)
            _gameFlagCls(f);
        else
            _gameFlagSet(f);
    }
    }
    base += B_00183E0C;
    B_00183DA8 = base;
    bossStatSetActiveBoss((char *)base);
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

int bossStatLayoutChk(char *b)
{
    return _gameFlagChk(*(int *)(dldResolve((unsigned int *)(b + 0x24)) + 0xC)) == 0;
}

void bossStatSetDeadBoss(void *arg0)
{
    D_00179F98 = arg0;
    _gameFlagCls((*(int *)((char *)(arg0) + 0x18)));
}

BossStatus *bossStatGetDeadBoss(void)
{
    return D_00179F98;
}

int bossStatChkDeadBoss(void *arg0)
{
    return _gameFlagChk((*(int *)((char *)(arg0) + 0x18))) == 0;
}

int bossStatGetDeadBossNum(void)
{
    int *sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    char *e = (char *)sh[4];
    int n = 0;
    int i;

    for (i = 0; i < sh[3]; i++) {
        if (!_gameFlagChk(*(int *)(e + 0x18)))
            n++;
        e += 0xEC;
    }
    return n;
}

int bossStatBootChk(void)
{
    char *boss = bossStatGetActiveBoss();

    if (boss != 0 && *(void **)(boss + 0xE8) != 0 &&
        gStatGetGObjAdrs(*(void **)(boss + 0xE8)) != 0)
        return _gameFlagChk(*(int *)(boss + 0x1C)) != 0;
    return -1;
}

char *bossStatGetActiveBoss(void)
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
    D_00179F94 = (char *)sh[4] + n * 0xEC;
    return D_00179F94;
}

char *bossStatSrhSheetAliveBoss(void)
{
    int *sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    char *e = (char *)sh[4];
    int i;

    for (i = 0; i < sh[3]; i++) {
        if (_gameFlagChk(*(int *)(e + 0x18)))
            return e;
        e += 0xEC;
    }
    return 0;
}

void bossStatSekibanJumpSetHorsePos(char *boss)
{
    float center[4] __attribute__((aligned(16)));
    Vector pos __attribute__((aligned(16)));
    void *horse = SCRGetFirstObj(gcGlobalVar + 0x2B4);

    if (horse != 0) {
        pos = (Vector){ -*(float *)(boss + 0x64), *(float *)(boss + 0x68), -*(float *)(boss + 0x6C), 1.0f };
        YattsukeGetSeamlessAreaCenter(center, *(unsigned char *)(boss + 0x51));
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vadd.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(&pos), "r"(center), "r"(&pos) : "memory");
        gameflowSetPos(horse, -pos.x, pos.y, -pos.z, 0.0f, *(float *)(boss + 0x70), 0.0f);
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
    func_000101D0();
    if (gstatKaisouMode == 0) {
        char *s = getBossStatus();

        setPlayerMaxHp(*(float *)(s + 0xBC));
        setPlayerMaxGrip(*(float *)(s + 0xC0));
    }
    scriptIntrSignal(ScrIntrDef_JUMP_SEKIBAN);
}
