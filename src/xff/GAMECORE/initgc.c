#include "port.h"
#include "gc_global.h"
#include "gamecore/initgc.h"

extern int D_00179EA0;
extern float D_00179EA4;
extern int D_00179EA8;
extern unsigned EE_LONG D_00179EB0;
extern int D_00179EB8;
extern EE_LONG D_00179EC0;
extern char D_00179EC8[];
extern char D_00179ED8[];
extern char D_00179EE8[];
extern volatile EE_LONG gpfinishctr;
extern char rootPtn[];
extern int SH_StageDataDEFAULT[];
extern char EntryPadHistory[];

extern EE_LONG iosGetTCount(void);
extern EE_LONG iosGetTCountExtension(void);
extern float iosGetSecondFromTCount(EE_LONG);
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

static void gcFrameStart(void);
static void gcFrameFinish(void);
static void gcGpFinish(void);
static void gcDlTrans(void);
static void gcRebaseAnimeTime(void);

static void advanceFixedClock(void)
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

static void gcUpdateTime(void)
{
    EE_LONG t;

    advanceFixedClock();
    if (D_00179EA8 == 0)
        t = iosGetTCount();
    else if (D_00179EA8 == 1)
        t = D_00179EB0;
    else
        t = D_00179EB0;
    gcGlobalVar.lastRealTicks = gcGlobalVar.realTicks;
    gcGlobalVar.lastGameTicks = gcGlobalVar.gameTicks;
    gcGlobalVar.lastAnimeTicks = gcGlobalVar.animeTicks;
    gcGlobalVar.count = t;
    if (gcGlobalVar.pause != 0) {
        gcGlobalVar.gameStart = ((unsigned EE_LONG)(t << 8) >> 8);
        gcGlobalVar.gameTicks = 0;
        gcGlobalVar.animeStart = (((unsigned EE_LONG)(t << 8) >> 8) * (int)(gcGlobalVar.animeRatio * 256.0f)) >> 8;
        gcGlobalVar.animeTicks = 0;
    } else {
        gcGlobalVar.gameTicks = ((unsigned EE_LONG)(t << 8) >> 8) - gcGlobalVar.gameStart;
        gcGlobalVar.animeTicks = ((((unsigned EE_LONG)(t << 8) >> 8) * (int)(gcGlobalVar.animeRatio * 256.0f)) >> 8) - gcGlobalVar.animeStart;
    }
    gcGlobalVar.realTicks = t - gcGlobalVar.realStart;
    gcGlobalVar.lastGameTime = gcGlobalVar.gameTime;
    gcGlobalVar.lastAnimeTime = gcGlobalVar.animeTime;
    gcGlobalVar.lastRealTime = gcGlobalVar.realTime;
    gcGlobalVar.gameTime = iosGetSecondFromTCount(gcGlobalVar.gameTicks + gcGlobalVar.gameBase);
    gcGlobalVar.animeTime = iosGetSecondFromTCount(gcGlobalVar.animeTicks + gcGlobalVar.animeBase);
    gcGlobalVar.realTime = iosGetSecondFromTCount(gcGlobalVar.realTicks + gcGlobalVar.realBase);
    gcGlobalVar.gameDelta = iosGetSecondFromTCount(gcGlobalVar.gameTicks - gcGlobalVar.lastGameTicks);
    gcGlobalVar.animeDelta = iosGetSecondFromTCount(gcGlobalVar.animeTicks - gcGlobalVar.lastAnimeTicks);
    gcGlobalVar.realDelta = iosGetSecondFromTCount(gcGlobalVar.realTicks - gcGlobalVar.lastRealTicks);
    gcGlobalVar.gameRate = 1.0f / gcGlobalVar.gameDelta;
    gcGlobalVar.animeRate = 1.0f / gcGlobalVar.animeDelta;
    gcGlobalVar.realRate = 1.0f / gcGlobalVar.realDelta;
}

static void gcResetTime(void)
{
    EE_LONG t;
    GcGlobalVar *g;

    advanceFixedClock();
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
    g->gameBase = t;
    g->realBase = t;
    g->animeStart = t;
    g->gameStart = t;
    g->realStart = t;
    g->animeTicks = 0;
    g->gameTicks = 0;
    g->realTicks = 0;
    g->gameTime = iosGetSecondFromTCount(t);
    g->animeTime = iosGetSecondFromTCount(g->animeTicks + g->animeBase);
    g->realTime = iosGetSecondFromTCount(g->realTicks + g->realBase);
    gcUpdateTime();
}

static inline void setRatio(float ratio)
{
    GcGlobalVar *g = &gcGlobalVar;

    g->animeRatio = ratio;
    g->animeBase = g->animeTicks + g->animeBase;
    g->animeStart = ((g->count << 8 >> 8) * (int)(ratio * 256.0f)) >> 8;
    g->animeTicks = 0;
}

/* Moves the anime time scale ratio toward its target. */
static void gcUpdateAnimeRatio(void)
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
    cur = old + vel * g->gameDelta;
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
    register float k REGPIN("$f1") = 256.0f;

    g->animeBase = g->animeTicks + g->animeBase;
    {
        register float pr REGPIN("$f0") = ratio * k;
        g->animeStart = ((g->count << 8 >> 8) * (int)pr) >> 8;
    }
    g->animeTicks = 0;
}

