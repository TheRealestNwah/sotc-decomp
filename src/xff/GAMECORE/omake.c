/* GAMECORE game-state flag block (_omakeSelectFlagSet .. omakeGetAndSelectSet).
   The game flag, work, fruit, tail, GEX and omake tables in .bss (B_00183E68
   .. B_001847A8), their accessors, and the checkpoint save/load. The two omake
   class helpers (findSelectCls, findGetCls) each build their pointer table on
   the stack, so gcc emits the table initializers into .rodata (RO_0017CB00,
   RO_0017CB10; the latter shared by omakeGetAndSelectCls and
   _omakeSelectFlagCls). */

#include "port.h"

typedef struct { int w[0x50 / 4]; } S50;
typedef struct { int w[0x68 / 4]; } S68;
typedef struct { int w[0x190 / 4]; } S190;
typedef struct { int w[0x320 / 4]; } S320;

/* The omake stat block (0x70 bytes, B_00184778). */
typedef struct {
    signed char placeId;
    char pad1[0xA];
    unsigned char flags;
    char padC[0x14];
    int x20;
    int x24;
    long long pad28[9];
} OmakeStat;

extern void *memset(void *, int, unsigned int);
extern void SetDamageClassDamageTableType(int);

extern unsigned char D_0017A038[];
extern unsigned char D_0017A040[];
extern unsigned char D_0017A048[];
extern float *D_0017A030;
extern int *D_0017A034;

extern int B_00183E68[];
extern unsigned char B_00183EF0[];
extern S68 B_00183F40;
extern S190 B_00183FA8;
extern S320 B_00184138;
extern S320 B_00184458;
extern OmakeStat B_00184778;
extern unsigned char B_0018477A[];
extern unsigned char B_00184782[];
extern int B_0018478C;
extern int B_00184790;
extern int B_00184794;
extern int B_00184798;
extern int B_0018479C;
extern EE_LONG B_001847A0;
extern float B_001847A8[];

typedef struct {
    char pad0[0x20];
    int port;
    int slot;
    int reserved;
    int offset;
    int used;
} McFile;
extern int mcWrite(McFile *, void *, int);
typedef struct { char b[0x88]; } OptionData;
extern int mcRead(int, void *, int);
extern void optionMenuParamSetLoadData(void);
extern void optionMenuParamSetDefault(void);


/* Clears every flag of the exclusive class holding i; the bit helpers take the
   array as a parameter so inlining substitutes the constant address into the
   indexed add, and each site gets its own indexed la. */
static inline unsigned char *findSelectCls(int i)
{
    unsigned char *tbl[4] = { D_0017A038, D_0017A040, D_0017A048, 0 };
    unsigned char **p = tbl;
    unsigned char *list;
    int j;

    for (list = *p; list != 0; list = *++p) {
        for (j = 0; list[j] != 0; j++) {
            if (i == list[j])
                return list;
        }
    }
    return 0;
}

static inline unsigned char *findGetCls(int i)
{
    unsigned char *tbl[2] = { D_0017A048, 0 };
    unsigned char **p = tbl;
    unsigned char *list;
    int j;

    for (list = *p; list != 0; list = *++p) {
        for (j = 0; list[j] != 0; j++) {
            if (i == list[j])
                return list;
        }
    }
    return 0;
}

static inline void bitClr(unsigned char *a, int i)
{
    a[i / 8] &= ~(1 << (i & 7));
}

static inline void bitSet(unsigned char *a, int i)
{
    a[i / 8] |= 1 << (i & 7);
}

void _omakeSelectFlagSet(int n)
{
    unsigned char *found = findSelectCls(n);
    int j;

    if (found != 0) {
        for (j = 0; found[j] != 0; j++)
            bitClr(B_00184782, found[j]);
    }
    bitSet(B_00184782, n);
}

