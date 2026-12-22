/* Stage manager: the stage grid, its areas and parts, their loading, and the parts' game objects
   (getstagenumber .. deleteGameObject). */
#ifndef GAMECORE_STAGE_MANAGER_H
#define GAMECORE_STAGE_MANAGER_H

#include "common.h"

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;


/* A stage data record of SH_StageDataDEFAULT; cnt counts its users. */
typedef struct {
    int v[4];
    unsigned short cnt;
    short pad;
} StageData;

/* One area of the grid: slot holds the part list handle of each segment variation. */
typedef struct {
    unsigned int ref[2];
    unsigned int slot[37];
} StageArea;

typedef struct {
    int pad0;
    unsigned int state : 2;
    unsigned int flags : 30;
    char pad8[0x38 - 8];
    unsigned int links;
} Part;

typedef struct {
    int a;
    unsigned int flags;
    char pad8[0x34];
} AreaStage;

typedef struct {
    int pad0[2];
    unsigned int slot[3];
    char pad14[0x28];
} StagePart;

typedef struct {
    unsigned int ref;
    unsigned int flags;
} SegRef;

/* The stage's grid header at D_0017A868. */
typedef struct {
    char pad0[0x14];
    float width;
    float depth;
    char pad1C[0x14];
    unsigned int areas; /* handle of the StageArea array */
    int columns;
    int rows;
    int subColumns;
    int subRows;
} StageGrid;

typedef struct {
    char name[4];
    Vec4 *position;
    int offsetX;
    int offsetZ;
    int width;
    int depth;
    int x;
    int z;
    int area;
    int part;
    char pad28[8];
    Vec4 center;
} StageContext;

/* A part's layout elements and their game objects. */
typedef struct {
    int a;
    int h;
    char pad[0x40];
    int done;
} Elem;

typedef struct {
    char pad[8];
    int obj;
    char pad2[4];
    int h;
} Ent;

typedef struct {
    char pad[8];
    char *type;
    int n;
    Ent *ents;
} GObj;

typedef struct {
    int a;
    int b;
    void *obj;
    int c;
    unsigned int h;
} GObjEnt;

typedef struct {
    int task;
} GroupEntry;

typedef struct {
    char pad0[0x20];
} LoadReq;

extern StageGrid *D_0017A868;
extern StageArea *D_0017A86C;
extern int D_0017A870; /* stage lock */
extern int D_0017A874; /* segment variation in use */
extern int D_0017A878;
extern int D_0017A87C; /* requested segment variation */
extern int D_0017A880; /* number of pending areas */
extern int D_0017A884;
extern char B_001886F0[];
extern char B_00188730[];
extern int B_00188650[]; /* loaded parts */
extern int B_00188668[]; /* loaded areas */
extern int B_00188738[]; /* pending areas */
extern char RO_0017CE30[];
extern int *DldSysUndefSymbol;
extern char SH_StageDataDEFAULT[];
extern char gcGlobalVar[];
extern char rootPtn[];
extern char _GameObject[];
extern Vec4 ZeroPoint;
extern Vec4 ZUnitVector;

extern int CheckCamFinalizerReady(void);
extern int backStageCheckLoadSeg(unsigned int *);
extern int createScriptObj(void *, int, void *, int, int, int, int, int);
extern void *gcCreateScriptObj(void *, int, void *, int, int, int, char *);
extern void gStatSetGObjAdrs(int, int);
extern char *GetLayoutClass(int);
extern int getDrawScreenWidth(void);
extern void initSlowManager(void);
extern int initstage(void *, int, int, int, int, int);
extern void iosInitKPrintfContext(void *, float, float, float, float, float, float, int, int);
extern void iosSPrintf(char *, const char *, ...);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern GroupEntry *isysGroupForFirst(void *group, int flag);
extern GroupEntry *isysGroupForNext(GroupEntry *e, int flag);
extern void isysGroupForExit(int task, int flag);
extern void isysInitGroup(void *);
extern void PauseCamFinalizer(int);
extern void ResetCamFinalizer(void);
extern void scrRun(void);
extern void SetCamFinalizerGeometry(Vec4 *, Vec4 *);
extern void sheetMgrAllReqWait(int *);
extern int sheetMgrChkStageIndexResolve(int);
extern int sheetMgrLoadSegmentIndex();
extern void sheetMgrNopSegmentIndex(int);
extern void sheetMgrUnloadSegmentIndex(void *, int, int *);
extern char *strcpy(char *, const char *);
extern void unloadObj(int);

/* Script callbacks of other groups. */
extern void func_0002D090(int);
extern void func_0002D198(int);
extern void func_0002D260(int);
extern void func_0002D388(int);
extern void func_0002D458(void);
extern void func_0002D480(int);
extern void func_0002D4F8(int);
extern void func_0002D570(int);
extern void func_0002D680(int);

int getstagenumber(int id);
/* In its own file: it needs -fno-gcse. */
extern int func_00026238(int, char *, float *, int, int);
void initlayout(int a0, int *h, int idx, int unused, int arg4, int flag);
int GetStageContext(StageContext *c);

#endif /* GAMECORE_STAGE_MANAGER_H */
