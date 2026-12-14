#ifndef GAMECORE_INITGC_H
#define GAMECORE_INITGC_H

/* The game core's frame timing, time scales and object groups: the GAMECORE
 * initgc Source group (0xB688..0xC2CC). Fields are named by offset where their
 * use isn't known yet. Other groups keep their own padded views of
 * gcGlobalVar. */

typedef struct {
    long a;
    long b;
} GcTickPair;

typedef struct {
    unsigned long count;  /* 0x000: frame counter (TCount or the dummy count) */
    long tick8;           /* 0x008 */
    GcTickPair ticks[15]; /* 0x010: task start/end times */
    long tick100;         /* 0x100 */
    long x108;
    long x110;
    long x118;
    long x120;
    long x128;
    long x130;
    unsigned long x138;
    long x140;
    long x148;
    long x150;
    unsigned long x158;
    long x160;
    float x168;
    float x16C;
    float x170;
    float x174;
    float x178;
    float x17C;
    float x180;
    float x184;
    float x188;
    float x18C;
    float x190;
    float x194;
    int timeScale;     /* 0x198 */
    float timeRatio;   /* 0x19C */
    float animeRatio;  /* 0x1A0: current anime time scale ratio */
    float animeSpeed;  /* 0x1A4: change per second toward animeTarget */
    float animeTarget; /* 0x1A8 */
    int pause;         /* 0x1AC: PauseGame bits */
    long frames;       /* 0x1B0 */
    char pad1B8[0x8];
    float packetUsed;  /* 0x1C0 */
    int particles;     /* 0x1C4 */
    char res1C8[0x228 - 0x1C8];
    int grp228[18];
    int grp270;
    int grp274;
    int grp278;
    int grp27C;
    int grp280;
    int grp284;
    int grp288[8];
    char pad2A8[0x2EC - 0x2A8];
    int grp2EC[4];
    int grp2FC;
    int grp300;
    int grp304;
    void *ptn;         /* 0x308 */
    int x30C;
    int aiPaused;      /* 0x310 */
    char button[0x28]; /* 0x314: player control button context */
} GcGlobalVar;

extern GcGlobalVar gcGlobalVar;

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
long getDummyCount(void);
void *getFrameRateMode(void);
void setFrameRateMode(void);
void setDefaultPlayerControlButton(ControlOwner *owner);

#endif
