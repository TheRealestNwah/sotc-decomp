/* Screen fades: the fade parameter blocks, the fade state machine and the script commands that start fades. */
#include "gamecore/gcmain_fade.h"

typedef struct {
    char unk0[0x168];
    float time;
} GcGlobalVar;

extern GcGlobalVar gcGlobalVar;
extern int ScrIntrDef_SCREEN_FADEIN;
extern int ScrIntrDef_SCREEN_FADEOUT;
extern float D_0017A01C; /* fade time */
extern int D_0017A020;   /* fade state */
extern int D_0017A024;   /* fade status bits */

extern void sheetMgrSetNoWaitMode(int);
extern void setFadeColor(int);
extern void scriptIntrSignal(int);
extern void ReleaseGame(int);
extern void PauseGame(int);
extern void scrRun(void);

/* Runs the requested fade: 100/101 fade out, 200/201 fade in. */
void fadeTickProc(void)
{
    do {
        switch (D_0017A020) {
        case 0:
            break;
        case 100:
            setFade(1.0f, D_0017A01C);
            D_0017A020++;
            sheetMgrSetNoWaitMode(1);
        case 101:
            if (getFade() == 0) {
                D_0017A020 = 0;
                D_0017A024 |= 2;
            }
            break;
        case 200:
            setFade(0.0f, D_0017A01C);
            D_0017A020++;
        case 201:
            if (getFade() == 0) {
                D_0017A020 = 0;
                D_0017A024 |= 8;
                sheetMgrSetNoWaitMode(0);
            }
            break;
        }
    } while (0);
}

void initFadeParam(FadeParam *fade, float time)
{
    GcGlobalVar *g = &gcGlobalVar;

    fade->s.start = g->time;
    fade->s.end = g->time;
    fade->s.from = time;
    fade->s.cur = time;
    fade->s.to = time;
}

void setFadeParam(FadeParam *fade, int kind, float to, float time)
{
    fade->s.start = gcGlobalVar.time;
    fade->s.end = gcGlobalVar.time + time;
    fade->s.from = fade->s.cur;
    fade->s.to = to;
    fade->s.kind = kind;
}

void calcFadeParam(FadeParam *f)
{
    float time = gcGlobalVar.time;
    float endTime = f->s.end;

    if (time <= endTime) {
        float startTime = f->s.start;
        float value = f->s.from;

        time = (time - startTime) / (endTime - startTime);
        value += (f->s.to - value) * time;
        f->s.cur = value;
    } else {
        f->s.cur = f->s.to;
    }
}

int checkFadeParam(FadeParam *f)
{
    if (gcGlobalVar.time <= f->s.end)
        return 1;
    return 0;
}

int fadeCheck(void)
{
    return D_0017A020;
}

int fadeChkStat(int mask)
{
    return (D_0017A024 & mask) != 0;
}

void fadeWait(void)
{
    if (D_0017A020 != 0) {
        do {
            scrRun();
        } while (D_0017A020 != 0);
    }
}

void fadeIn(int wait, int release, float t)
{
    if (t == 0.0f) {
        setFadeValue(0.0f);
        return;
    }
    D_0017A024 = 7;
    D_0017A020 = 200;
    D_0017A01C = t;
    if (release != 0)
        ReleaseGame(1);
    scriptIntrSignal(ScrIntrDef_SCREEN_FADEIN);
    if (wait != 0) {
        while (D_0017A020 != 0)
            scrRun();
    }
}

static inline void doFadeOut(int wait, int pause, float t)
{
    if (t == 0.0f) {
        setFadeValue(1.0f);
        return;
    }
    D_0017A024 = 1;
    D_0017A020 = 100;
    D_0017A01C = t;
    scriptIntrSignal(ScrIntrDef_SCREEN_FADEOUT);
    if (wait != 0) {
        while (D_0017A020 != 0)
            scrRun();
        if (pause != 0)
            PauseGame(1);
    }
}

void fadeOut(int wait, int pause, float t)
{
    setFadeColor(0);
    doFadeOut(wait, pause, t);
}

void fadeWhiteOut(int wait, int pause, float t)
{
    setFadeColor(1);
    doFadeOut(wait, pause, t);
}

void scrSetFadeColorBlack(void)
{
    setFadeColor(0);
}

void scrSetFadeColorWhite(void)
{
    setFadeColor(1);
}

static inline void startFadeIn(float t)
{
    if (t == 0.0f) {
        setFadeValue(0.0f);
        return;
    }
    D_0017A024 = 7;
    D_0017A020 = 200;
    D_0017A01C = t;
    scriptIntrSignal(ScrIntrDef_SCREEN_FADEIN);
    t = 0; /* keeps the call above from becoming a tail call */
}

static inline void startFadeOut(float t)
{
    if (t == 0.0f) {
        setFadeValue(1.0f);
        return;
    }
    D_0017A024 = 1;
    D_0017A020 = 100;
    D_0017A01C = t;
    scriptIntrSignal(ScrIntrDef_SCREEN_FADEOUT);
    t = 0; /* keeps the call above from becoming a tail call */
}

void scrFadeBlackIn(float t)
{
    setFadeColor(0);
    startFadeIn(t);
}

void scrFadeWhiteIn(float t)
{
    setFadeColor(1);
    startFadeIn(t);
}

void scrFadeBlackOut(float t)
{
    setFadeColor(0);
    startFadeOut(t);
}

void scrFadeWhiteOut(float t)
{
    setFadeColor(1);
    startFadeOut(t);
}

void _fadeOut(int wait, int pause, float t)
{
    if (t == 0.0f) {
        setFadeValue(1.0f);
        return;
    }
    D_0017A024 = 1;
    D_0017A020 = 100;
    D_0017A01C = t;
    scriptIntrSignal(ScrIntrDef_SCREEN_FADEOUT);
    if (wait != 0) {
        while (D_0017A020 != 0)
            scrRun();
        if (pause != 0)
            PauseGame(1);
    }
}

void fadeBlackOut(int wait, int pause, float t)
{
    setFadeColor(0);
    doFadeOut(wait, pause, t);
}

void scrFadeIn(float t)
{
    startFadeIn(t);
}
