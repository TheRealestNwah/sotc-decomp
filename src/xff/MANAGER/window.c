/* MANAGER window and ADPCM stream manager (Original source file name unknown). */

typedef struct {
    char pad0[0x54];
    int base;
    int index;
} WindowDef;

typedef struct {
    char b[56];
} AdpcmSeq;

typedef struct {
    unsigned long lo : 32;
    unsigned long loop : 1;
    unsigned long b33 : 1;
    unsigned long b34 : 1;
    unsigned long b35 : 1;
    unsigned long b36 : 1;
    unsigned long b37 : 1;
    unsigned long b38 : 1;
    unsigned long b39 : 1;
    unsigned long b40 : 1;
    unsigned long slot : 5;
    unsigned long rest : 18;
} AdpcmBits;

/* One ADPCM stream slot (0x560 bytes) of B_0014E898. */
typedef struct {
    int active;
    char seq[0x34];
    union {
        unsigned long flags;
        AdpcmBits bits;
    };
    int f40;
    int *done;
    int f48;
    float f4C;
    float f50;
    float f54;
    union {
        float f58;
        int fade_count;
    };
    float f5C;
    float f60;
    float f64;
    float f68;
    float f6C;
    int f70;
    char pad74[4];
    int f78;
    void (*cb)(void);
    int user;
    char pad84[0x274 - 0x84];
    char *file;
    int f278;
    int f27C;
    char work[0x560 - 0x280];
} AdpcmEntry;

typedef struct {
    long flags;
    char pad8[0x560 - 8];
} AdpcmFlagsEntry;

typedef struct {
    float pan;
    char pad[0x55C];
} AdpcmPan;

typedef struct Ptn Ptn;

extern void *memcpy(void *, const void *, unsigned int);
extern int DldSysUndefSymbol;
extern char SH_AdpcmFileDEFAULT[];
extern char SH_AdpcmSeqDEFAULT[];
extern Ptn rootPtn;
extern AdpcmEntry B_0014E898[];
extern AdpcmFlagsEntry B_0014E8D0[];
extern AdpcmPan B_0014E900[];
extern int B_0014E890;
extern int B_0014F8B8;
extern int D_00139B80;
extern int D_00139BE0;
extern int D_00139BE4;
extern int D_00139BE8;
extern int D_00139BF4;
extern int D_00139E10[];
extern void *schedAdpcmFunc;
extern void *schedAdpcmTickProc;

extern void *_isysCreateObj(void *, int, int, int, void *, int);
extern void isysSetObjImmediateDeleteFunc(void *, void *);
extern void isysRequestDeleteObj(void *);
extern void func_000DB490(void);
extern void D_000DB4A8(void);
extern void D_000DB500(void *);
extern void func_000DB0B8(void *, WindowDef *, void *, int, int, int);
extern void func_000DC448(void);
extern void T_000DBFC0(void);
extern void func_000DBC88(void);
extern int func_000DC8F8(void);
extern void Sg2ExStAdpcmWorkClear(void *, int);
extern int soundGetTickProcCnt(void);
extern int Sg2ExStAdpcmOpen(void *, int, int, int, int, int);
extern void iosJumpRecoverPoint(char *, int);
extern void Sg2ExStAdpcmSetLsn(void *, int);
extern void Sg2ExStAdpcmSetUserParam(void *, void *);
extern void Sg2ExStAdpcmPreLoad(void *);
extern int getSoundMode(void);
extern void Sg2ExStAdpcmSetOutputMode(int *, int);
extern int Sg2ExStAdpcmPlay(int *);
extern int LoaderSysCheckCDBootMode(void);
extern int iosCreateSema(int, int, int);
extern void Sg2ExStAdpcmInit(void);
extern void Sg2ExStAdpcmSlotReserv(int, int);
extern void Sg2ExStAdpcmSetSignal(void *);
extern void *iosMallocAlign(Ptn *, int, int);
extern char *sheetFileGetDataAdrs(void *);
extern void sheetFileRead(void *, void *, int);
extern void createSheetMenu(void *, int);

void windowSetTex(int arg0)
{
    D_00139B80 = arg0;
}

char *GetWindowClass(unsigned char *p)
{
    if (p[0x8] != 0xC) {
        return 0;
    }
    return (char *)p + 0x20;
}

void *CreateWindowObj(void *heap, WindowDef *def, void *thread, int arg)
{
    void *obj = _isysCreateObj(heap, 0xC, 0x420, def->base + def->index * 259 + 0x4703, func_000DB490, 0x10);

    isysSetObjImmediateDeleteFunc(obj, D_000DB500);
    func_000DB0B8(obj, def, thread ? thread : (void *)D_000DB4A8, 0x41A0, 3, arg);
    return obj;
}

void RequestDeleteWindowObj(void *object)
{
    isysRequestDeleteObj(object);
}

