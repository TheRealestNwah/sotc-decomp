/* Sheet file system: finds files on the disc through the segment, map and
 * special-file tables, or through an override sheet when one is set. */

#include "port.h"
#include "manager/sheetfs.h"

extern int D_00139F04;
extern Ptn rootPtn;
extern void *B_001517B8;
extern int B_001517BC;
extern NameEntry *B_001517C0;
extern int B_001517C8[2];
extern int B_001517D0[2];
extern int B_001517D8;
extern char *B_001517DC;
extern SegEntry *B_001517E0;
extern MapList B_001517E8;
extern FileList B_001517F0;
extern int *B_001517F4; /* B_001517F0.entries */
extern FileList B_001517F8;
extern FileEntry *B_001517FC; /* B_001517F8.entries */
extern SpecialFiles B_00151800;
extern int sheetFsLanguageCode;

extern int strcmp(const char *, const char *);
extern int memcmp(const void *, const void *, unsigned int);
extern unsigned int strlen(const char *);
extern char *strchr(const char *, int);
extern void *memset(void *, int, unsigned int);
extern void *iosMallocAlign(Ptn *, int, int);
extern int IosGetMergeDataFileName();
extern void iosCdStInit(int);
extern void iosCdStRead(void *, int);
extern void iosCdStStart(int);
extern void iosCdStStop(void);
extern void iosCdStSkip(EE_LONG);
extern void iosCdStSectorAlignSkip(void);
extern void iosCdSetMode(int mode);
extern void iosIopRead(int, int, int);
extern void iosJumpRecoverPoint(const char *, ...);

static int func_000E1030(Sheet *sheet, SheetEntry *key);

static const char RO_001419E0[] = "stagetexseg_def";