void omakeGetAndSelectCls(int i)
{
    unsigned char *found;

    B_0018477A[i / 8] &= ~(1 << (i & 7));
    found = findGetCls(i);
    B_00184782[i / 8] &= ~(1 << (i & 7));
    /* Byte poke rather than a struct field; a field folds the 0xB into the lbu offset. */
    if (found != 0 && B_00184778.x20 != 0)
        ((unsigned char *)&B_00184778)[0xB] |= 4;
}

static inline void statSelectFlagSet(char *stat, int i)
{
    stat[2 + i / 8] |= 1 << (i & 7);
    _omakeSelectFlagSet(i);
}

void omakeStatInit(int flag, OmakeStat *src, int arg)
{
    char *stat;

    if (src == 0) {
        stat = (char *)&B_00184778;
        memset(stat, 0, sizeof(OmakeStat));
        statSelectFlagSet(stat, 15);
        statSelectFlagSet(stat, 21);
        statSelectFlagSet(stat, 17);
        *(int *)(stat + 0x24) = arg;
        if (flag != 0) {
            *(int *)(stat + 0x20) = 1;
            statSelectFlagSet(stat, 10);
        }
    } else {
        B_00184778 = *src;
    }
}

static inline void flagClr(int i)
{
    unsigned char *q = B_00183EF0;

    q[i / 8] &= ~(1 << (i & 7));
}

void gameFlagCheckPointSave(S50 *a, S68 *b, S190 *c, S320 *d, S320 *e, OmakeStat *f)
{
    if (a) {
        S50 tmp;
        int i;

        tmp = *(S50 *)B_00183EF0;
        for (i = 0x272; i < 0x279; i++)
            flagClr(i);
        *a = *(S50 *)B_00183EF0;
        *(S50 *)B_00183EF0 = tmp;
    }
    if (b)
        *b = B_00183F40;
    if (c)
        *c = B_00183FA8;
    if (d)
        *d = B_00184138;
    if (e)
        *e = B_00184458;
    if (f)
        *f = B_00184778;
}

static inline void gameSetF(float f)
{
    D_0017A030[0x2C / 4] = f;
    D_0017A030[0x30 / 4] = f;
}

void gameFlagInit(void)
{
    memset(B_00183EF0, 0, 0x50);
    memset(&B_00183F40, 0, 0x68);
    gameSetF(100.0f);
    memset(&B_00183FA8, 0, 0x190);
    memset(&B_00184138, 0, 0x320);
    memset(&B_00184458, 0, 0x320);
}

void _optionWorkSet(int i, int v)
{
    B_00183E68[i] = v;
}

void _optionWorkCls(int i)
{
    B_00183E68[i] = 0;
}

int _optionWorkChk(int i)
{
    return B_00183E68[i];
}

int *_optionWorkPtr(int index)
{
    return &B_00183E68[index];
}

void _gameFlagSet(int i)
{
    B_00183EF0[i / 8] |= 1 << (i & 7);
}

void _gameFlagCls(int i)
{
    B_00183EF0[i / 8] &= ~(1 << (i & 7));
}

int _gameFlagChk(int n)
{
    return (B_00183EF0[n / 8] >> (n & 7)) & 1;
}

int _gameFlagXor(int i)
{
    unsigned char *p = &B_00183EF0[i / 8];
    *p ^= 1 << (i & 7);
    return (*p >> (i & 7)) & 1;
}

void _gameWorkSet(int i, int v)
{
    ((int *)&B_00183F40)[i] = v;
}

void _gameFWorkSet(int i, float f)
{
    D_0017A030[i] = f;
}

void _gameIWorkSet(int i, int v)
{
    D_0017A034[i] = v;
}

void _gameWorkCls(int i)
{
    ((int *)&B_00183F40)[i] = 0;
}

int _gameWorkChk(int i)
{
    return ((int *)&B_00183F40)[i];
}

float _gameFWorkChk(int i)
{
    return D_0017A030[i];
}

