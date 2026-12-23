/* Loading of sheet files: segments, field data, map blocks and stage textures, through the sheet file system's
 * callbacks. */
#ifndef MANAGER_SHEETFILE_H
#define MANAGER_SHEETFILE_H

typedef struct Ptn Ptn;

/* The data of one field being read: how much there is and how much the load function took. */
typedef struct {
    void *fs;
    int size;
    int used;
    int pad;
} SheetFile;

struct SegHeader;

/* What a field's load or unload function gets. */
typedef struct {
    SheetFile *file;
    struct SegHeader *segment;
    int row;
    int offset;
    int size;
} SheetEvent;

typedef int (*SheetLoad)(SheetEvent *event, char *name, int size);
typedef void (*SheetUnload)(SheetEvent *event, int data, int value);
typedef void (*StageLoad)(SheetEvent *event, char *name, void *texture, int size, int x, int y, int blockType);

typedef struct {
    int offset;
    SheetLoad load;
    SheetUnload unload;
} SheetField;

typedef struct {
    int name;
    int pad4[2];
    int stride;
    int pad10[2];
    int fieldCount;
    SheetField *fields;
} SheetLayout;

/* A loaded field in a segment's row. */
typedef struct {
    int data;
    int size;
    int value;
} SheetFieldData;

/* The XFF header of a segment. */
typedef struct SegHeader {
    int name;
    void (*init)(struct SegHeader *);
    SheetLayout *layout;
    int rows;
    char *data;
    struct SegObj *obj;
    int importCount;
    struct SegImport *imports;
} SegHeader;

/* An import; its segment is DldSysUndefSymbol until it is loaded. */
typedef struct SegImport {
    SegHeader *segment;
    int id;
    unsigned int pad0 : 10;
    unsigned int weak : 1;
    unsigned int lang : 4;
    unsigned int rest : 17;
} SegImport;

typedef struct {
    char pad0[0x38];
    SegHeader *header;
    int id;
} SheetObj;

typedef struct SegObj {
    char pad0[0x38];
    SegHeader *header;
    SheetObj *sheet;
    int xff;
    unsigned int id : 19;
    unsigned int locked : 1;
    int refs : 10;
    unsigned int high : 2;
    int group;
    struct SegObj *loadNext;
    struct SegObj *initNext;
} SegObj;

/* An entry of a sheet file's list of segments. */
typedef struct {
    int sheet;
    int segment;
    int skipSize;
    int fieldSize;
} SegEntry;

typedef struct {
    int offset;
    StageLoad load;
    void *unload;
} StageField;

typedef struct {
    char pad0[0x1C];
    StageField *fields;
} StageSegDef;

typedef struct {
    char pad0[0x2C];
    void *header;
} TexSegDef;

/* Turns loaded data into a segment object. */
typedef SegObj *(*SheetTransform)(void *data, int size, int sheet);
typedef void (*BootDataFunc)(void *data, int size, int count);
typedef void (*BootFileFunc)(void *data, int index);

typedef struct {
    int id;
    int pad;
    int *archive;
} SheetFileId;

void sheetFileUnloadCallBack(SegObj *obj);
void sheetFileRead(SheetEvent *event, void *out, int size);
char *sheetFileGetDataAdrs(SheetEvent *event);
int sheetFileGetSize(SheetEvent *event);
void sheetFileLoadSegmentIndex(SheetFileId *file, int index, Ptn *partition, SheetTransform transform);
void sheetFileLoadRootSegment(Ptn *partition, SheetTransform transform);
void sheetFileLoadBootData(Ptn *partition, BootDataFunc first, BootDataFunc second, BootFileFunc file);
void sheetFileLoadMap(int name, int blockType, int c, int d, int count, Ptn *partition, SheetTransform transform);
void sheetFileLoadStageTex(int stage, Ptn *partition, SheetTransform transform);
void sheetfileInit(void);

#endif