int _adpcmOpenReq(AdpcmSeq *seq, int loop, void (*cb)(void), int user)
{
    register void (*c)(void) __asm__("$22") = cb;
    char *m = DldSysUndefSymbol == (int)SH_AdpcmFileDEFAULT ? 0 : SH_AdpcmFileDEFAULT;
    char *file = *(char **)(m + 0x10);
    AdpcmEntry *e;
    int i;
    int r;

    file += ((int *)seq)[2] * 20;
    for (i = 0; i < 3; i++) {
        e = &B_0014E898[i];
        if (e->active == 0)
            goto found;
    }
    return -1;
found:
    memcpy(e->seq, seq, sizeof(AdpcmSeq));
    e->bits.slot = 0;
    Sg2ExStAdpcmWorkClear(e->work, 0x3B);
    e->bits.loop = loop & 1;
    e->bits.b33 = 0;
    e->bits.b35 = 1;
    e->bits.b34 = 0;
    e->bits.b36 = 0;
    e->bits.b37 = 0;
    e->bits.b38 = 0;
    e->bits.b39 = 0;
    e->f4C = 100.0f;
    e->f50 = 0.0f;
    e->f54 = -1.0f;
    e->f58 = 100.0f;
    e->f64 = 100.0f;
    e->f60 = 100.0f;
    e->f5C = 100.0f;
    e->f68 = e->f50;
    e->f6C = e->f50;
    e->f48 = soundGetTickProcCnt();
    e->bits.b40 = 0;
    e->active = 1;
    {
        int f78;

        e->cb = c;
        e->user = user;
        e->f40 = 0;
        e->file = file;
        e->f278 = 0;
        e->f27C = e->f70;
        f78 = e->f78;
        r = Sg2ExStAdpcmOpen(e->work, *(int *)(file + 0x10), e->f70, D_00139BE4, f78, 0x4000);
    }
    if (r != 0)
        iosJumpRecoverPoint("_adpcmOpenReq:Sg2ExStAdpcmOpen error %d\n", r);
    Sg2ExStAdpcmSetLsn(e->work, 0);
    Sg2ExStAdpcmSetUserParam(e->work, e);
    Sg2ExStAdpcmPreLoad(e->work);
    return i;
}

int adpcmOpenChkComplete(int ch)
{
    return (int)((unsigned long)B_0014E8D0[ch].flags >> 36) & 1;
}

void adpcmPlay(int channel, float volume)
{
    AdpcmEntry *work = &B_0014E898[channel];
    int mode = 2;
    if (getSoundMode() == 0)
        mode = 1;
    Sg2ExStAdpcmSetOutputMode((int *)work->work, mode);
    Sg2ExStAdpcmPlay((int *)work->work);
    work->flags |= 0x8000UL << 18;
    work->f4C = volume;
    work->flags = (work->flags & ~(3UL << 46)) | ((unsigned long)mode << 46);
}

void adpcmCloseReq(int ch, int *done)
{
    AdpcmEntry *c = &B_0014E898[ch];

    c->done = done;
    if (done != 0) {
        *done = 0;
    }
    c->flags |= 0x8000L << 22;
}

void adpcmCloseFadeReq(int ch, int *done, float time)
{
    AdpcmEntry *c = &B_0014E898[ch];

    c->f50 = time;
    c->fade_count = 0;
    c->flags |= 0x8000L << 24;
    c->done = done;
    if (done != 0) {
        *done = 0;
    }
    c->flags |= 0x8000L << 22;
}

void adpcmCloseFadeSetVol(int arg0, float fparg0)
{
    void *temp_a0;

    temp_a0 = (char *)B_0014E898 + (arg0 * 0x560);
    if ((*(float *)((char *)(temp_a0) + 0x4C)) != 0.0f) {
        (*(float *)((char *)(temp_a0) + 0x50)) = fparg0;
    }
}

int adpcmCloseChkComplete(int arg0)
{
    return arg0 == 1;
}

void adpcmDeleteAdpcmSeq(int i)
{
    AdpcmEntry *s = &B_0014E898[i];

    s->flags |= 0x8000L << 23;
}

void adpcmSetVol(int channel, float volume0, float volume1)
{
    AdpcmEntry *work = &B_0014E898[channel];
    if (!((work->flags >> 39) & 1)) {
        *(volatile float *)&work->f58 = volume0;
        *(volatile float *)&work->f50 = volume1;
    }
}

void adpcmSetPitch(int channel, float pitch0, float pitch1)
{
    AdpcmEntry *work = &B_0014E898[channel];
    work->f60 = pitch0;
    work->f64 = pitch1;
}

void adpcmSetPan(int i, float f)
{
    B_0014E900[i].pan = f;
}

void adpcmMgrInit(void)
{
    int *p;
    int mode = LoaderSysCheckCDBootMode();

    p = &B_0014E890;

    if (mode == 1) {
        D_00139BE0 = mode;
        D_00139BE4 = 0x20000;
    }
    *p = LoaderSysCheckCDBootMode() == 1 ? 0xB4 : 0x168;
    B_0014F8B8 = iosCreateSema(1, 1, 0);
    Sg2ExStAdpcmInit();
    Sg2ExStAdpcmSlotReserv(0, 6);
    func_000DC448();
    schedAdpcmFunc = T_000DBFC0;
    schedAdpcmTickProc = func_000DBC88;
    Sg2ExStAdpcmSetSignal(func_000DC8F8);
}

void adpcmGamePause(int arg0)
{
    D_00139BE8 = arg0;
}

int adpcmLoadStsFile(void *f, int unused, int size)
{
    void *b = iosMallocAlign(&rootPtn, size, 16);
    char *d = sheetFileGetDataAdrs(f);
    sheetFileRead(f, b, size);
    *(void **)(d + 0x10) = b;
    return 0;
}

void createAdpcmTest(void)
{
    char *s;
    D_00139BF4 = 1;
    s = (char *)DldSysUndefSymbol != SH_AdpcmSeqDEFAULT ? SH_AdpcmSeqDEFAULT : 0;
    D_00139E10[2] = *(int *)(s + 0x10);
    D_00139E10[3] = *(int *)(s + 0xC);
    createSheetMenu(D_00139E10, 0);
}