/* Reads the tables from the start of the merged data file. */
static void func_000DFEB0(void)
{
    int size;
    int nMap;
    int len;
    int nSpec;
    int strSize;
    int dataSize;
    int i;
    int j;
    int k;
    int m;

    iosCdStStart(0);
    iosCdStRead(B_001517C8, 8);
    iosCdStRead(B_001517D0, 8);
    iosCdStRead(&B_001517D8, 4);
    iosCdStRead(&size, 4);
    B_001517DC = iosMallocAlign(&rootPtn, size, 0x10);
    iosCdStRead(B_001517DC, size);
    B_001517E0 = iosMallocAlign(&rootPtn, B_001517D8 * sizeof(SegEntry), 0x10);
    for (i = 0; i < B_001517D8; i++) {
        SegEntry *e = &B_001517E0[i];
        char *p = B_001517DC;
        for (j = 0; j < i; j++) {
            p = strchr(p, 0) + 1;
        }
        e->name = p;
        iosCdStRead(&e->count, 4);
        e->map = iosMallocAlign(&rootPtn, e->count * 2, 4);
        iosCdStRead(e->map, e->count * 2);
        iosCdStRead(&e->nTab, 4);
        iosCdStRead(&e->nLang, 4);
        e->tab = e->nTab != 0 ? iosMallocAlign(&rootPtn, e->nTab * 8, 4) : 0;
        for (j = 0; j < e->nTab; j++) {
            iosCdStRead(&e->tab[j], 8);
        }
        e->langTab = e->nLang != 0 ? iosMallocAlign(&rootPtn, e->nLang * 8, 4) : 0;
        for (j = 0; j < e->nLang; j++) {
            iosCdStRead(&e->langTab[j], 8);
        }
    }
    iosCdStRead(&nMap, 4);
    B_001517E8.count = nMap;
    B_001517E8.entries = iosMallocAlign(&rootPtn, nMap * sizeof(MapEntry), 0x10);
    B_001517C0 = iosMallocAlign(&rootPtn, nMap * sizeof(NameEntry), 0x10);
    for (k = 0; k < nMap; k++) {
        MapEntry *m = &B_001517E8.entries[k];
        NameEntry *n;
        iosCdStRead(&len, 4);
        m->name = iosMallocAlign(&rootPtn, len, 4);
        iosCdStRead(m->name, len);
        iosCdStRead(&m->n0, 4);
        iosCdStRead(&m->n1, 4);
        iosCdStRead(&m->n2, 4);
        m->tab[0] = iosMallocAlign(&rootPtn, m->n0 * 8, 0x10);
        m->tab[1] = iosMallocAlign(&rootPtn, m->n0 * 8, 0x10);
        m->tab[2] = iosMallocAlign(&rootPtn, m->n1 * 8, 0x10);
        m->tab[3] = iosMallocAlign(&rootPtn, m->n1 * 8, 0x10);
        m->tab[4] = iosMallocAlign(&rootPtn, m->n2 * 8, 0x10);
        m->tab[5] = iosMallocAlign(&rootPtn, m->n2 * 8, 0x10);
        for (i = 0; i < m->n0; i++) {
            iosCdStRead(&m->tab[0][i], 8);
        }
        for (i = 0; i < m->n0; i++) {
            iosCdStRead(&m->tab[1][i], 8);
        }
        for (i = 0; i < m->n1; i++) {
            iosCdStRead(&m->tab[2][i], 8);
        }
        for (i = 0; i < m->n1; i++) {
            iosCdStRead(&m->tab[3][i], 8);
        }
        for (i = 0; i < m->n2; i++) {
            iosCdStRead(&m->tab[4][i], 8);
        }
        for (i = 0; i < m->n2; i++) {
            iosCdStRead(&m->tab[5][i], 8);
        }
        n = &B_001517C0[k];
        n->name = m->name;
        iosCdStRead(&n->count, 4);
        n->data = iosMallocAlign(&rootPtn, n->count * 0xC, 0x10);
        iosCdStRead(n->data, n->count * 0xC);
    }
    iosCdStRead(&B_001517F0.count, 4);
    B_001517F0.entries = iosMallocAlign(&rootPtn, B_001517F0.count * 8, 0x10);
    for (j = 0; j < B_001517F0.count; j++) {
        iosCdStRead(&B_001517F0.entries[j], 8);
    }
    iosCdStRead(&B_001517F8.count, 4);
    B_001517F8.entries = iosMallocAlign(&rootPtn, B_001517F8.count * 8, 0x10);
    for (j = 0; j < B_001517F8.count; j++) {
        iosCdStRead(&B_001517F8.entries[j], 8);
    }

    iosCdStRead(&nSpec, 4);
    B_00151800.count = nSpec;
    if (nSpec != 0) {
        char *s;
        char *buf;
        int l;
        B_00151800.entries = iosMallocAlign(&rootPtn, nSpec * sizeof(SpecialFile), 0x10);
        iosCdStRead(&strSize, 4);
        buf = iosMallocAlign(&rootPtn, strSize, 0x10);
        iosCdStRead(buf, strSize);
        s = buf;
        for (l = 0; l < nSpec; l++) {
            SpecialFile *f = &B_00151800.entries[l];
            f->name = s;
            s += strlen(s) + 1;
        }
        for (l = 0; l < nSpec; l++) {
            SpecialFile *f = &B_00151800.entries[l];
            iosCdStRead(&f->size, 4);
            iosCdStRead(&dataSize, 4);
            f->data = iosMallocAlign(&rootPtn, dataSize, 4);
            iosCdStRead(f->data, dataSize);
        }
    }
    iosCdStStop();
    for (m = 0; m < B_001517D8; m++) {
        SegEntry *e = &B_001517E0[m];
        if (strcmp(e->name, RO_001419E0) == 0) {
            B_001517BC = e->count;
            B_001517B8 = iosMallocAlign(&rootPtn, B_001517BC * 8, 0x10);
            memset(B_001517B8, 0, B_001517BC * 8);
            break;
        }
    }
}

void sheetFsDataRead(int unused, void *buffer, int size)
{
    iosCdStRead(buffer, size);
}

