#ifndef GAMECORE_SEAMLESS_STAGE_H
#define GAMECORE_SEAMLESS_STAGE_H

#include "common.h"

/* One loaded stage object (a chip's model) in the doubly linked list at D_0017A3D4. */
typedef struct SeamlessObj {
    int x;
    int y;
    int layer;
    int id; /* layout object */
    int arg;
    struct SeamlessObj *prev;
    struct SeamlessObj *next;
} SeamlessObj;

typedef struct {
    unsigned int lo : 4;  /* state */
    unsigned int hi : 28; /* model size */
} ChipFlags;

/* A load area group; kind selects how list is laid out. */
typedef struct AreaGroup {
    int kind;
    int x;
    int y;
    int near;
    int extra;
    int count;
    void *list; /* CellSpan (kind 5) or CellRect */
    int entry;
    struct AreaGroup *next;
} AreaGroup;

typedef struct {
    short x;
    short y;
    short w;
    short pad;
} CellSpan;

typedef union {
    struct {
        short x, y, w, h;
        int group;
    } s;
    int w[3];
} CellRect;

typedef struct {
    int data[2]; /* SeamlessObj of each layer */
    ChipFlags flags[2];
    AreaGroup *grp;
    int f14;
} ChipRow;

/* The stage's chip map at D_0017A340. */
typedef struct {
    int state;
    int busy;
    ChipRow *chips;
    int arg;
    int hdr;
    int sheetA;
    int sheetACount;
    int sheetB;
    int sheetBCount;
    int a24;
    int originX;
    int originZ;
    int areaW;
    int areaH;
    int unitX;
    int unitZ;
    float chipW;
    float chipD;
    int columns;
    int rows;
    float offsetX;
    float offsetZ;
    int count;
} StageMap;

typedef struct {
    char pad0[4];
    int nx;
    int ny;
    int cw;
    int ch;
    float sx;
    float sy;
    int dx;
    int dy;
    float ox;
    float oy;
    char pad2C[0x18];
    unsigned int h44;
    unsigned int h48;
} StageHdr;

typedef struct {
    char pad0[0x10];
    StageHdr *hdr;
} StageArg;

typedef struct {
    char pad0[0x40];
    long updateTime;
    long sleepTime;
    char pad50[0x1CC - 0x50];
    char group[0x308 - 0x1CC];
    int scriptPriority;
    char pad30C[0x340 - 0x30C];
    float cameraPos[4];
} GlobalVar;

/* The char member lets the id stores alias the position and offset floats, as in the original. */
typedef union {
    int i;
    char alias;
} ChipID;

/* A straight line of chips, along x (dir 0) or y (dir 1). */
typedef struct {
    int z;
    int dir;
    int x;
    int y;
    int count;
} LoadRequest;

typedef struct Run {
    int dir;
    int z;
    int x;
    int y;
    int count;
    struct Run *next;
} Run;

typedef struct {
    int x;
    int y;
    int pad[2];
} Cell;

typedef struct {
    int near;
    int far;
} Range;

typedef struct {
    int x;
    int y;
} ChipArg;

/* Area sheet records: rectangles (func_00022980) and points (func_00022CD0). */
typedef struct {
    int unk0;
    unsigned int sheet;
    int unk8;
    int unkC;
    int unk10;
} AreaRectEntry;

typedef struct {
    int x;
    int y;
    int unk8;
    int unkC;
    unsigned int sheet;
} AreaPointEntry;

typedef struct {
    int unk0;
    unsigned short x;
    short pad6;
    unsigned short y;
    short padA;
    unsigned short w;
    short padE;
    unsigned short h;
    short pad12;
    int unk14;
} AreaSrc;

typedef struct {
    unsigned short x;
    short pad2;
    unsigned short y;
    short pad6;
    unsigned short z;
    short padA;
} PointSrc;

typedef union {
    struct {
        short x, y, z, pad;
    } s;
    int w[2];
} Point;

typedef struct {
    char pad0[0x44];
    unsigned int listA;
    unsigned int listB;
} SheetPair;

typedef struct {
    int done;
    int step;
} UnloadReq;

typedef struct {
    void *name;
    int a;
    void *b;
    char pad[0x30];
    int c;
    char pad2[0x20];
    void *disp;
    int pad3;
    void *clip;
    void *light;
    char pad4[0xC];
} LayoutDesc;

typedef struct {
    char pad[0x260];
    long long flags;
} LayoutWork;

typedef struct {
    char pad[0x144];
    LayoutWork *work;
} Layout;

extern StageMap D_0017A340;
extern ChipRow *D_0017A348; /* D_0017A340.chips */
extern AreaGroup *D_0017A310;
extern int D_0017A314;
extern int D_0017A318;
extern int D_0017A31C;
extern int D_0017A320;
extern int D_0017A324;
extern int D_0017A328;
extern int D_0017A32C;
extern int D_0017A330[];
extern int D_0017A338[];
extern int D_0017A344;
extern int D_0017A34C;
extern int D_0017A364;
extern float D_0017A380; /* D_0017A340.chipW */
extern char D_0017A3AC[];
extern float D_0017A3B0;
extern int D_0017A3B4;
extern int D_0017A3D0;
extern SeamlessObj *D_0017A3D4;
extern char D_0017A3D8[];
extern float B_0018860C;
extern const char RO_0017CCB8[];
extern const char RO_0017CCD0[];
extern GlobalVar gcGlobalVar;
extern char rootPtn[];
extern int schedGarbageDisableFlag;
extern int *DldSysUndefSymbol;