int _gameIWorkChk(int i)
{
    return D_0017A034[i];
}

void fruitsFlagSet(unsigned int a, int b)
{
    unsigned char *base = (unsigned char *)&B_00183FA8;
    unsigned char *p;
    int bit;

    if (a >= 100 || b >= 32 || b < 0) {
        p = 0;
    } else {
        int n = a * 32 + b;

        bit = n & 7;
        p = base + (n >> 3);
    }
    if (p != 0)
        *p |= 1 << bit;
}

int fruitsFlagChk(unsigned int a, int b)
{
    unsigned char *base = (unsigned char *)&B_00183FA8;
    unsigned char *p;
    int bit;

    if (a >= 100 || b >= 32 || b < 0) {
        p = 0;
    } else {
        int n = a * 32 + b;

        bit = n & 7;
        p = base + (n >> 3);
    }
    if (p != 0 && ((*p >> bit) & 1))
        return 1;
    return 0;
}

int getGameDataExistIcoData(void)
{
    return B_00184798;
}

void *getGameDataExistIcoDataAdrs(void)
{
    return &B_00184798;
}

void setBossClearCnt(int arg0)
{
    B_00184790 = arg0;
}

float getBossIndexTimeAttackBestTime(int i)
{
    return B_001847A8[i];
}

void setBossIndexTimeAttackBestTime(int i, float f)
{
    B_001847A8[i] = f;
}

int getGameClearCnt(void)
{
    return B_00184794;
}

void *getGameClearCntAdrs(void)
{
    return &B_00184794;
}

void setGmaeClearCnt(int arg0)
{
    B_00184794 = arg0;
}

int getGameHardMode(void)
{
    return B_0018479C != 0;
}

void *getGameHardModeAdrs(void)
{
    return &B_0018479C;
}

void setGameHardMode(int arg0)
{
    B_0018479C = arg0;
    SetDamageClassDamageTableType(arg0 != 0);
}

int getSavedGameTime(void)
{
    return B_0018478C;
}

void setSavedGameTime(int arg0)
{
    B_0018478C = arg0;
}

void getSavedClock(EE_LONG *arg0)
{
    *arg0 = B_001847A0;
}

void setSavedClock(EE_LONG *arg0)
{
    B_001847A0 = *arg0;
}

signed char getSavedPlaceId(void)
{
    return B_00184778.placeId;
}

void setSavedPlaceId(signed char arg0)
{
    B_00184778.placeId = arg0;
}

void gameFlagCheckPointLoad(S50 *a, S68 *b, S190 *c, S320 *d, S320 *e, OmakeStat *f)
{
    *(S50 *)B_00183EF0 = *a;
    B_00183F40 = *b;
    B_00183FA8 = *c;
    B_00184138 = *d;
    B_00184458 = *e;
    B_00184778 = *f;
}

void tailsFlagSet(int a, int b)
{
    int bit;
    unsigned char *base = (unsigned char *)&B_00184138;
    unsigned char *p;

    if (a >= 100 || b >= 64) {
        p = 0;
    } else {
        int n = a * 64 + b;

        bit = n & 7;
        p = base + (n >> 3);
    }
    if (p != 0)
        *p |= 1 << bit;
}

void tailsFlagClr(int a, int b)
{
    unsigned char *base = (unsigned char *)&B_00184138;
    unsigned char *p;
    int bit;

    if (a >= 100 || b >= 64) {
        p = 0;
    } else {
        int n = a * 64 + b;

        bit = n & 7;
        p = base + (n >> 3);
    }
    if (p != 0)
        *p &= ~(1 << (bit & 7));
}

void tailsFlagsAllClr(void)
{
    memset(&B_00184138, 0, 0x320);
}

