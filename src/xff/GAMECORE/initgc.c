#include "gamecore/initgc.h"

extern int D_00179EA0;
extern float D_00179EA4;
extern int D_00179EA8;
extern unsigned long D_00179EB0;
extern int D_00179EB8;
extern long D_00179EC0;
extern char D_00179EC8[];
extern char D_00179ED8[];
extern char D_00179EE8[];
extern volatile long gpfinishctr;
extern char rootPtn[];
extern int SH_StageDataDEFAULT[];
extern char EntryPadHistory[];

extern long iosGetTCount(void);
extern long iosGetTCountExtension(void);
extern float iosGetSecondFromTCount(long);
extern void isysInitGroup(void *);
extern void InitObjectManagerResourceInfo(void *);
extern void iosInitRandom(float);
extern void gameModeInit(void);
extern void initmanager(void);
extern void sheetMgrCreateStageIndexSkipInfo(int);
extern void usbdevInit(void);
extern void InitPadHistory(void);
extern void initMcManager(void *, void *, void *);
extern void graphInit(void);
extern void optionFlagInit(void);
extern void initScriptSystem(void);
extern void execScript(void);
extern void iosSetISchedulerSubthreadTask(void *);
extern void iosSetIStartFunc(void *);
extern void iosSetIFinishFunc(void *);
extern void iosSetDlTransFunc(void *);
extern void iosSetGpFinishFunc(void *);
extern void iosSetIVSyncMode(int);
extern void iosPadEntryTickFunc(void *);
extern void *createScriptObj();
extern void FlushPadHistory(void);
extern void graphFrameBufferReInitialize(void);
extern void texTransResolve(void);
extern float iosUsedPacketBufferSize(void);
extern int ptclCounterGet(void);
extern int ptclCounterInit(void);

static void func_0000C0E8(void);
static void T_0000C130(void);
static void T_0000C180(void);
static void T_0000C1D0(void);
static void func_0000C260(void);

static void func_0000B688(void)
{
    if (D_00179EA8 != 2) {
        D_00179EB0 += 4999999.5f;
    } else {
        if (D_00179EB8 != 0)
            D_00179EB0 += 4999999.5f;
        else
            D_00179EB0 += 14999999.0f;
        D_00179EB8 = !D_00179EB8;
    }
}

static void func_0000B7C8(void)
{
    long t;

    func_0000B688();
    if (D_00179EA8 == 0)
        t = iosGetTCount();
    else if (D_00179EA8 == 1)
        t = D_00179EB0;
    else
        t = D_00179EB0;
    gcGlobalVar.x110 = gcGlobalVar.x108;
    gcGlobalVar.x130 = gcGlobalVar.x128;
    gcGlobalVar.x150 = gcGlobalVar.x148;
    gcGlobalVar.count = t;
    if (gcGlobalVar.pause != 0) {
        gcGlobalVar.x138 = ((unsigned long)(t << 8) >> 8);
        gcGlobalVar.x128 = 0;
        gcGlobalVar.x158 = (((unsigned long)(t << 8) >> 8) * (int)(gcGlobalVar.animeRatio * 256.0f)) >> 8;
        gcGlobalVar.x148 = 0;
    } else {
        gcGlobalVar.x128 = ((unsigned long)(t << 8) >> 8) - gcGlobalVar.x138;
        gcGlobalVar.x148 = ((((unsigned long)(t << 8) >> 8) * (int)(gcGlobalVar.animeRatio * 256.0f)) >> 8) - gcGlobalVar.x158;
    }
    gcGlobalVar.x108 = t - gcGlobalVar.x118;
    gcGlobalVar.x17C = gcGlobalVar.x178;
    gcGlobalVar.x18C = gcGlobalVar.x188;
    gcGlobalVar.x16C = gcGlobalVar.x168;
    gcGlobalVar.x178 = iosGetSecondFromTCount(gcGlobalVar.x128 + gcGlobalVar.x140);
    gcGlobalVar.x188 = iosGetSecondFromTCount(gcGlobalVar.x148 + gcGlobalVar.x160);
    gcGlobalVar.x168 = iosGetSecondFromTCount(gcGlobalVar.x108 + gcGlobalVar.x120);
    gcGlobalVar.x180 = iosGetSecondFromTCount(gcGlobalVar.x128 - gcGlobalVar.x130);
    gcGlobalVar.x190 = iosGetSecondFromTCount(gcGlobalVar.x148 - gcGlobalVar.x150);
    gcGlobalVar.x170 = iosGetSecondFromTCount(gcGlobalVar.x108 - gcGlobalVar.x110);
    gcGlobalVar.x184 = 1.0f / gcGlobalVar.x180;
    gcGlobalVar.x194 = 1.0f / gcGlobalVar.x190;
    gcGlobalVar.x174 = 1.0f / gcGlobalVar.x170;
}