extern void CalcLightLayoutObj(void);
extern int CheckCamFinalizerReady(void);
extern void ClipLayoutObjModel(void);
extern void *CreateLayoutObj(void *, int, void *);
extern void DispLayoutObjModel(void);
extern char *GetLayoutClass(int);
extern void ResetCamFinalizer(void);
extern void _isysDeleteGroup(void *, void *, int);
extern int createScriptObj(void *, void *, int, int, int, int, int, int);
extern void garbageNmoCallBack(void);
extern void gcCreateScriptObj(void *, int, void *, int, int, int, const char *);
extern int getModuleSize(int);
extern void iosFree(void *);
extern long iosGetTCountExtension(void);
extern void *iosMallocAlign(void *, int, int);
extern int iosMallocInGarbagePtn(int, int);
extern void iosMallocSetExecGarbageCallback(int, void *, int);
extern int isysAddGroupWithLinkParam(int, void *, int, int);
extern int isysCreateModuleObjExisted(int, int, void *, int, int, int, int);
extern int isysGetXffEntryPointPreRelocation(int);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern void isysRequestDeleteObj(void *);
extern int isysResolveOneModuleObj(int);
extern void isysSleepSubThread(void);
extern void *memset(void *, int, unsigned int);
extern void modelInitialize(int, int, char *);
extern int modelGetWorkSize(int);
extern void scrRun(void);
extern void setZFogFar(float);
extern void sheetFileRead(int, int, int);
extern void sheetMgrMapDataLoad(int, int, int, int, int, int *);
extern void sheetMgrMapDataUnloadOneBlock(int, int, int, int *);
extern void sheetMgrStageTexLoad(int, int, int, int *);
extern void sheetMgrStageTexUnload(int, int, int, int *);
extern void sheetWait(void);
extern void vschedSetNextFrameForceGarbage(void);

void getStageChipID(float *pos, ChipID *x, ChipID *z);
int getStageAreaIndexByPos(float *pos);
void EntrySeamlessStageObject(int id, int arg, int x, int y, int layer, int hi);
int SeamlessStageLoadComplete(void);
AreaGroup *CreateLoadAreaGroupData(void);
void DeleteNoUseLoadAreaGroupData(AreaGroup *g);
void InitSeamlessStageLoad(StageArg *arg);
int loadCdSeamlessStageFile(int file, int mode, int arg2, int size, int x, int y, int z);
void DeleteLoadAreaGroupData(AreaGroup *g);
void forceLoadSeamlessStage(void);
void *DeleteSeamlessStageObject(int layer, int group, unsigned int *count);

static inline int chipNo(int x, int y)
{
    if (x < 0 || x >= D_0017A340.columns || y < 0 || y >= D_0017A340.rows)
        return -1;
    return y * D_0017A340.columns + x;
}

/* The pins keep the row product and the chip number in the Original's registers. */
static inline ChipRow *getChip(int x, int y)
{
    register int no __asm__("$4");
    register int row __asm__("$5");

    if (x < 0 || x >= D_0017A340.columns || (row = y * D_0017A340.columns, y < 0) || y >= D_0017A340.rows)
        no = -1;
    else {
        no = row + x;
    }
    return (ChipRow *)(no * sizeof(ChipRow) + (int)D_0017A340.chips);
}

/* chipNo with the width pinned and the row tested through a long copy (getStageAreaIndexByPos). */
static inline int areaIndex(int x, int y)
{
    register int w asm("$3");
    long yy = y;
    if (x < 0 || x >= (w = D_0017A340.columns) || yy < 0 || yy >= D_0017A340.rows)
        return -1;
    return y * w + x;
}

static inline int getChipState(int no, int z)
{
    int s;

    if (no != -1)
        s = D_0017A340.chips[no].flags[z].lo;
    else
        s = 7;
    return s;
}

/* getChipState through the D_0017A348 symbol. */
static inline int getChipStateAt(int no, int z)
{
    int s;

    if (no != -1)
        s = D_0017A348[no].flags[z].lo;
    else
        s = 7;
    return s;
}

static inline int getKind(int x, int y)
{
    AreaGroup *g = D_0017A340.chips[chipNo(x, y)].grp;

    return g != 0 ? g->kind : 0;
}

static inline void *getChipObject(int layer, int no)
{
    void *data = (void *)D_0017A340.chips[no].data[layer];
    return data != 0 ? *(void **)((char *)data + 0xC) : 0;
}

static inline void clearChip(int x, int y, int v)
{
    StageMap *m = &D_0017A340;

    if (m->chips[x].data[y] != 0)
        iosFree((void *)m->chips[x].data[y]);
    m->chips[x].data[y] = 0;
    m->chips[x].flags[y].lo = v;
    m->chips[x].flags[y].hi = 0;
}

/* Sheet data is found through a back offset in the low 18 bits of the handle. */
static inline int *dldSheet(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return t;
}

static inline char *dldData(unsigned int *h)
{
    int *t = dldSheet(h);

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] : 0;
}

static inline int dldCount(unsigned int *h)
{
    int *t = dldSheet(h);

    return (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
}

#endif /* GAMECORE_SEAMLESS_STAGE_H */