int tailsFlagChk(int a, int b)
{
    int bit;
    unsigned char *base = (unsigned char *)&B_00184138;
    unsigned char *p;

    if (a >= 100 || b >= 64) {
        p = 0;
    } else {
        int n = a * 64 + b;

        bit = n & 7;
        p = base + (n >> 3);
    }
    if (p != 0 && ((*p >> bit) & 1))
        return 1;
    return 0;
}

void gexsFlagSet(int a, int b)
{
    int bit;
    unsigned char *base = (unsigned char *)&B_00184458;
    unsigned char *p;

    if (a >= 100 || b >= 64) {
        p = 0;
    } else {
        int n = a * 64 + b;

        bit = n & 7;
        p = base + (n >> 3);
    }
    if (p != 0)
        *p |= 1 << bit;
}

void gexsFlagClr(int a, int b)
{
    unsigned char *base = (unsigned char *)&B_00184458;
    unsigned char *p;
    int bit;

    if (a >= 100 || b >= 64) {
        p = 0;
    } else {
        int n = a * 64 + b;

        bit = n & 7;
        p = base + (n >> 3);
    }
    if (p != 0)
        *p &= ~(1 << (bit & 7));
}

int gexsFlagChk(int a, int b)
{
    int bit;
    unsigned char *base = (unsigned char *)&B_00184458;
    unsigned char *p;

    if (a >= 100 || b >= 64) {
        p = 0;
    } else {
        int n = a * 64 + b;

        bit = n & 7;
        p = base + (n >> 3);
    }
    if (p != 0 && ((*p >> bit) & 1))
        return 1;
    return 0;
}

void _omakeGetFlagSet(int i)
{
    B_0018477A[i / 8] |= 1 << (i & 7);
}

void _omakeGetFlagCls(int i)
{
    B_0018477A[i / 8] &= ~(1 << (i & 7));
}

int _omakeGetFlagChk(int n)
{
    return (B_0018477A[n / 8] >> (n & 7)) & 1;
}

void _omakeSelectFlagCls(int n)
{
    unsigned char *found = findGetCls(n);

    B_00184782[n / 8] &= ~(1 << (n & 7));
    if (found != 0) {
        OmakeStat *st = &B_00184778;

        if (st->x20 != 0) {
            unsigned char *f = &st->flags;

            *f |= 4;
        }
    }
}

/* Returns select flag bit n. */
int _omakeSelectFlagChk(int n)
{
    return (B_00184782[n / 8] >> (n & 7)) & 1;
}


void omakeGetAndSelectSet(int i)
{
    B_0018477A[i / 8] |= 1 << (i & 7);
    _omakeSelectFlagSet(i);
}

/* Sets the clear-game hot start bit. */
void setClearGameHotStartFlag(int arg0)
{
    *(EE_LONG *)&B_00184778 = (*(EE_LONG *)&B_00184778 & ~0x100) | ((arg0 & 1) << 8);
}

/* Returns the clear-game hot start bit. */
int getClearGameHotStartFlag(void)
{
    return (int)(*(EE_LONG *)&B_00184778 >> 8) & 1;
}

/* Writes the 0x88-byte option block to the memory card file. */
int gOptionMcSave(McFile *file, int b, int c, int d)
{
    return mcWrite(file, B_00183E68, 136);
}

/* Reads the option block from the memory card, keeping the old one on failure. */
int gOptionMcLoad(int port)
{
    OptionData save = *(OptionData *)B_00183E68;
    int r = mcRead(port, &B_00183E68, 0x88);
    if (r == 0) {
        optionMenuParamSetLoadData();
    } else {
        *(OptionData *)B_00183E68 = save;
    }
    return r;
}

/* Clears the option block and applies the menu defaults. */
void optionFlagInit(void)
{
    memset(B_00183E68, 0, 0x88);
    optionMenuParamSetDefault();
}

/* Returns the option block and stores its size. */
void *getOptionDataAdrsAndSize(int *arg0)
{
    *arg0 = 0x88;
    return B_00183E68;
}
