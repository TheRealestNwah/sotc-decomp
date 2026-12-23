#ifndef GAMECORE_INITGC_H
#define GAMECORE_INITGC_H

#include "port.h"
#include "gc_global.h"

/* The game core's frame timing, time scales and object groups: the GAMECORE
 * initgc Source group (0xB688..0xC2CC). Fields are named by offset where their
 * use isn't known yet. Other groups keep their own padded views of
 * gcGlobalVar. */

typedef struct {
    char button[0x28];
} ControlButton;

typedef struct {
    char pad0[0x10];
    ControlButton *button;
} ControlOwner;

void initgc(void);
void PauseGame(int m);
void ReleaseGame(int m);
void ChangeGameTimeScale(int a);
void ChangeGameTimeScaleRatio(float ratio);
float GetGameTimeScaleRatio(void);
void PauseAI(void);
void ReleaseAI(void);
void SwitchPadAct(void);
void *gcCreateScriptObj(void *a, void *b, int c, int d, int e, int f);
int _gcCreateChildScriptObj(int a, int b, int c, int d, int e, int f, int g, int h);
void ChangeGameAnimeTimeScaleRatio(float ratio, float time);
float GetCurrentGameAnimeTimeScaleRatio(void);
float GetGameAnimeTimeScaleRatio(void);
char *GetPlayerControlButtonContext(void);
void *getGameAnimeTimeScaleRatio(void);
void RestoreDefaultGameAnimeTimeScaleRatio(void);
void SetDefaultGameAnimeTimeScaleRatio(float ratio);
void setGameAnimeTimeScaleRatio(void);
EE_LONG getDummyCount(void);
void *getFrameRateMode(void);
void setFrameRateMode(void);
void setDefaultPlayerControlButton(ControlOwner *owner);

#endif