static void func_0000B9C0(void)
{
    long t;
    GcGlobalVar *g;

    func_0000B688();
    switch (D_00179EA8) {
    case 0:
        t = iosGetTCount();
        break;
    case 1:
        t = D_00179EB0;
        break;
    default:
        t = D_00179EB0;
        break;
    }
    g = &gcGlobalVar;
    g->x140 = t;
    g->x120 = t;
    g->x158 = t;
    g->x138 = t;
    g->x118 = t;
    g->x148 = 0;
    g->x128 = 0;
    g->x108 = 0;
    g->x178 = iosGetSecondFromTCount(t);
    g->x188 = iosGetSecondFromTCount(g->x148 + g->x160);
    g->x168 = iosGetSecondFromTCount(g->x108 + g->x120);
    func_0000B7C8();
}

static inline void setRatio(float ratio)
{
    GcGlobalVar *g = &gcGlobalVar;

    g->animeRatio = ratio;
    g->x160 = g->x148 + g->x160;
    g->x158 = ((g->count << 8 >> 8) * (int)(ratio * 256.0f)) >> 8;
    g->x148 = 0;
}

/* Moves the anime time scale ratio toward its target. */
static void func_0000BA70(void)
{
    GcGlobalVar *g = &gcGlobalVar;
    float target = g->animeTarget;
    float old = g->animeRatio;
    float d = target - old;
    float cur;
    float vel = g->animeSpeed;

    if (d == 0.0f) {
        g->animeSpeed = 0.0f;
        return;
    }
    cur = old + vel * g->x180;
    if (d > 0.0f) {
        if (vel <= 0.0f || target < cur)
            cur = target;
    } else {
        if (vel >= 0.0f || cur < target)
            cur = target;
    }
    setRatio(cur);
}

/* Same update as setRatio, without storing the ratio back (it was just read from there). The 256.0f
   constant and the product are pinned to $f1/$f0 so the multiply and the conversion use the
   Original's FP registers. */
static inline void advanceRatio(float ratio)
{
    GcGlobalVar *g = &gcGlobalVar;
    register float k __asm__("$f1") = 256.0f;

    g->x160 = g->x148 + g->x160;
    {
        register float pr __asm__("$f0") = ratio * k;
        g->x158 = ((g->count << 8 >> 8) * (int)pr) >> 8;
    }
    g->x148 = 0;
}

static void func_0000BB50(void)
{
    GcGlobalVar *g = &gcGlobalVar;

    g->x140 = g->x128 + g->x140;
    g->x138 = g->count << 8 >> 8;
    g->x128 = 0;
    advanceRatio(g->animeRatio);
}

static void func_0000BBD8(void)
{
    int i;

    for (i = 0; i < 18; i++)
        isysInitGroup(&gcGlobalVar.grp228[i]);
    gcGlobalVar.tick8 = iosGetTCountExtension();
    for (i = 0; i < 15; i++) {
        gcGlobalVar.ticks[i].a = gcGlobalVar.ticks[i].b = gcGlobalVar.tick8;
    }
    gcGlobalVar.timeRatio = 1.0f;
    gcGlobalVar.animeRatio = 1.0f;
    gpfinishctr = 0;
    gcGlobalVar.pause = 0;
    gcGlobalVar.timeScale = 0;
    gcGlobalVar.frames = 0;
    func_0000B9C0();
    gcGlobalVar.aiPaused = 0;
    gcGlobalVar.x30C = -1;
    isysInitGroup(&gcGlobalVar.grp270);
    isysInitGroup(&gcGlobalVar.grp274);
    isysInitGroup(&gcGlobalVar.grp278);
    isysInitGroup(&gcGlobalVar.grp280);
    isysInitGroup(&gcGlobalVar.grp284);
    isysInitGroup(&gcGlobalVar.grp27C);
    InitObjectManagerResourceInfo(gcGlobalVar.res1C8);
    for (i = 0; i < 8; i++)
        isysInitGroup(&gcGlobalVar.grp288[i]);
    for (i = 0; i < 4; i++)
        isysInitGroup(&gcGlobalVar.grp2EC[i]);
    isysInitGroup(&gcGlobalVar.grp2FC);
    isysInitGroup(&gcGlobalVar.grp300);
    isysInitGroup(&gcGlobalVar.grp304);
}

void initgc(void)
{
    gcGlobalVar.ptn = rootPtn;
    iosInitRandom(9.4356f);
    gameModeInit();
    initmanager();
    sheetMgrCreateStageIndexSkipInfo(SH_StageDataDEFAULT[3]);
    usbdevInit();
    InitPadHistory();
    initMcManager(D_00179EE8, D_00179EC8, D_00179ED8);
    func_0000BBD8();
    gcGlobalVar.animeTarget = D_00179EA4;
    gcGlobalVar.animeSpeed = 0;
    gcGlobalVar.animeRatio = D_00179EA4;
    gcGlobalVar.x160 = gcGlobalVar.x148 + gcGlobalVar.x160;
    gcGlobalVar.x158 = (((gcGlobalVar.count << 8) >> 8) * (int)(D_00179EA4 * 256.0f)) >> 8;
    gcGlobalVar.x148 = 0;
    graphInit();
    optionFlagInit();
    initScriptSystem();
    iosSetISchedulerSubthreadTask(execScript);
    iosSetIStartFunc(func_0000C0E8);
    iosSetIFinishFunc(T_0000C130);
    iosSetDlTransFunc(T_0000C1D0);
    iosSetGpFinishFunc(T_0000C180);
    iosSetIVSyncMode(0);
    iosPadEntryTickFunc(EntryPadHistory);
}

