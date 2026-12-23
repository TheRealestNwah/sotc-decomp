#ifndef MANAGER_SHEETMGR_H
#define MANAGER_SHEETMGR_H

typedef struct Ptn Ptn;
typedef struct Sheet Sheet;
typedef struct SheetHeaderObj SheetHeaderObj;

/* An import of a sheet's XFF header (0xC bytes). Once resolved, addr points
 * at the exporting sheet's header, or at DldSysUndefSymbol. */
typedef struct SheetImport {
    struct SheetXffHeader *addr;
    int id;
    union {
        unsigned int flags;
        struct {
            unsigned int pad0 : 10;
            unsigned int weak : 1;
            unsigned int lang : 4;
            unsigned int rest : 17;
        } f;
    };
} SheetImport;

/* The XFF header of a sheet module. */
typedef struct SheetXffHeader {
    int name;
    int id;
    void (*unload)(struct SheetXffHeader *);
    char padC[8];
    Sheet *sheet;
    int nimp;
    SheetImport *imp;
} SheetXffHeader;

/* A sheet data object (0x60 bytes, isys object type 5). */
struct Sheet {
    int **code;
    char pad4[0x34];
    SheetXffHeader *hdr;
    SheetHeaderObj *parent;
    int xff;
    union {
        unsigned int flags;
        struct {
            unsigned int id : 19;
            unsigned int locked : 1;
            int refs : 10;
            unsigned int high : 2;
        } f;
    };
    int group;
    Sheet *loadNext;
    Sheet *initNext;
    Sheet *mgrNext;
    Sheet *next;
    Sheet *prev;
};

/* A sheet header object (0x4C bytes, isys object type 4). */
struct SheetHeaderObj {
    char pad0[0x38];
    SheetXffHeader *hdr;
    int id;
    Sheet *head;
    SheetHeaderObj *next;
    SheetHeaderObj *prev;
};

/* The indexed data of a segment-index module, see func_000E2CC8. */
typedef struct {
    char pad0[0xC];
    int stride;
    int count;
    int *offs;
} SegIndexInfo;

typedef struct {
    char pad0[8];
    SegIndexInfo *info;
    char padC[4];
    char *base;
} SegIndexMod;

typedef struct {
    char pad0[0x38];
    SheetXffHeader *seg;
} StageDef;

/* A request to the sheet manager thread (0x30 bytes). The meaning of a8..a24
 * depends on op. */
typedef struct SheetReq {
    int op;
    unsigned int flags;
    int a8;
    int aC;
    int a10;
    int a14;
    int a18;
    int a1C;
    int a20;
    int a24;
    int *status;
    struct SheetReq *next;
} SheetReq;

typedef struct {
    SheetReq *head;
    SheetReq *tail;
} SheetReqQueue;

typedef struct {
    int unknown;
    unsigned char *entries;
    unsigned char *bits;
} SkipInfo;

typedef struct {
    char pad0[0x1C];
    void (**fns)(int, int);
} StageSegDef;

void sheetMgrResolve(int all);
void sheetMgrInit(void);
void sheetWait(void);
int sheetIdToName(int i);
SheetHeaderObj *sheetHeaderObjSearchSheetId(int i);
Sheet *sheetMgrSheetHeaderSearchSheetDataObj(SheetHeaderObj *mgr, int id);
Sheet *sheetMgrSearchSheetDataObj(int idx, int hash);
void sheetMgrAddSegLoadList(Sheet *s);
Sheet *sheetMgrGetSegLoadHeader(void);
void sheetMgrAddSegInitList(Sheet *s);
int sheetMgrCheckSegInitList(Sheet *s);
Sheet *sheetMgrGetSegInitHeader(void);
void sheetMgrCreateStageIndexSkipInfo(int count);
int sheetMgrChkStageIndexResolve(int i);
void sheetMgrLoadSegmentIndex(int a, int b, int *result);
void sheetMgrUnloadSegmentIndex(int a, int b, int *result);
void sheetMgrNopSegmentIndex(int *result);
void sheetMgrMapDataLoad(int arg, int b, int c, int d, int e, int *result);
void sheetMgrMapDataUnloadOneBlock(int a, int b, int c, int *result);
void sheetMgrStageTexLoad(int arg, int a, int b, int *result);
void sheetMgrStageTexUnload(int arg, int a, int b, int *result);
void sheetMgrAdpcmIntLoad(int a, int b, int c, int d, int e, int f, int *result);
void sheetMgrDirectFileLoad(int a, int b, int c, int d, int *result);
void sheetMgrAllReqWait(int *result);
void sheetMgrSpecialFsStart(int name, int arg, int *result);
void sheetMgrSpecialFsEnd(int fs, int *result);
void sheetMgrSetNoWaitMode(int mode);
int *getSheetDebugNoLoadMode(void);

#endif