void sheetFsSkipRead(int context, EE_LONG size)
{
    iosCdStSkip(size);
}

void sheetFsSectorAlignSkip(void)
{
    iosCdStSectorAlignSkip();
}

void sheetFsLoadBootData(void (*cb)(int, int), Ptn *unusedPartition)
{
    iosCdStStart(B_001517C8[0]);
    cb(0, 0);
    iosCdStStop();
}

void sheetFsLoadRootSegment(void (*cb)(int, int), Ptn *unusedPartition)
{
    iosCdStStart(B_001517D0[0]);
    cb(0, 0);
    iosCdStStop();
}

/* Streams entry idx of the named segment table to cb. */
static inline void loadSeg(char *name, int idx, void (*cb)(int, int))
{
    struct {
        char flag;
        char pad1[3];
        short idx;
        char pad6[2];
    } req;
    Tag6 tag;
    int pos = -1;
    SegEntry *e;

    if (D_00139F04 != 0) {
        tag = *(Tag6 *)"stage";
        req.idx = idx;
        if (strcmp((char *)&tag, name) == 0)
            req.flag = 0;
        else
            req.flag = 1;
        pos = func_000E1030((Sheet *)D_00139F04, (SheetEntry *)&req);
    }
    if (pos < 0) {
        int i = 0;
        e = 0;
        for (; i < B_001517D8; i++) {
            e = &B_001517E0[i];
            if (strcmp(name, e->name) == 0)
                goto found;
        }
        iosJumpRecoverPoint("sheetFsLoadSegmentIndex: %s not foune", name);
    found:
        {
            int m = e->map[idx];
            if ((m & 0x8000) == 0)
                pos = *(int *)((char *)e->tab + m * 8);
            else {
                int lang = sheetFsLanguageCode;
                int t = (int)e->langTab;
                int t2;
                m &= 0x7FFF;
                t2 = m * 8 + t;
                pos = *(int *)(lang * 8 + t2 - 8);
            }
        }
    }
    iosCdStStart(pos);
    cb(0, 0);
    iosCdStStop();
}

void sheetFsLoadSegmentIndex(char *name, int unused, int idx, void (*cb)(int, int))
{
    struct {
        char flag;
        char pad1[3];
        short idx;
        char pad6[2];
    } req;
    Tag6 tag;
    int pos = -1;
    SegEntry *e;

    if (D_00139F04 != 0) {
        tag = *(Tag6 *)"stage";
        req.idx = idx;
        if (strcmp((char *)&tag, name) == 0)
            req.flag = 0;
        else
            req.flag = 1;
        pos = func_000E1030((Sheet *)D_00139F04, (SheetEntry *)&req);
    }
    if (pos < 0) {
        int i = 0;
        e = 0;
        for (; i < B_001517D8; i++) {
            e = &B_001517E0[i];
            if (strcmp(name, e->name) == 0)
                goto found;
        }
        iosJumpRecoverPoint("sheetFsLoadSegmentIndex: %s not foune", name);
    found:
        {
            int m = e->map[idx];
            if ((m & 0x8000) == 0)
                pos = *(int *)((char *)e->tab + m * 8);
            else {
                int lang = sheetFsLanguageCode;
                int t = (int)e->langTab;
                int t2;
                m &= 0x7FFF;
                t2 = m * 8 + t;
                pos = *(int *)(lang * 8 + t2 - 8);
            }
        }
    }
    iosCdStStart(pos);
    cb(0, 0);
    iosCdStStop();
}

