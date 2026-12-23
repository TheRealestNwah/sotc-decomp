/* Needs -fno-strict-aliasing (config/ee_cflags.json). */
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

extern Sheet *(*B_0015181C)(void *, int, int);
extern void *B_00151820;
extern int sheetFsLanguageCode;
extern void *DldSysUndefSymbol;
extern void sheetFsDataRead(void *, void *, int);
extern void sheetFsSkipRead(void *, int);
extern void *iosMallocAlign(void *, int, int);
extern void iosJumpRecoverPoint(const char *, ...);
extern char *sheetIdToName(int);
extern SheetHeaderObj *sheetHeaderObjSearchSheetId(int);
extern Sheet *sheetMgrSearchSheetDataObj(int, int);
extern void sheetMgrAddSegInitList(Sheet *);
extern void sheetMgrAddSegLoadList(Sheet *);
extern int sheetMgrCheckSegInitList(Sheet *);
extern Sheet *sheetMgrGetSegInitHeader(void);
extern Sheet *sheetMgrGetSegLoadHeader(void);
extern void sheetMgrResolve(int);

/* Counts a user of the segment. */
static inline void incSegRefCnt(Sheet *s)
{
    if (s->refs < 0x1FF)
        s->refs++;
    else {
        SegHeader *h = s->header;

        iosJumpRecoverPoint("incSegRefCnt:seg ref over %s:%s\n", h->layout->name, h->name);
    }
}

static inline SegHeader *getImport(Import *e)
{
    SegHeader *s = e->segment;

    if (s == 0 || s == DldSysUndefSymbol)
        return 0;
    return s;
}

/* Loads the segments that a sheet file lists: creates the ones not in memory yet, resolves them, runs the load
   function of each of their fields and counts the users of what they import. */
static void func_000E1270(void *fs, int all)
{
    int n;
    int i;
    int num; /* n again: the second loop keeps its own copy */

    sheetFsDataRead(fs, &n, 4);
    {
        SegEntry entries[n];
        int loaded[n];

        sheetFsDataRead(fs, entries, sizeof(entries));
        for (i = 0; i < n; i++) {
            int sheet = entries[i].sheet;
            Sheet *s;

            s = sheetMgrSearchSheetDataObj(sheet, entries[i].segment);
            if (s != 0) {
                sheetFsSkipRead(fs, entries[i].skipSize);
                loaded[i] = 1;
            } else {
                int nameSize;
                int size;

                loaded[i] = 0;
                sheetFsDataRead(fs, &nameSize, 4);
                sheetFsDataRead(fs, &size, 4);
                {
                    char name[nameSize];
                    void *data;
                    SheetHeaderObj *obj;

                    sheetFsDataRead(fs, name, nameSize);
                    data = iosMallocAlign(B_00151820, size, 0x10);
                    sheetFsDataRead(fs, data, size);
                    obj = sheetHeaderObjSearchSheetId(sheet);
                    /* The EUC-JP text says "not found". */
                    if (obj == 0)
                        iosJumpRecoverPoint("_loadSegIndexCallBack:sheet %s"
                                            "\xa4\xac\xa4\xdf\xa4\xc4\xa4\xab\xa4\xea\xa4\xde\xa4\xbb\xa4\xf3\n",
                                            sheetIdToName(sheet));
                    s = B_0015181C(data, size, obj->id);
                    sheetMgrAddSegInitList(s);
                }
            }
            sheetMgrAddSegLoadList(s);
        }
        sheetMgrResolve(all);
        num = n;
        for (i = 0; i < num; i++) {
            int count;
            int nameSize;

            if (entries[i].fieldSize == 0)
                continue;
            if (loaded[i] != 0) {
                sheetFsSkipRead(fs, entries[i].fieldSize);
                continue;
            }
            sheetFsDataRead(fs, &count, 4);
            sheetFsDataRead(fs, &nameSize, 4);
            {
                char name[nameSize];
                int sheet = entries[i].sheet;
                int segment = entries[i].segment;
                Sheet *s;
                SegHeader *header;
                SheetLayout *layout;
                int j;

                sheetFsDataRead(fs, name, nameSize);
                s = sheetMgrSearchSheetDataObj(sheet, segment);
                if (s == 0)
                    iosJumpRecoverPoint("_loadSegIndexCallBack:%s %s sdobj segid %x not found\n",
                                        sheetIdToName(sheet), name, segment);
                header = s->header;
                layout = header->layout;
                for (j = 0; j < count; j++) {
                    int row;
                    int field;
                    int dataSize;
                    int size;

                    sheetFsDataRead(fs, &row, 4);
                    sheetFsDataRead(fs, &field, 4);
                    sheetFsDataRead(fs, &dataSize, 4);
                    sheetFsDataRead(fs, &size, 4);
                    {
                        char data[dataSize];
                        char *record = header->data + layout->stride * row;
                        int offset = layout->fields[field].offset;
                        int (*load)(SheetEvent *, char *, int) = layout->fields[field].load;
                        SheetFieldData *out = (SheetFieldData *)(record + offset);
                        SheetFile file;
                        SheetEvent event;
                        int rest;

                        file.fs = fs;
                        file.size = size;
                        file.used = 0;
                        sheetFsDataRead(fs, data, dataSize);
                        if (load != 0 && sheetMgrCheckSegInitList(s)) {
                            event.file = &file;
                            event.segment = header;
                            event.row = row;
                            event.offset = offset;
                            event.size = size;
                            out->size = size;
                            out->value = load(&event, data, file.size);
                        }
                        rest = file.size - file.used;
                        if (rest != 0)
                            sheetFsSkipRead(fs, rest);
                    }
                }
            }
        }
    }
    {
        Sheet *s;

        for (s = sheetMgrGetSegInitHeader(); s != 0; s = s->initNext) {
            if (s->parent->header->init != 0)
                s->parent->header->init(s->header);
        }
    }
    {
        Sheet *s;

        for (s = sheetMgrGetSegLoadHeader(); s != 0; s = s->loadNext) {
            SegHeader *header = s->header;
            int i;

            incSegRefCnt(s);
            for (i = 0; i < header->importCount; i++) {
                Import *e = &header->imports[i];
                SegHeader *t;

                if (e->lang != 0 && e->lang != sheetFsLanguageCode)
                    continue;
                t = getImport(e);
                if (t == 0 || e->weak)
                    continue;
                if (!t->sheet->locked)
                    incSegRefCnt(t->sheet);
            }
        }
    }
}
