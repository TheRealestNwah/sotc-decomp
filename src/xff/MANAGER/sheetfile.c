/* Sheet file loading. Needs -fno-strict-aliasing (config/ee_cflags.json). */

#include "port.h"
#include "manager/sheetfile.h"

extern StageSegDef _StageSegDef;
extern TexSegDef _TexSegDef;
extern int sheetFsLanguageCode;
extern void *DldSysUndefSymbol;
extern void sheetFsInit(void);
extern void sheetFsDataRead(void *, void *, int);
extern void sheetFsSkipRead(void *, int);
#ifdef TARGET_PC
#define sheetFsSkipRead(a0, a1) ((void (*)(int, long long))sheetFsSkipRead)(a0, a1)
#endif
extern void sheetFsSectorAlignSkip(void *);
extern void sheetFsLoadSegmentIndex(int, int, int, void (*)(void *), Ptn *);
extern void sheetFsLoadRootSegment(void (*)(void *), Ptn *);
extern void sheetFsLoadBootData(void (*)(void *), Ptn *);
extern void sheetFsLoadMap(int, int, int, int, int, void (*)(void *), Ptn *);
extern void sheetFsLoadStageTex(int, void (*)(void *), Ptn *);
extern void *iosMallocAlign(void *, int, int);
extern void iosJumpRecoverPoint(const char *, ...);
extern char *sheetIdToName(int);
extern SheetObj *sheetHeaderObjSearchSheetId(int);
extern SegObj *sheetMgrSheetHeaderSearchSheetDataObj(void *, int);
extern SegObj *sheetMgrSearchSheetDataObj(int, int);
extern void sheetMgrAddSegInitList(SegObj *);
extern void sheetMgrAddSegLoadList(SegObj *);
extern int sheetMgrCheckSegInitList(SegObj *);
extern SegObj *sheetMgrGetSegInitHeader(void);
extern SegObj *sheetMgrGetSegLoadHeader(void);
extern void sheetMgrResolve(int);

static SheetEvent unloadEvent;
static SheetTransform sheetTransform;
static Ptn *sheetPartition;
static int mapBlockType;
static int mapBlockCount;
static BootDataFunc bootSecond;
static BootDataFunc bootFirst;
static BootFileFunc bootFile;

static int bootFileIndex = 1;

static const char readOver[] = "sheetFileRead:file size over\n";

static void func_000E1E98(void *fs);
static void T_000E1EB0(void *fs);
static void T_000E1EC8(void *fs);

static inline SheetEvent *setUnloadEvent(SegHeader *segment, int row, int offset, int size)
{
    SheetEvent *event = &unloadEvent;

    event->offset = offset;
    event->size = size;
    event->file = 0;
    event->segment = segment;
    event->row = row;
    return event;
}

/* Runs the unload function of every loaded field of a segment. */
void sheetFileUnloadCallBack(SegObj *obj)
{
    SegHeader *header = obj->header;
    int rows = header->rows;
    SheetLayout *layout = header->layout;
    int i;
    int j;

    for (i = 0; i < rows; i++) {
        char *record = header->data + layout->stride * i;

        for (j = 0; j < layout->fieldCount; j++) {
            SheetUnload unload = layout->fields[j].unload;
            int offset = layout->fields[j].offset;

            if (unload != 0) {
                SheetFieldData *field = (SheetFieldData *)(record + offset);
                int data = field->data;

                if (data != 0) {
                    SheetEvent *event = setUnloadEvent(header, i, offset, field->size);

                    if (event == 0)
                        iosJumpRecoverPoint("sheetFileUnloadCallBack:file %s not open\n", data);
                    unload(event, data, field->value);
                }
            }
        }
    }
}

/* Counts a user of the segment. */
static inline void incSegRefCnt(SegObj *s)
{
    if (s->refs < 0x1FF)
        s->refs++;
    else {
        SegHeader *h = s->header;

        iosJumpRecoverPoint("incSegRefCnt:seg ref over %s:%s\n", h->layout->name, h->name);
    }
}

static inline SegHeader *getImport(SegImport *e)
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
            SegObj *s;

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
                    SheetObj *obj;

                    sheetFsDataRead(fs, name, nameSize);
                    data = iosMallocAlign(sheetPartition, size, 0x10);
                    sheetFsDataRead(fs, data, size);
                    obj = sheetHeaderObjSearchSheetId(sheet);
                    /* The EUC-JP text says "not found". */
                    if (obj == 0)
                        iosJumpRecoverPoint("_loadSegIndexCallBack:sheet %s"
                                            "\xa4\xac\xa4\xdf\xa4\xc4\xa4\xab\xa4\xea\xa4\xde\xa4\xbb\xa4\xf3\n",
                                            sheetIdToName(sheet));
                    s = sheetTransform(data, size, obj->id);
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
                SegObj *s;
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
        SegObj *s;

        for (s = sheetMgrGetSegInitHeader(); s != 0; s = s->initNext) {
            if (s->sheet->header->init != 0)
                s->sheet->header->init(s->header);
        }
    }
    {
        SegObj *s;

        for (s = sheetMgrGetSegLoadHeader(); s != 0; s = s->loadNext) {
            SegHeader *header = s->header;
            int i;

            incSegRefCnt(s);
            for (i = 0; i < header->importCount; i++) {
                SegImport *e = &header->imports[i];
                SegHeader *t;

                if (e->lang != 0 && e->lang != sheetFsLanguageCode)
                    continue;
                t = getImport(e);
                if (t == 0 || e->weak)
                    continue;
                if (!t->obj->locked)
                    incSegRefCnt(t->obj);
            }
        }
    }
}