void sheetFsLoadMap(char *name, int dataType, int blockType, int idx, int e, void (*cb)(int, int))
{
    struct {
        char flag;
        char dataType;
        char blockType;
        char e;
        char pad4[2];
        short idx;
    } req;
    int pos = -1;
    MapEntry *ent = 0;
    FileEntry *tab = 0;

    if (D_00139F04 != 0) {
        req.flag = 2;
        req.e = e;
        req.dataType = dataType;
        req.blockType = blockType;
        req.idx = idx;
        pos = func_000E1030((Sheet *)D_00139F04, (SheetEntry *)&req);
    }
    if (pos < 0) {
        int i;
        for (i = 0; i < B_001517E8.count; i++) {
            ent = &B_001517E8.entries[i];
            if (strcmp(name, ent->name) == 0)
                goto found;
        }
        iosJumpRecoverPoint("sheetFsLoadMap:world name %s not found\n", name);
    found:
        if (dataType == 2 && blockType == 0)
            tab = ent->tab[0];
        else if (dataType == 2 && blockType == 1)
            tab = ent->tab[1];
        else if (dataType == 1 && blockType == 0)
            tab = ent->tab[2];
        else if (dataType == 1 && blockType == 1)
            tab = ent->tab[3];
        else if (dataType == 0 && blockType == 0)
            tab = ent->tab[4];
        else if (dataType == 0 && blockType == 1)
            tab = ent->tab[5];
        else
            iosJumpRecoverPoint("sheetFsLoadMap:world name %s param error dataType:%d blockType:%d\n", name, dataType,
                    blockType);
        pos = tab[idx].offset;
    }
    iosCdStStart(pos);
    cb(0, 0);
    iosCdStStop();
}

static const char RO_00141A90[] = "DEFAULT";

void sheetFsLoadStageTex(int idx, void (*cb)(int, int))
{
    loadSeg((char *)RO_001419E0, idx, cb);
}

void sheetFsLoadAdpcmInt(int a, int i, int off, int buf, int size)
{
    int *t = B_001517F4 + i * 2;
    iosIopRead(*t + off, buf, size);
}

static inline FileEntry *fileEntry(int file)
{
    return &B_001517FC[file];
}

void sheetFsLoadDirectFile(int file, int offset, void *destination, int size)
{
    int sector = offset / 2048;
    int skip = offset % 2048;
    iosCdStStart(fileEntry(file)->offset + sector);
    if (skip) {
        char discarded[skip];
        iosCdStRead(discarded, skip);
    }
    iosCdStRead(destination, size);
    iosCdStStop();
}

int sheetFsGetDirectFileSize(int i)
{
    return *(int *)((char *)B_001517FC + (i << 3) + 4);
}

SpecialFile *sheetFsSrhSpecialFs(const char *name)
{
    int i = 0;
    if (B_00151800.count > 0) {
        int offset = 0;
        do {
            SpecialFile *entry = (SpecialFile *)((char *)B_00151800.entries + offset);
            offset += sizeof(SpecialFile);
            if (strcmp(entry->name, name) == 0) return entry;
        } while (++i < B_00151800.count);
    }
    return 0;
}

void sheetFsSetSpecialFs(int fs, int mode)
{
    D_00139F04 = fs;
    iosCdSetMode(fs != 0 && mode != 0);
}

void sheetFsInit(void)
{
    iosCdStInit(IosGetMergeDataFileName());
    func_000DFEB0();
}

int sheetFsGetStageTexSegIndex(int x, int y)
{
    return ((StageTex *)B_001517C0->data)[(4 - y) * 10 + (x + 5) % 10].seg;
}

/* Looks a request up in the override sheet; returns the disc position or -1. */
static int func_000E1030(Sheet *sheet, SheetEntry *key)
{
    SheetEntry *e = sheet->entries;
    int i;

    for (i = 0; i < sheet->count; i++, e++) {
        signed char t = e->type;

        if (key->type != t)
            continue;
        switch (key->type) {
        case 0:
        case 1:
            if (key->id == e->id)
                goto found;
            break;
        case 3:
        case 4:
            if (key->id == e->id)
                goto found_lang;
            break;
        case 2:
            key->id = 0;
            if (memcmp(key, e, 8) == 0)
                goto found;
            break;
        }
    }
    return -1;
found:
    return e->value[0];
found_lang:
    return e->value[sheetFsLanguageCode * 2];
}
