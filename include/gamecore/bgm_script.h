#ifndef GAMECORE_BGM_SCRIPT_H
#define GAMECORE_BGM_SCRIPT_H

#include "port.h"
#include "dld.h"
#include "gc_global.h"
#include "script_ctrl_work.h"

/* GAMECORE BGM script / ADPCM package group (src/xff/GAMECORE/bgm_script.c):
 * the script-driven BGM slot allocator and state machine, the boss, sound
 * script and environment ticks, and the ADPCM package tables. Structs are
 * padded views: only the fields the group reads are named. */

typedef struct Play Play;
typedef void (*BgmHook)();

/* One BGM script entry (0x50 bytes). The two entry kinds the group walks share
   the layout: a condition at handle (startBgmEntries) or cond (selectBgmEntry). */
typedef struct Entry {
    unsigned int bgm;
    unsigned int caption;
    unsigned int handle;
    int once;
    float limit;
    unsigned int cond;
    int keep;
    float limit2;
    float delay;
    float vol2;
    unsigned int onPlay;
    unsigned int volCtrl;
    unsigned int onTick;
    int endMode;
    float endTime;
    float fade;
    Play *busy;
    unsigned int flags;
    char p48[8];
} Entry;

typedef union SlotTimer {
    int clear;
    float t;
} SlotTimer;

/* One play slot of B_001887D0[3] (0x40 bytes). */
struct Play {
    int state;
    int prio;
    int arg;
    int done;
    float start;
    int count;
    int *hnd;
    Entry *owner;
    void *ctx;
    float fade;
    SlotTimer tmr28;
    SlotTimer tmr2C;
    void (*cb)(Play *);
    float vol;
    long long mode;
};

typedef struct Pkg {
    int type;
    unsigned int h[2];
    int area;
} Pkg;

typedef struct Cond {
    unsigned int h;
    float mul;
} Cond;

typedef struct VolCtrl {
    int kind;
    int vol;
    float f8;
    float lo;
    float hi;
    Cond cond[3];
} VolCtrl;

extern int gstatKaisouMode;
extern int ScrIntrDef_TIMEATTACK_MENU_START;

extern Pkg *B_00188890[4];
extern Pkg *B_001888A0[4];
extern Pkg *B_001888B0[1];
extern Pkg *B_001888B8[5];
extern Play B_001887D0[3];
extern Play *B_001888D0[2];
extern Play *B_001888D8[2];
extern int B_001887C8;
extern int B_001888E0;
extern int D_0017A930;
extern Play *D_0017A934;
extern int D_0017A938;
extern long long D_0017A940[];
extern int D_0017A960;
extern int D_0017A964;
extern void *D_0017A968;
extern void *D_0017A96C;
extern Play *D_0017A970;
extern int D_0017A974;

extern int scriptIntrSignal();
extern void adpcmCloseFadeSetVol(int, float);
extern int *bgmStandbyWithPri(void *, int, BgmHook, Play *, int);
extern int bgmChkStandbyComplete(int *);
extern void bgmPlay(int *, float);
extern void bgmChangeVol(int *, float, float);
extern void bgmStop(int *, int *, float);
extern void adpcmSetPan(int, float);
extern void adpcmSetPitch(int, float, float);
extern void execSCRBaseFunc(void *, unsigned int *);
extern int execCondition(void *, void *);
extern void *SCRGetFirstObj(void *);
extern char *GetLayoutClass(void *);
extern int GetStageAreaNumberByPos(void *);
extern void DisplayCaptionTableChild(unsigned int *, void *, int);
extern SCRDataCtrlWork *getSCRDataCtrlWork();
extern EE_LONG getPlayerLastAttrStatus(void);
extern int soundGetRevMode(void);
extern void *getPlayerLastParentObj(void);
extern int rand(void);
extern void testGetCamPos(float *, float *);
extern void iosInverseMatrix(float *, float *);
extern void iosApplyRotMatrix(float *, float *, float *);
extern void iosGetStabXZVector(float *, float *);
void scriptNormalHook(int a, int b, int c, int d, char *e);
void demoNormalHook(int a, int b, int c, int d, char *e);
static void demoBgmEnd(void);

int time_attack_begin(void);
void soundScriptTickProc(void *obj);
int bgmDemoPackagePreload(Pkg *pkg);
void initAdpcmPackage(char *a);
void deleteAdpcmPackage(char *a);
void bgmScriptSetStatus(int status);
void bgmPlayerDemoEndTypeAllClose(void);
void bgmMinPriorityForceClose(int priority);
void bgmScriptTickProc(void);
void bgmScriptBossTickProc(void *obj);
void bgmScriptSendSoundSignal(int arg0);
int bgmScriptRecvSoundSignal(int arg0);
void bgmDemoPackagePlay(Pkg *package);
void bgmEnvTickProckMask(int arg0);
void initBgmScript(void);
void bossNormalHook(int a, int b, int c, int d, Play *e);

#endif
