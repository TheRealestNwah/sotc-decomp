#ifndef GAMECORE_GAMEFLOW_H
#define GAMECORE_GAMEFLOW_H

typedef struct {
    char pad0[0x178];
    float time;
    char pad17C[0x1AC - 0x17C];
    int menuOpen;
    char pad1B0[0x280 - 0x1B0];
    char group[0x2B0 - 0x280];
    char objList[4];
    char horseList[4];
} GcGlobal;

typedef struct {
    int pad0;
    int status;
} ScriptCtrlDef;

typedef struct {
    int done;
    int a;
    int b;
    int run;
    int end;
} BootWork;

typedef struct {
    int normal;
    int pad4;
    int hard;
    int padC;
    int *flag;
} TAItem;

typedef struct {
    char pad[0x10];
    TAItem *items;
} TAList;

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;

typedef struct {
    int v[3];
} Segs;

void st_menupause(void);
void st_gameflow(void);
void gameflowBossEyeCameraDisable(int on);
int gameflowMpegCancelChk(void);
void gameflowSheetMgrAllReqWait(void);
void gameflowSheetMgrSplFsStart(char *a);
void gameflowSheetMgrSplFsEnd(char *a);
void gameflowSelectGameoverMenu(int arg0);
void gameflowChangeHorse(void);
void gameflowSetPos(void *o, float x, float y, float z, float rx, float ry, float rz);
void gameflowJumpOp2DemoSkip(void);
void gameflowSetPauseEnable(int enable);
void gameflowSetCaptionPause(int on);
void gameflowGameOver(void);
int gameflowGetJumpSekiban(void);
void gameflowSetJumpSekiban(int arg0);
void gameflowJumpOp2DemoNoSkip(void);

#endif /* GAMECORE_GAMEFLOW_H */