void PauseGame(int m)
{
    gcGlobalVar.pause |= m;
    func_0000BB50();
}

void ReleaseGame(int m)
{
    gcGlobalVar.pause &= ~m;
}

void ChangeGameTimeScale(int a)
{
    gcGlobalVar.timeScale = a;
    func_0000BB50();
}

void ChangeGameTimeScaleRatio(float ratio)
{
    gcGlobalVar.timeRatio = ratio;
    func_0000BB50();
}

float GetGameTimeScaleRatio(void)
{
    return gcGlobalVar.timeRatio;
}

void PauseAI(void)
{
    gcGlobalVar.aiPaused = 1;
}

void ReleaseAI(void)
{
    gcGlobalVar.aiPaused = 0;
}

void SwitchPadAct(void)
{
}

void *gcCreateScriptObj(void *a, void *b, int c, int d, int e, int f)
{
    return createScriptObj(a, b, c, d, e, f, 0, 0);
}

int _gcCreateChildScriptObj(int a, int b, int c, int d, int e, int f, int g, int h)
{
    return (int)createScriptObj(a, b, c, d, e, f, h, 0);
}

void ChangeGameAnimeTimeScaleRatio(float ratio, float time)
{
    GcGlobalVar *g = &gcGlobalVar;

    g->animeTarget = ratio;
    g->animeSpeed = time;
    if (time == 0.0f) {
        g->animeRatio = ratio;
        g->x160 = g->x148 + g->x160;
        g->x158 = ((g->count << 8 >> 8) * (int)(ratio * 256.0f)) >> 8;
        g->x148 = 0;
    }
}

float GetCurrentGameAnimeTimeScaleRatio(void)
{
    return gcGlobalVar.animeRatio;
}

float GetGameAnimeTimeScaleRatio(void)
{
    return D_00179EA4;
}

char *GetPlayerControlButtonContext(void)
{
    return gcGlobalVar.button;
}

void *getGameAnimeTimeScaleRatio(void)
{
    return &D_00179EA0;
}

void RestoreDefaultGameAnimeTimeScaleRatio(void)
{
    D_00179EA4 = 0.9f;
}

void SetDefaultGameAnimeTimeScaleRatio(float ratio)
{
    D_00179EA4 = ratio;
}

void setGameAnimeTimeScaleRatio(void)
{
    ChangeGameAnimeTimeScaleRatio(D_00179EA4, 0.0f);
}

long getDummyCount(void)
{
    return D_00179EB0;
}

void *getFrameRateMode(void)
{
    return &D_00179EA8;
}

void setFrameRateMode(void)
{
    long *p = (long *)&D_00179EB0;
    long t = iosGetTCount();
    *p = t;
    gcGlobalVar.count = t;
    func_0000C260();
}

/* The frame start task. */
static void func_0000C0E8(void)
{
    gcGlobalVar.ticks[0].a = gcGlobalVar.tick100;
    gcGlobalVar.tick100 = iosGetTCountExtension();
    func_0000B7C8();
    FlushPadHistory();
    func_0000BA70();
    graphFrameBufferReInitialize();
}

/* The frame finish task. */
static void T_0000C130(void)
{
    texTransResolve();
    gcGlobalVar.ticks[0].b = iosGetTCountExtension();
    gcGlobalVar.packetUsed = iosUsedPacketBufferSize();
    gcGlobalVar.particles = ptclCounterGet();
    ptclCounterInit();
    gcGlobalVar.frames += 1;
}

/* The GS finish task. */
static void T_0000C180(void)
{
    gcGlobalVar.ticks[1].a = D_00179EC0;
    gcGlobalVar.ticks[1].b = iosGetTCountExtension();
    (*(long *)&gpfinishctr)++;
}

/* The display list transfer task. */
static void T_0000C1D0(void)
{
    D_00179EC0 = iosGetTCountExtension();
}

void setDefaultPlayerControlButton(ControlOwner *owner)
{
    *(ControlButton *)gcGlobalVar.button = *owner->button;
}

static void func_0000C260(void)
{
    GcGlobalVar *g = &gcGlobalVar;
    unsigned long r;
    float f = g->animeRatio * 256.0f;
    g->x160 = g->x148 + g->x160;
    r = ((g->count << 8) >> 8) * (long)(int)f;
    g->x148 = 0;
    g->x158 = r >> 8;
}
