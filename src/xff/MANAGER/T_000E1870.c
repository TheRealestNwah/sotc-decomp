typedef struct {
    int sheet;
    int segment;
    int skipSize;
    int fieldSize;
} SegEntry;

typedef struct {
    void *fs;
    int size;
    int used;
    int pad;
} SheetFile;

struct SegHeader;

typedef struct {
    SheetFile *file;
    struct SegHeader *segment;
    int row;
    int offset;
    int size;
    int pad[3];
} SheetEvent;

typedef struct {
    int offset;
    int (*load)(SheetEvent *, char *, int);
    void (*unload)(SheetEvent *, int, int);
} SheetField;

typedef struct {
    int name;
    int pad4[2];
    int stride;
    int pad10[3];
    SheetField *fields;
} SheetLayout;

/* The XFF header of a segment. An import's segment is DldSysUndefSymbol until it is loaded. */
typedef struct SegHeader {
    int name;
    void (*init)(struct SegHeader *);
    SheetLayout *layout;
    int rows;
    char *data;
    struct Sheet *sheet;
    int importCount;
    struct Import *imports;
} SegHeader;

typedef struct Import {
    SegHeader *segment;
    int id;
    unsigned int pad0 : 10;
    unsigned int weak : 1;
    unsigned int lang : 4;
    unsigned int rest : 17;
} Import;

typedef struct {
    char pad0[0x38];
    SegHeader *header;
    int id;
} SheetHeaderObj;

typedef struct Sheet {
    char pad0[0x38];
    SegHeader *header;
    SheetHeaderObj *parent;
    int xff;
    unsigned int id : 19;
    unsigned int locked : 1;
    int refs : 10;
    unsigned int high : 2;
    int group;
    struct Sheet *loadNext;
    struct Sheet *initNext;
} Sheet;

typedef struct {
    int pad0;
    int size;
    int value;
} SheetFieldData;

typedef void (*SheetLoad)(SheetEvent *, char *, void *, int, int, int, int);

typedef struct {
    int offset;
    SheetLoad load;
    void (*unload)(SheetEvent *, int, int);
} StageField;

typedef struct {
    char pad0[0x1C];
    StageField *fields;
} StageSegDef;

typedef struct {
    char pad0[0x2C];
    void *header;
} TexSegDef;

extern StageSegDef _StageSegDef;
extern TexSegDef _TexSegDef;
extern int B_00151824;
extern int B_00151828;
extern void sheetFsDataRead(void *, void *, int);
extern void sheetFsSectorAlignSkip(void *);
extern Sheet *sheetMgrSheetHeaderSearchSheetDataObj(void *, int);

/* Callback for a map's blocks: hands each block, with its texture segment if it has one, to the stage segment's
   load function. */
static void T_000E1870(void *fs)
{
    int n = B_00151828;
    int i;
    SheetFile file;
    SheetEvent event;
    SheetEvent event2;
    char buf[0x1000];
    int type;
    int x;
    int y;
    int id;
    int dataSize;
    int size;
    int rest;
    char *data;

    for (i = 0; i < n; i++) {
        sheetFsDataRead(fs, &type, 4);
        if (type == 0) {
            SheetLoad load = _StageSegDef.fields[0].load;

            sheetFsDataRead(fs, &x, 4);
            sheetFsDataRead(fs, &y, 4);
            file.fs = fs;
            file.size = 0;
            file.used = 0;
            if (load != 0) {
                event.file = &file;
                event.segment = 0;
                event.row = 0;
                event.offset = 0;
                load(&event, 0, 0, 0, x, y, B_00151824);
            }
        } else {
            SegHeader *texture = 0;

            sheetFsDataRead(fs, &x, 4);
            sheetFsDataRead(fs, &y, 4);
            sheetFsDataRead(fs, &id, 4);
            sheetFsDataRead(fs, &dataSize, 4);
            {
                char array[dataSize];
                SheetLoad load = _StageSegDef.fields[0].load;
                Sheet *s;

                data = array;
                s = sheetMgrSheetHeaderSearchSheetDataObj(_TexSegDef.header, id);
                if (s != 0)
                    texture = s->header;
                __asm__("" : : "r"(data)); /* keeps the array address in its own register, as in the Original */
                sheetFsDataRead(fs, data, dataSize);
                sheetFsDataRead(fs, &size, 4);
                file.fs = fs;
                file.size = size;
                file.used = 0;
                if (load != 0 && size != 0) {
                    event2.file = &file;
                    event2.segment = 0;
                    event2.row = 0;
                    event2.offset = 0;
                    load(&event2, data, texture, size, x, y, B_00151824);
                }
                rest = file.size - file.used;
                while (rest > 0) {
                    int chunk = rest > 0x1000 ? 0x1000 : rest;

                    sheetFsDataRead(fs, buf, chunk);
                    rest -= chunk;
                }
            }
        }
        if (i + 1 < n) {
            __asm__(""); /* lengthens the loop constant's life by one, for the Original's register choice */
            sheetFsSectorAlignSkip(fs);
        }
    }
}