/* Callback for a map's blocks: hands each block, with its texture segment if it has one, to the stage segment's
   load function. */
static void T_000E1870(void *fs)
{
    int n = mapBlockCount;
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
            StageLoad load = _StageSegDef.fields[0].load;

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
                load(&event, 0, 0, 0, x, y, mapBlockType);
            }
        } else {
            SegHeader *texture = 0;

            sheetFsDataRead(fs, &x, 4);
            sheetFsDataRead(fs, &y, 4);
            sheetFsDataRead(fs, &id, 4);
            sheetFsDataRead(fs, &dataSize, 4);
            {
                char array[dataSize];
                StageLoad load = _StageSegDef.fields[0].load;
                SegObj *s;

                data = array;
                s = sheetMgrSheetHeaderSearchSheetDataObj(_TexSegDef.header, id);
                if (s != 0)
                    texture = s->header;
                ASM_BARRIER("" : : "r"(data)); /* keeps the array address in its own register, as in the Original */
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
                    load(&event2, data, texture, size, x, y, mapBlockType);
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
            ASM_BARRIER(""); /* lengthens the loop constant's life by one, for the Original's register choice */
            sheetFsSectorAlignSkip(fs);
        }
    }
}

/* Callback for the boot data: two blocks for the boot functions, then a list of files. */
static void T_000E1AD0(void *fs)
{
    int size0;
    int size1;
    int count;
    int nameLen;
    int size2;
    void *p0;
    void *p;
    int i;

    i = 0;
    sheetFsDataRead(fs, &size0, 4);
    p = iosMallocAlign(sheetPartition, size0, 0x10);

    sheetFsDataRead(fs, p, size0);
    p0 = p;
    sheetFsDataRead(fs, &size1, 4);
    p = iosMallocAlign(sheetPartition, size1, 0x10);
    sheetFsDataRead(fs, p, size1);
    sheetFsDataRead(fs, &count, 4);
    {
        register BootDataFunc first REGPIN("$7") = bootFirst;

        first(p0, 0, count);
    }
    {
        register BootDataFunc second REGPIN("$2") = bootSecond;

        second(p, size1, 0);
    }
    {
        register int c REGPIN("$3") = count;

        if (c <= 0)
            return;
    }
    for (; i < count; i++) {
        sheetFsDataRead(fs, &nameLen, 4);
        sheetFsDataRead(fs, &size2, 4);
        {
            char name[nameLen];

            sheetFsDataRead(fs, name, nameLen);
            p = iosMallocAlign(sheetPartition, size2, 0x10);
            sheetFsDataRead(fs, p, size2);
            bootFile(p, bootFileIndex++);
        }
    }
}

/* Reads more of the field's data, for its load function. */
void sheetFileRead(SheetEvent *event, void *out, int size)
{
    SheetFile *file = event->file;

    sheetFsDataRead(file->fs, out, size);
    file->used += size;
    if (file->size < file->used)
        iosJumpRecoverPoint(readOver);
}

/* The row that the event is about. */
char *sheetFileGetDataAdrs(SheetEvent *event)
{
    SegHeader *segment = event->segment;
    char *data = segment->data;

    if (data != 0)
        data += segment->layout->stride * event->row;
    return data;
}

/* The size of the field's data. */
int sheetFileGetSize(SheetEvent *event)
{
    return event->size;
}

/* Loads the segments of one index of a sheet file. */
void sheetFileLoadSegmentIndex(SheetFileId *file, int index, Ptn *partition, SheetTransform transform)
{
    int *archive = file->archive;

    sheetTransform = transform;
    sheetPartition = partition;
    sheetFsLoadSegmentIndex(*archive, file->id, index, func_000E1E98, partition);
}

/* Loads the root segments. */
void sheetFileLoadRootSegment(Ptn *partition, SheetTransform transform)
{
    sheetTransform = transform;
    sheetPartition = partition;
    sheetFsLoadRootSegment(T_000E1EB0, partition);
}

/* Loads the boot data and hands its parts to the three functions. */
void sheetFileLoadBootData(Ptn *partition, BootDataFunc first, BootDataFunc second, BootFileFunc file)
{
    bootFirst = first;
    bootSecond = second;
    bootFile = file;
    sheetPartition = partition;
    sheetFsLoadBootData(T_000E1AD0, partition);
}

/* Loads map blocks. */
void sheetFileLoadMap(int name, int blockType, int c, int d, int count, Ptn *partition, SheetTransform transform)
{
    sheetTransform = transform;
    sheetPartition = partition;
    mapBlockType = blockType;
    mapBlockCount = count;
    sheetFsLoadMap(name, blockType, c, d, count, T_000E1870, partition);
}

/* Loads a stage's textures. */
void sheetFileLoadStageTex(int stage, Ptn *partition, SheetTransform transform)
{
    sheetTransform = transform;
    sheetPartition = partition;
    sheetFsLoadStageTex(stage, T_000E1EC8, partition);
}

/* Starts the sheet file system. */
void sheetfileInit(void)
{
    sheetFsInit();
}

/* Callbacks for the segment, root segment and stage texture files. */
static void func_000E1E98(void *fs)
{
    func_000E1270(fs, 1);
}

static void T_000E1EB0(void *fs)
{
    func_000E1270(fs, 1);
}

static void T_000E1EC8(void *fs)
{
    func_000E1270(fs, 0);
}