static void gcRebaseGameTime(void)
{
    GcGlobalVar *g = &gcGlobalVar;

    g->gameBase = g->gameTicks + g->gameBase;
    g->gameStart = g->count << 8 >> 8;
    g->gameTicks = 0;
    advanceRatio(g->animeRatio);
}

static void gcInitGlobalVar(void)
{
    int i;

    for (i = 0; i < 18; i++)
        isysInitGroup(&gcGlobalVar.collisionGroups[i]);
    gcGlobalVar.tick8 = iosGetTCountExtension();
    for (i = 0; i < 15; i++) {
        gcGlobalVar.ticks[i].start = gcGlobalVar.ticks[i].end = gcGlobalVar.tick8;
    }
    gcGlobalVar.timeRatio = 1.0f;
    gcGlobalVar.animeRatio = 1.0f;
    gpfinishctr = 0;
    gcGlobalVar.pause = 0;
    gcGlobalVar.timeScale = 0;
    gcGlobalVar.frames = 0;
    gcResetTime();
    gcGlobalVar.aiPaused = 0;
    gcGlobalVar.stage = -1;
    isysInitGroup(&gcGlobalVar.grp270);
    isysInitGroup(&gcGlobalVar.grp274);
    isysInitGroup(&gcGlobalVar.grp278);
    isysInitGroup(&gcGlobalVar.grp280);
    isysInitGroup(&gcGlobalVar.grp284);
    isysInitGroup(&gcGlobalVar.grp27C);
    InitObjectManagerResourceInfo(gcGlobalVar.resourceInfo);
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
    gcInitGlobalVar();
    gcGlobalVar.animeTarget = D_00179EA4;
    gcGlobalVar.animeSpeed = 0;
    gcGlobalVar.animeRatio = D_00179EA4;
    gcGlobalVar.animeBase = gcGlobalVar.animeTicks + gcGlobalVar.animeBase;
    gcGlobalVar.animeStart = (((gcGlobalVar.count << 8) >> 8) * (int)(D_00179EA4 * 256.0f)) >> 8;
    gcGlobalVar.animeTicks = 0;
    graphInit();
    optionFlagInit();
    initScriptSystem();
    iosSetISchedulerSubthreadTask(execScript);
    iosSetIStartFunc(gcFrameStart);
    iosSetIFinishFunc(gcFrameFinish);
    iosSetDlTransFunc(gcDlTrans);
    iosSetGpFinishFunc(gcGpFinish);
    iosSetIVSyncMode(0);
    iosPadEntryTickFunc(EntryPadHistory);
}

void PauseGame(int m)
{
    gcGlobalVar.pause |= m;
    gcRebaseGameTime();
}

void ReleaseGame(int m)
{
    gcGlobalVar.pause &= ~m;
}

void ChangeGameTimeScale(int a)
{
    gcGlobalVar.timeScale = a;
    gcRebaseGameTime();
}

void ChangeGameTimeScaleRatio(float ratio)
{
    gcGlobalVar.timeRatio = ratio;
    gcRebaseGameTime();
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
        g->animeBase = g->animeTicks + g->animeBase;
        g->animeStart = ((g->count << 8 >> 8) * (int)(ratio * 256.0f)) >> 8;
        g->animeTicks = 0;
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

EE_LONG getDummyCount(void)
{
    return D_00179EB0;
}

void *getFrameRateMode(void)
{
    return &D_00179EA8;
}

void setFrameRateMode(void)
{
    EE_LONG *p = (EE_LONG *)&D_00179EB0;
    EE_LONG t = iosGetTCount();
    *p = t;
    gcGlobalVar.count = t;
    gcRebaseAnimeTime();
}

/* The frame start task. */
static void gcFrameStart(void)
{
    gcGlobalVar.ticks[0].start = gcGlobalVar.tick100;
    gcGlobalVar.tick100 = iosGetTCountExtension();
    gcUpdateTime();
    FlushPadHistory();
    gcUpdateAnimeRatio();
    graphFrameBufferReInitialize();
}

/* The frame finish task. */
static void gcFrameFinish(void)
{
    texTransResolve();
    gcGlobalVar.ticks[0].end = iosGetTCountExtension();
    gcGlobalVar.packetUsed = iosUsedPacketBufferSize();
    gcGlobalVar.particles = ptclCounterGet();
    ptclCounterInit();
    gcGlobalVar.frames += 1;
}

/* The GS finish task. */
static void gcGpFinish(void)
{
    gcGlobalVar.ticks[1].start = D_00179EC0;
    gcGlobalVar.ticks[1].end = iosGetTCountExtension();
    (*(EE_LONG *)&gpfinishctr)++;
}

/* The display list transfer task. */
static void gcDlTrans(void)
{
    D_00179EC0 = iosGetTCountExtension();
}

void setDefaultPlayerControlButton(ControlOwner *owner)
{
    *(ControlButton *)gcGlobalVar.button = *owner->button;
}

static void gcRebaseAnimeTime(void)
{
    GcGlobalVar *g = &gcGlobalVar;
    unsigned EE_LONG r;
    float f = g->animeRatio * 256.0f;
    g->animeBase = g->animeTicks + g->animeBase;
    r = ((g->count << 8) >> 8) * (EE_LONG)(int)f;
    g->animeTicks = 0;
    g->animeStart = r >> 8;
}
